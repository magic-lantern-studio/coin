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
  \class SoX3DTextureBackground SoX3DTextureBackground.h Inventor/X3Dnodes/SoX3DTextureBackground.h
  \brief The SoX3DTextureBackground class is the X3D TextureBackground node.

  \ingroup coin_X3Dnodes

  A background like SoX3DBackground, but its images are texture nodes. These can also be
  movies, or several textures. The \a transparency is not used for them. See ISO/IEC
  19775-1, 24.2.1 and 24.4.5.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::frontTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::backTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::leftTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::rightTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::topTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::bottomTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

#include <Inventor/X3Dnodes/SoX3DTextureBackground.h>

#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DTextureBackground);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureBackground::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureBackground);
}

/*!
  Constructor.
*/
SoX3DTextureBackground::SoX3DTextureBackground(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureBackground);
  SO_X3D_ADD_FIELDS_TextureBackground();
}

/*!
  Destructor.
*/
SoX3DTextureBackground::~SoX3DTextureBackground()
{
}

// Doc in parent
void
SoX3DTextureBackground::renderImages(SoGLRenderAction * action)
{
  const SoSFNode * textures[] = {
    &this->frontTexture, &this->backTexture, &this->leftTexture, &this->rightTexture, &this->topTexture, &this->bottomTexture
  };
  for (int i = 0; i < 6; i++) {
    SoNode * node = textures[i]->getValue();
    if (node && (node->isOfType(SoX3DTexture2DNode::getClassTypeId()) || node->isOfType(SoX3DMultiTexture::getClassTypeId()))) {
      this->renderSide(action, Side(i), node);
    }
  }
}

#endif // HAVE_X3D
