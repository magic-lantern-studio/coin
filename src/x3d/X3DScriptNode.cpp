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
  \class SoX3DScriptNode SoX3DScriptNode.h Inventor/X3Dnodes/SoX3DScriptNode.h
  \brief The SoX3DScriptNode class is for X3D nodes with code.

  \ingroup coin_X3Dnodes

  The base class of nodes with code.
*/

/*!
  \var SoSFNode SoX3DScriptNode::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DScriptNode::url
  The code, or files with it. The first which can be used is run.
*/

#include <Inventor/X3Dnodes/SoX3DScriptNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DScriptNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScriptNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DScriptNode);
}

/*!
  Constructor.
*/
SoX3DScriptNode::SoX3DScriptNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DScriptNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DScriptNode();
}

/*!
  Destructor.
*/
SoX3DScriptNode::~SoX3DScriptNode()
{
}

#endif // HAVE_X3D
