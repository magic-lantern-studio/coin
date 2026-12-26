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

#ifndef COIN_SOX3DGEOELEVATIONGRID_H
#define COIN_SOX3DGEOELEVATIONGRID_H

#include <Inventor/X3Dnodes/SoX3DMeshGeometryNode.h>
#include <Inventor/fields/SoMFDouble.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFDouble.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFVec3d.h>

class SbVec3d;
class SoX3DGeoElevationGridP;

class COIN_DLL_API SoX3DGeoElevationGrid : public SoX3DMeshGeometryNode {
  typedef SoX3DMeshGeometryNode inherited;
  SO_NODE_HEADER(SoX3DGeoElevationGrid);

public:
  static void initClass(void);
  SoX3DGeoElevationGrid(void);

  SoSFBool ccw;
  SoSFNode color;
  SoSFBool colorPerVertex;
  SoSFDouble creaseAngle;
  SoSFVec3d geoGridOrigin;
  SoSFNode geoOrigin;
  SoMFString geoSystem;
  SoMFDouble height;
  SoSFNode normal;
  SoSFBool normalPerVertex;
  SoMFDouble set_height;
  SoSFBool solid;
  SoSFNode texCoord;
  SoSFInt32 xDimension;
  SoSFDouble xSpacing;
  SoSFFloat yScale;
  SoSFInt32 zDimension;
  SoSFDouble zSpacing;

  const SbVec3d & getOffset(void);

  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DGeoElevationGrid();

  void getProperties(Properties & properties) override;
  void createFaces(SoX3DMesh & mesh) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SoX3DGeoElevationGridP * pimpl;
};

#endif // !COIN_SOX3DGEOELEVATIONGRID_H
