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
