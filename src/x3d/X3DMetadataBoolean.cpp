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
