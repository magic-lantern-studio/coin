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
  \class SoX3DLayout SoX3DLayout.h Inventor/X3Dnodes/SoX3DLayout.h
  \brief The SoX3DLayout class is the X3D Layout node.

  \ingroup coin_X3Dnodes

  The size and place of a rectangular region in the window, and the scale of what is in it. See
  ISO/IEC 19775-1, 36.4.1. It is used by SoX3DLayoutLayer and SoX3DLayoutGroup.

  All fields have one value for the horizontal and one for the vertical direction. If there is only
  one, it is for both.

  For an SoX3DLayoutLayer, which is not in another region, the unit "WORLD" is the same as "FRACTION", and
  so is the scale "NONE".
*/

/*!
  \var SoSFNode SoX3DLayout::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DLayout::align
  Which side of the region is at the one it is in: "LEFT", "CENTER" or "RIGHT", and "BOTTOM", "CENTER" or
  "TOP".
*/

/*!
  \var SoMFFloat SoX3DLayout::offset
  How far the region is then moved to the right and up.
*/

/*!
  \var SoMFString SoX3DLayout::offsetUnits
  The units of the offset: "WORLD" for the units of what it is in, "FRACTION" for
  fractions of that, or "PIXEL".
*/

/*!
  \var SoMFString SoX3DLayout::scaleMode
  How large one unit is for the children: "NONE" for the same as outside, "FRACTION" for the
  size of the region, "PIXEL", or "STRETCH" for the same as in the other direction. If both are
  "STRETCH", it is the larger size of the region.
*/

/*!
  \var SoMFFloat SoX3DLayout::size
  The width and height of the region.
*/

/*!
  \var SoMFString SoX3DLayout::sizeUnits
  The units of the size, as for \a offsetUnits.
*/

#include <Inventor/X3Dnodes/SoX3DLayout.h>

#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DLayoutRegionP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLayout);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLayout::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLayout);
}

/*!
  Constructor.
*/
SoX3DLayout::SoX3DLayout(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLayout);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Layout();
}

/*!
  Destructor.
*/
SoX3DLayout::~SoX3DLayout()
{
}

namespace {

// The first one is the default.
enum Unit { WORLD, FRACTION, PIXEL };
const char * const UNITS[] = { "WORLD", "FRACTION", "PIXEL", NULL };
enum Mode { MODE_NONE, MODE_FRACTION, MODE_STRETCH, MODE_PIXEL };
const char * const MODES[] = { "NONE", "FRACTION", "STRETCH", "PIXEL", NULL };
enum Side { CENTER, LOW, HIGH };
const char * const SIDES[2][4] = { { "CENTER", "LEFT", "RIGHT", NULL }, { "CENTER", "BOTTOM", "TOP", NULL } };

int
get_choice(const SoMFString & field, const int index, const char * const * choices)
{
  if (field.getNum() == 0) return 0;
  const SbString & value = field[SbMin(index, field.getNum() - 1)];
  for (int i = 0; choices[i]; i++) if (value == choices[i]) return i;
  return 0;
}

float
get_number(const SoMFFloat & field, const int index, const float standard)
{
  return field.getNum() ? field[SbMin(index, field.getNum() - 1)] : standard;
}

} // namespace

SbMatrix
SoX3DLayoutRegion::apply(SoState * state, SoNode * node, const SbBool islayer)
{
  static const float SMALLEST = 1e-3f; // the matrix must have an inverse
  SoX3DLayoutElement::Values values = SoX3DLayoutElement::get(state);
  const SbVec2s surface = SoX3DLayoutElement::getSurface(state).getViewportSizePixels();
  // What it is in. The units of the window are such that it has the size 1 1.
  const SbVec2f outer = islayer ? SbVec2f(surface[0], surface[1]) : values.size;
  const SbVec2f outerscale = islayer ? outer : values.scale;
  const SbVec2f outercenter = islayer ? SbVec2f(0.0f, 0.0f) : values.center;

  const SoX3DLayout * layout = node && node->isOfType(SoX3DLayout::getClassTypeId()) ? static_cast<SoX3DLayout *>(node) : NULL;
  SbVec2f size = outer, offset(0.0f, 0.0f), scale;
  int modes[2] = { MODE_NONE, MODE_NONE };
  for (int i = 0; i < 2 && layout; i++) {
    const float units[] = { outerscale[i], outer[i], 1.0f };
    size[i] = SbMax(get_number(layout->size, i, 1.0f) * units[get_choice(layout->sizeUnits, i, UNITS)], 0.0f);
    const int side = get_choice(layout->align, i, SIDES[i]);
    if (side != CENTER) offset[i] = (outer[i] - size[i]) * (side == HIGH ? 0.5f : -0.5f);
    offset[i] += get_number(layout->offset, i, 0.0f) * units[get_choice(layout->offsetUnits, i, UNITS)];
    modes[i] = get_choice(layout->scaleMode, i, MODES);
  }
  for (int i = 0; i < 2; i++) {
    if (modes[i] == MODE_PIXEL) scale[i] = 1.0f;
    else if (modes[i] == MODE_NONE && !islayer) scale[i] = outerscale[i];
    else scale[i] = size[i];
  }
  if (modes[0] == MODE_STRETCH && modes[1] == MODE_STRETCH) scale[0] = scale[1] = SbMax(size[0], size[1]);
  else if (modes[0] == MODE_STRETCH) scale[0] = scale[1];
  else if (modes[1] == MODE_STRETCH) scale[1] = scale[0];
  for (int i = 0; i < 2; i++) scale[i] = SbMax(scale[i], SMALLEST);

  values.haslayout = TRUE;
  values.center = outercenter + offset;
  values.size = size;
  values.scale = scale;
  if (islayer) {
    const SbVec2s origin = SoX3DLayoutElement::getSurface(state).getViewportOriginPixels();
    SbVec4f rectangle;
    for (int i = 0; i < 2; i++) {
      rectangle[i] = origin[i] + surface[i] * 0.5f + values.center[i] - size[i] * 0.5f;
      rectangle[i + 2] = rectangle[i] + size[i];
    }
    values.clip(rectangle);
  }
  SoX3DLayoutElement::set(state, values);

  // The matrix of the region around it is there already.
  const SbVec2f known = islayer ? SbVec2f(1.0f, 1.0f) : outerscale;
  const float depth = SbMin(scale[0], scale[1]) / SbMin(known[0], known[1]);
  SbMatrix matrix;
  matrix.setScale(SbVec3f(scale[0] / known[0], scale[1] / known[1], depth));
  matrix[3][0] = offset[0] / known[0];
  matrix[3][1] = offset[1] / known[1];
  return matrix;
}

#endif // HAVE_X3D
