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
  \class SoX3DGeoMetadata SoX3DGeoMetadata.h Inventor/X3Dnodes/SoX3DGeoMetadata.h
  \brief The SoX3DGeoMetadata class is the X3D GeoMetadata node.

  \ingroup coin_X3Dnodes

  Information about geospatial nodes. It has no effect. See ISO/IEC 19775-1, 25.3.5.
*/

/*!
  \var SoSFNode SoX3DGeoMetadata::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DGeoMetadata::data
  The nodes it is about. They are not drawn.
*/

/*!
  \var SoMFString SoX3DGeoMetadata::summary
  Pairs of a keyword and a value.
*/

/*!
  \var SoMFString SoX3DGeoMetadata::url
  Where there is more information.
*/

#include <Inventor/X3Dnodes/SoX3DGeoMetadata.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoMetadata);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoMetadata::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoMetadata);
}

/*!
  Constructor.
*/
SoX3DGeoMetadata::SoX3DGeoMetadata(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoMetadata);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_GeoMetadata();
}

/*!
  Destructor.
*/
SoX3DGeoMetadata::~SoX3DGeoMetadata()
{
}

#endif // HAVE_X3D
