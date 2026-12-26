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
  \class SoX3DShaderPart SoX3DShaderPart.h Inventor/X3Dnodes/SoX3DShaderPart.h
  \brief The SoX3DShaderPart class is the X3D ShaderPart node.

  \ingroup coin_X3Dnodes

  The source code of one part of an SoX3DComposedShader. See ISO/IEC 19775-1, 31.4.7.
*/

/*!
  \var SoSFNode SoX3DShaderPart::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DShaderPart::type
  "VERTEX" or "FRAGMENT".
*/

/*!
  \var SoMFString SoX3DShaderPart::url
  The source code, or the name of a file with it. If there are several, the first one
  which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DShaderPart.h>

#include <Inventor/misc/SoNotification.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DShaderSourceP.h"

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DShaderPart);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DShaderPart::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DShaderPart);
}

/*!
  Constructor.
*/
SoX3DShaderPart::SoX3DShaderPart(void)
{
  PRIVATE(this) = new SoX3DShaderSource;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DShaderPart);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_ShaderPart();
}

/*!
  Destructor.
*/
SoX3DShaderPart::~SoX3DShaderPart()
{
  SoX3DShaderSource * source = PRIVATE(this);
  PRIVATE(this) = NULL;
  delete source;
}

/*!
  Returns the source code. The file is read if necessary. Returns an empty string if
  there is none.
*/
const SbString &
SoX3DShaderPart::getSource(void)
{
  return PRIVATE(this)->get(this->url);
}

// Doc in parent
SbBool
SoX3DShaderPart::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DShaderPart::notify(SoNotList * list)
{
  if (PRIVATE(this) && list->getLastField() == &this->url) PRIVATE(this)->invalidate();
  inherited::notify(list);
}

// Doc in parent
void
SoX3DShaderPart::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DShaderPart *>(from))->directories;
  PRIVATE(this)->invalidate();
}

#undef PRIVATE

#endif // HAVE_X3D
