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
  \class SoX3DMultiTextureTransform SoX3DMultiTextureTransform.h Inventor/X3Dnodes/SoX3DMultiTextureTransform.h
  \brief The SoX3DMultiTextureTransform class is the X3D MultiTextureTransform node.

  \ingroup coin_X3Dnodes

  Texture coordinate transforms for several textures, for the
  \a textureTransform field of SoX3DAppearance. If there are fewer than there are
  textures, the last is used for the rest. See ISO/IEC 19775-1, 18.4.5.
*/

/*!
  \var SoMFNode SoX3DMultiTextureTransform::textureTransform
  The transforms, one for each texture.
*/

#include <Inventor/X3Dnodes/SoX3DMultiTextureTransform.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMultiTextureTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMultiTextureTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMultiTextureTransform);
}

/*!
  Constructor.
*/
SoX3DMultiTextureTransform::SoX3DMultiTextureTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMultiTextureTransform);
  SO_X3D_ADD_FIELDS_MultiTextureTransform();
}

/*!
  Destructor.
*/
SoX3DMultiTextureTransform::~SoX3DMultiTextureTransform()
{
}

// Doc in parent
const SoMFNode &
SoX3DMultiTextureTransform::getChannels(void) const
{
  return this->textureTransform;
}

// Doc in parent
void
SoX3DMultiTextureTransform::doAction(SoAction * action)
{
  inherited::doAction(action);
  this->repeatLastChannel(action);
}

#endif // HAVE_X3D
