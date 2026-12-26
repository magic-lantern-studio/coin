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
  \class SoX3DBooleanTrigger SoX3DBooleanTrigger.h Inventor/X3Dnodes/SoX3DBooleanTrigger.h
  \brief The SoX3DBooleanTrigger class is the X3D BooleanTrigger node.

  \ingroup coin_X3Dnodes

  Sends \c TRUE when it gets a time. See ISO/IEC 19775-1, 30.4.4.
*/

/*!
  \var SoSFNode SoX3DBooleanTrigger::metadata
  Information about the node.
*/

/*!
  \var SoSFTime SoX3DBooleanTrigger::set_triggerTime
  Event which causes \a triggerTrue. The value is not used.
*/

/*!
  \var SoSFBool SoX3DBooleanTrigger::triggerTrue
  Event which always is \c TRUE.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanTrigger.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanTrigger);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanTrigger::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanTrigger);
}

/*!
  Constructor.
*/
SoX3DBooleanTrigger::SoX3DBooleanTrigger(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanTrigger);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_BooleanTrigger();
  this->input = new SoX3DEventInput(&this->set_triggerTime, SoX3DBooleanTrigger::inputCB, this);
}

/*!
  Destructor.
*/
SoX3DBooleanTrigger::~SoX3DBooleanTrigger()
{
  delete this->input;
}

// Doc in parent
void
SoX3DBooleanTrigger::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

void
SoX3DBooleanTrigger::inputCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBooleanTrigger * thisp = static_cast<SoX3DBooleanTrigger *>(closure);
  if (SoX3DEvents::canSend(&thisp->triggerTrue)) thisp->triggerTrue = TRUE;
}

#endif // HAVE_X3D
