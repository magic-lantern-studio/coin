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
  \class SoX3DText SoX3DText.h Inventor/X3Dnodes/SoX3DText.h
  \brief The SoX3DText class is the X3D Text node.

  \ingroup coin_X3Dnodes

  Flat text. See ISO/IEC 19775-1, 15.4.2.

  The events with sizes are sent when the text changes, unless \a length or \a
  maxExtent is used. An image is as large as the height of the text, and repeated.
*/

/*!
  \var SoSFNode SoX3DText::fontStyle
  The font and layout, as an SoX3DFontStyle.
*/

/*!
  \var SoMFFloat SoX3DText::length
  The length of each line, which is stretched to it. It is not if this is 0.
*/

/*!
  \var SoMFVec2f SoX3DText::lineBounds
  Event with the size of each line.
*/

/*!
  \var SoSFFloat SoX3DText::maxExtent
  The length all of the text is compressed to, if it is longer. There is no limit if
  this is 0.
*/

/*!
  \var SoSFVec3f SoX3DText::origin
  Event with the upper left corner of the text.
*/

/*!
  \var SoSFBool SoX3DText::solid
  Whether only the front is visible. Default value is \c FALSE.
*/

/*!
  \var SoMFString SoX3DText::string
  The lines, in UTF-8.
*/

/*!
  \var SoSFVec2f SoX3DText::textBounds
  Event with the size of all of the text.
*/

#include <Inventor/X3Dnodes/SoX3DText.h>

#include <cfloat>
#include <string>
#include <vector>

#include <Inventor/C/base/string.h>
#include <Inventor/SbBox2f.h>
#include <Inventor/X3Dnodes/SoX3DFontStyle.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/details/SoTextDetail.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "fonts/fontspec.h"
#include "fonts/glyph3d.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

// More text than this would use a lot of memory, as there are triangles for it.
static const size_t MAXCHARACTERS = 200000;

class SoX3DTextP : public SoX3DOwnCoordinates {
public:
  SoX3DTextP(SoX3DText * node) : master(node), sensor(sendCB, this), send(FALSE) { }

  struct Character { int line, index; };
  struct Layout {
    SbBool horizontal, right, down;
    int major, minor; // FIRST, BEGIN, MIDDLE or END
    float size, spacing;
  };
  enum { FIRST, BEGIN, MIDDLE, END };

  static int getJustify(const SoMFString & justify, const int index);
  void build(void);
  static void sendCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DTextP *>(closure)->sendBounds();
  }
  void sendBounds(void);

  std::vector<Character> characters; // for each triangle
  std::vector<SbVec2f> linesizes;
  SbBox2f box;

  SoX3DText * master;
  SoOneShotSensor sensor;
  SbBool send;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

int
SoX3DTextP::getJustify(const SoMFString & justify, const int index)
{
  const int standard = index ? FIRST : BEGIN;
  if (index >= justify.getNum()) return standard;
  const SbString & value = justify[index];
  return value == "FIRST" ? FIRST : value == "BEGIN" ? BEGIN : value == "MIDDLE" ? MIDDLE : value == "END" ? END : standard;
}

// The offset which puts a part of the range at 0. The direction is from the
// beginning to the end of the text.
static float
justify_range(const int justify, const float min, const float max, const SbBool positive)
{
  if (justify == SoX3DTextP::MIDDLE) return -(min + max) * 0.5f;
  return (justify == SoX3DTextP::END) == positive ? -max : -min;
}

void
SoX3DTextP::build(void)
{
  this->valid = TRUE;
  this->characters.clear();
  this->linesizes.clear();
  this->box.makeEmpty();

  const SoX3DText * text = PUBLIC(this);
  Layout layout = { TRUE, TRUE, TRUE, BEGIN, FIRST, 1.0f, 1.0f };
  std::string family, style;
  SoNode * node = text->fontStyle.getValue();
  if (node && node->isOfType(SoX3DFontStyle::getClassTypeId())) {
    const SoX3DFontStyle * font = static_cast<SoX3DFontStyle *>(node);
    layout.horizontal = font->horizontal.getValue();
    layout.right = font->leftToRight.getValue();
    layout.down = font->topToBottom.getValue();
    layout.major = getJustify(font->justify, 0);
    layout.minor = getJustify(font->justify, 1);
    layout.size = font->size.getValue();
    layout.spacing = font->spacing.getValue();
    if (font->family.getNum()) family = font->family[0].getString();
    style = font->style.getValue().getString();
  }
  if (family.empty() || family == "SERIF") family = "Times New Roman";
  else if (family == "SANS") family = "Arial";
  else if (family == "TYPEWRITER") family = "Courier New";
  if (style == "BOLD") family += ":Bold";
  else if (style == "ITALIC") family += ":Italic";
  else if (style == "BOLDITALIC") family += ":Bold Italic";
  cc_font_specification spec;
  cc_fontspec_construct(&spec, family.c_str(), 1.0f, 0.5f);

  // Each line is made with its beginning at 0 0, and then moved.
  struct Line { size_t first; float min, max; SbBox2f ink; };
  std::vector<SbVec2f> points;
  std::vector<Line> lines(text->string.getNum());
  size_t total = 0;
  float longest = 0.0f;
  for (size_t l = 0; l < lines.size(); l++) {
    Line & line = lines[l];
    line.first = points.size();
    const SbString string = text->string[int(l)];
    const char * p = string.getString();
    const size_t length = cc_string_utf8_validate_length(p);
    float cursor = 0.0f; // along the text
    cc_glyph3d * previous = NULL;
    for (size_t i = 0; i < length; i++) {
      if (++total > MAXCHARACTERS) break;
      cc_glyph3d * glyph = cc_glyph3d_ref(cc_string_utf8_get_char(p), &spec);
      p = cc_string_utf8_next_char(p);
      float advance = 1.0f;
      if (layout.horizontal) {
        float advancey, kerning = 0.0f, kerningy;
        cc_glyph3d_getadvance(glyph, &advance, &advancey);
        if (previous) cc_glyph3d_getkerning(previous, glyph, &kerning, &kerningy);
        if (layout.right) cursor += kerning;
        else cursor -= kerning + advance;
      }
      else if (layout.down) cursor -= 1.0f;
      const SbVec2f offset = layout.horizontal ? SbVec2f(cursor, 0.0f) : SbVec2f(0.0f, cursor);
      const SbVec2f * coords = reinterpret_cast<const SbVec2f *>(cc_glyph3d_getcoords(glyph));
      const Character character = { int(l), int(i) };
      for (const int * index = cc_glyph3d_getfaceindices(glyph); *index >= 0; index += 3) {
        const SbVec2f a = coords[index[0]], b = coords[index[1]], c = coords[index[2]];
        // The front is in the direction of the z axis.
        const SbVec2f ab = b - a, ac = c - a;
        const float area = ab[0] * ac[1] - ab[1] * ac[0];
        if (area == 0.0f) continue; // the tessellator makes some of these
        const SbBool turned = area < 0.0f;
        points.push_back(a + offset);
        points.push_back((turned ? c : b) + offset);
        points.push_back((turned ? b : c) + offset);
        this->characters.push_back(character);
      }
      if (layout.horizontal ? layout.right : !layout.down) cursor += advance;
      if (previous) cc_glyph3d_unref(previous);
      previous = glyph;
    }
    if (previous) cc_glyph3d_unref(previous);

    for (size_t i = line.first; i < points.size(); i++) line.ink.extendBy(points[i]);
    // Vertical text has no space between characters which is known.
    if (layout.horizontal || line.ink.isEmpty()) {
      line.min = SbMin(cursor, 0.0f);
      line.max = SbMax(cursor, 0.0f);
    }
    else {
      line.min = line.ink.getMin()[1];
      line.max = line.ink.getMax()[1];
    }
    float extent = (line.max - line.min) * layout.size;
    if (int(l) < text->length.getNum() && text->length[int(l)] > 0.0f) extent = text->length[int(l)];
    longest = SbMax(longest, extent);
  }
  cc_fontspec_clean(&spec);
  if (total > MAXCHARACTERS) {
    SoDebugError::postWarning("SoX3DText", "Only the first %d characters are used.", int(MAXCHARACTERS));
  }

  const float limit = text->maxExtent.getValue();
  const float compress = limit > 0.0f && longest > limit ? limit / longest : 1.0f;
  const int major = layout.horizontal ? 0 : 1, minor = 1 - major;
  const SbBool forward = layout.horizontal ? layout.right : !layout.down;
  const SbBool nextup = layout.horizontal ? !layout.down : layout.right;
  // Without the bounds of the first and last line, the position across the text
  // is not known. Lines without anything visible are as high as their position.
  float blockmin = FLT_MAX, blockmax = -FLT_MAX, firstedge = 0.0f, lastedge = 0.0f;
  std::vector<SbBox2f> boxes(lines.size());
  for (size_t l = 0; l < lines.size(); l++) {
    const Line & line = lines[l];
    const float natural = line.max - line.min;
    float stretch = layout.size * compress;
    if (int(l) < text->length.getNum() && text->length[int(l)] > 0.0f && natural > 0.0f) {
      stretch = text->length[int(l)] / natural * compress;
    }
    const float along = justify_range(layout.major, line.min * stretch, line.max * stretch, forward);
    const float across = (nextup ? 1.0f : -1.0f) * float(l) * layout.spacing * layout.size;
    const size_t end = l + 1 < lines.size() ? lines[l + 1].first : points.size();
    for (size_t i = line.first; i < end; i++) {
      points[i][major] = points[i][major] * stretch + along;
      points[i][minor] = points[i][minor] * layout.size + across;
    }
    SbVec2f min, max;
    min[major] = line.min * stretch + along;
    max[major] = line.max * stretch + along;
    min[minor] = (line.ink.isEmpty() ? 0.0f : line.ink.getMin()[minor] * layout.size) + across;
    max[minor] = (line.ink.isEmpty() ? 0.0f : line.ink.getMax()[minor] * layout.size) + across;
    boxes[l].setBounds(min, max);
    blockmin = SbMin(blockmin, min[minor]);
    blockmax = SbMax(blockmax, max[minor]);
    if (l == 0) firstedge = nextup ? min[minor] : max[minor];
    lastedge = nextup ? max[minor] : min[minor];
  }

  SbVec2f offset(0.0f, 0.0f);
  if (!lines.empty()) {
    if (layout.minor == MIDDLE) offset[minor] = -(blockmin + blockmax) * 0.5f;
    else if (layout.minor == END) offset[minor] = -lastedge;
    // The first line has its baseline at 0 already.
    else if (layout.minor == BEGIN || !layout.horizontal) offset[minor] = -firstedge;
  }
  for (size_t l = 0; l < lines.size(); l++) {
    this->linesizes.push_back(boxes[l].getMax() - boxes[l].getMin());
    this->box.extendBy(boxes[l].getMin() + offset);
    this->box.extendBy(boxes[l].getMax() + offset);
  }

  const int num = int(points.size());
  this->coord->point.setNum(num);
  this->texcoord->point.setNum(num);
  SbVec3f * coords = this->coord->point.startEditing();
  SbVec2f * texcoords = this->texcoord->point.startEditing();
  const float scale = layout.size > 0.0f ? 1.0f / layout.size : 1.0f;
  for (int i = 0; i < num; i++) {
    const SbVec2f point = points[i] + offset;
    coords[i].setValue(point[0], point[1], 0.0f);
    texcoords[i] = point * scale;
  }
  this->coord->point.finishEditing();
  this->texcoord->point.finishEditing();
}

// Events can not be sent while the scene is being rendered.
void
SoX3DTextP::sendBounds(void)
{
  if (!this->send) return;
  this->send = FALSE;
  SoX3DText * text = PUBLIC(this);
  if (text->maxExtent.getValue() > 0.0f) return;
  for (int i = 0; i < text->length.getNum(); i++) if (text->length[i] > 0.0f) return;
  if (!this->valid) this->build();
  if (this->box.isEmpty()) return;
  const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
  text->lineBounds.setValues(0, int(this->linesizes.size()), &this->linesizes[0]);
  text->lineBounds.setNum(int(this->linesizes.size()));
  text->origin.setValue(this->box.getMin()[0], this->box.getMax()[1], 0.0f);
  text->textBounds = this->box.getMax() - this->box.getMin();
}

SO_NODE_SOURCE(SoX3DText);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DText::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DText);
}

/*!
  Constructor.
*/
SoX3DText::SoX3DText(void)
{
  PRIVATE(this) = new SoX3DTextP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DText);
  SO_X3D_ADD_FIELDS_Text();
}

/*!
  Destructor.
*/
SoX3DText::~SoX3DText()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DText::getProperties(Properties & properties)
{
  if (!PRIVATE(this)->valid) PRIVATE(this)->build();
  properties.coord = PRIVATE(this)->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = PRIVATE(this)->texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DText::createFaces(SoX3DMesh & mesh)
{
  for (int i = 0; i + 2 < mesh.source.numcoords; i += 3) mesh.addTriangle(i, i + 1, i + 2);
  mesh.end(FALSE, 0.0f, TRUE);
}

// Doc in parent
void
SoX3DText::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (action->is3DTextCountedAsTriangles()) inherited::getPrimitiveCount(action);
  else if (this->shouldPrimitiveCount(action)) action->addNumText(this->string.getNum());
}

// Doc in parent
SoDetail *
SoX3DText::createTriangleDetail(SoRayPickAction * action, const SoPrimitiveVertex * v1, const SoPrimitiveVertex * v2,
                                const SoPrimitiveVertex * v3, SoPickedPoint * pp)
{
  SoFaceDetail * face = static_cast<SoFaceDetail *>(inherited::createTriangleDetail(action, v1, v2, v3, pp));
  if (!face) return NULL;
  // Each triangle has three coordinates of its own.
  const SoX3DTextP::Character & character =
    PRIVATE(this)->characters[face->getPoint(0)->getCoordinateIndex() / 3];
  delete face;
  SoTextDetail * detail = new SoTextDetail;
  detail->setStringIndex(character.line);
  detail->setCharacterIndex(character.index);
  detail->setPart(0);
  return detail;
}

// Doc in parent
void
SoX3DText::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (field != &this->lineBounds && field != &this->origin && field != &this->textBounds && field != &this->metadata) {
    PRIVATE(this)->valid = FALSE;
    PRIVATE(this)->send = TRUE;
    if (!PRIVATE(this)->sensor.isScheduled()) PRIVATE(this)->sensor.schedule();
  }
  inherited::notify(list);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
