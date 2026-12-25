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

#ifndef COIN_SOX3DGEOPROXIMITYSENSOR_H
#define COIN_SOX3DGEOPROXIMITYSENSOR_H

#include <Inventor/SbVec3d.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFVec3d.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DGeoProximitySensor : public SoX3DEnvironmentalSensorNode {
  typedef SoX3DEnvironmentalSensorNode inherited;
  SO_NODE_HEADER(SoX3DGeoProximitySensor);

public:
  static void initClass(void);
  SoX3DGeoProximitySensor(void);

  SoSFVec3d center;
  SoSFVec3f centerOfRotation_changed;
  SoSFVec3d geoCenter;
  SoSFVec3d geoCoord_changed;
  SoSFNode geoOrigin;
  SoMFString geoSystem;
  SoSFRotation orientation_changed;
  SoSFVec3f position_changed;

protected:
  virtual ~SoX3DGeoProximitySensor();

  void update(const SoX3DView & view, const SbMatrix * instances, const int numinstances) override;

private:
  int current; // the instance the viewer is in
  SbVec3f lastposition; // relative to the box
  SbVec3f lastcenter;
};

#endif // !COIN_SOX3DGEOPROXIMITYSENSOR_H
