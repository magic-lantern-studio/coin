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
