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
  \class SoX3DSplinePositionInterpolator2D SoX3DSplinePositionInterpolator2D.h Inventor/X3Dnodes/SoX3DSplinePositionInterpolator2D.h
  \brief The SoX3DSplinePositionInterpolator2D class is the X3D SplinePositionInterpolator2D node.

  \ingroup coin_X3Dnodes

  It interpolates smoothly between 2D positions, with Hermite splines. See ISO/IEC
  19775-1, 19.2.4 and 19.4.11.
*/

/*!
  \var SoSFBool SoX3DSplinePositionInterpolator2D::closed
  Whether the last key is followed by the first one, without a change of the velocity.
  This needs the same value for both, and is not used if \a keyVelocity has the velocity
  of both.
*/

/*!
  \var SoMFVec2f SoX3DSplinePositionInterpolator2D::keyValue
  The position for each key.
*/

/*!
  \var SoMFVec2f SoX3DSplinePositionInterpolator2D::keyVelocity
  The velocity for each key, or only for the first and the last one. With any other
  number of values, all of them are computed.
*/

/*!
  \var SoSFBool SoX3DSplinePositionInterpolator2D::normalizeVelocity
  Whether only the direction of \a keyVelocity is used.
*/

/*!
  \var SoSFVec2f SoX3DSplinePositionInterpolator2D::value_changed
  Event sent with the interpolated position.
*/

#include <Inventor/X3Dnodes/SoX3DSplinePositionInterpolator2D.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DSplineP.h"

SO_NODE_SOURCE(SoX3DSplinePositionInterpolator2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSplinePositionInterpolator2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSplinePositionInterpolator2D);
}

/*!
  Constructor.
*/
SoX3DSplinePositionInterpolator2D::SoX3DSplinePositionInterpolator2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSplinePositionInterpolator2D);
  SO_X3D_ADD_FIELDS_SplinePositionInterpolator2D();
}

/*!
  Destructor.
*/
SoX3DSplinePositionInterpolator2D::~SoX3DSplinePositionInterpolator2D()
{
}

// Doc in parent
void
SoX3DSplinePositionInterpolator2D::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const int num = SbMin(this->key.getNum(), this->keyValue.getNum());
  const SbVec2f * values = this->keyValue.getValues(0);
  if (weight == 0.0f) {
    this->value_changed.setValue(values[i]);
    return;
  }
  int numvelocities = this->keyVelocity.getNum();
  if (numvelocities != 2 && numvelocities != num) numvelocities = 0;
  const SoX3DSpline<SbVec2f> spline = {
    this->key.getValues(0), values, numvelocities ? this->keyVelocity.getValues(0) : NULL, num, numvelocities,
    this->closed.getValue(), this->normalizeVelocity.getValue()
  };
  this->value_changed.setValue(spline.get(i, weight));
}

#endif // HAVE_X3D
