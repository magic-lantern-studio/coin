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
  \class SoX3DMetadataBoolean SoX3DMetadataBoolean.h Inventor/X3Dnodes/SoX3DMetadataBoolean.h
  \brief The SoX3DMetadataBoolean class is the X3D MetadataBoolean node.

  \ingroup coin_X3Dnodes

  Metadata made up of Boolean values, for use in the \a metadata field
  of other nodes. It does not affect rendering. See ISO/IEC 19775-1, 7.4.
*/

/*!
  \var SoSFNode SoX3DMetadataBoolean::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DMetadataBoolean::name
  The name of the metadata item.
*/

/*!
  \var SoSFString SoX3DMetadataBoolean::reference
  The metadata standard or definition which \a name belongs to.
*/

/*!
  \var SoMFBool SoX3DMetadataBoolean::value
  The metadata.
*/

#include <Inventor/X3Dnodes/SoX3DMetadataBoolean.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMetadataBoolean);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMetadataBoolean::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMetadataBoolean);
}

/*!
  Constructor.
*/
SoX3DMetadataBoolean::SoX3DMetadataBoolean(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMetadataBoolean);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_MetadataBoolean();
}

/*!
  Destructor.
*/
SoX3DMetadataBoolean::~SoX3DMetadataBoolean()
{
}

#endif // HAVE_X3D
