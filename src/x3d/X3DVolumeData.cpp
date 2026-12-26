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
  \class SoX3DVolumeData SoX3DVolumeData.h Inventor/X3Dnodes/SoX3DVolumeData.h
  \brief The SoX3DVolumeData class is the X3D VolumeData node.

  \ingroup coin_X3Dnodes

  Draws a volume with one style. See ISO/IEC 19775-1, 41.4.13.
*/

/*!
  \var SoSFNode SoX3DVolumeData::renderStyle
  How the data is drawn. Without a style, the color of a voxel is that of the texture. Its
  opacity is the alpha component. For textures without one it is the brightness.
*/

/*!
  \var SoSFNode SoX3DVolumeData::voxels
  The data, as a texture with three dimensions.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeData.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DVolumeData);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeData::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVolumeData);
}

/*!
  Constructor.
*/
SoX3DVolumeData::SoX3DVolumeData(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeData);
  SO_X3D_ADD_FIELDS_VolumeData();
}

/*!
  Destructor.
*/
SoX3DVolumeData::~SoX3DVolumeData()
{
}

// Doc in parent
void
SoX3DVolumeData::setupShader(SoX3DVolumeShader & shader) const
{
  if (!shader.setVoxels(this->voxels.getValue())) return;
  shader.addCode("  " + shader.getStyle(this->renderStyle.getValue()) + "\n");
}

#endif // HAVE_X3D
