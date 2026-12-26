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
  \class SoX3DDamperNode SoX3DDamperNode.h Inventor/X3Dnodes/SoX3DDamperNode.h
  \brief The SoX3DDamperNode class is the base class for the X3D damper nodes.

  \ingroup coin_X3Dnodes

  The value gets nearer to the destination more and more slowly. See ISO/IEC 19775-1, 39.3.2.
*/

/*!
  \var SoSFInt32 SoX3DDamperNode::order
  The number of filters, from 0 to 5. More make the movement smoother, but also later. With 0,
  there is no transition.
*/

/*!
  \var SoSFTime SoX3DDamperNode::tau
  The time in which a filter comes 63% nearer to its destination. With 0, there is no
  transition.
*/

/*!
  \var SoSFFloat SoX3DDamperNode::tolerance
  The transition ends when all filters are this near to their destination. The default value,
  -1, means a thousandth of the size of the transition.
*/

#include <Inventor/X3Dnodes/SoX3DDamperNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DDamperNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDamperNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DDamperNode);
}

/*!
  Constructor.
*/
SoX3DDamperNode::SoX3DDamperNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDamperNode);
  SO_X3D_ADD_FIELDS_X3DDamperNode();
}

/*!
  Destructor.
*/
SoX3DDamperNode::~SoX3DDamperNode()
{
}

#endif // HAVE_X3D
