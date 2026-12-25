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
  \class SoX3DPositionInterpolator2D SoX3DPositionInterpolator2D.h Inventor/X3Dnodes/SoX3DPositionInterpolator2D.h
  \brief The SoX3DPositionInterpolator2D class is the X3D PositionInterpolator2D node.

  \ingroup coin_X3Dnodes

  It interpolates linearly between 2D positions. See ISO/IEC 19775-1, 19.4.8.
*/

/*!
  \var SoMFVec2f SoX3DPositionInterpolator2D::keyValue
  The position for each key.
*/

/*!
  \var SoSFVec2f SoX3DPositionInterpolator2D::value_changed
  Event sent with the interpolated position.
*/

#include <Inventor/X3Dnodes/SoX3DPositionInterpolator2D.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DPositionInterpolator2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPositionInterpolator2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPositionInterpolator2D);
}

/*!
  Constructor.
*/
SoX3DPositionInterpolator2D::SoX3DPositionInterpolator2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPositionInterpolator2D);
  SO_X3D_ADD_FIELDS_PositionInterpolator2D();
}

/*!
  Destructor.
*/
SoX3DPositionInterpolator2D::~SoX3DPositionInterpolator2D()
{
}

// Doc in parent
void
SoX3DPositionInterpolator2D::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const SbVec2f * values = this->keyValue.getValues(0);
  this->value_changed.setValue(weight == 0.0f ? values[i] :
                               values[i] + (values[i + 1] - values[i]) * weight);
}

#endif // HAVE_X3D
