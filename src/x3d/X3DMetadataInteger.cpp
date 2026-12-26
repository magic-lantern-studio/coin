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
  \class SoX3DMetadataInteger SoX3DMetadataInteger.h Inventor/X3Dnodes/SoX3DMetadataInteger.h
  \brief The SoX3DMetadataInteger class is the X3D MetadataInteger node.

  \ingroup coin_X3Dnodes

  Metadata made up of integers, for use in the \a metadata field
  of other nodes. It does not affect rendering. See ISO/IEC 19775-1, 7.4.
*/

/*!
  \var SoSFNode SoX3DMetadataInteger::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DMetadataInteger::name
  The name of the metadata item.
*/

/*!
  \var SoSFString SoX3DMetadataInteger::reference
  The metadata standard or definition which \a name belongs to.
*/

/*!
  \var SoMFInt32 SoX3DMetadataInteger::value
  The metadata.
*/

#include <Inventor/X3Dnodes/SoX3DMetadataInteger.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMetadataInteger);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMetadataInteger::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMetadataInteger);
}

/*!
  Constructor.
*/
SoX3DMetadataInteger::SoX3DMetadataInteger(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMetadataInteger);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_MetadataInteger();
}

/*!
  Destructor.
*/
SoX3DMetadataInteger::~SoX3DMetadataInteger()
{
}

#endif // HAVE_X3D
