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
  \class SoX3DSwitch SoX3DSwitch.h Inventor/X3Dnodes/SoX3DSwitch.h
  \brief The SoX3DSwitch class is the X3D Switch node.

  \ingroup coin_X3Dnodes

  A group where only one of the children is used. Those which are not used still get
  events from routes. See ISO/IEC 19775-1, 10.4.3.
*/

/*!
  \var SoSFInt32 SoX3DSwitch::whichChoice
  The index of the child to use. None is used if there is no such child.
*/

#include <Inventor/X3Dnodes/SoX3DSwitch.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DSwitch);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSwitch::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSwitch);
}

/*!
  Constructor.
*/
SoX3DSwitch::SoX3DSwitch(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSwitch);
  SO_X3D_ADD_FIELDS_Switch();
}

/*!
  Destructor.
*/
SoX3DSwitch::~SoX3DSwitch()
{
}

/*!
  Returns the child which is used, or \c NULL.
*/
SoNode *
SoX3DSwitch::getChosenChild(void) const
{
  const int index = this->whichChoice.getValue();
  return index >= 0 && index < this->getNumChildren() ? this->getChild(index) : NULL;
}

// Doc in parent
int
SoX3DSwitch::getCurrentChoice(void) const
{
  return this->whichChoice.getValue();
}

#endif // HAVE_X3D
