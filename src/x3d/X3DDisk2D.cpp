// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DDisk2D SoX3DDisk2D.h Inventor/X3Dnodes/SoX3DDisk2D.h
  \brief The SoX3DDisk2D class is the X3D Disk2D node.

  \ingroup coin_X3Dnodes

  A filled circle in the plane z = 0, which can have a hole. The number of lines does not
  depend on the complexity in the state. See ISO/IEC 19775-1, 14.3.4.
*/

/*!
  \var SoSFFloat SoX3DDisk2D::innerRadius
  The radius of the hole, or 0 if there is none. If it is the same as \a outerRadius, only
  a line is drawn.
*/

/*!
  \var SoSFFloat SoX3DDisk2D::outerRadius
  The radius of the disk.
*/

/*!
  \var SoSFBool SoX3DDisk2D::solid
  Whether it can only be seen from the front.
*/

#include <Inventor/X3Dnodes/SoX3DDisk2D.h>

#include <Inventor/X3Dnodes/SoX3DCircle2D.h>

#include "x3d/SoX3DArcP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DDisk2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDisk2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDisk2D);
}

/*!
  Constructor.
*/
SoX3DDisk2D::SoX3DDisk2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDisk2D);
  SO_X3D_ADD_FIELDS_Disk2D();
  this->own = new SoX3DOwnCoordinates;
  this->line = NULL;
}

/*!
  Destructor.
*/
SoX3DDisk2D::~SoX3DDisk2D()
{
  if (this->line) this->line->unref();
  delete this->own;
}

// Doc in parent
void
SoX3DDisk2D::getProperties(Properties & properties)
{
  if (!this->own->valid) {
    std::vector<SbVec2f> points;
    (void) SoX3DArc::add(points, this->outerRadius.getValue(), 0.0f, 0.0f);
    if (!points.empty()) points.pop_back(); // the same as the first one
    const float inner = this->innerRadius.getValue();
    if (inner > 0.0f && inner < this->outerRadius.getValue()) {
      (void) SoX3DArc::add(points, inner, 0.0f, 0.0f);
      points.pop_back();
    }
    this->own->set(points.empty() ? NULL : &points[0], int(points.size()));
  }
  properties.coord = this->own->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = this->own->texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DDisk2D::createFaces(SoX3DMesh & mesh)
{
  const int num = int(mesh.coords.size());
  const float inner = this->innerRadius.getValue();
  if (this->isLine()) { }
  else if (inner > 0.0f) {
    const int half = num / 2;
    for (int i = 0; i < half; i++) {
      const int next = (i + 1) % half;
      mesh.addQuad(i, next, half + next, half + i);
    }
  }
  else {
    std::vector<SoX3DMesh::Corner> corners(mesh.coords.size());
    for (int i = 0; i < num; i++) {
      corners[size_t(i)].coord = corners[size_t(i)].texcoord = i;
      corners[size_t(i)].color = corners[size_t(i)].normal = 0;
    }
    if (num > 2) mesh.addFace(&corners[0], num, TRUE);
  }
  mesh.end(FALSE, 0.0f, TRUE);
}

// If the hole is as large as the disk, there is only a circle.
SbBool
SoX3DDisk2D::isLine(void) const
{
  return this->innerRadius.getValue() > 0.0f && this->innerRadius.getValue() >= this->outerRadius.getValue();
}

SoX3DCircle2D *
SoX3DDisk2D::getLine(void)
{
  if (!this->line) {
    this->line = new SoX3DCircle2D;
    this->line->ref();
  }
  if (this->line->radius.getValue() != this->outerRadius.getValue()) this->line->radius = this->outerRadius.getValue();
  return this->line;
}

// Doc in parent
void
SoX3DDisk2D::GLRender(SoGLRenderAction * action)
{
  if (this->isLine()) this->getLine()->GLRender(action);
  else inherited::GLRender(action);
}

// Doc in parent
void
SoX3DDisk2D::callback(SoCallbackAction * action)
{
  if (this->isLine()) this->getLine()->callback(action);
  else inherited::callback(action);
}

// Doc in parent
void
SoX3DDisk2D::rayPick(SoRayPickAction * action)
{
  if (this->isLine()) this->getLine()->rayPick(action);
  else inherited::rayPick(action);
}

// Doc in parent
void
SoX3DDisk2D::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (this->isLine()) this->getLine()->getPrimitiveCount(action);
  else inherited::getPrimitiveCount(action);
}

// Doc in parent
void
SoX3DDisk2D::computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center)
{
  if (this->isLine()) {
    const float radius = this->outerRadius.getValue();
    if (!(radius > 0.0f)) return;
    box.setBounds(-radius, -radius, 0.0f, radius, radius, 0.0f);
    center.setValue(0.0f, 0.0f, 0.0f);
  }
  else inherited::computeBBox(action, box, center);
}

// Doc in parent
void
SoX3DDisk2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
