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

#ifndef COIN_SOX3DINDEXEDFACESET_H
#define COIN_SOX3DINDEXEDFACESET_H

#include <Inventor/X3Dnodes/SoX3DComposedGeometryNode.h>
#include <Inventor/fields/SoMFInt32.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>

class SoX3DMesh;
class SoX3DIndexedFaceSetP;

class COIN_DLL_API SoX3DIndexedFaceSet : public SoX3DComposedGeometryNode {
  typedef SoX3DComposedGeometryNode inherited;
  SO_NODE_HEADER(SoX3DIndexedFaceSet);

public:
  static void initClass(void);
  SoX3DIndexedFaceSet(void);

  SoMFInt32 set_colorIndex;
  SoMFInt32 set_coordIndex;
  SoMFInt32 set_normalIndex;
  SoMFInt32 set_texCoordIndex;
  SoMFInt32 colorIndex;
  SoSFBool convex;
  SoMFInt32 coordIndex;
  SoSFFloat creaseAngle;
  SoMFInt32 normalIndex;
  SoMFInt32 texCoordIndex;

protected:
  virtual ~SoX3DIndexedFaceSet();

  void createFaces(SoX3DMesh & mesh) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SoX3DIndexedFaceSetP * pimpl;
};

#endif // !COIN_SOX3DINDEXEDFACESET_H
