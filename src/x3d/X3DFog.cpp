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
  \class SoX3DFog SoX3DFog.h Inventor/X3Dnodes/SoX3DFog.h
  \brief The SoX3DFog class is the X3D Fog node.

  \ingroup coin_X3Dnodes

  Fog which hides what is far away. Only the bound one is used, see SoX3DScene. See
  ISO/IEC 19775-1, 24.4.2.

  Exponential fog is that of SoEnvironment, and is not quite dense at the end of the
  range. The background has no fog.
*/

/*!
  \var SoSFColor SoX3DFog::color
  The color of the fog.
*/

/*!
  \var SoSFString SoX3DFog::fogType
  How the fog gets denser with the distance, "LINEAR" or "EXPONENTIAL".
*/

/*!
  \var SoSFFloat SoX3DFog::visibilityRange
  The distance where nothing is visible. If it is 0, there is no fog.
*/

#include <Inventor/X3Dnodes/SoX3DFog.h>

#include "x3d/SoX3DFogStateP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DFog);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFog::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DFog);
}

/*!
  Constructor.
*/
SoX3DFog::SoX3DFog(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFog);
  SO_X3D_ADD_FIELDS_Fog();
}

/*!
  Destructor.
*/
SoX3DFog::~SoX3DFog()
{
}

/*!
  Sets the fog in the \a state. The \a scale is that from the coordinate system of
  this node to the one of the viewer. SoX3DScene does this for the bound node.
*/
void
SoX3DFog::apply(SoState * state, const float scale)
{
  so_x3d_set_fog(state, this, this->color, this->fogType, this->visibilityRange.getValue() * scale);
}

#endif // HAVE_X3D
