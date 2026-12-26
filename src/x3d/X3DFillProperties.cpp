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
  \class SoX3DFillProperties SoX3DFillProperties.h Inventor/X3Dnodes/SoX3DFillProperties.h
  \brief The SoX3DFillProperties class is the X3D FillProperties node.

  \ingroup coin_X3Dnodes

  How SoX3DShape draws surfaces: filled, hatched, or both. The lines of the hatch are 8
  pixels apart, and are the same at any distance. See ISO/IEC 19775-1, 12.4.3.
*/

/*!
  \var SoSFNode SoX3DFillProperties::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DFillProperties::filled
  Whether the surface is drawn as usual.
*/

/*!
  \var SoSFColor SoX3DFillProperties::hatchColor
  The color of the hatch. It does not depend on lights.
*/

/*!
  \var SoSFBool SoX3DFillProperties::hatched
  Whether the surface has a hatch, which is drawn over it.
*/

/*!
  \var SoSFInt32 SoX3DFillProperties::hatchStyle
  The lines: 1 is horizontal, 2 is vertical, 3 has a positive slope, 4 has a negative
  slope, 5 is horizontal and vertical, and 6 has both slopes. For other values, 1 is
  used.
*/

#include <Inventor/X3Dnodes/SoX3DFillProperties.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DFillProperties);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFillProperties::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DFillProperties);
}

/*!
  Constructor.
*/
SoX3DFillProperties::SoX3DFillProperties(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFillProperties);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_FillProperties();
}

/*!
  Destructor.
*/
SoX3DFillProperties::~SoX3DFillProperties()
{
}

/*!
  Returns the pattern of the hatch, as glPolygonStipple() uses it. It does not change.
*/
const unsigned char *
SoX3DFillProperties::getPattern(void) const
{
  static const struct Patterns {
    Patterns(void) {
      for (int style = 0; style < 6; style++) {
        for (int y = 0; y < 32; y++) {
          for (int x = 0; x < 32; x++) {
            const SbBool horizontal = y % 8 == 0, vertical = x % 8 == 0;
            const SbBool rising = (x + 32 - y) % 8 == 0, falling = (x + y) % 8 == 0;
            const SbBool on = style == 0 ? horizontal : style == 1 ? vertical : style == 2 ? rising :
              style == 3 ? falling : style == 4 ? horizontal || vertical : rising || falling;
            if (x % 8 == 0) this->bits[style][y * 4 + x / 8] = 0;
            if (on) this->bits[style][y * 4 + x / 8] |= static_cast<unsigned char>(128 >> (x % 8));
          }
        }
      }
    }
    unsigned char bits[6][128];
  } patterns;
  const int style = this->hatchStyle.getValue();
  return patterns.bits[style >= 1 && style <= 6 ? style - 1 : 0];
}

#endif // HAVE_X3D
