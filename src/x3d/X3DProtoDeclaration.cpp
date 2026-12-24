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
  \class SoX3DProtoDeclaration SoX3DProtoDeclaration.h Inventor/X3Dnodes/SoX3DProtoDeclaration.h
  \brief The SoX3DProtoDeclaration class is a declaration of a prototype.

  \ingroup coin_X3Dnodes

  It is found with SoX3DExecutionContext::getProtoDeclaration() or
  SoX3DExecutionContext::getExternProtoDeclaration().
*/

#include <Inventor/X3Dnodes/SoX3DProtoDeclaration.h>

#include "x3d/SoX3DProtoDeclarationP.h"

#define PRIVATE(obj) ((obj)->pimpl)

/*!
  Constructor. The object is not valid.
*/
SoX3DProtoDeclaration::SoX3DProtoDeclaration(void)
{
  PRIVATE(this) = new SoX3DProtoDeclarationP;
}

/*!
  Copy constructor.
*/
SoX3DProtoDeclaration::SoX3DProtoDeclaration(const SoX3DProtoDeclaration & other)
{
  PRIVATE(this) = new SoX3DProtoDeclarationP(*PRIVATE(&other));
}

/*!
  Destructor.
*/
SoX3DProtoDeclaration::~SoX3DProtoDeclaration()
{
  delete PRIVATE(this);
}

/*!
  Assignment operator.
*/
SoX3DProtoDeclaration &
SoX3DProtoDeclaration::operator=(const SoX3DProtoDeclaration & other)
{
  *PRIVATE(this) = *PRIVATE(&other);
  return *this;
}

/*!
  Returns whether there is a declaration.
*/
SbBool
SoX3DProtoDeclaration::isValid(void) const
{
  return PRIVATE(this)->prototype != nullptr;
}

/*!
  Returns the name of the prototype.
*/
SbString
SoX3DProtoDeclaration::getName(void) const
{
  return this->isValid() ? PRIVATE(this)->prototype->name.c_str() : "";
}

/*!
  Returns the number of fields.
*/
int
SoX3DProtoDeclaration::getNumFields(void) const
{
  return this->isValid() ? int(PRIVATE(this)->prototype->fields.size()) : 0;
}

/*!
  Returns one of the fields. This is valid as long as there is an object for the
  declaration.
*/
const SoX3DTypeInfo::FieldInfo &
SoX3DProtoDeclaration::getField(const int index) const
{
  return PRIVATE(this)->prototype->fields[index]->info;
}

/*!
  Returns whether the prototype is in another file.
*/
SbBool
SoX3DProtoDeclaration::isExternProto(void) const
{
  return this->isValid() && PRIVATE(this)->prototype->external;
}

/*!
  Returns how many URLs there are for the other file.
*/
int
SoX3DProtoDeclaration::getNumURLs(void) const
{
  return this->isValid() ? int(PRIVATE(this)->prototype->urls.size()) : 0;
}

/*!
  Returns one of the URLs.
*/
SbString
SoX3DProtoDeclaration::getURL(const int index) const
{
  return PRIVATE(this)->prototype->urls[index].c_str();
}

/*!
  Returns whether the other file has been read. This is done for the first instance,
  or by SoX3DExecutionContext::loadProto().
*/
SoX3DProtoDeclaration::LoadState
SoX3DProtoDeclaration::getLoadState(void) const
{
  if (!this->isExternProto()) return COMPLETE;
  if (!PRIVATE(this)->prototype->searched) return NOT_STARTED;
  return PRIVATE(this)->prototype->actual ? COMPLETE : FAILED;
}

#undef PRIVATE

#endif // HAVE_X3D
