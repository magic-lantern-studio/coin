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

#include "x3d/SoX3DHSVP.h"
#include "x3d/SoX3DMacrosP.h"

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
                               so_x3d_interpolate_hsv(values[i], values[i + 1], weight));
}

#endif // HAVE_X3D
