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
  \class SoX3DBooleanFilter SoX3DBooleanFilter.h Inventor/X3Dnodes/SoX3DBooleanFilter.h
  \brief The SoX3DBooleanFilter class is the X3D BooleanFilter node.

  \ingroup coin_X3Dnodes

  Separates events with the values \c TRUE and \c FALSE. See ISO/IEC 19775-1, 30.4.1.
*/

/*!
  \var SoSFNode SoX3DBooleanFilter::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputFalse
  Event which is sent if \a set_boolean is \c FALSE. The value is \c FALSE.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputNegate
  Event with the opposite value of \a set_boolean.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputTrue
  Event which is sent if \a set_boolean is \c TRUE. The value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::set_boolean
  The event to filter.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanFilter.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanFilter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanFilter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanFilter);
}

/*!
  Constructor.
*/
SoX3DBooleanFilter::SoX3DBooleanFilter(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanFilter);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_BooleanFilter();
  this->input = new SoX3DEventInput(&this->set_boolean, SoX3DBooleanFilter::inputCB, this);
}

/*!
  Destructor.
*/
SoX3DBooleanFilter::~SoX3DBooleanFilter()
{
  delete this->input;
}

// Doc in parent
void
SoX3DBooleanFilter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

void
SoX3DBooleanFilter::inputCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBooleanFilter * thisp = static_cast<SoX3DBooleanFilter *>(closure);
  const SbBool value = thisp->set_boolean.getValue();
  SoSFBool & output = value ? thisp->inputTrue : thisp->inputFalse;
  if (SoX3DEvents::canSend(&output)) output = value;
  if (SoX3DEvents::canSend(&thisp->inputNegate)) thisp->inputNegate = !value;
}

#endif // HAVE_X3D
