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
  \class SoX3DScreenFontStyle SoX3DScreenFontStyle.h Inventor/X3Dnodes/SoX3DScreenFontStyle.h
  \brief The SoX3DScreenFontStyle class is the X3D ScreenFontStyle node.

  \ingroup coin_X3Dnodes

  The font and layout of SoX3DText which has the same size in the window wherever it is. See ISO/IEC
  19775-1, 36.4.4.

  Each character is a rectangle with a small image, whose edges are smooth. The scale of the
  text is that of an SoX3DScreenGroup, so it can also be in one. An inch has as many pixels as
  SbViewportRegion::getPixelsPerInch() returns, so usually a point is one pixel.

  Only the first name in \a family is used. Coin uses another font if there is none
  with that name.
*/

/*!
  \var SoSFNode SoX3DScreenFontStyle::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DScreenFontStyle::family
  The names of the fonts, with the preferred one first. "SERIF", "SANS" and
  "TYPEWRITER" can always be used.
*/

/*!
  \var SoSFBool SoX3DScreenFontStyle::horizontal
  Whether the text is horizontal. Default value is \c TRUE.
*/

/*!
  \var SoMFString SoX3DScreenFontStyle::justify
  What is at 0 0 along the text, and then across it: "BEGIN", "MIDDLE", "END" or
  "FIRST".
*/

/*!
  \var SoSFString SoX3DScreenFontStyle::language
  The language of the text. Not used.
*/

/*!
  \var SoSFBool SoX3DScreenFontStyle::leftToRight
  The horizontal direction. Default value is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DScreenFontStyle::pointSize
  The height of the text, in points. There are 72 of them in an inch.
*/

/*!
  \var SoSFFloat SoX3DScreenFontStyle::spacing
  The distance between lines, relative to the size.
*/

/*!
  \var SoSFString SoX3DScreenFontStyle::style
  "PLAIN", "BOLD", "ITALIC" or "BOLDITALIC".
*/

/*!
  \var SoSFBool SoX3DScreenFontStyle::topToBottom
  The vertical direction. Default value is \c TRUE.
*/

#include <Inventor/X3Dnodes/SoX3DScreenFontStyle.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DScreenFontStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScreenFontStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DScreenFontStyle);
}

/*!
  Constructor.
*/
SoX3DScreenFontStyle::SoX3DScreenFontStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DScreenFontStyle);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_ScreenFontStyle();
}

/*!
  Destructor.
*/
SoX3DScreenFontStyle::~SoX3DScreenFontStyle()
{
}

#endif // HAVE_X3D
