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
  \class SoX3DFontStyle SoX3DFontStyle.h Inventor/X3Dnodes/SoX3DFontStyle.h
  \brief The SoX3DFontStyle class is the X3D FontStyle node.

  \ingroup coin_X3Dnodes

  The font and layout of SoX3DText. See ISO/IEC 19775-1, 15.4.1.

  Only the first name in \a family is used. Coin uses another font if there is none
  with that name.
*/

/*!
  \var SoSFNode SoX3DFontStyle::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DFontStyle::family
  The names of the fonts, with the preferred one first. "SERIF", "SANS" and
  "TYPEWRITER" can always be used.
*/

/*!
  \var SoSFBool SoX3DFontStyle::horizontal
  Whether the text is horizontal. Default value is \c TRUE.
*/

/*!
  \var SoMFString SoX3DFontStyle::justify
  What is at 0 0 along the text, and then across it: "BEGIN", "MIDDLE", "END" or
  "FIRST".
*/

/*!
  \var SoSFString SoX3DFontStyle::language
  The language of the text. Not used.
*/

/*!
  \var SoSFBool SoX3DFontStyle::leftToRight
  The horizontal direction. Default value is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DFontStyle::size
  The height of the text.
*/

/*!
  \var SoSFFloat SoX3DFontStyle::spacing
  The distance between lines, relative to the size.
*/

/*!
  \var SoSFString SoX3DFontStyle::style
  "PLAIN", "BOLD", "ITALIC" or "BOLDITALIC".
*/

/*!
  \var SoSFBool SoX3DFontStyle::topToBottom
  The vertical direction. Default value is \c TRUE.
*/

#include <Inventor/X3Dnodes/SoX3DFontStyle.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DFontStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFontStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DFontStyle);
}

/*!
  Constructor.
*/
SoX3DFontStyle::SoX3DFontStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFontStyle);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_FontStyle();
}

/*!
  Destructor.
*/
SoX3DFontStyle::~SoX3DFontStyle()
{
}

#endif // HAVE_X3D
