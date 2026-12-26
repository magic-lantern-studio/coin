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
