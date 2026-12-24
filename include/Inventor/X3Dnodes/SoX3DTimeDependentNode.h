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

#ifndef COIN_SOX3DTIMEDEPENDENTNODE_H
#define COIN_SOX3DTIMEDEPENDENTNODE_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFTime.h>

class SoX3DTimeDependentNodeP;

class COIN_DLL_API SoX3DTimeDependentNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DTimeDependentNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFTime elapsedTime;
  SoSFBool isActive;
  SoSFBool isPaused;
  SoSFBool loop;
  SoSFTime pauseTime;
  SoSFTime resumeTime;
  SoSFTime startTime;
  SoSFTime stopTime;

protected:
  SoX3DTimeDependentNode(void);
  virtual ~SoX3DTimeDependentNode();

  virtual double getCycleLength(void) const = 0;
  double getActiveCycleLength(void) const;
  virtual SbBool isEnabled(void) const;
  virtual void timeChanged(const double now, const double cyclestart, const float fraction,
                           const SbBool newcycle) = 0;
  void enabledChanged(void);

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SoX3DTimeDependentNodeP * pimpl;
  friend class SoX3DTimeDependentNodeP;
};

#endif // !COIN_SOX3DTIMEDEPENDENTNODE_H
