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
  \class SoX3DIsoSurfaceVolumeData SoX3DIsoSurfaceVolumeData.h Inventor/X3Dnodes/SoX3DIsoSurfaceVolumeData.h
  \brief The SoX3DIsoSurfaceVolumeData class is the X3D IsoSurfaceVolumeData node.

  \ingroup coin_X3Dnodes

  Draws surfaces in a volume, which are between voxels with values larger and smaller than
  a given one. They are opaque if their style does not change that. Without a style, they
  have the color of the data, and are not lighted. See ISO/IEC 19775-1, 41.4.6.
*/

/*!
  \var SoSFFloat SoX3DIsoSurfaceVolumeData::contourStepSize
  If this is not 0 and there is one value in \a surfaceValues, there are more surfaces with
  this difference between their values.
*/

/*!
  \var SoSFNode SoX3DIsoSurfaceVolumeData::gradients
  A texture with three dimensions which has the normals, see
  SoX3DShadedVolumeStyle::surfaceNormals.
*/

/*!
  \var SoMFNode SoX3DIsoSurfaceVolumeData::renderStyle
  The styles for the surfaces. The last one is also for all which follow. With
  \a contourStepSize, the first one is for the surface in \a surfaceValues, and the others
  for the other surfaces from the smallest value.
*/

/*!
  \var SoSFFloat SoX3DIsoSurfaceVolumeData::surfaceTolerance
  Surfaces are only where the difference to the next voxel is larger than this.
*/

/*!
  \var SoMFFloat SoX3DIsoSurfaceVolumeData::surfaceValues
  The values with a surface, where 0 to 1 is all of the range of the data. The value of a
  voxel with a color is the average of its components.
*/

/*!
  \var SoSFNode SoX3DIsoSurfaceVolumeData::voxels
  The data, as a texture with three dimensions.
*/

#include <Inventor/X3Dnodes/SoX3DIsoSurfaceVolumeData.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DIsoSurfaceVolumeData);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIsoSurfaceVolumeData::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIsoSurfaceVolumeData);
}

/*!
  Constructor.
*/
SoX3DIsoSurfaceVolumeData::SoX3DIsoSurfaceVolumeData(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIsoSurfaceVolumeData);
  SO_X3D_ADD_FIELDS_IsoSurfaceVolumeData();
}

/*!
  Destructor.
*/
SoX3DIsoSurfaceVolumeData::~SoX3DIsoSurfaceVolumeData()
{
}

// Doc in parent
void
SoX3DIsoSurfaceVolumeData::setupShader(SoX3DVolumeShader & shader) const
{
  std::vector<std::pair<float, int> > surfaces;
  const int numstyles = this->renderStyle.getNum(), numvalues = this->surfaceValues.getNum();
  const float step = std::fabs(this->contourStepSize.getValue());
  if (numvalues == 1 && step > 0.0f) {
    // All of those in the range of the data, but not more than there are different bytes.
    const float value = this->surfaceValues[0];
    const float lowest = std::ceil(-value / step), last = std::floor((1.0f - value) / step);
    if (last - lowest > 255.0f) {
      static SbBool first = TRUE;
      if (first) {
        first = FALSE;
        SoDebugError::postWarning("SoX3DIsoSurfaceVolumeData", "contourStepSize is too small, so only the first surface is drawn.");
      }
      surfaces.push_back(std::make_pair(value, 0));
    }
    else {
      int style = 1;
      for (float i = lowest; i <= last; i += 1.0f) surfaces.push_back(std::make_pair(value + i * step, i == 0.0f ? 0 : style++));
    }
  }
  else {
    for (int i = 0; i < numvalues; i++) surfaces.push_back(std::make_pair(this->surfaceValues[i], i));
  }
  std::sort(surfaces.begin(), surfaces.end());
  if (surfaces.empty() || surfaces.size() > 256) return;

  std::vector<float> values;
  std::vector<int> styles;
  for (size_t i = 0; i < surfaces.size(); i++) {
    // No data is smaller than 0 or larger than 1. This also leaves out what is not a number.
    if (!(surfaces[i].first > 1e-5f && surfaces[i].first < 1.0f - 1e-5f)) continue;
    values.push_back(surfaces[i].first);
    styles.push_back(SbMin(surfaces[i].second, SbMax(numstyles - 1, 0)));
  }
  if (values.empty() || !shader.setVoxels(this->voxels.getValue())) return;
  shader.setSurfaces(values, styles, this->surfaceTolerance.getValue(), this->gradients.getValue());
  for (int i = 0; i < numstyles; i++) {
    if (std::find(styles.begin(), styles.end(), i) == styles.end()) continue;
    shader.addCode("  if (surface == " + std::to_string(i) + ") " + shader.getStyle(this->renderStyle[i]) + "\n");
  }
  shader.addCode("  " + shader.getStyle(NULL) + "\n");
}

#endif // HAVE_X3D
