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
  \class SoX3DGeneratedCubeMapTexture SoX3DGeneratedCubeMapTexture.h Inventor/X3Dnodes/SoX3DGeneratedCubeMapTexture.h
  \brief The SoX3DGeneratedCubeMapTexture class is the X3D GeneratedCubeMapTexture node.

  \ingroup coin_X3Dnodes

  A cube map with what can be seen from the shape which uses it, without the shape itself.
  If there are several such shapes, the first one is used, and none of them is in the
  images. The images are drawn at the end of a frame, so they are seen in the next one.

  This is only done if the node is in an SoX3DScene, and only this scene is in the images.
  Lights outside of it, such as that of a viewer, are used too.

  The sides of the cube are those of the coordinate system of the shape, as the standard has
  it. The modes of SoX3DTextureCoordinateGenerator are for the coordinate system of the
  viewer, so a reflection is only correct if both have the same orientation. See ISO/IEC
  19775-1, 34.4.2.
*/

/*!
  \var SoSFInt32 SoX3DGeneratedCubeMapTexture::size
  The number of pixels along the sides of each image. This is limited by OpenGL.
*/

/*!
  \var SoSFNode SoX3DGeneratedCubeMapTexture::textureProperties
  An SoX3DTextureProperties node, of which the filters are used.
*/

/*!
  \var SoSFString SoX3DGeneratedCubeMapTexture::update
  "ALWAYS" for each frame, "NEXT_FRAME_ONLY" for one frame, after which the node changes it
  to "NONE".
*/

#include <Inventor/X3Dnodes/SoX3DGeneratedCubeMapTexture.h>

#include <cstring>

#include <Inventor/SbImage.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DCubeMapsP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DGeneratedCubeMapTextureP {
public:
  SoX3DGeneratedCubeMapTextureP(SoX3DGeneratedCubeMapTexture * node) : master(node), sensor(updateCB, this), changed(FALSE) { }
  static void updateCB(void * closure, SoSensor * sensor);

  SoX3DGeneratedCubeMapTexture * master;
  SbImage images[6];
  SoOneShotSensor sensor;
  SbBool changed;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DGeneratedCubeMapTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeneratedCubeMapTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeneratedCubeMapTexture);
}

/*!
  Constructor.
*/
SoX3DGeneratedCubeMapTexture::SoX3DGeneratedCubeMapTexture(void)
{
  PRIVATE(this) = new SoX3DGeneratedCubeMapTextureP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeneratedCubeMapTexture);
  SO_X3D_ADD_FIELDS_GeneratedCubeMapTexture();
}

/*!
  Destructor.
*/
SoX3DGeneratedCubeMapTexture::~SoX3DGeneratedCubeMapTexture()
{
  delete PRIVATE(this);
}

void
SoX3DGeneratedCubeMapTextureP::updateCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DGeneratedCubeMapTextureP * thisp = static_cast<SoX3DGeneratedCubeMapTextureP *>(closure);
  SoX3DGeneratedCubeMapTexture * node = thisp->master;
  node->ref();
  if (node->update.getValue() == "NEXT_FRAME_ONLY") node->update = "NONE";
  if (thisp->changed) {
    thisp->changed = FALSE;
    node->touch(); // so that the images are seen
  }
  node->unref();
}

// Called at the end of a frame.
void
SoX3DGeneratedCubeMapTexture::setImages(const SbImage * images)
{
  SbBool changed = FALSE;
  for (int i = 0; i < 6; i++) {
    SbVec2s oldsize, newsize;
    int oldnum, newnum;
    const unsigned char * oldbytes = PRIVATE(this)->images[i].getValue(oldsize, oldnum);
    const unsigned char * newbytes = images[i].getValue(newsize, newnum);
    if (oldbytes && oldsize == newsize && oldnum == newnum &&
        memcmp(oldbytes, newbytes, size_t(newsize[0]) * size_t(newsize[1]) * size_t(newnum)) == 0) continue;
    PRIVATE(this)->images[i] = images[i];
    changed = TRUE;
  }
  if (changed) {
    PRIVATE(this)->changed = TRUE;
    this->imagesChanged();
  }
  // Fields must not be changed while rendering.
  if (changed || this->update.getValue() == "NEXT_FRAME_ONLY") PRIVATE(this)->sensor.schedule();
}

// Doc in parent
const SbImage *
SoX3DGeneratedCubeMapTexture::getImages(void)
{
  return PRIVATE(this)->images;
}

// Doc in parent
void
SoX3DGeneratedCubeMapTexture::GLRender(SoGLRenderAction * action)
{
  // The shape is not always drawn, and the node has to know when it is.
  SoState * state = action->getState();
  SoCacheElement::setInvalid(TRUE);
  if (state->isCacheOpen()) SoCacheElement::invalidate(state);

  const SbString & mode = this->update.getValue();
  if (mode == "ALWAYS" || mode == "NEXT_FRAME_ONLY") {
    if (this->size.getValue() > 0) SoX3DCubeMaps::request(this, SoModelMatrixElement::get(state));
  }
  else if (mode != "NONE") {
    static SbBool first = TRUE;
    if (first) {
      first = FALSE;
      SoDebugError::postWarning("SoX3DGeneratedCubeMapTexture", "Unknown value \"%s\" for update, using \"NONE\".", mode.getString());
    }
  }
  inherited::GLRender(action);
}

#undef PRIVATE

#endif // HAVE_X3D
