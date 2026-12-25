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

#ifndef COIN_SOX3DGEOP_H
#define COIN_SOX3DGEOP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <functional>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec3d.h>
#include <Inventor/elements/SoElement.h>
#include <Inventor/elements/SoSubElement.h>

class SoGetBoundingBoxAction;
class SoGetMatrixAction;
class SoMFString;
class SoNode;
class SoSFNode;

// Converts between the coordinates of a geospatial node and those of its coordinate
// system. That one is geocentric, unless there is an SoX3DGeoOrigin node.
class SoX3DGeo {
public:
  SoX3DGeo(const SoMFString & system, const SoSFNode & origin);

  enum Type { GD, UTM, GC };
  Type getType(void) const { return this->frame.type; }

  SbVec3d toLocal(const SbVec3d & coords) const;
  SbVec3d fromLocal(const SbVec3d & point) const;

  // From a coordinate system with its origin at coords, x to the east, y up and z to the south.
  SbDPMatrix getPlacement(const SbVec3d & coords) const;

  // The coordinates for a place which is moved to the east and north, in the units
  // of the system: degrees or meters.
  SbVec3d move(const SbVec3d & coords, const double east, const double north, const double up) const;

  // Meters above the ellipsoid.
  double getElevation(const SbVec3d & point) const;

  // Multiplies the model matrix in the state, or of the action, without losing the precision of large
  // translations which cancel each other.
  static void apply(SoState * state, SoNode * node, const SbDPMatrix & matrix);
  static void apply(SoGetMatrixAction * action, const SbDPMatrix & matrix);
  static SbDPMatrix getModelMatrix(SoState * state);

  // Calls the function, which must extend the bounding box of the action. Groups keep their box in their
  // own coordinates. If those are large, what is added is made larger by the possible error. The same is
  // done if the size of other coordinates is large.
  static void extendBox(SoGetBoundingBoxAction * action, const std::function<void (void)> & function, const double size = 0.0);

  // The translation for the coordinates of a geometry node. Returns FALSE if there is none.
  static SbBool getOffset(SoNode * geometry, SbDPMatrix & matrix);

  static SbMatrix toFloat(const SbDPMatrix & matrix);
  static SbDPMatrix toDouble(const SbMatrix & matrix);

private:
  struct Frame {
    Frame(void);
    void parse(const SoMFString & system);
    void getAngles(const SbVec3d & coords, double & latitude, double & longitude, double & elevation) const;
    SbVec3d toGeocentric(const SbVec3d & coords) const;
    SbVec3d fromGeocentric(const SbVec3d & point) const;
    void toGeodetic(const SbVec3d & point, double & latitude, double & longitude, double & elevation) const;

    Type type;
    double radius, flattening;
    int zone;
    SbBool south;
    SbBool swapped; // longitude or easting is first
  };
  Frame frame;
  SbBool hasorigin;
  Frame originframe;
  SbDPMatrix fromlocal; // to geocentric, if there is an origin
  SbDPMatrix tolocal;
};

// The model matrix with double precision, if a geospatial node has set it.
class SoX3DGeoElement : public SoElement {
  typedef SoElement inherited;
  SO_ELEMENT_HEADER(SoX3DGeoElement);

public:
  static void initClass(void);

  // Returns the matrix which is the same as a single precision one.
  static SbDPMatrix get(SoState * state, const SbMatrix & matrix);
  static void set(SoState * state, const SbMatrix & matrix, const SbDPMatrix & precise);

  void init(SoState * state) override;
  void push(SoState * state) override;
  SbBool matches(const SoElement * element) const override;
  SoElement * copyMatchInfo(void) const override;

protected:
  virtual ~SoX3DGeoElement();

private:
  SbMatrix matrix;
  SbDPMatrix precise;
};

#endif // !COIN_SOX3DGEOP_H
