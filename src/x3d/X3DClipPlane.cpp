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
  \class SoX3DClipPlane SoX3DClipPlane.h Inventor/X3Dnodes/SoX3DClipPlane.h
  \brief The SoX3DClipPlane class is the X3D ClipPlane node.

  \ingroup coin_X3Dnodes

  Only what is on one side of the plane is drawn, and can be picked. In a group which is an
  SoX3DChildrenNode, the plane is for all of the children, and not only those after it. A
  background is cut as well, as if it was infinitely far away.

  OpenGL has a limited number of planes. If there are more, those which are nearest to the
  root of the scene are used. See ISO/IEC 19775-1, 11.4.1.
*/

/*!
  \var SoSFNode SoX3DClipPlane::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DClipPlane::enabled
  Whether the plane is used.
*/

/*!
  \var SoSFVec4f SoX3DClipPlane::plane
  The numbers a, b, c and d. A point is drawn if ax + by + cz + d is not negative.
*/

#include <Inventor/X3Dnodes/SoX3DClipPlane.h>

#include <Inventor/SbPlane.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoClipPlaneElement.h>
#include <Inventor/elements/SoCullElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DClipPlane);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DClipPlane::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DClipPlane);
}

/*!
  Constructor.
*/
SoX3DClipPlane::SoX3DClipPlane(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DClipPlane);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_ClipPlane();
}

/*!
  Destructor.
*/
SoX3DClipPlane::~SoX3DClipPlane()
{
}

// Returns FALSE if there is none.
SbBool
SoX3DClipPlane::getPlane(SbPlane & result) const
{
  const SbVec4f p = this->plane.getValue();
  const SbVec3f normal(p[0], p[1], p[2]);
  const float length = normal.length();
  if (!this->enabled.getValue() || !(length > 0.0f)) return FALSE;
  result = SbPlane(normal, -p[3] / length);
  return TRUE;
}

// Returns FALSE if the plane is not used. The group has already added it when it is
// traversed as one of the children.
SbBool
SoX3DClipPlane::add(SoAction * action)
{
  SoState * state = action->getState();
  SbPlane local;
  if (!state->isElementEnabled(SoClipPlaneElement::getClassStackIndex()) || !this->getPlane(local)) return FALSE;
  SbPlane world = local;
  world.transform(SoModelMatrixElement::get(state));
  const SoClipPlaneElement * element = SoClipPlaneElement::getInstance(state);
  for (int i = 0; i < element->getNum(); i++) if (element->get(i) == world) return FALSE;

  if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
    GLint limit = 6;
    glGetIntegerv(GL_MAX_CLIP_PLANES, &limit);
    if (element->getNum() >= limit) {
      static SbBool first = TRUE;
      if (first) {
        first = FALSE;
        SoDebugError::postWarning("SoX3DClipPlane", "There are more than %d planes for a shape, which is what OpenGL "
                                  "supports. The rest are not used.", int(limit));
      }
      return FALSE;
    }
  }
  SoClipPlaneElement::add(state, this, local);
  return TRUE;
}

// Doc in parent
void
SoX3DClipPlane::doAction(SoAction * action)
{
  (void) this->add(action);
}

// Doc in parent
void
SoX3DClipPlane::GLRender(SoGLRenderAction * action)
{
  if (!this->add(action)) return;
  // Shapes which are on the other side do not have to be drawn at all.
  SbPlane world;
  (void) this->getPlane(world);
  world.transform(SoModelMatrixElement::get(action->getState()));
  SoCullElement::addPlane(action->getState(), world);
}

// Doc in parent
void
SoX3DClipPlane::callback(SoCallbackAction * action)
{
  SoX3DClipPlane::doAction(action);
}

// Doc in parent
void
SoX3DClipPlane::pick(SoPickAction * action)
{
  SoX3DClipPlane::doAction(action);
}

/*!
  Has the current planes cut what is infinitely far away, like a background, or what is
  where it is drawn again. This is only for rendering.
*/
void
SoX3DClipPlane::setInfinite(SoState * state, const SbBool infinite)
{
  const SoClipPlaneElement * element = SoClipPlaneElement::getInstance(state);
  if (element->getNum() == 0) return;
  // OpenGL transforms the planes when they are set.
  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadMatrixf(SoViewingMatrixElement::get(state)[0]);
  for (int i = 0; i < element->getNum(); i++) {
    const SbPlane & plane = element->get(i);
    const SbVec3f & normal = plane.getNormal();
    double distance = -plane.getDistanceFromOrigin();
    if (infinite) {
      // Everything is in a direction from the viewer.
      SbVec3f viewer;
      SoViewingMatrixElement::get(state).inverse().multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), viewer);
      distance = -normal.dot(viewer);
    }
    const GLdouble equation[4] = { normal[0], normal[1], normal[2], distance };
    glClipPlane(GLenum(GL_CLIP_PLANE0 + i), equation);
  }
  glPopMatrix();
}

#endif // HAVE_X3D
