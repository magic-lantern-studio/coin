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

#ifndef COIN_SOX3DPARTICLEGEOMETRYP_H
#define COIN_SOX3DPARTICLEGEOMETRYP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>
#include <Inventor/nodes/SoSubNode.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DColorPackerP.h"
#include "x3d/SoX3DParticlesP.h"

class SoMFFloat;

// Draws all particles of an SoX3DParticleSystem, which has it as a child instead of the node in its field. It is
// not a node of the standard, so it can not be in a file.
class SoX3DParticleGeometry : public SoX3DGeometryNode {
  typedef SoX3DGeometryNode inherited;
  SO_NODE_HEADER(SoX3DParticleGeometry);

public:
  static void initClass(void);
  SoX3DParticleGeometry(void);

  enum Type { LINE, POINT, QUAD, SPRITE, TRIANGLE, GEOMETRY };
  // How the particles look at their age. The nodes can be NULL.
  void update(const Type type, SoNode * colorramp, const SoMFFloat & colorkey, SoNode * texcoordramp, const SoMFFloat & texcoordkey);

  // Must be called when the geometry nodes in the system have changed. They are the children of this node.
  void updateChildren(void);
  SoChildList * getChildren(void) const override { return this->children; }

  // Whether there are faces. The geometry nodes of particles are not asked.
  SbBool hasFaces(void) const { return this->type != LINE && this->type != POINT; }

  void GLRender(SoGLRenderAction * action) override;
  void callback(SoCallbackAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;

  SoX3DParticles system;

protected:
  virtual ~SoX3DParticleGeometry();

  void generatePrimitives(SoAction * action) override;
  void computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center) override;

private:
  // The corners of a particle are at its position plus these times half of its size.
  struct Axes {
    SbVec3f right, up;
  };
  Axes getAxes(SoState * state) const;
  static void getCorners(const SoX3DParticle & particle, const Axes & axes, SbVec3f corners[4]);
  static SbBool getEnds(const SoX3DParticle & particle, SbVec3f ends[2]);

  SbBool setupState(SoAction * action);
  void setupTextureCoordinates(SoAction * action);
  SbBool isGeometryTransparent(void) const;
  std::vector<int> getOrder(SoState * state) const;
  void traverseGeometry(SoAction * action, const std::vector<int> & order, const SbBool usecolors);

  SoChildList * children;
  SoX3DChildList childlist;
  Type type;
  std::vector<uint32_t> colors; // for each particle, if there are any
  SbBool transparent;
  std::vector<SbVec2f> texcoords;
  SbBool ramp;              // whether those are given
  std::vector<int> stages;  // the first texture coordinate of each particle
  SoX3DColorPacker packer;
};

#endif // !COIN_SOX3DPARTICLEGEOMETRYP_H
