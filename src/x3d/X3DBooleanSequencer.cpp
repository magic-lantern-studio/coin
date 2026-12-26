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
  \class SoX3DBooleanSequencer SoX3DBooleanSequencer.h Inventor/X3Dnodes/SoX3DBooleanSequencer.h
  \brief The SoX3DBooleanSequencer class is the X3D BooleanSequencer node.

  \ingroup coin_X3Dnodes

  Sends booleans one at a time. See ISO/IEC 19775-1, 30.4.2.
*/

/*!
  \var SoMFBool SoX3DBooleanSequencer::keyValue
  The values.
*/

/*!
  \var SoSFBool SoX3DBooleanSequencer::value_changed
  Event with one of the values.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanSequencer.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanSequencer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanSequencer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanSequencer);
}

/*!
  Constructor.
*/
SoX3DBooleanSequencer::SoX3DBooleanSequencer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanSequencer);
  SO_X3D_ADD_FIELDS_BooleanSequencer();
}

/*!
  Destructor.
*/
SoX3DBooleanSequencer::~SoX3DBooleanSequencer()
{
}

// Doc in parent
int
SoX3DBooleanSequencer::getNumValues() const
{
  return this->keyValue.getNum();
}

// Doc in parent
void
SoX3DBooleanSequencer::sendValue(const int index)
{
  this->value_changed = this->keyValue[index];
}

#endif // HAVE_X3D
