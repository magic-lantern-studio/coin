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
  \class SoX3DCoordinateInterpolator2D SoX3DCoordinateInterpolator2D.h Inventor/X3Dnodes/SoX3DCoordinateInterpolator2D.h
  \brief The SoX3DCoordinateInterpolator2D class is the X3D CoordinateInterpolator2D node.

  \ingroup coin_X3Dnodes

  It interpolates linearly between sets of coordinates.
  The number of key values must be a multiple of the number of keys. See ISO/IEC
  19775-1, 19.4.3.
*/

/*!
  \var SoMFVec2f SoX3DCoordinateInterpolator2D::keyValue
  The coordinates for each key.
*/

/*!
  \var SoMFVec2f SoX3DCoordinateInterpolator2D::value_changed
  Event sent with the interpolated coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DCoordinateInterpolator2D.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCoordinateInterpolator2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCoordinateInterpolator2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCoordinateInterpolator2D);
}

/*!
  Constructor.
*/
SoX3DCoordinateInterpolator2D::SoX3DCoordinateInterpolator2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCoordinateInterpolator2D);
  SO_X3D_ADD_FIELDS_CoordinateInterpolator2D();
}

/*!
  Destructor.
*/
SoX3DCoordinateInterpolator2D::~SoX3DCoordinateInterpolator2D()
{
}

// Doc in parent
void
SoX3DCoordinateInterpolator2D::interpolate(const float fraction)
{
  // There are several values for each key.
  const int num = this->key.getNum() ? this->keyValue.getNum() / this->key.getNum() : 0;
  float weight;
  const int i = num ? this->findInterval(fraction, this->key.getNum(), weight) : -1;
  if (i < 0) return;

  // Only notify once, when all the values are set.
  const SbBool notify = this->value_changed.enableNotify(FALSE);
  this->value_changed.setNum(num);
  const SbVec2f * from = this->keyValue.getValues(i * num);
  SbVec2f * result = this->value_changed.startEditing();
  for (int j = 0; j < num; j++) {
    result[j] = weight == 0.0f ? from[j] : from[j] + (from[num + j] - from[j]) * weight;
  }
  this->value_changed.enableNotify(notify);
  this->value_changed.finishEditing();
}

#endif // HAVE_X3D
