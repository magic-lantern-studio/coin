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
  \class SoX3DNormalInterpolator SoX3DNormalInterpolator.h Inventor/X3Dnodes/SoX3DNormalInterpolator.h
  \brief The SoX3DNormalInterpolator class is the X3D NormalInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates between sets of normals, along the surface of the unit sphere.
  The number of key values must be a multiple of the number of keys. See ISO/IEC
  19775-1, 19.4.5.
*/

/*!
  \var SoMFVec3f SoX3DNormalInterpolator::keyValue
  The normals for each key.
*/

/*!
  \var SoMFVec3f SoX3DNormalInterpolator::value_changed
  Event sent with the interpolated normals.
*/

#include <Inventor/X3Dnodes/SoX3DNormalInterpolator.h>

#include <Inventor/SbRotation.h>

#include "x3d/SoX3DMacrosP.h"

static SbVec3f
interpolate_normal(const SbVec3f & from, const SbVec3f & to, const float weight)
{
  SbVec3f a(from), b(to), result;
  if (a.normalize() == 0.0f || b.normalize() == 0.0f) return from;
  SbRotation rotation(a, b);
  rotation.scaleAngle(weight);
  rotation.multVec(a, result);
  return result;
}

SO_NODE_SOURCE(SoX3DNormalInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNormalInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNormalInterpolator);
}

/*!
  Constructor.
*/
SoX3DNormalInterpolator::SoX3DNormalInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNormalInterpolator);
  SO_X3D_ADD_FIELDS_NormalInterpolator();
}

/*!
  Destructor.
*/
SoX3DNormalInterpolator::~SoX3DNormalInterpolator()
{
}

// Doc in parent
void
SoX3DNormalInterpolator::interpolate(const float fraction)
{
  // There are several values for each key.
  const int num = this->key.getNum() ? this->keyValue.getNum() / this->key.getNum() : 0;
  float weight;
  const int i = num ? this->findInterval(fraction, this->key.getNum(), weight) : -1;
  if (i < 0) return;

  // Only notify once, when all the values are set.
  const SbBool notify = this->value_changed.enableNotify(FALSE);
  this->value_changed.setNum(num);
  const SbVec3f * from = this->keyValue.getValues(i * num);
  SbVec3f * result = this->value_changed.startEditing();
  for (int j = 0; j < num; j++) {
    result[j] = weight == 0.0f ? from[j] : interpolate_normal(from[j], from[num + j], weight);
  }
  this->value_changed.enableNotify(notify);
  this->value_changed.finishEditing();
}

#endif // HAVE_X3D
