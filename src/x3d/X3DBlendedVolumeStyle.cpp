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
  \class SoX3DBlendedVolumeStyle SoX3DBlendedVolumeStyle.h Inventor/X3Dnodes/SoX3DBlendedVolumeStyle.h
  \brief The SoX3DBlendedVolumeStyle class is the X3D BlendedVolumeStyle node.

  \ingroup coin_X3Dnodes

  Adds the color and opacity of a second volume, both with a weight.
  See ISO/IEC 19775-1, 41.4.1.

  The standard has other names for the weight functions in the definition of the node than in the
  table which explains them. Those of the table are used, which are also in version 4 of the
  standard. The other names "ALPHA0" and "ONE_MINUS_ALPHA0" are for the first color as well.
*/

/*!
  \var SoSFNode SoX3DBlendedVolumeStyle::renderStyle
  The style for the second volume.
*/

/*!
  \var SoSFNode SoX3DBlendedVolumeStyle::voxels
  The data of the second volume, which is in the same box.
*/

/*!
  \var SoSFFloat SoX3DBlendedVolumeStyle::weightConstant1
  The weight for "CONSTANT".
*/

/*!
  \var SoSFFloat SoX3DBlendedVolumeStyle::weightConstant2
  The weight for "CONSTANT".
*/

/*!
  \var SoSFString SoX3DBlendedVolumeStyle::weightFunction1
  What the weight of the first color is: "CONSTANT", "ALPHA1" (the opacity of the first color),
  "ALPHA2" (that of the second one), "ONE_MINUS_ALPHA1", "ONE_MINUS_ALPHA2" or "TABLE".
*/

/*!
  \var SoSFString SoX3DBlendedVolumeStyle::weightFunction2
  What the weight of the second color is: "CONSTANT", "ALPHA1" (the opacity of the first color),
  "ALPHA2" (that of the second one), "ONE_MINUS_ALPHA1", "ONE_MINUS_ALPHA2" or "TABLE".
*/

/*!
  \var SoSFNode SoX3DBlendedVolumeStyle::weightTransferFunction1
  A texture with two dimensions for "TABLE". Its texture coordinates are the two opacities,
  and the weight is its first component. Without it, "TABLE" is the same as "ALPHA1".
*/

/*!
  \var SoSFNode SoX3DBlendedVolumeStyle::weightTransferFunction2
  A texture with two dimensions for "TABLE". Its texture coordinates are the two opacities,
  and the weight is its first component. Without it, "TABLE" is the same as "ALPHA1".
*/

#include <Inventor/X3Dnodes/SoX3DBlendedVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DBlendedVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBlendedVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBlendedVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DBlendedVolumeStyle::SoX3DBlendedVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBlendedVolumeStyle);
  SO_X3D_ADD_FIELDS_BlendedVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DBlendedVolumeStyle::~SoX3DBlendedVolumeStyle()
{
}

static std::string
get_weight(SoX3DVolumeShader & shader, const SbString & function, const float constant, SoNode * table)
{
  if (function == "ALPHA0" || function == "ALPHA1") return "c.a";
  if (function == "ALPHA2") return "o.a";
  if (function == "ONE_MINUS_ALPHA0" || function == "ONE_MINUS_ALPHA1") return "(1.0 - c.a)";
  if (function == "ONE_MINUS_ALPHA2") return "(1.0 - o.a)";
  if (function == "TABLE") {
    int num;
    std::string size;
    const std::string name = SoX3DVolumeTextures::is3D(table) ? std::string() : shader.addTexture(table, num, size);
    if (name.empty()) return "c.a";
    return "texture2D(" + name + ", (vec2(c.a, o.a) * (" + size + ".xy - 1.0) + 0.5) / " + size + ".xy).r";
  }
  return shader.addNumber(constant);
}

// Doc in parent
void
SoX3DBlendedVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  shader.needAll();
  const std::string name = shader.addVolume(this->voxels.getValue(), this->renderStyle.getValue());
  shader.add("  vec4 o = " + (name.empty() ? std::string("vec4(0.0)") : name + "(v)") + ";\n");
  const std::string first = get_weight(shader, this->weightFunction1.getValue(), this->weightConstant1.getValue(),
                                       this->weightTransferFunction1.getValue());
  const std::string second = get_weight(shader, this->weightFunction2.getValue(), this->weightConstant2.getValue(),
                                        this->weightTransferFunction2.getValue());
  shader.add("  c = clamp(c * " + first + " + o * " + second + ", 0.0, 1.0);\n");
}

#endif // HAVE_X3D
