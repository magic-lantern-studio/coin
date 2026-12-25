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
