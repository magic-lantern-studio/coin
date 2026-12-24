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
