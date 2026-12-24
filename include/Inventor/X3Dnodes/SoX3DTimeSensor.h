/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifndef COIN_SOX3DTIMESENSOR_H
#define COIN_SOX3DTIMESENSOR_H

#include <Inventor/X3Dnodes/SoX3DTimeDependentNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFTime.h>

class SoFieldSensor;
class SoSensor;

class COIN_DLL_API SoX3DTimeSensor : public SoX3DTimeDependentNode {
  typedef SoX3DTimeDependentNode inherited;
  SO_NODE_HEADER(SoX3DTimeSensor);

public:
  static void initClass(void);
  SoX3DTimeSensor(void);

  SoSFTime cycleInterval;
  SoSFTime cycleTime;
  SoSFBool enabled;
  SoSFFloat fraction_changed;
  SoSFTime time;

protected:
  virtual ~SoX3DTimeSensor();

  double getCycleLength(void) const override;
  SbBool isEnabled(void) const override;
  void timeChanged(const double now, const double cyclestart, const float fraction,
                   const SbBool newcycle) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static void enabledCB(void * closure, SoSensor * sensor);
  static void cycleIntervalCB(void * closure, SoSensor * sensor);

  SoFieldSensor * enabledsensor;
  SoFieldSensor * cyclesensor;
};

#endif // !COIN_SOX3DTIMESENSOR_H
