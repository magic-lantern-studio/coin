/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DCubeMapsP.h"

#include <cmath>
#include <vector>

#include <Inventor/C/glue/gl.h>
#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>
#include <Inventor/X3Dnodes/SoX3DGeneratedCubeMapTexture.h>
#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoLight.h>
#include <Inventor/nodes/SoMatrixTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoTransformSeparator.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"

namespace {

struct Request {
  SoX3DGeneratedCubeMapTexture * node; // has a reference
  SbMatrix matrix;
};

struct Current {
  Current(void) : depth(0), node(NULL) { }
  int depth; // of the scenes
  std::vector<Request> requests;
  const SoX3DGeneratedCubeMapTexture * node; // the one whose images are being drawn
};

Current &
get_current(void)
{
  static thread_local Current current;
  return current;
}

// Everything in OpenGL which another action changes. This restores it.
class SavedState {
public:
  SavedState(const cc_glglue * glueptr) : glue(glueptr) {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_ALL_ATTRIB_BITS);
    glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT, &this->framebuffer);
    glGetFloatv(GL_PROJECTION_MATRIX, this->projection);
    glGetFloatv(GL_MODELVIEW_MATRIX, this->modelview);
  }
  ~SavedState() {
    cc_glglue_glBindFramebuffer(this->glue, GL_FRAMEBUFFER_EXT, GLuint(this->framebuffer));
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(this->projection);
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(this->modelview);
    glPopClientAttrib();
    glPopAttrib(); // this also restores the matrix mode
  }
private:
  const cc_glglue * glue;
  GLint framebuffer;
  GLfloat projection[16], modelview[16];
};

// What an action expects at the start.
void
reset_state(const cc_glglue * glue)
{
  GLint numlights = 0, numplanes = 0;
  glGetIntegerv(GL_MAX_LIGHTS, &numlights);
  glGetIntegerv(GL_MAX_CLIP_PLANES, &numplanes);
  for (GLint i = 0; i < numlights; i++) glDisable(GLenum(GL_LIGHT0 + i));
  for (GLint i = 0; i < numplanes; i++) glDisable(GLenum(GL_CLIP_PLANE0 + i));
  static const GLenum others[] = { GL_FOG, GL_BLEND, GL_ALPHA_TEST, GL_SCISSOR_TEST, GL_STENCIL_TEST, GL_POLYGON_STIPPLE, GL_CULL_FACE };
  for (size_t i = 0; i < sizeof(others) / sizeof(others[0]); i++) glDisable(others[i]);
  static const GLenum targets[] = { GL_TEXTURE_2D, GL_TEXTURE_3D, GL_TEXTURE_CUBE_MAP, GL_TEXTURE_GEN_S, GL_TEXTURE_GEN_T, GL_TEXTURE_GEN_R, GL_TEXTURE_GEN_Q };
  for (int unit = cc_glglue_max_texture_units(glue) - 1; unit >= 0; unit--) {
    cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + unit));
    for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); i++) glDisable(targets[i]);
  }
  glEnable(GL_DEPTH_TEST);
  glDepthMask(GL_TRUE);
  glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
  glDepthRange(0.0, 1.0);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

// A framebuffer for one of the images.
class Framebuffer {
public:
  Framebuffer(const cc_glglue * glueptr, const int size) : glue(glueptr) {
    cc_glglue_glGenFramebuffers(this->glue, 1, &this->framebuffer);
    cc_glglue_glGenRenderbuffers(this->glue, 2, this->buffers);
    cc_glglue_glBindFramebuffer(this->glue, GL_FRAMEBUFFER_EXT, this->framebuffer);
    static const GLenum formats[] = { GL_RGBA8, GL_DEPTH_COMPONENT24 }, attachments[] = { GL_COLOR_ATTACHMENT0_EXT, GL_DEPTH_ATTACHMENT_EXT };
    for (int i = 0; i < 2; i++) {
      cc_glglue_glBindRenderbuffer(this->glue, GL_RENDERBUFFER_EXT, this->buffers[i]);
      cc_glglue_glRenderbufferStorage(this->glue, GL_RENDERBUFFER_EXT, formats[i], size, size);
      cc_glglue_glFramebufferRenderbuffer(this->glue, GL_FRAMEBUFFER_EXT, attachments[i], GL_RENDERBUFFER_EXT, this->buffers[i]);
    }
    cc_glglue_glBindRenderbuffer(this->glue, GL_RENDERBUFFER_EXT, 0);
  }
  ~Framebuffer() {
    cc_glglue_glBindFramebuffer(this->glue, GL_FRAMEBUFFER_EXT, 0);
    cc_glglue_glDeleteRenderbuffers(this->glue, 2, this->buffers);
    cc_glglue_glDeleteFramebuffers(this->glue, 1, &this->framebuffer);
  }
  SbBool isComplete(void) const {
    return cc_glglue_glCheckFramebufferStatus(this->glue, GL_FRAMEBUFFER_EXT) == GL_FRAMEBUFFER_COMPLETE_EXT;
  }
private:
  Framebuffer(const Framebuffer &); // not implemented
  Framebuffer & operator=(const Framebuffer &);
  const cc_glglue * glue;
  GLuint framebuffer, buffers[2];
};

// How the camera is turned for each side.
SbRotation
get_rotation(const int side)
{
  const float quarter = float(M_PI) / 2.0f;
  switch (side) {
  case SoX3DEnvironmentTextureNode::BACK: return SbRotation(SbVec3f(0.0f, 1.0f, 0.0f), 2.0f * quarter);
  case SoX3DEnvironmentTextureNode::LEFT: return SbRotation(SbVec3f(0.0f, 1.0f, 0.0f), quarter);
  case SoX3DEnvironmentTextureNode::RIGHT: return SbRotation(SbVec3f(0.0f, 1.0f, 0.0f), -quarter);
  case SoX3DEnvironmentTextureNode::TOP: return SbRotation(SbVec3f(1.0f, 0.0f, 0.0f), quarter);
  case SoX3DEnvironmentTextureNode::BOTTOM: return SbRotation(SbVec3f(1.0f, 0.0f, 0.0f), -quarter);
  default: return SbRotation::identity();
  }
}

// The scene, with the camera first, and with the lights from outside of it.
SoSeparator *
make_root(SoState * state, SoNode * scene, SoPerspectiveCamera * camera)
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  root->renderCaching = SoSeparator::OFF;
  root->addChild(camera);
  const SbMatrix toworld = SoViewingMatrixElement::get(state).inverse();
  const SoNodeList & lights = SoLightElement::getLights(state);
  for (int i = 0; i < lights.getLength(); i++) {
    // A SoTransformSeparator keeps the light, but not the matrix.
    SoTransformSeparator * group = new SoTransformSeparator;
    SoMatrixTransform * transform = new SoMatrixTransform;
    transform->matrix = SoLightElement::getMatrix(state, i) * toworld;
    group->addChild(transform);
    group->addChild(lights[i]);
    root->addChild(group);
  }
  SoMatrixTransform * transform = new SoMatrixTransform;
  transform->matrix = SoModelMatrixElement::get(state);
  root->addChild(transform);
  root->addChild(scene);
  return root;
}

// Returns FALSE if OpenGL can not do it.
SbBool
render(SoGLRenderAction * action, SoNode * scene, const Request & request, const int wanted, SbImage images[6])
{
  SoState * state = action->getState();
  const int context = SoGLCacheContextElement::get(state);
  const cc_glglue * glue = cc_glglue_instance(context);
  if (!glue->has_fbo) return FALSE;
  GLint limits[2] = { 0, 0 };
  glGetIntegerv(GL_MAX_CUBE_MAP_TEXTURE_SIZE, &limits[0]);
  glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE_EXT, &limits[1]);
  const int size = SbMin(wanted, int(SbMin(limits[0], limits[1])));
  if (size < 1) return FALSE;

  SoPerspectiveCamera * camera = new SoPerspectiveCamera;
  SoSeparator * root = make_root(state, scene, camera);
  const SbViewportRegion region(static_cast<short>(size), static_cast<short>(size));
  SbVec3f position, scale;
  SbRotation rotation, scaleorientation;
  request.matrix.getTransform(position, rotation, scale, scaleorientation);
  camera->position = position;
  camera->heightAngle = float(M_PI) / 2.0f;
  SoGetBoundingBoxAction boxaction(region);
  boxaction.apply(root);
  const SbBox3f box = boxaction.getBoundingBox();
  float farthest = 100.0f;
  if (!box.isEmpty()) {
    SbVec3f most;
    for (int i = 0; i < 3; i++) most[i] = SbMax(std::fabs(box.getMin()[i] - position[i]), std::fabs(box.getMax()[i] - position[i]));
    if (most.length() > 0.0f) farthest = most.length() * 1.01f;
  }
  camera->farDistance = farthest;
  camera->nearDistance = farthest / 5000.0f;

  SbBool ok;
  {
    const SavedState saved(glue);
    const Framebuffer framebuffer(glue, size);
    ok = framebuffer.isComplete();
    if (ok) {
      SoGLRenderAction sides(region);
      sides.setCacheContext(uint32_t(context));
      sides.setTransparencyType(action->getTransparencyType());
      std::vector<unsigned char> pixels(size_t(size) * size_t(size) * 3);
      const SbBool invalid = SoCacheElement::setInvalid(FALSE);
      for (int i = 0; i < 6; i++) {
        camera->orientation = get_rotation(i) * rotation;
        reset_state(glue);
        glViewport(0, 0, size, size);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        sides.apply(root);
        // SoOffscreenRenderer and applications can have left other values.
        glPixelStorei(GL_PACK_ROW_LENGTH, 0);
        glPixelStorei(GL_PACK_SKIP_ROWS, 0);
        glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, 0, size, size, GL_RGB, GL_UNSIGNED_BYTE, &pixels[0]);
        images[i].setValue(SbVec2s(static_cast<short>(size), static_cast<short>(size)), 3, &pixels[0]);
      }
      (void) SoCacheElement::setInvalid(invalid);
    }
  }
  root->unref();
  return ok;
}

} // namespace

SoX3DCubeMaps::Scope::Scope(void)
{
  get_current().depth++;
}

SoX3DCubeMaps::Scope::~Scope()
{
  Current & current = get_current();
  if (--current.depth > 0 || current.node) return;
  for (size_t i = 0; i < current.requests.size(); i++) current.requests[i].node->unref();
  current.requests.clear();
}

void
SoX3DCubeMaps::Scope::finish(SoGLRenderAction * action, SoNode * scene)
{
  Current & current = get_current();
  if (current.depth != 1 || current.node || current.requests.empty()) return;
  // The nodes keep their references until this object is destroyed.
  const std::vector<Request> requests = current.requests;
  for (size_t i = 0; i < requests.size(); i++) {
    SoX3DGeneratedCubeMapTexture * node = requests[i].node;
    SbImage images[6];
    current.node = node;
    const SbBool ok = render(action, scene, requests[i], node->size.getValue(), images);
    current.node = NULL;
    if (ok) node->setImages(images);
    else {
      static SbBool first = TRUE;
      if (first) {
        first = FALSE;
        SoDebugError::postWarning("SoX3DGeneratedCubeMapTexture", "This version of OpenGL can not be used to generate textures.");
      }
    }
  }
}

SbBool
SoX3DCubeMaps::isRendering(void)
{
  return get_current().node != NULL;
}

SbBool
SoX3DCubeMaps::isFor(SoNode * texture)
{
  const SoX3DGeneratedCubeMapTexture * node = get_current().node;
  if (!node || !texture) return FALSE;
  if (texture == node) return TRUE;
  if (!texture->isOfType(SoX3DMultiTexture::getClassTypeId())) return FALSE;
  const SoMFNode & textures = static_cast<SoX3DMultiTexture *>(texture)->texture;
  for (int i = 0; i < textures.getNum(); i++) if (textures[i] == node) return TRUE;
  return FALSE;
}

void
SoX3DCubeMaps::request(SoX3DGeneratedCubeMapTexture * node, const SbMatrix & matrix)
{
  Current & current = get_current();
  if (current.depth == 0 || current.node) return;
  // The first one is used if there are several shapes.
  for (size_t i = 0; i < current.requests.size(); i++) if (current.requests[i].node == node) return;
  node->ref();
  const Request request = { node, matrix };
  current.requests.push_back(request);
}


#endif // HAVE_X3D
