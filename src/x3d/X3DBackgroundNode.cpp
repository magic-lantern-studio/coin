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

/*!
  \class SoX3DBackgroundNode SoX3DBackgroundNode.h Inventor/X3Dnodes/SoX3DBackgroundNode.h
  \brief The SoX3DBackgroundNode class is the base class for X3D backgrounds.

  \ingroup coin_X3Dnodes

  It is drawn behind everything else, and follows the camera. In an SoX3DScene, the
  scene draws the background which is bound. Other background nodes are drawn
  where they are in the scene graph, whether they are bound or not. See ISO/IEC
  19775-1, 24.2.1.
*/

/*!
  \var SoMFFloat SoX3DBackgroundNode::groundAngle
  The angles from straight down for the ground colors, except the first.
*/

/*!
  \var SoMFColor SoX3DBackgroundNode::groundColor
  The colors of the ground, with the first one straight down.
*/

/*!
  \var SoMFFloat SoX3DBackgroundNode::skyAngle
  The angles from straight up for the sky colors, except the first.
*/

/*!
  \var SoMFColor SoX3DBackgroundNode::skyColor
  The colors of the sky, with the first one straight up.
*/

/*!
  \var SoSFFloat SoX3DBackgroundNode::transparency
  Transparency of the sky and the ground.
*/

#include <Inventor/X3Dnodes/SoX3DBackgroundNode.h>

#include <cmath>
#include <vector>

#include <Inventor/SbRotation.h>
#include <Inventor/SbViewVolume.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoDepthBufferElement.h>
#include <Inventor/elements/SoDrawStyleElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLLazyElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoProjectionMatrixElement.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "coindefs.h"
#include "glue/glp.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

static SbMatrix
get_rotation(const SbMatrix & matrix)
{
  SbVec3f translation, scale;
  SbRotation rotation, scaleorientation;
  matrix.getTransform(translation, rotation, scale, scaleorientation);
  SbMatrix result;
  result.setRotate(rotation);
  return result;
}

// Draws rings around the y axis, from the top or the bottom. There is one
// more color than there are angles.
static void
draw_sphere(const SoMFFloat & angles, const SoMFColor & colors, const float end,
            const SbBool ground, const float alpha)
{
  const int slices = 48;
  const float step = float(M_PI) / 36;
  const int numcolors = colors.getNum();
  if (numcolors == 0) return;

  struct Ring {
    float angle;
    SbColor color;
  };
  std::vector<Ring> rings;
  const Ring first = { 0.0f, colors[0] };
  rings.push_back(first);
  const int numangles = SbMin(angles.getNum(), numcolors - 1);
  for (int i = 0; i <= numangles; i++) {
    const Ring last = rings.back();
    Ring next = { end, last.color };
    if (i < numangles) {
      next.angle = SbClamp(angles[i], last.angle, end);
      next.color = colors[i + 1];
    }
    else if (ground && numangles > 0) break; // nothing after the last angle
    // More rings, as the color is not linear in the angle across a flat face.
    const int num = SbMax(1, int(std::ceil((next.angle - last.angle) / step)));
    for (int j = 1; j <= num; j++) {
      const float t = float(j) / num;
      const Ring ring = { last.angle + t * (next.angle - last.angle),
                          SbColor(last.color * (1.0f - t) + next.color * t) };
      rings.push_back(ring);
    }
  }

  const float top = ground ? -1.0f : 1.0f;
  for (size_t i = 0; i + 1 < rings.size(); i++) {
    if (rings[i].angle == rings[i + 1].angle) continue;
    glBegin(GL_TRIANGLE_STRIP);
    for (int j = 0; j <= slices; j++) {
      const float a = (j % slices) * 2.0f * float(M_PI) / slices;
      for (size_t k = i; k < i + 2; k++) {
        const float radius = std::sin(rings[k].angle);
        glColor4f(rings[k].color[0], rings[k].color[1], rings[k].color[2], alpha);
        glVertex3f(std::cos(a) * radius, std::cos(rings[k].angle) * top, std::sin(a) * radius);
      }
    }
    glEnd();
  }
}

SO_NODE_ABSTRACT_SOURCE(SoX3DBackgroundNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBackgroundNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DBackgroundNode);
}

/*!
  Constructor.
*/
SoX3DBackgroundNode::SoX3DBackgroundNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBackgroundNode);
  SO_X3D_ADD_FIELDS_X3DBackgroundNode();
}

/*!
  Destructor.
*/
SoX3DBackgroundNode::~SoX3DBackgroundNode()
{
}

/*!
  Called when the sky and ground have been drawn. The state is set up for drawing
  without lights around the origin. The default method does nothing.
*/
void
SoX3DBackgroundNode::renderImages(SoGLRenderAction * COIN_UNUSED_ARG(action))
{
}

/*!
  Draws a texture on one of the sides of the cube. This is for renderImages().
*/
void
SoX3DBackgroundNode::renderSide(SoGLRenderAction * action, const Side side, SoNode * texture)
{
  // The direction to the side, and what is right and up in its image.
  struct Direction {
    SbVec3f direction, right, up;
  };
  static const Direction directions[] = {
    { SbVec3f(0, 0, -1), SbVec3f(1, 0, 0), SbVec3f(0, 1, 0) },
    { SbVec3f(0, 0, 1), SbVec3f(-1, 0, 0), SbVec3f(0, 1, 0) },
    { SbVec3f(-1, 0, 0), SbVec3f(0, 0, -1), SbVec3f(0, 1, 0) },
    { SbVec3f(1, 0, 0), SbVec3f(0, 0, 1), SbVec3f(0, 1, 0) },
    { SbVec3f(0, 1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, 1) },
    { SbVec3f(0, -1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, -1) }
  };
  SoState * state = action->getState();
  state->push();
  texture->GLRender(action);
  const int last = SoX3DTextureUnits::getLast(state);
  int numtextures = 0, numcomponents = 0;
  for (int unit = 0; unit <= last; unit++) {
    const int num = SoX3DTextureUnits::getNumComponents(action, unit);
    if (num > 0) numtextures++;
    numcomponents = SbMax(numcomponents, num == 2 ? 4 : num);
  }
  if (numtextures > 0) {
    if (numcomponents == 4) SoLazyElement::enableBlending(state, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    else SoLazyElement::disableBlending(state);
    SoGLLazyElement::getInstance(state)->send(state, SoLazyElement::ALL_MASK);

    // A texture which is repeated has the colors of its other side at the edges.
    const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
    std::vector<GLint> wrap((last + 1) * 2, GL_REPEAT);
    for (int unit = 0; unit <= last; unit++) {
      if (SoMultiTextureEnabledElement::getMode(state, unit) != SoMultiTextureEnabledElement::TEXTURE2D) continue;
      if (last > 0) cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + unit));
      glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &wrap[unit * 2]);
      glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, &wrap[unit * 2 + 1]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    const Direction & to = directions[side];
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    static const float corners[][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
    for (int j = 0; j < 4; j++) {
      const float s = corners[j][0], t = corners[j][1];
      glTexCoord2f(s, t);
      for (int unit = 1; unit <= last; unit++) cc_glglue_glMultiTexCoord2f(glue, GLenum(GL_TEXTURE0 + unit), s, t);
      const SbVec3f v = to.direction + to.right * (s * 2.0f - 1.0f) + to.up * (t * 2.0f - 1.0f);
      glVertex3fv(v.getValue());
    }
    glEnd();

    for (int unit = last; unit >= 0; unit--) {
      if (SoMultiTextureEnabledElement::getMode(state, unit) != SoMultiTextureEnabledElement::TEXTURE2D) continue;
      if (last > 0) cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + unit));
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap[unit * 2]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap[unit * 2 + 1]);
    }
    if (last > 0) cc_glglue_glActiveTexture(glue, GL_TEXTURE0);
  }
  state->pop();
}

// Doc in parent
void
SoX3DBackgroundNode::GLRender(SoGLRenderAction * action)
{
  if (!this->isInScene()) this->render(action);
}

/*!
  Draws the background, with the rotation of the current model matrix.
*/
void
SoX3DBackgroundNode::render(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();

  // Everything is in the direction it is seen in, and at the far end of the
  // depth range.
  SbMatrix projection = SoProjectionMatrixElement::get(state);
  const SbViewVolume & volume = SoViewVolumeElement::get(state);
  if (volume.getProjectionType() != SbViewVolume::PERSPECTIVE) {
    // An orthographic camera has no view angle, so use the default one.
    const float width = volume.getWidth(), height = volume.getHeight();
    const float smallest = SbMin(width, height);
    const float scale = smallest > 0.0f ? 0.1f * std::tan(float(M_PI) / 8) / smallest : 0.0f;
    SbViewVolume perspective;
    perspective.frustum(-width * scale, width * scale, -height * scale, height * scale, 0.1f, 10.0f);
    SbMatrix affine;
    if (scale > 0.0f) perspective.getMatrices(affine, projection);
  }
  // This keeps the near and far planes from clipping it.
  for (int i = 0; i < 4; i++) projection[i][2] = 0.0f;
  const SbMatrix model = get_rotation(SoModelMatrixElement::get(state));
  const SbMatrix viewing = get_rotation(SoViewingMatrixElement::get(state));
  SoProjectionMatrixElement::set(state, this, projection);
  // The viewing matrix would take in the model matrix which is current when it is set.
  SoModelMatrixElement::makeIdentity(state, this);
  SoViewingMatrixElement::set(state, this, viewing);
  SoModelMatrixElement::set(state, this, model);

  const float alpha = 1.0f - SbClamp(this->transparency.getValue(), 0.0f, 1.0f);
  SoDepthBufferElement::set(state, TRUE, FALSE, SoDepthBufferElement::LEQUAL, SbVec2f(1.0f, 1.0f));
  SoDrawStyleElement::set(state, SoDrawStyleElement::FILLED);
  SoMultiTextureEnabledElement::disableAll(state);
  SoLazyElement::setLightModel(state, SoLazyElement::BASE_COLOR);
  SoLazyElement::setBackfaceCulling(state, FALSE);
  if (alpha < 1.0f) SoLazyElement::enableBlending(state, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  else SoLazyElement::disableBlending(state);

  const SbBool fog = glIsEnabled(GL_FOG);
  if (fog) glDisable(GL_FOG);
  const SoGLLazyElement * lazy = SoGLLazyElement::getInstance(state);
  lazy->send(state, SoLazyElement::ALL_MASK);
  draw_sphere(this->skyAngle, this->skyColor, float(M_PI), FALSE, alpha);
  draw_sphere(this->groundAngle, this->groundColor, float(M_PI) / 2, TRUE, alpha);
  this->renderImages(action);
  if (fog) glEnable(GL_FOG);
  SoGLLazyElement::getInstance(state)->reset(state, SoLazyElement::DIFFUSE_MASK);
  state->pop();
}

#endif // HAVE_X3D
