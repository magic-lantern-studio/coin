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

#ifndef COIN_SOX3DBOUNDEDPHYSICSMODEL_H
#define COIN_SOX3DBOUNDEDPHYSICSMODEL_H

#include <Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h>
#include <Inventor/fields/SoSFNode.h>

class SoX3DBoundedPhysicsModelP;

class COIN_DLL_API SoX3DBoundedPhysicsModel : public SoX3DParticlePhysicsModelNode {
  typedef SoX3DParticlePhysicsModelNode inherited;
  SO_NODE_HEADER(SoX3DBoundedPhysicsModel);

public:
  static void initClass(void);
  SoX3DBoundedPhysicsModel(void);

  SoSFNode geometry;

protected:
  virtual ~SoX3DBoundedPhysicsModel();

  void addForces(SoX3DParticleForces & forces, const float area, SoX3DRandom & random) override;

private:
  SoX3DBoundedPhysicsModelP * pimpl;
};

#endif // !COIN_SOX3DBOUNDEDPHYSICSMODEL_H
