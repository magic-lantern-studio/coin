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
  \class SoX3DNormal SoX3DNormal.h Inventor/X3Dnodes/SoX3DNormal.h
  \brief The SoX3DNormal class is the X3D Normal node.

  \ingroup coin_X3Dnodes

  A set of normal vectors, for the \a normal field of geometry nodes. See
  ISO/IEC 19775-1, 11.4.10.
*/

/*!
  \var SoSFNode SoX3DNormal::metadata
  Information about the node.
*/

/*!
  \var SoMFVec3f SoX3DNormal::vector
  The normal vectors. They should have unit length.
*/

#include <Inventor/X3Dnodes/SoX3DNormal.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoNormalElement.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNormal);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNormal::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNormal);
}

/*!
  Constructor.
*/
SoX3DNormal::SoX3DNormal(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNormal);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Normal();
}

/*!
  Destructor.
*/
SoX3DNormal::~SoX3DNormal()
{
}

// Doc in parent
void
SoX3DNormal::doAction(SoAction * action)
{
  SoNormalElement::set(action->getState(), this,
                       this->vector.getNum(), this->vector.getValues(0));
}

// Doc in parent
void
SoX3DNormal::GLRender(SoGLRenderAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::callback(SoCallbackAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::pick(SoPickAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DNormal::doAction(action);
}

#endif // HAVE_X3D
