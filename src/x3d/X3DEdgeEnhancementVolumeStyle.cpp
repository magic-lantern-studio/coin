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
  \class SoX3DEdgeEnhancementVolumeStyle SoX3DEdgeEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DEdgeEnhancementVolumeStyle.h
  \brief The SoX3DEdgeEnhancementVolumeStyle class is the X3D EdgeEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Colors voxels where the surface is seen from the side. See ISO/IEC 19775-1, 41.4.5.
*/

/*!
  \var SoSFColorRGBA SoX3DEdgeEnhancementVolumeStyle::edgeColor
  The color of edges.
*/

/*!
  \var SoSFFloat SoX3DEdgeEnhancementVolumeStyle::gradientThreshold
  The angle between the normal and the direction to the viewer from which the color is
  changed.
*/

/*!
  \var SoSFNode SoX3DEdgeEnhancementVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DEdgeEnhancementVolumeStyle.h>

#include <Inventor/SbColor4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DEdgeEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEdgeEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DEdgeEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DEdgeEnhancementVolumeStyle::SoX3DEdgeEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEdgeEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_EdgeEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DEdgeEnhancementVolumeStyle::~SoX3DEdgeEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DEdgeEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  const std::string normal = shader.getNormal(this->surfaceNormals.getValue());
  shader.add("  vec3 n = " + normal + ";\n  float angle = abs(dot(n, v.viewer));\n"
             "  if (n != vec3(0.0) && angle < cos(" + shader.addNumber(this->gradientThreshold.getValue()) + ")) c.rgb = mix(" +
             shader.addColor(this->edgeColor.getValue()) + ".rgb, c.rgb, angle);\n");
}

#endif // HAVE_X3D
