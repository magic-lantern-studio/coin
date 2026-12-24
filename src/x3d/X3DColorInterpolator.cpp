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
  \class SoX3DColorInterpolator SoX3DColorInterpolator.h Inventor/X3Dnodes/SoX3DColorInterpolator.h
  \brief The SoX3DColorInterpolator class is the X3D ColorInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates between RGB colors, in HSV space. See ISO/IEC
  19775-1, 19.4.1.
*/

/*!
  \var SoMFColor SoX3DColorInterpolator::keyValue
  The color for each key.
*/

/*!
  \var SoSFColor SoX3DColorInterpolator::value_changed
  Event sent with the interpolated color.
*/

#include <Inventor/X3Dnodes/SoX3DColorInterpolator.h>

#include "x3d/SoX3DMacrosP.h"

static SbColor
interpolate_hsv(const SbColor & from, const SbColor & to, const float weight)
{
  float a[3], b[3];
  from.getHSVValue(a);
  to.getHSVValue(b);

  // Gray has no hue and black has no saturation either, so use those of the
  // other color.
  if (a[2] == 0.0f) a[1] = b[1];
  if (b[2] == 0.0f) b[1] = a[1];
  if (a[1] == 0.0f || a[2] == 0.0f) a[0] = b[0];
  if (b[1] == 0.0f || b[2] == 0.0f) b[0] = a[0];

  // Hue is an angle, where 1 is a full circle. Go the shortest way.
  if (b[0] - a[0] > 0.5f) a[0] += 1.0f;
  else if (a[0] - b[0] > 0.5f) b[0] += 1.0f;

  float hsv[3];
  for (int i = 0; i < 3; i++) hsv[i] = a[i] + (b[i] - a[i]) * weight;
  if (hsv[0] >= 1.0f) hsv[0] -= 1.0f;
  SbColor color;
  color.setHSVValue(hsv);
  return color;
}

SO_NODE_SOURCE(SoX3DColorInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DColorInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DColorInterpolator);
}

/*!
  Constructor.
*/
SoX3DColorInterpolator::SoX3DColorInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DColorInterpolator);
  this->value_changed.setValue(0.0f, 0.0f, 0.0f);
  SO_X3D_ADD_FIELDS_ColorInterpolator();
}

/*!
  Destructor.
*/
SoX3DColorInterpolator::~SoX3DColorInterpolator()
{
}

// Doc in parent
void
SoX3DColorInterpolator::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const SbColor * values = this->keyValue.getValues(0);
  this->value_changed.setValue(weight == 0.0f ? values[i] :
                               interpolate_hsv(values[i], values[i + 1], weight));
}

#endif // HAVE_X3D
