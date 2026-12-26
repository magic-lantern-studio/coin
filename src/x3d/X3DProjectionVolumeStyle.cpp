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
  \class SoX3DProjectionVolumeStyle SoX3DProjectionVolumeStyle.h Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h
  \brief The SoX3DProjectionVolumeStyle class is the X3D ProjectionVolumeStyle node.

  \ingroup coin_X3Dnodes

  Has the largest, the smallest or the average value on the ray of a pixel. The value of a
  voxel with a color is the average of its components, and the result is gray. The opacity is
  that of the voxel, or 1 for data without an alpha component.

  In an SoX3DSegmentedVolumeData, this is drawn behind the segments with other styles. It is
  ignored in an SoX3DIsoSurfaceVolumeData. See ISO/IEC 19775-1, 41.4.8.
*/

/*!
  \var SoSFFloat SoX3DProjectionVolumeStyle::intensityThreshold
  If this is not 0, "MAX" is the first largest value on the ray which is larger than this.
*/

/*!
  \var SoSFString SoX3DProjectionVolumeStyle::type
  "MAX", "MIN" or "AVERAGE".
*/

#include <Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DProjectionVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DProjectionVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DProjectionVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DProjectionVolumeStyle::SoX3DProjectionVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DProjectionVolumeStyle);
  SO_X3D_ADD_FIELDS_ProjectionVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DProjectionVolumeStyle::~SoX3DProjectionVolumeStyle()
{
}

// Doc in parent
void
SoX3DProjectionVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  // This is not for a single voxel, so it is in SoX3DVolumeShader.
  (void) shader;
}

#endif // HAVE_X3D
