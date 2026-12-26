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
  \class SoX3DSplinePositionInterpolator SoX3DSplinePositionInterpolator.h Inventor/X3Dnodes/SoX3DSplinePositionInterpolator.h
  \brief The SoX3DSplinePositionInterpolator class is the X3D SplinePositionInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates smoothly between 3D positions, with Hermite splines. See ISO/IEC
  19775-1, 19.2.4 and 19.4.10.
*/

/*!
  \var SoSFBool SoX3DSplinePositionInterpolator::closed
  Whether the last key is followed by the first one, without a change of the velocity.
  This needs the same value for both, and is not used if \a keyVelocity has the velocity
  of both.
*/

/*!
  \var SoMFVec3f SoX3DSplinePositionInterpolator::keyValue
  The position for each key.
*/

/*!
  \var SoMFVec3f SoX3DSplinePositionInterpolator::keyVelocity
  The velocity for each key, or only for the first and the last one. With any other
  number of values, all of them are computed.
*/

/*!
  \var SoSFBool SoX3DSplinePositionInterpolator::normalizeVelocity
  Whether only the direction of \a keyVelocity is used.
*/

/*!
  \var SoSFVec3f SoX3DSplinePositionInterpolator::value_changed
  Event sent with the interpolated position.
*/

#include <Inventor/X3Dnodes/SoX3DSplinePositionInterpolator.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DSplineP.h"

SO_NODE_SOURCE(SoX3DSplinePositionInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSplinePositionInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSplinePositionInterpolator);
}

/*!
  Constructor.
*/
SoX3DSplinePositionInterpolator::SoX3DSplinePositionInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSplinePositionInterpolator);
  SO_X3D_ADD_FIELDS_SplinePositionInterpolator();
}

/*!
  Destructor.
*/
SoX3DSplinePositionInterpolator::~SoX3DSplinePositionInterpolator()
{
}

// Doc in parent
void
SoX3DSplinePositionInterpolator::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const int num = SbMin(this->key.getNum(), this->keyValue.getNum());
  const SbVec3f * values = this->keyValue.getValues(0);
  if (weight == 0.0f) {
    this->value_changed.setValue(values[i]);
    return;
  }
  int numvelocities = this->keyVelocity.getNum();
  if (numvelocities != 2 && numvelocities != num) numvelocities = 0;
  const SoX3DSpline<SbVec3f> spline = {
    this->key.getValues(0), values, numvelocities ? this->keyVelocity.getValues(0) : NULL, num, numvelocities,
    this->closed.getValue(), this->normalizeVelocity.getValue()
  };
  this->value_changed.setValue(spline.get(i, weight));
}

#endif // HAVE_X3D
