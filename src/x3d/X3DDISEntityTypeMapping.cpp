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
  \class SoX3DDISEntityTypeMapping SoX3DDISEntityTypeMapping.h Inventor/X3Dnodes/SoX3DDISEntityTypeMapping.h
  \brief The SoX3DDISEntityTypeMapping class is the X3D DISEntityTypeMapping node.

  \ingroup coin_X3Dnodes

  The file with the model for a type of entity, for an SoX3DDISEntityManager. See ISO/IEC 19775-1, 28.3.2.

  The fields are compared in the order \a kind, \a domain, \a country, \a category, \a subcategory, \a specific and \a extra. The first one
  which is 0 ends this.
*/

/*!
  \var SoSFNode SoX3DDISEntityTypeMapping::metadata
  Information about the node.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::category
  The category of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::country
  The country of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::domain
  The domain of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::extra
  The extra information of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::kind
  The kind of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::specific
  The specific information of the entity, or 0 for all.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityTypeMapping::subcategory
  The subcategory of the entity, or 0 for all.
*/

/*!
  \var SoMFString SoX3DDISEntityTypeMapping::url
  The names of the file with the model. The first one which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DDISEntityTypeMapping.h>

#include <Inventor/X3Dnodes/SoX3DInline.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DDISEntityTypeMappingP {
public:
  SoX3DUrl::Context context;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DDISEntityTypeMapping);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDISEntityTypeMapping::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDISEntityTypeMapping);
}

/*!
  Constructor.
*/
SoX3DDISEntityTypeMapping::SoX3DDISEntityTypeMapping(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDISEntityTypeMapping);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_DISEntityTypeMapping();
  PRIVATE(this) = new SoX3DDISEntityTypeMappingP;
  if (const SoX3DUrl::Context * context = SoX3DUrl::getContext()) PRIVATE(this)->context = *context;
}

/*!
  Destructor.
*/
SoX3DDISEntityTypeMapping::~SoX3DDISEntityTypeMapping()
{
  delete PRIVATE(this);
}

// Doc in parent
SbBool
SoX3DDISEntityTypeMapping::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->context.directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DDISEntityTypeMapping::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->context = PRIVATE(static_cast<const SoX3DDISEntityTypeMapping *>(from))->context;
}

// Returns how many of the values are the same, or -1 if this is for another type.
int
SoX3DDISEntityTypeMapping::compare(const int (& type)[7]) const
{
  const int32_t values[7] = {
    this->kind.getValue(), this->domain.getValue(), this->country.getValue(), this->category.getValue(), this->subcategory.getValue(),
    this->specific.getValue(), this->extra.getValue()
  };
  int num = 0;
  while (num < 7 && values[num] != 0) {
    if (values[num] != type[num]) return -1;
    num++;
  }
  return num;
}

// The names of files are relative to the one with this node.
SoNode *
SoX3DDISEntityTypeMapping::createModel(void) const
{
  const SoX3DUrl::ReadScope scope(PRIVATE(this)->context);
  SoX3DInline * model = new SoX3DInline;
  model->ref();
  model->url = this->url;
  model->update();
  model->unrefNoDelete();
  return model;
}

#undef PRIVATE

#endif // HAVE_X3D
