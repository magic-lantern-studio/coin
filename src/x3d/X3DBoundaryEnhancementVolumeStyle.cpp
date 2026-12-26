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
  \class SoX3DBoundaryEnhancementVolumeStyle SoX3DBoundaryEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DBoundaryEnhancementVolumeStyle.h
  \brief The SoX3DBoundaryEnhancementVolumeStyle class is the X3D BoundaryEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Makes voxels more opaque where the data changes, and less where it does not. The opacity is
  multiplied with retainedOpacity + boundaryOpacity * difference ^ opacityFactor. The
  difference is that to the next voxel, from 0 to 1. See ISO/IEC 19775-1, 41.4.2.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::boundaryOpacity
  How much of the opacity depends on the difference between voxels.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::opacityFactor
  The power of the difference.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::retainedOpacity
  How much of the opacity stays.
*/

#include <Inventor/X3Dnodes/SoX3DBoundaryEnhancementVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DBoundaryEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBoundaryEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBoundaryEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DBoundaryEnhancementVolumeStyle::SoX3DBoundaryEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBoundaryEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_BoundaryEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DBoundaryEnhancementVolumeStyle::~SoX3DBoundaryEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DBoundaryEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  shader.needGradient();
  shader.add("  c.a *= " + shader.addNumber(this->retainedOpacity.getValue()) + " + " + shader.addNumber(this->boundaryOpacity.getValue()) +
             " * pow(max(v.slope, 1e-10), " + shader.addNumber(this->opacityFactor.getValue()) + ");\n");
}

#endif // HAVE_X3D
