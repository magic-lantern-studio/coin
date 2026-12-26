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
