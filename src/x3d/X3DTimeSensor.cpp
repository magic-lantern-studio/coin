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
  \class SoX3DTimeSensor SoX3DTimeSensor.h Inventor/X3Dnodes/SoX3DTimeSensor.h
  \brief The SoX3DTimeSensor class is the X3D TimeSensor node.

  \ingroup coin_X3Dnodes

  It sends events as time passes, for animations. See ISO/IEC 19775-1, 8.4.1.
*/

/*!
  \var SoSFTime SoX3DTimeSensor::cycleInterval
  The length of a cycle. It can not be changed while the node is active.
*/

/*!
  \var SoSFTime SoX3DTimeSensor::cycleTime
  Event which is sent at the start of each cycle, with the time.
*/

/*!
  \var SoSFBool SoX3DTimeSensor::enabled
  Whether the node can be active.
*/

/*!
  \var SoSFFloat SoX3DTimeSensor::fraction_changed
  How much of the cycle has passed, from 0 to 1.
*/

/*!
  \var SoSFTime SoX3DTimeSensor::time
  The time.
*/

#include <Inventor/X3Dnodes/SoX3DTimeSensor.h>

#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DTimeSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTimeSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTimeSensor);
}

/*!
  Constructor.
*/
SoX3DTimeSensor::SoX3DTimeSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTimeSensor);
  SO_X3D_ADD_FIELDS_TimeSensor();

  this->enabledsensor = new SoFieldSensor(SoX3DTimeSensor::enabledCB, this);
  this->enabledsensor->setPriority(0); // process events immediately
  this->enabledsensor->attach(&this->enabled);
  this->cyclesensor = new SoFieldSensor(SoX3DTimeSensor::cycleIntervalCB, this);
  this->cyclesensor->setPriority(0);
  this->cyclesensor->attach(&this->cycleInterval);
}

/*!
  Destructor.
*/
SoX3DTimeSensor::~SoX3DTimeSensor()
{
  delete this->enabledsensor;
  delete this->cyclesensor;
}

// Doc in parent
double
SoX3DTimeSensor::getCycleLength() const
{
  return this->cycleInterval.getValue().getValue();
}

// Doc in parent
SbBool
SoX3DTimeSensor::isEnabled() const
{
  return this->enabled.getValue();
}

// Doc in parent
void
SoX3DTimeSensor::timeChanged(const double now, const double cyclestart, const float fraction,
                             const SbBool newcycle)
{
  if (newcycle) this->cycleTime = SbTime(cyclestart);
  this->fraction_changed = fraction;
  this->time = SbTime(now);
}

// Doc in parent
void
SoX3DTimeSensor::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->enabledsensor->detach();
  this->cyclesensor->detach();
  inherited::copyContents(from, copyconnections);
  this->enabledsensor->attach(&this->enabled);
  this->cyclesensor->attach(&this->cycleInterval);
}

void
SoX3DTimeSensor::enabledCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  static_cast<SoX3DTimeSensor *>(closure)->enabledChanged();
}

// Changes are ignored while active.
void
SoX3DTimeSensor::cycleIntervalCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DTimeSensor * thisp = static_cast<SoX3DTimeSensor *>(closure);
  const double length = thisp->cycleInterval.getValue().getValue();
  if (thisp->isActive.getValue() && length != thisp->getActiveCycleLength()) {
    thisp->cycleInterval = SbTime(thisp->getActiveCycleLength());
  }
}

#endif // HAVE_X3D
