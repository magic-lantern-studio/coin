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
  \class SoX3DSegmentedVolumeData SoX3DSegmentedVolumeData.h Inventor/X3Dnodes/SoX3DSegmentedVolumeData.h
  \brief The SoX3DSegmentedVolumeData class is the X3D SegmentedVolumeData node.

  \ingroup coin_X3Dnodes

  Draws a volume with one style for each segment. See ISO/IEC 19775-1, 41.4.9.
*/

/*!
  \var SoMFNode SoX3DSegmentedVolumeData::renderStyle
  The styles for the segments. Segments without one are drawn like an SoX3DVolumeData without
  a style.
*/

/*!
  \var SoMFBool SoX3DSegmentedVolumeData::segmentEnabled
  Whether a segment is drawn. Those which are not in the list are.
*/

/*!
  \var SoSFNode SoX3DSegmentedVolumeData::segmentIdentifiers
  A texture with three dimensions of the same size as \a voxels, which has the number of
  the segment for each voxel in its first component. It is ignored if its size is another
  one. Then all voxels are in segment 0.
*/

/*!
  \var SoSFNode SoX3DSegmentedVolumeData::voxels
  The data, as a texture with three dimensions.
*/

#include <Inventor/X3Dnodes/SoX3DSegmentedVolumeData.h>

#include <Inventor/SbImage.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DSegmentedVolumeData);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSegmentedVolumeData::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSegmentedVolumeData);
}

/*!
  Constructor.
*/
SoX3DSegmentedVolumeData::SoX3DSegmentedVolumeData(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSegmentedVolumeData);
  SO_X3D_ADD_FIELDS_SegmentedVolumeData();
}

/*!
  Destructor.
*/
SoX3DSegmentedVolumeData::~SoX3DSegmentedVolumeData()
{
}

// Doc in parent
void
SoX3DSegmentedVolumeData::setupShader(SoX3DVolumeShader & shader) const
{
  if (!shader.setVoxels(this->voxels.getValue())) return;
  std::string name, size;
  SbVec3s dimensions;
  int num;
  if (SoX3DVolumeTextures::is3D(this->segmentIdentifiers.getValue())) {
    const SbImage * image = SoX3DVolumeTextures::getImage(this->segmentIdentifiers.getValue());
    if (image && image->getValue(dimensions, num) && dimensions == shader.getSize()) {
      name = shader.addTexture(this->segmentIdentifiers.getValue(), num, size, TRUE);
    }
  }
  const int numstyles = this->renderStyle.getNum(), numenabled = this->segmentEnabled.getNum();
  // There are not more than 256 numbers in a byte.
  const int numsegments = name.empty() ? 1 : SbMin(SbMax(numstyles, numenabled), 256);
  shader.addCode(name.empty() ? std::string("  int segment = 0;\n") :
                 "  int segment = int(texture3D(" + name + ", v.t).r * 255.0 + 0.5);\n");
  for (int i = 0; i < numsegments; i++) {
    const SbBool enabled = i >= numenabled || this->segmentEnabled[i];
    shader.addCode("  if (segment == " + std::to_string(i) + ") " +
                   (enabled ? shader.getStyle(i < numstyles ? this->renderStyle[i] : NULL) : std::string("return vec4(0.0);")) + "\n");
  }
  shader.addCode("  " + shader.getStyle(NULL) + "\n");
}

#endif // HAVE_X3D
