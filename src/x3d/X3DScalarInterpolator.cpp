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
  \class SoX3DScalarInterpolator SoX3DScalarInterpolator.h Inventor/X3Dnodes/SoX3DScalarInterpolator.h
  \brief The SoX3DScalarInterpolator class is the X3D ScalarInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates linearly between numbers. See ISO/IEC
  19775-1, 19.4.9.
*/

/*!
  \var SoMFFloat SoX3DScalarInterpolator::keyValue
  The number for each key.
*/

/*!
  \var SoSFFloat SoX3DScalarInterpolator::value_changed
  Event sent with the interpolated number.
*/

#include <Inventor/X3Dnodes/SoX3DScalarInterpolator.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DScalarInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScalarInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DScalarInterpolator);
}

/*!
  Constructor.
*/
SoX3DScalarInterpolator::SoX3DScalarInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DScalarInterpolator);
  SO_X3D_ADD_FIELDS_ScalarInterpolator();
}

/*!
  Destructor.
*/
SoX3DScalarInterpolator::~SoX3DScalarInterpolator()
{
}

// Doc in parent
void
SoX3DScalarInterpolator::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const float * values = this->keyValue.getValues(0);
  this->value_changed.setValue(weight == 0.0f ? values[i] :
                               values[i] + (values[i + 1] - values[i]) * weight);
}

#endif // HAVE_X3D
