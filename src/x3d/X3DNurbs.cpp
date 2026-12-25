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

#include "x3d/SoX3DNurbsP.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <mutex>
#include <string>

#include <Inventor/X3Dnodes/SoX3DContourPolyline2D.h>
#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateDouble.h>
#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>
#include <Inventor/X3Dnodes/SoX3DNurbsCurve.h>
#include <Inventor/X3Dnodes/SoX3DNurbsCurve2D.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSet.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSurfaceGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DNurbsTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate3D.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate4D.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFDouble.h>

#include "x3d/SoX3DMeshP.h"

// Small files can have very many points otherwise.
static const double MAXPOINTS = 1e6;
static const int MAXSTEPS = 1000;

// SbVec3d::normalize() has a warning if the length is zero.
static SbVec3d
get_unit(const SbVec3d & v)
{
  const double length = v.length();
  return length > 0.0 ? v / length : SbVec3d(0.0, 0.0, 0.0);
}

template <class Field> static std::vector<double>
get_numbers(const Field & field)
{
  return std::vector<double>(field.getValues(0), field.getValues(0) + field.getNum());
}

// ------------------------------------------------------------------------------------------------

SoX3DNurbsBasis::SoX3DNurbsBasis(void)
  : order(1), numpoints(1), num(1), knots(2, 0.0), spans(1, 0)
{
  this->knots[1] = 1.0;
}

SbBool
SoX3DNurbsBasis::set(const char * name, const int numpointsarg, const int curveorder, const SoMFDouble & knot, const SbBool joined,
                     const double first, const double last)
{
  if (curveorder < 2 || curveorder > MAXORDER) {
    SoDebugError::postWarning(name, "The order %d is not supported. It must be from 2 to %d.", curveorder, int(MAXORDER));
    return FALSE;
  }
  if (numpointsarg < curveorder) {
    SoDebugError::postWarning(name, "There are only %d control points, for the order %d.", numpointsarg, curveorder);
    return FALSE;
  }
  this->order = curveorder;
  this->numpoints = this->num = numpointsarg;

  const int numknots = this->num + this->order;
  this->knots = get_numbers(knot);
  SbBool ok = int(this->knots.size()) == numknots;
  for (int i = 0, equal = 0; i < numknots && ok; i++) {
    const double value = this->knots[i];
    ok = std::fabs(value) < 1e100 && (i == 0 || value >= this->knots[i - 1]);
    equal = i > 0 && value == this->knots[i - 1] ? equal + 1 : 1;
    // Only the ends can have as many equal knots as the order. The curve would have a gap otherwise.
    if (equal > this->order || (equal == this->order && i != equal - 1 && i != numknots - 1)) ok = FALSE;
  }
  ok = ok && this->getLast() - this->getFirst() > 1e-12 * SbMax(std::fabs(this->getLast()), std::fabs(this->getFirst()));
  if (!ok && !this->knots.empty()) {
    SoDebugError::postWarning(name, "The knots are not valid. A uniform vector is used. There must be %d values in ascending order, "
                              "of which less than %d are equal, or %d at the ends.", numknots, this->order, this->order);
  }

  // A closed curve goes on with its first control points, so the knots must be periodic.
  SbBool closed = joined;
  const int period = this->numpoints - 1;
  if (closed && ok) {
    const double length = this->knots[this->order - 1 + period] - this->knots[this->order - 1];
    for (int i = 0; i + period < numknots; i++) {
      if (!(std::fabs(this->knots[i + period] - this->knots[i] - length) <= 1e-6 * length)) closed = FALSE;
    }
  }
  if (!ok) {
    this->knots.resize(numknots);
    const int numspans = closed ? period : this->num - this->order + 1;
    for (int i = 0; i < numknots; i++) {
      int position = i - this->order + 1;
      if (!closed) position = SbClamp(position, 0, numspans);
      this->knots[i] = position == numspans ? last : first + (last - first) * position / numspans;
    }
  }
  if (closed) {
    this->num += this->order - 2;
    const double length = this->knots[this->order - 1 + period] - this->knots[this->order - 1];
    for (int i = numknots; i < this->num + this->order; i++) this->knots.push_back(this->knots[i - period] + length);
  }

  this->spans.clear();
  for (int i = this->order - 1; i < this->num; i++) {
    if (this->knots[i] < this->knots[i + 1]) this->spans.push_back(i);
  }
  return !this->spans.empty();
}

SbBool
SoX3DNurbsBasis::isSharp(const int span) const
{
  if (span == 0) return FALSE;
  const int knot = this->spans[span];
  int equal = 1;
  while (equal < this->order && knot - equal >= 0 && this->knots[knot - equal] == this->knots[knot]) equal++;
  return equal >= this->order - 1;
}

int
SoX3DNurbsBasis::findSpan(const double u) const
{
  int first = 0, last = int(this->spans.size()) - 1;
  while (first < last) {
    const int middle = (first + last + 1) / 2;
    if (this->getStart(middle) <= u) first = middle;
    else last = middle - 1;
  }
  return first;
}

int
SoX3DNurbsBasis::get(const int span, const double u, double * values, double * slopes) const
{
  // See for example "The NURBS Book" by Piegl and Tiller, algorithms A2.2 and A2.3.
  const int k = this->spans[span], degree = this->order - 1;
  double left[MAXORDER], right[MAXORDER], lower[MAXORDER + 1];
  values[0] = 1.0;
  lower[0] = 1.0;
  for (int j = 1; j <= degree; j++) {
    left[j] = u - this->knots[k + 1 - j];
    right[j] = this->knots[k + j] - u;
    if (j == degree) std::copy(values, values + j, lower);
    double saved = 0.0;
    for (int r = 0; r < j; r++) {
      const double temp = values[r] / (right[r + 1] + left[j - r]);
      values[r] = saved + right[r + 1] * temp;
      saved = left[j - r] * temp;
    }
    values[j] = saved;
  }
  for (int j = 0; j <= degree; j++) {
    double slope = 0.0;
    if (j > 0) slope += lower[j - 1] / (this->knots[k + j] - this->knots[k + j - degree]);
    if (j < degree) slope -= lower[j] / (this->knots[k + j + 1] - this->knots[k + j + 1 - degree]);
    slopes[j] = slope * degree;
  }
  return k - degree;
}

// ------------------------------------------------------------------------------------------------

// Whether the weights near the seam of a closed curve are all one.
static SbBool
has_unit_weights(const std::vector<double> & weight, const int first, const int step, const int num, const int order)
{
  if (order < 2 || order > num) return FALSE;
  if (weight.empty()) return TRUE;
  for (int i = 0; i < num; i++) {
    if ((i < order - 1 || i > num - order) && weight[first + i * step] != 1.0) return FALSE;
  }
  return TRUE;
}

static SbBool
is_equal(const SoX3DNurbsNet::Value & a, const SoX3DNurbsNet::Value & b)
{
  return std::equal(a.v, a.v + 4, b.v);
}

// Weights which are not valid are not used.
static std::vector<double>
get_weights(const char * name, const std::vector<double> & weight, const size_t num)
{
  SbBool ok = weight.size() >= num;
  if (!ok && !weight.empty()) SoDebugError::postWarning(name, "There are less weights than control points, so they are not used.");
  for (size_t i = 0; i < num && ok; i++) {
    ok = weight[i] > 1e-100 && weight[i] < 1e100;
    if (!ok) SoDebugError::postWarning(name, "The weights are not used, as they must be greater than zero.");
  }
  return ok ? std::vector<double>(weight.begin(), weight.begin() + num) : std::vector<double>();
}

void
SoX3DNurbsNet::setPoints(const Values & values, const std::vector<double> & weight)
{
  this->weights = weight;
  const int columns = this->basis[0].getNum(), rows = this->basis[1].getNum(), dimension = this->basis[0].getNumPoints();
  this->points.resize(size_t(columns) * rows);
  Value least = values[0], greatest = values[0];
  for (int j = 0; j < rows; j++) {
    for (int i = 0; i < columns; i++) {
      const size_t index = this->basis[0].getPoint(i) + size_t(this->basis[1].getPoint(j)) * dimension;
      Point & point = this->points[i + size_t(j) * columns];
      point.w = weight.empty() ? 1.0 : weight[index];
      for (int k = 0; k < 4; k++) {
        const double value = values[index].v[k];
        point.v[k] = value * point.w;
        least.v[k] = SbMin(least.v[k], value);
        greatest.v[k] = SbMax(greatest.v[k], value);
      }
    }
  }
  this->size = (greatest.get() - least.get()).length();
}

SbBool
SoX3DNurbsNet::setCurve(const char * name, const Values & values, const std::vector<double> & weight, const int order, const SoMFDouble & knot, const SbBool closed)
{
  if (values.empty()) return FALSE;
  const std::vector<double> used = get_weights(name, weight, values.size());
  const int num = int(values.size());
  const SbBool joined = closed && is_equal(values.front(), values.back()) && has_unit_weights(used, 0, 1, num, order);
  if (!this->basis[0].set(name, num, order, knot, joined)) return FALSE;
  this->basis[1] = SoX3DNurbsBasis();
  this->setPoints(values, used);
  return TRUE;
}

SbBool
SoX3DNurbsNet::setSurface(const char * name, const Values & values, const std::vector<double> & weight, const int udimension, const int vdimension,
                          const int uorder, const int vorder, const SoMFDouble & uknot, const SoMFDouble & vknot, const SbBool uclosed, const SbBool vclosed,
                          const SoX3DNurbsNet * host)
{
  if (values.empty() || udimension <= 0 || vdimension <= 0) return FALSE;
  if (double(udimension) * vdimension > double(values.size())) {
    SoDebugError::postWarning(name, "There are only %d control points, for %d x %d.", int(values.size()), udimension, vdimension);
    return FALSE;
  }
  const std::vector<double> used = get_weights(name, weight, size_t(udimension) * vdimension);
  SbBool ujoined = uclosed, vjoined = vclosed;
  for (int j = 0; j < vdimension && ujoined; j++) {
    const int first = j * udimension;
    ujoined = is_equal(values[first], values[first + udimension - 1]) && has_unit_weights(used, first, 1, udimension, uorder);
  }
  for (int i = 0; i < udimension && vjoined; i++) {
    vjoined = is_equal(values[i], values[i + size_t(vdimension - 1) * udimension]) && has_unit_weights(used, i, udimension, vdimension, vorder);
  }
  const SoX3DNurbsBasis standard;
  const SoX3DNurbsBasis & u = host ? host->basis[0] : standard, & v = host ? host->basis[1] : standard;
  if (!this->basis[0].set(name, udimension, uorder, uknot, ujoined, u.getFirst(), u.getLast()) ||
      !this->basis[1].set(name, vdimension, vorder, vknot, vjoined, v.getFirst(), v.getLast())) return FALSE;
  this->setPoints(values, used);
  return TRUE;
}

SbBool
SoX3DNurbsNet::setValues(const SoX3DNurbsNet & host, const Values & values)
{
  this->basis[0] = host.basis[0];
  this->basis[1] = host.basis[1];
  const int columns = this->basis[0].getNum(), rows = this->basis[1].getNum();
  const int udimension = this->basis[0].getNumPoints(), vdimension = this->basis[1].getNumPoints();
  if (values.size() < size_t(udimension) * vdimension) return FALSE;
  this->setPoints(values, host.weights);
  // An image goes on after the seam of a closed surface, and does not go back to its other side.
  for (int j = 0; j < rows; j++) {
    for (int i = 0; i < columns; i++) {
      if (i < udimension && j < vdimension) continue;
      const int first = this->basis[0].getPoint(i), second = this->basis[1].getPoint(j) * udimension;
      Point & point = this->points[i + size_t(j) * columns];
      for (int k = 0; k < 4; k++) {
        double value = values[first + second].v[k];
        if (i >= udimension) value += values[udimension - 1 + second].v[k] - values[second].v[k];
        if (j >= vdimension) value += values[first + size_t(vdimension - 1) * udimension].v[k] - values[first].v[k];
        point.v[k] = value * point.w;
      }
    }
  }
  return TRUE;
}

void
SoX3DNurbsNet::getPoints(SoNode * coord, Values & values, SbVec3d & offset)
{
  values.clear();
  offset.setValue(0.0, 0.0, 0.0);
  const SbVec3f * floats = NULL;
  int num = 0;
  if (coord && coord->isOfType(SoX3DCoordinateDouble::getClassTypeId())) {
    const SoMFVec3d & point = static_cast<SoX3DCoordinateDouble *>(coord)->point;
    values.resize(point.getNum());
    for (int i = 0; i < point.getNum(); i++) std::copy(point[i].getValue(), point[i].getValue() + 3, values[i].v);
    return;
  }
  if (coord && coord->isOfType(SoX3DCoordinate::getClassTypeId())) {
    const SoMFVec3f & point = static_cast<SoX3DCoordinate *>(coord)->point;
    num = point.getNum();
    floats = point.getValues(0);
  }
  else if (coord && coord->isOfType(SoX3DGeoCoordinate::getClassTypeId())) {
    SoX3DGeoCoordinate * node = static_cast<SoX3DGeoCoordinate *>(coord);
    num = node->point.getNum();
    floats = node->getPoints();
    offset = node->getOffset();
  }
  values.resize(num);
  for (int i = 0; i < num; i++) std::copy(floats[i].getValue(), floats[i].getValue() + 3, values[i].v);
}

SbBool
SoX3DNurbsNet::set(SoNode * node)
{
  Values values;
  SbVec3d offset;
  if (!node) return FALSE;
  if (node->isOfType(SoX3DNurbsCurve::getClassTypeId())) {
    const SoX3DNurbsCurve * curve = static_cast<SoX3DNurbsCurve *>(node);
    getPoints(curve->controlPoint.getValue(), values, offset);
    return this->setCurve("SoX3DNurbsCurve", values, get_numbers(curve->weight), curve->order.getValue(), curve->knot, curve->closed.getValue());
  }
  if (node->isOfType(SoX3DNurbsCurve2D::getClassTypeId())) {
    const SoX3DNurbsCurve2D * curve = static_cast<SoX3DNurbsCurve2D *>(node);
    values.resize(curve->controlPoint.getNum());
    for (size_t i = 0; i < values.size(); i++) std::copy(curve->controlPoint[int(i)].getValue(), curve->controlPoint[int(i)].getValue() + 2, values[i].v);
    return this->setCurve("SoX3DNurbsCurve2D", values, get_numbers(curve->weight), curve->order.getValue(), curve->knot, curve->closed.getValue());
  }
  if (node->isOfType(SoX3DNurbsSurfaceGeometryNode::getClassTypeId())) {
    const SoX3DNurbsSurfaceGeometryNode * surface = static_cast<SoX3DNurbsSurfaceGeometryNode *>(node);
    getPoints(surface->controlPoint.getValue(), values, offset);
    const std::string name = std::string("So") + surface->getTypeId().getName().getString();
    return this->setSurface(name.c_str(), values, get_numbers(surface->weight),
                            surface->uDimension.getValue(), surface->vDimension.getValue(), surface->uOrder.getValue(), surface->vOrder.getValue(),
                            surface->uKnot, surface->vKnot, surface->uClosed.getValue(), surface->vClosed.getValue());
  }
  return FALSE;
}

void
SoX3DNurbsNet::get(const int uspan, const double u, const int vspan, const double v, Value & value, Value & du, Value & dv) const
{
  double uvalues[SoX3DNurbsBasis::MAXORDER], uslopes[SoX3DNurbsBasis::MAXORDER];
  double vvalues[SoX3DNurbsBasis::MAXORDER], vslopes[SoX3DNurbsBasis::MAXORDER];
  const int column = this->basis[0].get(uspan, u, uvalues, uslopes);
  const int row = this->basis[1].get(vspan, v, vvalues, vslopes);
  double sums[3][5] = { { 0.0, 0.0, 0.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0, 0.0, 0.0 } };
  for (int j = 0; j < this->basis[1].getOrder(); j++) {
    const Point * line = &this->points[column + size_t(row + j) * this->basis[0].getNum()];
    for (int i = 0; i < this->basis[0].getOrder(); i++) {
      const double factors[3] = { uvalues[i] * vvalues[j], uslopes[i] * vvalues[j], uvalues[i] * vslopes[j] };
      for (int k = 0; k < 3; k++) {
        for (int l = 0; l < 4; l++) sums[k][l] += line[i].v[l] * factors[k];
        sums[k][4] += line[i].w * factors[k];
      }
    }
  }
  for (int l = 0; l < 4; l++) {
    value.v[l] = sums[0][l] / sums[0][4];
    du.v[l] = (sums[1][l] - value.v[l] * sums[1][4]) / sums[0][4];
    dv.v[l] = (sums[2][l] - value.v[l] * sums[2][4]) / sums[0][4];
  }
}

SbVec3d
SoX3DNurbsNet::getNormal(const int uspan, const double u, const int vspan, const double v, const SbVec3d & du, const SbVec3d & dv) const
{
  // At a point where a border of the control points comes together, the normal beside it is used.
  const SoX3DNurbsBasis & ubasis = this->basis[0], & vbasis = this->basis[1];
  const double ulength = ubasis.getEnd(uspan) - ubasis.getStart(uspan), vlength = vbasis.getEnd(vspan) - vbasis.getStart(vspan);
  SbVec3d a = du, b = dv;
  for (int i = 0; i < 3; i++) {
    const double x = a.length() * ulength, y = b.length() * vlength;
    const SbVec3d normal = get_unit(a).cross(get_unit(b));
    if (x > 1e-7 * this->size && y > 1e-7 * this->size && normal.length() > 1e-6) return get_unit(normal);
    const double amount = i == 0 ? 1e-3 : 0.05;
    Value value, da, db;
    this->get(uspan, u + ((ubasis.getStart(uspan) + ubasis.getEnd(uspan)) / 2.0 - u) * amount,
              vspan, v + ((vbasis.getStart(vspan) + vbasis.getEnd(vspan)) / 2.0 - v) * amount, value, da, db);
    a = da.get();
    b = db.get();
  }
  return SbVec3d(0.0, 0.0, 0.0);
}

std::vector<double>
SoX3DNurbsNet::getPoint(const int i, const int j) const
{
  const Point & point = this->points[i + size_t(j) * this->basis[0].getNum()];
  std::vector<double> result(point.v, point.v + 3);
  result.push_back(point.w);
  return result;
}

int
SoX3DNurbsNet::getSteps(const SoX3DNurbsBasis & basis, const int tessellation, const SbBool surface, const double scale)
{
  // Each knot has a vertex, as there can be an edge. So the numbers of the standard are rounded up. The
  // default there is too coarse for a circle. This one only depends on the numbers of the control points and
  // spans, so surfaces with the same border have the same steps.
  const double numspans = basis.getNumSpans(), num = basis.getNumPoints();
  double steps;
  if (tessellation > 0) steps = std::ceil(tessellation * scale / numspans);
  else if (tessellation < 0) steps = std::ceil(-double(tessellation) * num * scale / numspans);
  else if (basis.getOrder() == 2) steps = surface ? std::ceil(2.0 * num * scale / numspans) : 1.0;
  else {
    const double fine = surface ? 12.0 : 24.0;
    steps = std::ceil(SbMax(2.0 * num / numspans, SbMin(fine, 8.0 * fine / numspans)) * scale);
  }
  return int(SbClamp(steps, 1.0, double(MAXSTEPS)));
}

// ------------------------------------------------------------------------------------------------

SoX3DNurbsSamples::SoX3DNurbsSamples(const SoX3DNurbsBasis & basis, const int numsteps)
{
  for (int span = 0; span < basis.getNumSpans(); span++) {
    const double start = basis.getStart(span), end = basis.getEnd(span);
    if (span == 0 || basis.isSharp(span)) {
      const int index = int(this->samples.size());
      const Sample sample = { start, span, span == 0 ? index : index - 1 };
      this->samples.push_back(sample);
    }
    for (int i = 1; i <= numsteps; i++) {
      const int index = int(this->samples.size());
      const Sample sample = { i == numsteps ? end : start + (end - start) * i / numsteps, span, index };
      this->samples.push_back(sample);
      this->steps.push_back(std::make_pair(index - 1, index));
    }
  }
}

SbBool
SoX3DNurbsPath::set(SoNode * node, const SbBool surface)
{
  this->points.clear();
  this->steps.clear();
  this->closed = FALSE;
  if (!node) return FALSE;
  if (node->isOfType(SoX3DContourPolyline2D::getClassTypeId())) {
    const SoMFVec2d & controls = static_cast<SoX3DContourPolyline2D *>(node)->controlPoint;
    for (int i = 0; i + 1 < controls.getNum(); i++) {
      const SbVec3d a(controls[i][0], controls[i][1], 0.0), b(controls[i + 1][0], controls[i + 1][1], 0.0);
      const int index = int(this->points.size());
      const Point first = { a, b - a, double(i), i > 0 ? index - 1 : index }, second = { b, b - a, i + 1.0, index + 1 };
      this->points.push_back(first);
      this->points.push_back(second);
      this->steps.push_back(std::make_pair(index, index + 1));
    }
  }
  else {
    SoX3DNurbsNet net;
    int tessellation = 0;
    if (node->isOfType(SoX3DNurbsCurve::getClassTypeId())) tessellation = static_cast<SoX3DNurbsCurve *>(node)->tessellation.getValue();
    else if (node->isOfType(SoX3DNurbsCurve2D::getClassTypeId())) tessellation = static_cast<SoX3DNurbsCurve2D *>(node)->tessellation.getValue();
    else return FALSE;
    if (!net.set(node)) return FALSE;
    const SoX3DNurbsBasis & basis = net.getBasis(0);
    const SoX3DNurbsSamples samples(basis, SoX3DNurbsNet::getSteps(basis, tessellation, surface));
    this->steps = samples.steps;
    for (size_t i = 0; i < samples.samples.size(); i++) {
      const SoX3DNurbsSamples::Sample & sample = samples.samples[i];
      SoX3DNurbsNet::Value value, du, dv;
      net.get(sample.span, sample.u, 0, 0.0, value, du, dv);
      const Point point = { sample.same < int(i) ? this->points[sample.same].place : value.get(), du.get(), sample.u, sample.same };
      this->points.push_back(point);
    }
  }
  if (this->points.empty()) return FALSE;

  // The ends of a closed curve are the same, except for rounding.
  double size = 0.0;
  for (size_t i = 1; i < this->points.size(); i++) size = SbMax(size, (this->points[i].place - this->points[0].place).length());
  this->closed = size > 0.0 && (this->points.back().place - this->points.front().place).length() <= 1e-7 * size;
  if (this->closed) this->points.back().place = this->points.front().place;
  return size > 0.0;
}

std::vector<double>
SoX3DNurbsPath::getDistances(void) const
{
  std::vector<double> result(this->points.size(), 0.0);
  for (size_t i = 1; i < result.size(); i++) result[i] = result[i - 1] + (this->points[i].place - this->points[i - 1].place).length();
  const double length = result.back() > 0.0 ? result.back() : 1.0;
  for (size_t i = 0; i < result.size(); i++) result[i] /= length;
  return result;
}

// ------------------------------------------------------------------------------------------------

SoX3DNurbsShape::SoX3DNurbsShape(void)
  : coord(new SoX3DCoordinate), normal(new SoX3DNormal), texcoord(NULL)
{
  this->coord->ref();
  this->normal->ref();
  this->clear();
}

SoX3DNurbsShape::~SoX3DNurbsShape()
{
  this->coord->unref();
  this->normal->unref();
  this->texcoord->unref();
}

void
SoX3DNurbsShape::setTexCoord(SoNode * node)
{
  node->ref();
  if (this->texcoord) this->texcoord->unref();
  this->texcoord = node;
}

void
SoX3DNurbsShape::clear(void)
{
  this->reversed = FALSE;
  this->triangles.clear();
  this->setVertices(std::vector<SbVec3f>(), std::vector<SbVec3f>());
  this->setTexCoord(new SoX3DTextureCoordinate);
}

void
SoX3DNurbsShape::setVertices(const std::vector<SbVec3f> & places, const std::vector<SbVec3f> & normals)
{
  this->coord->point.setNum(int(places.size()));
  this->normal->vector.setNum(int(normals.size()));
  if (!places.empty()) this->coord->point.setValues(0, int(places.size()), &places[0]);
  if (!normals.empty()) this->normal->vector.setValues(0, int(normals.size()), &normals[0]);
}

// Triangles without an area are at points where a border comes together.
void
SoX3DNurbsShape::addTriangle(const std::vector<SbVec3f> & places, const int a, const int b, const int c)
{
  if (places[a] == places[b] || places[b] == places[c] || places[c] == places[a]) return;
  this->triangles.push_back(a);
  this->triangles.push_back(b);
  this->triangles.push_back(c);
}

void
SoX3DNurbsShape::addTo(SoX3DMesh & mesh) const
{
  for (size_t i = 0; i < this->triangles.size(); i += 3) mesh.addTriangle(this->triangles[i], this->triangles[i + 1], this->triangles[i + 2]);
  mesh.end(TRUE, 0.0f, TRUE);
}

static void
set_values(SoX3DNurbsNet::Values & values, const float * floats, const int dimension)
{
  for (size_t i = 0; i < values.size(); i++) {
    if (dimension == 4) values[i].v[3] = 1.0;
    std::copy(floats + i * dimension, floats + (i + 1) * dimension, values[i].v);
  }
}

// Evaluates the values for the control points at the vertices.
template <class Node, class Vector> static SoNode *
create_texcoord(const Node * node, const SoX3DNurbsNet & host, const std::vector<SoX3DNurbsPlace> & places)
{
  SoX3DNurbsNet::Values values(node->point.getNum());
  if (!values.empty()) set_values(values, node->point.getValues(0)->getValue(), int(sizeof(Vector) / sizeof(float)));
  SoX3DNurbsNet net;
  if (values.empty() || !net.setValues(host, values)) return NULL;
  std::vector<Vector> result(places.size());
  for (size_t i = 0; i < places.size(); i++) {
    const SoX3DNurbsPlace & place = places[i];
    SoX3DNurbsNet::Value value, du, dv;
    net.get(place.uspan, place.u, place.vspan, place.v, value, du, dv);
    for (size_t k = 0; k < sizeof(Vector) / sizeof(float); k++) result[i][int(k)] = float(value.v[k]);
  }
  Node * created = new Node;
  created->point.setValues(0, int(result.size()), &result[0]);
  return created;
}

static SoNode *
create_default_texcoord(const SoX3DNurbsNet & host, const std::vector<SoX3DNurbsPlace> & places)
{
  const SoX3DNurbsBasis & u = host.getBasis(0), & v = host.getBasis(1);
  std::vector<SbVec2f> result(places.size());
  for (size_t i = 0; i < places.size(); i++) {
    result[i].setValue(float((places[i].u - u.getFirst()) / (u.getLast() - u.getFirst())),
                       float((places[i].v - v.getFirst()) / (v.getLast() - v.getFirst())));
  }
  SoX3DTextureCoordinate * created = new SoX3DTextureCoordinate;
  created->point.setValues(0, int(result.size()), &result[0]);
  return created;
}

// Returns NULL if the node can not be used.
static SoNode *
create_texcoord(SoNode * node, const SoX3DNurbsNet & host, const std::vector<SoX3DNurbsPlace> & places)
{
  if (!node) return NULL;
  if (node->isOfType(SoX3DNurbsTextureCoordinate::getClassTypeId())) {
    const SoX3DNurbsTextureCoordinate * surface = static_cast<SoX3DNurbsTextureCoordinate *>(node);
    SoX3DNurbsNet::Values values(surface->controlPoint.getNum());
    if (!values.empty()) set_values(values, surface->controlPoint.getValues(0)->getValue(), 2);
    SoX3DNurbsNet net;
    if (!net.setSurface("SoX3DNurbsTextureCoordinate", values, get_numbers(surface->weight), surface->uDimension.getValue(), surface->vDimension.getValue(),
                        surface->uOrder.getValue(), surface->vOrder.getValue(), surface->uKnot, surface->vKnot, FALSE, FALSE, &host)) return NULL;
    const SoX3DNurbsBasis & ubasis = net.getBasis(0), & vbasis = net.getBasis(1);
    std::vector<SbVec2f> result(places.size());
    for (size_t i = 0; i < places.size(); i++) {
      const double u = SbClamp(places[i].u, ubasis.getFirst(), ubasis.getLast()), v = SbClamp(places[i].v, vbasis.getFirst(), vbasis.getLast());
      SoX3DNurbsNet::Value value, du, dv;
      net.get(ubasis.findSpan(u), u, vbasis.findSpan(v), v, value, du, dv);
      result[i].setValue(float(value.v[0]), float(value.v[1]));
    }
    SoX3DTextureCoordinate * created = new SoX3DTextureCoordinate;
    created->point.setValues(0, int(result.size()), &result[0]);
    return created;
  }
  SoNode * created = node; // it generates the coordinates
  if (node->isOfType(SoX3DTextureCoordinate::getClassTypeId())) {
    created = create_texcoord<SoX3DTextureCoordinate, SbVec2f>(static_cast<SoX3DTextureCoordinate *>(node), host, places);
  }
  else if (node->isOfType(SoX3DTextureCoordinate3D::getClassTypeId())) {
    created = create_texcoord<SoX3DTextureCoordinate3D, SbVec3f>(static_cast<SoX3DTextureCoordinate3D *>(node), host, places);
  }
  else if (node->isOfType(SoX3DTextureCoordinate4D::getClassTypeId())) {
    created = create_texcoord<SoX3DTextureCoordinate4D, SbVec4f>(static_cast<SoX3DTextureCoordinate4D *>(node), host, places);
  }
  else if (node->isOfType(SoX3DMultiTextureCoordinate::getClassTypeId())) {
    const SoMFNode & nodes = static_cast<SoX3DMultiTextureCoordinate *>(node)->texCoord;
    SoX3DMultiTextureCoordinate * multi = new SoX3DMultiTextureCoordinate;
    for (int i = 0; i < nodes.getNum(); i++) {
      // They can not be nested.
      SoNode * child = nodes[i] && nodes[i]->isOfType(node->getTypeId()) ? NULL : create_texcoord(nodes[i], host, places);
      multi->texCoord.set1Value(i, child ? child : create_default_texcoord(host, places));
    }
    created = multi;
  }
  if (!created) SoDebugError::postWarning("SoX3DNurbsSurfaceGeometryNode", "texCoord needs a value for each control point. It is not used.");
  return created;
}

void
SoX3DNurbsShape::set(const SoX3DNurbsNet & net, int usteps, int vsteps, const SoX3DNurbsTrimming & trimming, SoNode * texcoordnode)
{
  this->clear();
  const SoX3DNurbsBasis & ubasis = net.getBasis(0), & vbasis = net.getBasis(1);
  while (double(usteps) * ubasis.getNumSpans() * vsteps * vbasis.getNumSpans() > MAXPOINTS && SbMax(usteps, vsteps) > 1) {
    int & larger = usteps > vsteps ? usteps : vsteps;
    larger = (larger + 1) / 2;
  }
  const SoX3DNurbsSamples u(ubasis, usteps), v(vbasis, vsteps);
  std::vector<SoX3DNurbsPlace> places;
  std::vector<int> corners;
  const int columns = int(u.samples.size()), rows = int(v.samples.size());
  if (!trimming.isEmpty()) trimming.triangulate(net, u, v, places, corners);
  else {
    places.reserve(size_t(columns) * rows);
    for (int j = 0; j < rows; j++) {
      for (int i = 0; i < columns; i++) {
        const SoX3DNurbsPlace place = { u.samples[i].u, v.samples[j].u, u.samples[i].span, v.samples[j].span };
        places.push_back(place);
      }
    }
    for (size_t j = 0; j < v.steps.size(); j++) {
      for (size_t i = 0; i < u.steps.size(); i++) {
        const int a = v.steps[j].first * columns, b = v.steps[j].second * columns;
        const int quad[] = { a + u.steps[i].first, a + u.steps[i].second, b + u.steps[i].second, b + u.steps[i].first };
        for (const int k : { 0, 1, 2, 0, 2, 3 }) corners.push_back(quad[k]);
      }
    }
  }
  if (places.empty()) return;

  std::vector<SbVec3f> points(places.size()), normals(places.size());
  for (size_t i = 0; i < places.size(); i++) {
    const SoX3DNurbsPlace & place = places[i];
    SoX3DNurbsNet::Value value, du, dv;
    net.get(place.uspan, place.u, place.vspan, place.v, value, du, dv);
    normals[i].setValue(net.getNormal(place.uspan, place.u, place.vspan, place.v, du.get(), dv.get()));
    // Both sides of a knot must have exactly the same place.
    const int uspan = place.uspan > 0 && place.u == ubasis.getStart(place.uspan) ? place.uspan - 1 : place.uspan;
    const int vspan = place.vspan > 0 && place.v == vbasis.getStart(place.vspan) ? place.vspan - 1 : place.vspan;
    if (uspan != place.uspan || vspan != place.vspan) net.get(uspan, place.u, vspan, place.v, value, du, dv);
    points[i].setValue(value.get());
  }
  for (size_t i = 0; i < corners.size(); i += 3) this->addTriangle(points, corners[i], corners[i + 1], corners[i + 2]);
  this->setVertices(points, normals);
  SoNode * created = create_texcoord(texcoordnode, net, places);
  this->setTexCoord(created ? created : create_default_texcoord(net, places));
}

// The slope of the parabola through three points.
static SbVec3d
get_slope(const SbVec3d & p, const SbVec3d & a, const double ua, const SbVec3d & b, const double ub)
{
  return ((a - p) * (ub / ua) - (b - p) * (ua / ub)) / (ub - ua);
}

void
SoX3DNurbsShape::sweep(const SoX3DNurbsPath & section, const SoX3DNurbsPath & path, const std::vector<Frame> & frames, const SbBool isreversed)
{
  this->clear();
  this->reversed = isreversed;
  const int columns = int(section.points.size()), rows = int(path.points.size());
  if (double(columns) * rows > 4.0 * MAXPOINTS) {
    SoDebugError::postWarning("SoX3DNurbsShape", "There are too many points, %d x %d.", columns, rows);
    return;
  }
  std::vector<SbVec3d> places(size_t(columns) * rows);
  for (int j = 0; j < rows; j++) {
    for (int i = 0; i < columns; i++) {
      const SbVec3d & p = section.points[i].place;
      places[i + size_t(j) * columns] = frames[j].origin + frames[j].x * p[0] + frames[j].y * p[1];
    }
  }
  // The parts of the path without edges.
  std::vector<int> starts(rows), ends(rows);
  for (int j = 0; j < rows; j++) starts[j] = j > 0 && path.points[j].same == j ? starts[j - 1] : j;
  for (int j = rows - 1; j >= 0; j--) ends[j] = j + 1 < rows && path.points[j + 1].same == j + 1 ? ends[j + 1] : j;
  const auto along = [&](const int i, const int j) {
    const auto place = [&](const int row) { return places[i + size_t(row) * columns]; };
    const auto distance = [&](const int row) { return path.points[row].u - path.points[j].u; };
    if (ends[j] - starts[j] < 2) return place(ends[j]) - place(starts[j]);
    const int a = j == starts[j] ? j + 1 : j - 1, b = j == starts[j] ? j + 2 : j == ends[j] ? j - 2 : j + 1;
    return get_slope(place(j), place(a), distance(a), place(b), distance(b));
  };
  // Where the path has no length, the normal is that beside it.
  std::vector<int> beside(columns);
  for (size_t i = 0; i < section.steps.size(); i++) {
    beside[section.steps[i].first] = section.steps[i].second;
    beside[section.steps[i].second] = section.steps[i].first;
  }
  double size = 0.0;
  for (const SbVec3d & place : places) size = SbMax(size, (place - places[0]).length());

  std::vector<SbVec3f> points(places.size()), normals(places.size());
  std::vector<SbVec2f> images(places.size());
  const std::vector<double> s = section.getDistances(), t = path.getDistances();
  const double length = path.points.back().u - path.points.front().u;
  for (int j = 0; j < rows; j++) {
    for (int i = 0; i < columns; i++) {
      const size_t index = i + size_t(j) * columns;
      const SbVec3d & direction = section.points[i].direction;
      SbVec3d other = along(i, j);
      if (other.length() * length < 1e-6 * size) other = along(beside[i], j);
      const SbVec3d normalvector = get_unit(get_unit(frames[j].x * direction[0] + frames[j].y * direction[1]).cross(get_unit(other)));
      normals[index].setValue(isreversed ? -normalvector : normalvector);
      points[index].setValue(places[index]);
      images[index].setValue(float(s[i]), float(t[j]));
    }
  }
  for (size_t j = 0; j < path.steps.size(); j++) {
    for (size_t i = 0; i < section.steps.size(); i++) {
      const int a = path.steps[j].first * columns, b = path.steps[j].second * columns;
      const int quad[] = { a + section.steps[i].first, a + section.steps[i].second, b + section.steps[i].second, b + section.steps[i].first };
      this->addTriangle(points, quad[0], quad[1], quad[2]);
      this->addTriangle(points, quad[0], quad[2], quad[3]);
    }
  }
  this->setVertices(points, normals);
  SoX3DTextureCoordinate * created = new SoX3DTextureCoordinate;
  created->point.setValues(0, int(images.size()), &images[0]);
  this->setTexCoord(created);
}

// ------------------------------------------------------------------------------------------------

static std::mutex seamsmutex;
static std::vector<SoX3DNurbsSeams *> * allseams = NULL;

SoX3DNurbsSeams::SoX3DNurbsSeams(const SoX3DNurbsSet * node)
  : master(node), valid(FALSE)
{
  const std::lock_guard<std::mutex> lock(seamsmutex);
  if (!allseams) allseams = new std::vector<SoX3DNurbsSeams *>;
  allseams->push_back(this);
}

SoX3DNurbsSeams::~SoX3DNurbsSeams()
{
  {
    const std::lock_guard<std::mutex> lock(seamsmutex);
    allseams->erase(std::find(allseams->begin(), allseams->end(), this));
    if (allseams->empty()) {
      delete allseams;
      allseams = NULL;
    }
  }
  this->clear(this->members);
  this->clear(this->changed);
}

void
SoX3DNurbsSeams::clear(Members & list)
{
  Members old;
  old.swap(list);
  for (Members::iterator it = old.begin(); it != old.end(); ++it) it->first->unref();
}

void
SoX3DNurbsSeams::update(void)
{
  this->valid = TRUE;
  std::vector<std::pair<SoX3DNurbsSurfaceGeometryNode *, Steps> > surfaces;

  // Each direction of a surface is in a group with those which must have the same steps.
  std::vector<int> group;
  const auto find = [&](int i) {
    while (group[i] != i) i = group[i];
    return i;
  };
  std::map<std::vector<double>, int> borders;
  const float value = this->master->tessellationScale.getValue();
  const double scale = value > 0.0f ? value : 1.0;
  for (int i = 0; i < this->master->geometry.getNum(); i++) {
    SoNode * node = this->master->geometry[i];
    SoX3DNurbsNet net;
    if (!node || !node->isOfType(SoX3DNurbsSurfaceGeometryNode::getClassTypeId())) continue;
    SoX3DNurbsSurfaceGeometryNode * surface = static_cast<SoX3DNurbsSurfaceGeometryNode *>(node);
    if (!net.set(surface)) continue;
    const Steps steps = { { SoX3DNurbsNet::getSteps(net.getBasis(0), surface->uTessellation.getValue(), TRUE, scale),
                            SoX3DNurbsNet::getSteps(net.getBasis(1), surface->vTessellation.getValue(), TRUE, scale) } };
    surfaces.push_back(std::make_pair(surface, steps));
    const int sizes[] = { net.getBasis(0).getNumPoints(), net.getBasis(1).getNumPoints() };
    for (int direction = 0; direction < 2; direction++) {
      const int index = int(group.size());
      group.push_back(index);
      for (int side = 0; side < 2; side++) {
        const int other = side ? sizes[1 - direction] - 1 : 0;
        std::vector<double> forwards, backwards;
        for (int k = 0; k < 2 * sizes[direction]; k++) {
          const int position = k < sizes[direction] ? k : 2 * sizes[direction] - 1 - k;
          const std::vector<double> point = direction ? net.getPoint(other, position) : net.getPoint(position, other);
          std::vector<double> & list = k < sizes[direction] ? forwards : backwards;
          list.insert(list.end(), point.begin(), point.end());
        }
        const int first = borders.insert(std::make_pair(SbMin(forwards, backwards), index)).first->second;
        group[find(index)] = find(first);
      }
    }
  }
  std::vector<int> most(group.size(), 0);
  for (size_t i = 0; i < group.size(); i++) {
    int & steps = most[find(int(i))];
    steps = SbMax(steps, surfaces[i / 2].second.num[i % 2]);
  }
  Members old;
  old.swap(this->members);
  for (size_t i = 0; i < surfaces.size(); i++) {
    const Steps steps = { { most[find(int(2 * i))], most[find(int(2 * i + 1))] } };
    if (this->members.insert(std::make_pair(surfaces[i].first, steps)).second) surfaces[i].first->ref();
  }

  const auto compare = [&](const Members & some, const Members & others) {
    for (Members::const_iterator it = some.begin(); it != some.end(); ++it) {
      const Members::const_iterator other = others.find(it->first);
      if (other != others.end() && std::equal(it->second.num, it->second.num + 2, other->second.num)) continue;
      if (this->changed.insert(*it).second) it->first->ref();
    }
  };
  compare(old, this->members);
  compare(this->members, old);
  this->clear(old);
}

void
SoX3DNurbsSeams::notifyChanged(void)
{
  Members list;
  {
    const std::lock_guard<std::mutex> lock(seamsmutex);
    if (!this->valid) this->update();
    list.swap(this->changed);
  }
  for (Members::iterator it = list.begin(); it != list.end(); ++it) it->first->touch();
  this->clear(list);
}

SbBool
SoX3DNurbsSeams::getSteps(SoX3DNurbsSurfaceGeometryNode * surface, int steps[2])
{
  const std::lock_guard<std::mutex> lock(seamsmutex);
  SbBool found = FALSE;
  for (size_t i = 0; allseams && i < allseams->size(); i++) {
    SoX3DNurbsSeams * seams = (*allseams)[i];
    if (!seams->valid) seams->update();
    const Members::const_iterator it = seams->members.find(surface);
    if (it == seams->members.end()) continue;
    for (int k = 0; k < 2; k++) steps[k] = found ? SbMax(steps[k], it->second.num[k]) : it->second.num[k];
    found = TRUE;
  }
  return found;
}

#endif // HAVE_X3D
