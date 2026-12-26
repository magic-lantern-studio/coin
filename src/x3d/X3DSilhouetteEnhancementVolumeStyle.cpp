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
  \class SoX3DSilhouetteEnhancementVolumeStyle SoX3DSilhouetteEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DSilhouetteEnhancementVolumeStyle.h
  \brief The SoX3DSilhouetteEnhancementVolumeStyle class is the X3D SilhouetteEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Makes voxels more opaque where the surface is seen from the side. The opacity is multiplied
  with silhouetteRetainedOpacity + silhouetteBoundaryOpacity * (1 - |n * v|) ^
  silhouetteSharpness, where n is the normal and v the direction to the viewer. Voxels without
  a normal only have the first part. See ISO/IEC 19775-1, 41.4.11.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteBoundaryOpacity
  How much of the opacity depends on the angle.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteRetainedOpacity
  How much of the opacity stays.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteSharpness
  The power for the angle.
*/

/*!
  \var SoSFNode SoX3DSilhouetteEnhancementVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DSilhouetteEnhancementVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DSilhouetteEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSilhouetteEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSilhouetteEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DSilhouetteEnhancementVolumeStyle::SoX3DSilhouetteEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSilhouetteEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_SilhouetteEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DSilhouetteEnhancementVolumeStyle::~SoX3DSilhouetteEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DSilhouetteEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  const std::string normal = shader.getNormal(this->surfaceNormals.getValue());
  shader.add("  vec3 n = " + normal + ";\n  float side = n == vec3(0.0) ? 0.0 : pow(max(1.0 - abs(dot(n, v.viewer)), 1e-10), " +
             shader.addNumber(this->silhouetteSharpness.getValue()) + ");\n  c.a *= " + shader.addNumber(this->silhouetteRetainedOpacity.getValue()) +
             " + " + shader.addNumber(this->silhouetteBoundaryOpacity.getValue()) + " * side;\n");
}

#endif // HAVE_X3D
