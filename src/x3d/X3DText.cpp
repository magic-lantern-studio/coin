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

  With an SoX3DScreenFontStyle, all sizes are in pixels. The texture of the appearance is not
  used then.
*/

/*!
  \var SoSFNode SoX3DText::fontStyle
  The font and layout, as an SoX3DFontStyle or SoX3DScreenFontStyle.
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

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <map>
#include <string>
#include <vector>

#include <Inventor/C/base/string.h>
#include <Inventor/SbBox2f.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/X3Dnodes/SoX3DFontStyle.h>
#include <Inventor/X3Dnodes/SoX3DScreenFontStyle.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/details/SoTextDetail.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoGLMultiTextureEnabledElement.h>
#include <Inventor/elements/SoGLMultiTextureImageElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>
#include <Inventor/elements/SoTextureQualityElement.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/elements/SoViewportRegionElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoGLImage.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "fonts/fontspec.h"
#include "fonts/glyph2d.h"
#include "fonts/glyph3d.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"
#include "x3d/SoX3DScreenP.h"

// More text than this would use a lot of memory, as there are triangles for it.
static const size_t MAXCHARACTERS = 200000;

class SoX3DTextP : public SoX3DOwnCoordinates {
public:
  SoX3DTextP(SoX3DText * node)
    : glimage(NULL), imagevalid(FALSE), pixelsperinch(72.0f), scale(1.0f, 1.0f, 1.0f), master(node), sensor(sendCB, this), send(FALSE) { }
  ~SoX3DTextP() {
    if (this->glimage) this->glimage->unref(NULL);
    for (size_t i = 0; i < this->outlines.size(); i++) cc_glyph3d_unref(this->outlines[i]);
  }

  struct Character { int line, index; };
  struct Layout {
    SbBool horizontal, right, down;
    int major, minor; // FIRST, BEGIN, MIDDLE or END
    float size, spacing;
  };
  enum { FIRST, BEGIN, MIDDLE, END };

  static int getJustify(const SoMFString & justify, const int index);
  void build(void);

  // For SoX3DScreenFontStyle, whose characters are images.
  struct Glyph { cc_glyph2d * glyph; int advance; SbVec2s size, origin, place; };
  typedef std::map<uint32_t, Glyph> Glyphs;
  void createImage(Glyphs & glyphs);
  SbBool isScreen(void) const;
  void updateResolution(SoState * state);
  void applyScreen(SoState * state);
  void applyImage(SoState * state);
  static void sendCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DTextP *>(closure)->sendBounds();
  }
  void sendBounds(void);

  std::vector<Character> characters; // for each triangle
  std::vector<SbVec2f> linesizes;
  std::vector<cc_glyph3d *> outlines; // the ones which are used, each has a reference
  SbBox2f box;

  SbImage image; // has all of the characters
  SoGLImage * glimage;
  SbBool imagevalid; // whether glimage is for the image
  float pixelsperinch;
  SbVec3f scale; // when it was last rendered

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

SbBool
SoX3DTextP::isScreen(void) const
{
  SoNode * node = PUBLIC(this)->fontStyle.getValue();
  return node && node->isOfType(SoX3DScreenFontStyle::getClassTypeId());
}

// Puts the images of the characters into one, with some space between them.
void
SoX3DTextP::createImage(Glyphs & glyphs)
{
  int widest = 1;
  double area = 0.0;
  for (Glyphs::iterator it = glyphs.begin(); it != glyphs.end(); ++it) {
    widest = SbMax(widest, it->second.size[0] + 2);
    area += double(it->second.size[0] + 2) * (it->second.size[1] + 2);
  }
  int width = 16;
  while (width < 8192 && (width < widest || double(width) * width < area)) width *= 2;
  int x = 0, y = 0, highest = 0;
  for (Glyphs::iterator it = glyphs.begin(); it != glyphs.end(); ++it) {
    Glyph & glyph = it->second;
    if (x + glyph.size[0] + 2 > width) {
      x = 0;
      y += highest;
      highest = 0;
    }
    glyph.place.setValue(short(x + 1), short(y + 1));
    x += glyph.size[0] + 2;
    highest = SbMax(highest, glyph.size[1] + 2);
  }
  int height = 16;
  while (height < y + highest) height *= 2;

  std::vector<unsigned char> pixels(size_t(width) * size_t(height) * 2);
  for (size_t i = 0; i < pixels.size(); i += 2) pixels[i] = 255;
  for (Glyphs::const_iterator it = glyphs.begin(); it != glyphs.end(); ++it) {
    const Glyph & glyph = it->second;
    int size[2], origin[2];
    const unsigned char * bitmap = cc_glyph2d_getbitmap(glyph.glyph, size, origin);
    if (!bitmap) continue;
    const SbBool mono = cc_glyph2d_getmono(glyph.glyph);
    for (int j = 0; j < glyph.size[1]; j++) {
      for (int i = 0; i < glyph.size[0]; i++) {
        const unsigned char value = !mono ? bitmap[j * size[0] + i] :
          bitmap[j * ((size[0] + 7) / 8) + i / 8] & (0x80 >> (i % 8)) ? 255 : 0;
        pixels[(size_t(glyph.place[1] + j) * size_t(width) + size_t(glyph.place[0] + i)) * 2 + 1] = value;
      }
    }
  }
  this->image.setValue(SbVec2s(short(width), short(height)), 2, &pixels[0]);
  this->imagevalid = FALSE;
}

void
SoX3DTextP::updateResolution(SoState * state)
{
  if (!state->isElementEnabled(SoViewportRegionElement::getClassStackIndex())) return;
  const float resolution = SoViewportRegionElement::get(state).getPixelsPerInch();
  if (resolution != this->pixelsperinch && resolution > 0.0f) {
    this->pixelsperinch = resolution;
    this->valid = FALSE;
    PUBLIC(this)->invalidateMesh();
  }
}

// Sets the scale for text with a size in pixels.
void
SoX3DTextP::applyScreen(SoState * state)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return;
  this->updateResolution(state);
  SbVec3f current;
  const SbBool known = SoX3DScreen::getScale(state, current);
  if (!known) current = this->scale;
  else if (state->getAction()->isOfType(SoGLRenderAction::getClassTypeId())) this->scale = current;
  SoModelMatrixElement::scaleBy(state, PUBLIC(this), current);
  if (!known) return;

  // The images are sharp if they are at whole pixels.
  const SbVec3f origin = SoX3DScreen::getOrigin(state);
  SbVec3f ends[2];
  for (int i = 0; i < 2; i++) {
    static const float LENGTH = 1000.0f;
    SbVec3f end(0.0f, 0.0f, 0.0f), world, point;
    end[i] = LENGTH;
    SoModelMatrixElement::get(state).multVecMatrix(end, world);
    SoViewVolumeElement::get(state).projectToScreen(world, point);
    const SbVec2s size = SoViewportRegionElement::get(state).getViewportSizePixels();
    for (int j = 0; j < 2; j++) {
      const float moved = point[j] * size[j] - origin[j];
      if (std::fabs(moved - (i == j ? LENGTH : 0.0f)) > 0.5f) return; // it is turned
    }
  }
  if (std::fabs(origin[0]) > 1e5f || std::fabs(origin[1]) > 1e5f) return;
  SoModelMatrixElement::translateBy(state, PUBLIC(this),
                                    SbVec3f(std::floor(origin[0] + 0.5f) - origin[0], std::floor(origin[1] + 0.5f) - origin[1], 0.0f));
}

// Replaces the texture of the appearance.
void
SoX3DTextP::applyImage(SoState * state)
{
  static const float QUALITY = 0.3f; // smooth, but without smaller images
  if (!this->valid) this->build();
  SoGLMultiTextureEnabledElement::disableAll(state);
  if (!this->image.hasData()) return;
  if (!this->glimage || !this->imagevalid) {
    if (this->glimage) this->glimage->unref(state);
    this->glimage = new SoGLImage;
    this->glimage->setData(&this->image, SoGLImage::CLAMP, SoGLImage::CLAMP, QUALITY);
    this->imagevalid = TRUE;
    // Do not cache while creating a texture object.
    SoCacheElement::setInvalid(TRUE);
    if (state->isCacheOpen()) SoCacheElement::invalidate(state);
  }
  SoTextureQualityElement::set(state, QUALITY);
  SoGLMultiTextureImageElement::set(state, PUBLIC(this), 0, this->glimage, SoMultiTextureImageElement::MODULATE, SbColor(1.0f, 1.0f, 1.0f));
  SoGLMultiTextureEnabledElement::set(state, PUBLIC(this), 0, TRUE);
  SoMultiTextureMatrixElement::set(state, PUBLIC(this), 0, SbMatrix::identity());
}

template <class Font> static void
read_font(const Font * font, SoX3DTextP::Layout & layout, std::string & family, std::string & style)
{
  layout.horizontal = font->horizontal.getValue();
  layout.right = font->leftToRight.getValue();
  layout.down = font->topToBottom.getValue();
  layout.major = SoX3DTextP::getJustify(font->justify, 0);
  layout.minor = SoX3DTextP::getJustify(font->justify, 1);
  layout.spacing = font->spacing.getValue();
  if (font->family.getNum()) family = font->family[0].getString();
  style = font->style.getValue().getString();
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
    read_font(font, layout, family, style);
    layout.size = font->size.getValue();
  }
  const SbBool screen = this->isScreen();
  if (screen) {
    static const float MAXPIXELS = 1000.0f; // the images need memory
    const SoX3DScreenFontStyle * font = static_cast<SoX3DScreenFontStyle *>(node);
    read_font(font, layout, family, style);
    layout.size = SbClamp(std::floor(font->pointSize.getValue() * this->pixelsperinch / 72.0f + 0.5f), 1.0f, MAXPIXELS);
  }
  if (family.empty() || family == "SERIF") family = "Times New Roman";
  else if (family == "SANS") family = "Arial";
  else if (family == "TYPEWRITER") family = "Courier New";
  if (style == "BOLD") family += ":Bold";
  else if (style == "ITALIC") family += ":Italic";
  else if (style == "BOLDITALIC") family += ":Bold Italic";
  cc_font_specification spec;
  cc_fontspec_construct(&spec, family.c_str(), screen ? layout.size : 1.0f, 0.5f);

  // The outlines are kept, so that other nodes with the same characters can share them.
  std::vector<cc_glyph3d *> used;
  Glyphs glyphs;
  if (screen) {
    size_t count = 0;
    for (int l = 0; l < text->string.getNum(); l++) {
      const SbString string = text->string[l];
      const char * p = string.getString();
      for (size_t i = cc_string_utf8_validate_length(p); i > 0 && count < MAXCHARACTERS; i--, count++) {
        const uint32_t character = cc_string_utf8_get_char(p);
        p = cc_string_utf8_next_char(p);
        if (glyphs.count(character)) continue;
        Glyph glyph;
        int size[2] = { 0, 0 }, origin[2] = { 0, 0 }, unused;
        glyph.glyph = cc_glyph2d_ref(character, &spec, 0.0f);
        cc_glyph2d_getadvance(glyph.glyph, &glyph.advance, &unused);
        if (!cc_glyph2d_getbitmap(glyph.glyph, size, origin)) size[0] = size[1] = 0;
        glyph.size.setValue(short(size[0]), short(size[1]));
        glyph.origin.setValue(short(origin[0]), short(origin[1] - size[1]));
        glyphs[character] = glyph;
      }
    }
    this->createImage(glyphs);
  }

  // Each line is made with its beginning at 0 0, and then moved.
  struct Line { size_t first; float min, max; SbBox2f ink; };
  std::vector<SbVec2f> points, places; // these are in the image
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
    const Glyph * neighbor = NULL;
    for (size_t i = 0; i < length && screen; i++) {
      if (++total > MAXCHARACTERS) break;
      // The sizes are divided by that of the font, as those of the outlines are.
      const float unit = 1.0f / layout.size;
      const Glyph * glyph = &glyphs[cc_string_utf8_get_char(p)];
      p = cc_string_utf8_next_char(p);
      float advance = 1.0f;
      if (layout.horizontal) {
        int kerning = 0, kerningy = 0;
        advance = glyph->advance * unit;
        if (neighbor) cc_glyph2d_getkerning(neighbor->glyph, glyph->glyph, &kerning, &kerningy);
        if (layout.right) cursor += kerning * unit;
        else cursor -= kerning * unit + advance;
      }
      else if (layout.down) cursor -= 1.0f;
      const SbVec2f offset = layout.horizontal ? SbVec2f(cursor, 0.0f) : SbVec2f(0.0f, cursor);
      const SbVec3s imagesize = this->image.getSize();
      const Character character = { int(l), int(i) };
      static const int corners[6][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0 }, { 1, 1 }, { 0, 1 } };
      for (int j = 0; j < 6 && glyph->size[0] > 0 && glyph->size[1] > 0; j++) {
        SbVec2f point, place;
        for (int k = 0; k < 2; k++) {
          const int step = corners[j][k] * glyph->size[k];
          point[k] = (glyph->origin[k] + step) * unit;
          place[k] = float(glyph->place[k] + step) / imagesize[k];
        }
        points.push_back(point + offset);
        places.push_back(place);
        if (j % 3 == 0) this->characters.push_back(character);
      }
      if (layout.horizontal ? layout.right : !layout.down) cursor += advance;
      neighbor = glyph;
    }
    cc_glyph3d * previous = NULL;
    for (size_t i = 0; i < length && !screen; i++) {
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
      used.push_back(glyph);
      previous = glyph;
    }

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
  for (Glyphs::const_iterator it = glyphs.begin(); it != glyphs.end(); ++it) cc_glyph2d_unref(it->second.glyph);
  // One reference for each character is enough.
  std::sort(used.begin(), used.end());
  this->outlines.swap(used);
  for (size_t i = 0; i < used.size(); i++) cc_glyph3d_unref(used[i]);
  for (size_t i = 1; i < this->outlines.size(); i++) if (this->outlines[i] == this->outlines[i - 1]) cc_glyph3d_unref(this->outlines[i]);
  this->outlines.erase(std::unique(this->outlines.begin(), this->outlines.end()), this->outlines.end());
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
    float along = justify_range(layout.major, line.min * stretch, line.max * stretch, forward);
    float across = (nextup ? 1.0f : -1.0f) * float(l) * layout.spacing * layout.size;
    if (screen) {
      along = std::floor(along + 0.5f);
      across = std::floor(across + 0.5f);
    }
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
    if (screen) offset[minor] = std::floor(offset[minor] + 0.5f);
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
  const float texturescale = layout.size > 0.0f ? 1.0f / layout.size : 1.0f;
  for (int i = 0; i < num; i++) {
    const SbVec2f point = points[i] + offset;
    coords[i].setValue(point[0], point[1], 0.0f);
    texcoords[i] = screen ? places[i] : point * texturescale;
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
SoX3DText::GLRender(SoGLRenderAction * action)
{
  if (!PRIVATE(this)->isScreen()) {
    inherited::GLRender(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->applyScreen(state);
  PRIVATE(this)->applyImage(state);
  inherited::GLRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DText::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  if (PRIVATE(this)->isScreen()) PRIVATE(this)->applyScreen(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DText::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  if (PRIVATE(this)->isScreen()) PRIVATE(this)->applyScreen(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DText::computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center)
{
  if (PRIVATE(this)->isScreen()) PRIVATE(this)->updateResolution(action->getState());
  inherited::computeBBox(action, box, center);
  if (box.isEmpty() || !PRIVATE(this)->isScreen()) return;
  SoState * state = action->getState();
  SoCacheElement::invalidate(state); // the size changes with the view
  // The other actions have set the scale already.
  if (!action->isOfType(SoGetBoundingBoxAction::getClassTypeId())) return;
  SbVec3f scale;
  if (!SoX3DScreen::getScale(state, scale)) scale = PRIVATE(this)->scale;
  SbMatrix matrix;
  matrix.setScale(scale);
  box.transform(matrix);
  center = box.getCenter();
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
