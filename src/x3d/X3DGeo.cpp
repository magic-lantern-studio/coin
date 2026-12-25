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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DGeoP.h"

#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <mutex>
#include <set>
#include <string>

#include <Inventor/SbXfBox3f.h>
#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DGeoElevationGrid.h>
#include <Inventor/X3Dnodes/SoX3DGeoOrigin.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSweptSurface.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoLocalBBoxMatrixElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFNode.h>

static const double DEGREE = M_PI / 180.0;

// Matrices with smaller translations are precise enough.
static const double LARGE = 10000.0;

// Table 25.3 of ISO/IEC 19775-1.
static const struct { const char * code; double radius, inverseflattening; } ellipsoids[] = {
  { "AA", 6377563.396, 299.3249646 },
  { "AM", 6377340.189, 299.3249646 },
  { "AN", 6378160.0, 298.25 },
  { "BN", 6377483.865, 299.1528128 },
  { "BR", 6377397.155, 299.1528128 },
  { "CC", 6378206.4, 294.9786982 },
  { "CD", 6378249.145, 293.465 },
  { "EA", 6377276.345, 300.8017 },
  { "EB", 6377298.556, 300.8017 },
  { "EC", 6377301.243, 300.8017 },
  { "ED", 6377295.664, 300.8017 },
  { "EE", 6377304.063, 300.8017 },
  { "EF", 6377309.613, 300.8017 },
  { "FA", 6378155.0, 298.3 },
  { "HE", 6378200.0, 298.3 },
  { "HO", 6378270.0, 297.0 },
  { "ID", 6378160.0, 298.247 },
  { "IN", 6378388.0, 297.0 },
  { "KA", 6378245.0, 298.3 },
  { "RF", 6378137.0, 298.257222101 },
  { "SA", 6378160.0, 298.25 },
  { "WD", 6378135.0, 298.26 },
  { "WE", 6378137.0, 298.257223563 }
};

// The fields are read very often, so the same problem is only reported once.
static void
warn_once(const std::string & message)
{
  static std::mutex mutex;
  static std::set<std::string> known;
  {
    const std::lock_guard<std::mutex> lock(mutex);
    if (known.size() >= 1000 || !known.insert(message).second) return;
  }
  SoDebugError::postWarning("SoX3DGeo", "%s", message.c_str());
}

static SbVec3d
make_finite(const SbVec3d & v)
{
  SbVec3d result = v;
  for (int i = 0; i < 3; i++) {
    if (!std::isfinite(result[i])) result[i] = 0.0;
    result[i] = SbClamp(result[i], -1e15, 1e15);
  }
  return result;
}

// The series of Krueger for the transverse Mercator projection. The error is less than a
// millimeter in and near the zone.
class TransverseMercator {
public:
  TransverseMercator(const double radius, const double flattening)
    : e(std::sqrt(flattening * (2.0 - flattening))) {
    const double n = flattening / (2.0 - flattening), n2 = n * n, n3 = n2 * n, n4 = n3 * n;
    this->scale = 0.9996 * radius / (1.0 + n) * (1.0 + n2 / 4.0 + n4 / 64.0);
    this->alpha[0] = n / 2.0 - n2 * 2.0 / 3.0 + n3 * 5.0 / 16.0 + n4 * 41.0 / 180.0;
    this->alpha[1] = n2 * 13.0 / 48.0 - n3 * 3.0 / 5.0 + n4 * 557.0 / 1440.0;
    this->alpha[2] = n3 * 61.0 / 240.0 - n4 * 103.0 / 140.0;
    this->alpha[3] = n4 * 49561.0 / 161280.0;
    this->beta[0] = n / 2.0 - n2 * 2.0 / 3.0 + n3 * 37.0 / 96.0 - n4 / 360.0;
    this->beta[1] = n2 / 48.0 + n3 / 15.0 - n4 * 437.0 / 1440.0;
    this->beta[2] = n3 * 17.0 / 480.0 - n4 * 37.0 / 840.0;
    this->beta[3] = n4 * 4397.0 / 161280.0;
  }

  // The longitude is relative to the middle of the zone.
  void project(const double latitude, const double longitude, double & x, double & y) const {
    const double t = this->getConformal(std::tan(latitude));
    const double xi0 = std::atan2(t, std::cos(longitude));
    const double eta0 = std::asinh(std::sin(longitude) / std::hypot(t, std::cos(longitude)));
    double xi = xi0, eta = eta0;
    for (int i = 0; i < 4; i++) {
      const double k = 2.0 * (i + 1);
      xi += this->alpha[i] * std::sin(k * xi0) * std::cosh(k * eta0);
      eta += this->alpha[i] * std::cos(k * xi0) * std::sinh(k * eta0);
    }
    x = this->scale * eta;
    y = this->scale * xi;
  }

  void unproject(const double x, const double y, double & latitude, double & longitude) const {
    const double xi0 = y / this->scale, eta0 = SbClamp(x / this->scale, -5.0, 5.0);
    double xi = xi0, eta = eta0;
    for (int i = 0; i < 4; i++) {
      const double k = 2.0 * (i + 1);
      xi -= this->beta[i] * std::sin(k * xi0) * std::cosh(k * eta0);
      eta -= this->beta[i] * std::cos(k * xi0) * std::sinh(k * eta0);
    }
    longitude = std::atan2(std::sinh(eta), std::cos(xi));
    const double wanted = std::sin(xi) / std::hypot(std::sinh(eta), std::cos(xi));
    // Newton's method.
    double t = wanted;
    const double e2 = this->e * this->e;
    for (int i = 0; i < 8; i++) {
      const double current = this->getConformal(t);
      const double step = (wanted - current) / std::hypot(1.0, current) * (1.0 + (1.0 - e2) * t * t) /
        ((1.0 - e2) * std::hypot(1.0, t));
      t += step;
      if (!(std::fabs(step) > 1e-15 * (1.0 + std::fabs(t)))) break;
    }
    latitude = std::atan(t);
  }

private:
  // The tangent of the conformal latitude.
  double getConformal(const double t) const {
    const double sigma = std::sinh(this->e * std::atanh(this->e * t / std::hypot(1.0, t)));
    return t * std::hypot(1.0, sigma) - sigma * std::hypot(1.0, t);
  }

  double e, scale, alpha[4], beta[4];
};

SoX3DGeo::Frame::Frame(void)
  : type(GD), radius(6378137.0), flattening(1.0 / 298.257223563), zone(0), south(FALSE), swapped(FALSE)
{
}

void
SoX3DGeo::Frame::parse(const SoMFString & system)
{
  const int num = system.getNum();
  if (num == 0) return;
  const SbString & code = system[0];
  if (code == "UTM") this->type = UTM;
  else if (code == "GC" || code == "GCC") this->type = GC;
  else if (code != "GD" && code != "GDC") {
    warn_once(std::string("The spatial reference frame \"") + code.getString() + "\" is not known. \"GD\" is used.");
  }
  for (int i = 1; i < num; i++) {
    const std::string option = system[i].getString();
    SbBool known = FALSE;
    for (size_t j = 0; j < sizeof(ellipsoids) / sizeof(ellipsoids[0]) && this->type != GC; j++) {
      if (option != ellipsoids[j].code) continue;
      this->radius = ellipsoids[j].radius;
      this->flattening = 1.0 / ellipsoids[j].inverseflattening;
      known = TRUE;
    }
    if (known) continue;
    if (option == "WGS84" && this->type != GC) {
      warn_once("Heights above the WGS84 geoid are used as heights above the ellipsoid. The difference is up to about 100 meters.");
    }
    else if (this->type == GD && (option == "latitude_first" || option == "longitude_first")) this->swapped = option[1] == 'o';
    else if (this->type == UTM && (option == "northing_first" || option == "easting_first")) this->swapped = option[0] == 'e';
    else if (this->type == UTM && option == "S") this->south = TRUE;
    else if (this->type == UTM && option == "N") { } // often used, but not in the standard
    else if (this->type == UTM && option.size() > 1 && option[0] == 'Z' &&
             option.find_first_not_of("0123456789", 1) == std::string::npos && option.size() <= 3) {
      this->zone = std::atoi(option.c_str() + 1);
    }
    else warn_once("\"" + option + "\" is not known in a geoSystem field for \"" + code.getString() + "\".");
  }
  if (this->type == UTM && (this->zone < 1 || this->zone > 60)) {
    warn_once("UTM needs a zone from \"Z1\" to \"Z60\" in the geoSystem field. \"Z1\" is used.");
    this->zone = 1;
  }
}

// Only for GD and UTM. The angles are in radians.
void
SoX3DGeo::Frame::getAngles(const SbVec3d & coords, double & latitude, double & longitude, double & elevation) const
{
  const double first = coords[this->swapped ? 1 : 0], second = coords[this->swapped ? 0 : 1];
  elevation = coords[2];
  if (this->type == GD) {
    latitude = first * DEGREE;
    longitude = second * DEGREE;
    return;
  }
  const TransverseMercator projection(this->radius, this->flattening);
  projection.unproject(second - 500000.0, first - (this->south ? 10000000.0 : 0.0), latitude, longitude);
  longitude += (this->zone * 6 - 183) * DEGREE;
}

SbVec3d
SoX3DGeo::Frame::toGeocentric(const SbVec3d & coords) const
{
  if (this->type == GC) return make_finite(coords);
  double latitude, longitude, elevation;
  this->getAngles(coords, latitude, longitude, elevation);
  const double e2 = this->flattening * (2.0 - this->flattening);
  const double s = std::sin(latitude), c = std::cos(latitude);
  const double n = this->radius / std::sqrt(1.0 - e2 * s * s);
  return make_finite(SbVec3d((n + elevation) * c * std::cos(longitude), (n + elevation) * c * std::sin(longitude),
                             (n * (1.0 - e2) + elevation) * s));
}

void
SoX3DGeo::Frame::toGeodetic(const SbVec3d & point, double & latitude, double & longitude, double & elevation) const
{
  const double e2 = this->flattening * (2.0 - this->flattening);
  const double p = std::hypot(point[0], point[1]);
  longitude = p > 0.0 ? std::atan2(point[1], point[0]) : 0.0;
  latitude = std::atan2(point[2], p * (1.0 - e2));
  // Each step reduces the error by more than a factor of 100, except near the center of the earth.
  for (int i = 0; i < 10; i++) {
    const double s = std::sin(latitude);
    latitude = std::atan2(point[2] + e2 * this->radius / std::sqrt(1.0 - e2 * s * s) * s, p);
  }
  const double s = std::sin(latitude);
  elevation = p * std::cos(latitude) + point[2] * s - this->radius * std::sqrt(1.0 - e2 * s * s);
}

SbVec3d
SoX3DGeo::Frame::fromGeocentric(const SbVec3d & point) const
{
  if (this->type == GC) return point;
  double latitude, longitude, elevation, first, second;
  this->toGeodetic(point, latitude, longitude, elevation);
  if (this->type == GD) {
    first = latitude / DEGREE;
    second = longitude / DEGREE;
  }
  else {
    const TransverseMercator projection(this->radius, this->flattening);
    projection.project(latitude, std::remainder(longitude - (this->zone * 6 - 183) * DEGREE, 2.0 * M_PI), second, first);
    second += 500000.0;
    if (this->south) first += 10000000.0;
  }
  return make_finite(this->swapped ? SbVec3d(second, first, elevation) : SbVec3d(first, second, elevation));
}

SoX3DGeo::SoX3DGeo(const SoMFString & system, const SoSFNode & origin)
  : hasorigin(FALSE)
{
  this->frame.parse(system);
  const SoNode * node = origin.getValue();
  if (!node || !node->isOfType(SoX3DGeoOrigin::getClassTypeId())) return;
  const SoX3DGeoOrigin * geoorigin = static_cast<const SoX3DGeoOrigin *>(node);
  this->originframe.parse(geoorigin->geoSystem);
  // The matrices are for toLocal(), which does not use them yet.
  if (geoorigin->rotateYUp.getValue()) {
    SoX3DGeo other(geoorigin->geoSystem, SoSFNode());
    this->fromlocal = other.getPlacement(geoorigin->geoCoords.getValue());
  }
  else this->fromlocal.setTranslate(this->originframe.toGeocentric(geoorigin->geoCoords.getValue()));
  this->tolocal = this->fromlocal.inverse();
  this->hasorigin = TRUE;
}

SbVec3d
SoX3DGeo::toLocal(const SbVec3d & coords) const
{
  SbVec3d point = this->frame.toGeocentric(coords);
  if (this->hasorigin) this->tolocal.multVecMatrix(point, point);
  return point;
}

SbVec3d
SoX3DGeo::fromLocal(const SbVec3d & point) const
{
  SbVec3d geocentric = point;
  if (this->hasorigin) this->fromlocal.multVecMatrix(point, geocentric);
  return this->frame.fromGeocentric(geocentric);
}

SbDPMatrix
SoX3DGeo::getPlacement(const SbVec3d & coords) const
{
  double latitude, longitude, elevation;
  const SbVec3d point = this->frame.toGeocentric(coords);
  // This has a direction to the north at the poles too.
  if (this->frame.type == GC) this->frame.toGeodetic(point, latitude, longitude, elevation);
  else this->frame.getAngles(coords, latitude, longitude, elevation);
  if (!std::isfinite(latitude) || !std::isfinite(longitude)) latitude = longitude = 0.0;
  const double slat = std::sin(latitude), clat = std::cos(latitude), slon = std::sin(longitude), clon = std::cos(longitude);
  const SbDPMatrix result(-slon, clon, 0.0, 0.0,
                          clat * clon, clat * slon, slat, 0.0,
                          slat * clon, slat * slon, -clat, 0.0,
                          point[0], point[1], point[2], 1.0);
  return this->hasorigin ? result * this->tolocal : result;
}

SbVec3d
SoX3DGeo::move(const SbVec3d & coords, const double east, const double north, const double up) const
{
  // The first value of GC is not to the north, but there is nothing better for it.
  return coords + (this->frame.swapped ? SbVec3d(east, north, up) : SbVec3d(north, east, up));
}

double
SoX3DGeo::getElevation(const SbVec3d & point) const
{
  SbVec3d geocentric = point;
  if (this->hasorigin) this->fromlocal.multVecMatrix(point, geocentric);
  double latitude, longitude, elevation;
  this->frame.toGeodetic(geocentric, latitude, longitude, elevation);
  return elevation;
}

SbMatrix
SoX3DGeo::toFloat(const SbDPMatrix & matrix)
{
  SbMatrix result;
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) result[i][j] = float(matrix[i][j]);
  return result;
}

SbDPMatrix
SoX3DGeo::toDouble(const SbMatrix & matrix)
{
  SbDPMatrix result;
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) result[i][j] = matrix[i][j];
  return result;
}

static SbBool
is_large(const SbDPMatrix & matrix)
{
  return std::fabs(matrix[3][0]) > LARGE || std::fabs(matrix[3][1]) > LARGE || std::fabs(matrix[3][2]) > LARGE;
}

void
SoX3DGeo::apply(SoState * state, SoNode * node, const SbDPMatrix & matrix)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex()) || matrix == SbDPMatrix::identity()) return;
  const SbDPMatrix old = SoX3DGeo::getModelMatrix(state);
  const SbDPMatrix result = matrix * old;
  // A render cache around this depends on the camera if the matrix is set, so it is only done if
  // that is necessary.
  if (is_large(matrix) && is_large(old)) {
    const SbBool hasbox = state->isElementEnabled(SoLocalBBoxMatrixElement::getClassStackIndex());
    const SbMatrix local = hasbox ? SoLocalBBoxMatrixElement::pushMatrix(state) : SbMatrix::identity();
    const SbMatrix before = SoModelMatrixElement::get(state);
    SoModelMatrixElement::set(state, node, SoX3DGeo::toFloat(result));
    // The matrix for bounding boxes, which are relative to the closest separator, can only be multiplied.
    if (hasbox) {
      SoLocalBBoxMatrixElement::popMatrix(state, SoX3DGeo::toFloat(local == before ? result : matrix * SoX3DGeo::toDouble(local)));
    }
  }
  else SoModelMatrixElement::mult(state, node, SoX3DGeo::toFloat(matrix));
  SoX3DGeoElement::set(state, SoModelMatrixElement::get(state), result);
}

void
SoX3DGeo::apply(SoGetMatrixAction * action, const SbDPMatrix & matrix)
{
  if (matrix == SbDPMatrix::identity()) return;
  const SbDPMatrix result = matrix * SoX3DGeoElement::get(action->getState(), action->getMatrix());
  action->getMatrix() = SoX3DGeo::toFloat(result);
  action->getInverse() = SoX3DGeo::toFloat(result.inverse());
  SoX3DGeoElement::set(action->getState(), action->getMatrix(), result);
}

SbDPMatrix
SoX3DGeo::getModelMatrix(SoState * state)
{
  return SoX3DGeoElement::get(state, SoModelMatrixElement::get(state));
}

void
SoX3DGeo::extendBox(SoGetBoundingBoxAction * action, const std::function<void (void)> & function, const double size)
{
  const SbXfBox3f old = action->getXfBoundingBox();
  action->getXfBoundingBox().makeEmpty();
  function();
  SbXfBox3f result = old;
  if (!action->getXfBoundingBox().isEmpty()) {
    SbBox3f box = action->getXfBoundingBox().project();
    float largest = size > LARGE ? float(size) : 0.0f;
    for (int i = 0; i < 3; i++) largest = SbMax(largest, SbMax(std::fabs(box.getMin()[i]), std::fabs(box.getMax()[i])));
    if (largest > float(LARGE)) {
      const float error = largest * 2.0f * FLT_EPSILON;
      const SbVec3f margin(error, error, error);
      result.extendBy(SbBox3f(box.getMin() - margin, box.getMax() + margin));
    }
    else if (old.isEmpty()) result = action->getXfBoundingBox();
    else result.extendBy(action->getXfBoundingBox());
  }
  action->getXfBoundingBox() = result;
}

SbBool
SoX3DGeo::getOffset(SoNode * geometry, SbDPMatrix & matrix)
{
  if (!geometry) return FALSE;
  SbVec3d offset;
  if (geometry->isOfType(SoX3DGeoElevationGrid::getClassTypeId())) {
    offset = static_cast<SoX3DGeoElevationGrid *>(geometry)->getOffset();
  }
  else {
    if (geometry->isOfType(SoX3DNurbsSweptSurface::getClassTypeId())) {
      geometry = static_cast<SoX3DNurbsSweptSurface *>(geometry)->trajectoryCurve.getValue();
      if (!geometry) return FALSE;
    }
    static const SbName name("coord"), nurbsname("controlPoint");
    const SoField * field = geometry->getField(name);
    if (!field) field = geometry->getField(nurbsname);
    if (!field || !field->isOfType(SoSFNode::getClassTypeId())) return FALSE;
    SoNode * coord = static_cast<const SoSFNode *>(field)->getValue();
    if (!coord || !coord->isOfType(SoX3DGeoCoordinate::getClassTypeId())) return FALSE;
    offset = static_cast<SoX3DGeoCoordinate *>(coord)->getOffset();
  }
  if (offset == SbVec3d(0.0, 0.0, 0.0)) return FALSE;
  matrix.setTranslate(offset);
  return TRUE;
}

SO_ELEMENT_SOURCE(SoX3DGeoElement);

void
SoX3DGeoElement::initClass(void)
{
  SO_ELEMENT_INIT_CLASS(SoX3DGeoElement, inherited);
  SO_ENABLE(SoAudioRenderAction, SoX3DGeoElement);
  SO_ENABLE(SoCallbackAction, SoX3DGeoElement);
  SO_ENABLE(SoGLRenderAction, SoX3DGeoElement);
  SO_ENABLE(SoGetBoundingBoxAction, SoX3DGeoElement);
  SO_ENABLE(SoGetMatrixAction, SoX3DGeoElement);
  SO_ENABLE(SoGetPrimitiveCountAction, SoX3DGeoElement);
  SO_ENABLE(SoHandleEventAction, SoX3DGeoElement);
  SO_ENABLE(SoRayPickAction, SoX3DGeoElement);
}

SoX3DGeoElement::~SoX3DGeoElement()
{
}

SbDPMatrix
SoX3DGeoElement::get(SoState * state, const SbMatrix & matrix)
{
  if (state->isElementEnabled(classStackIndex)) {
    const SoX3DGeoElement * element = static_cast<const SoX3DGeoElement *>(SoElement::getConstElement(state, classStackIndex));
    if (element->matrix == matrix) return element->precise;
  }
  return SoX3DGeo::toDouble(matrix);
}

void
SoX3DGeoElement::set(SoState * state, const SbMatrix & matrix, const SbDPMatrix & precise)
{
  if (!state->isElementEnabled(classStackIndex)) return;
  SoX3DGeoElement * element = static_cast<SoX3DGeoElement *>(SoElement::getElement(state, classStackIndex));
  if (!element) return;
  element->matrix = matrix;
  element->precise = precise;
}

void
SoX3DGeoElement::init(SoState * state)
{
  inherited::init(state);
  this->matrix.makeIdentity();
  this->precise.makeIdentity();
}

void
SoX3DGeoElement::push(SoState * state)
{
  inherited::push(state);
  const SoX3DGeoElement * previous = static_cast<const SoX3DGeoElement *>(this->getNextInStack());
  this->matrix = previous->matrix;
  this->precise = previous->precise;
}

SbBool
SoX3DGeoElement::matches(const SoElement * element) const
{
  const SoX3DGeoElement * other = static_cast<const SoX3DGeoElement *>(element);
  return this->matrix == other->matrix && this->precise == other->precise;
}

SoElement *
SoX3DGeoElement::copyMatchInfo(void) const
{
  SoX3DGeoElement * element = static_cast<SoX3DGeoElement *>(this->getTypeId().createInstance());
  element->matrix = this->matrix;
  element->precise = this->precise;
  return element;
}

#endif // HAVE_X3D
