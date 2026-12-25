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

#include <Inventor/errors/SoDebugError.h>

// The surface is cut into strips between all values of u where there is a sample or a point of
// a contour. In a strip, the contours are straight lines from one side to the other, which do not
// cross. So the parts inside are trapezoids, which are then cut at the samples of v.

static const size_t MAXTRIANGLES = 3000000;

namespace {

// A line of a contour, from left to right.
struct Line {
  SbVec2d a, b;
  int winding; // 1 if the inside is above it

  // These are exact at the ends, so that neighbours have the same vertices.
  double getV(const double u) const {
    if (u <= this->a[0]) return this->a[1];
    if (u >= this->b[0]) return this->b[1];
    return this->a[1] + (this->b[1] - this->a[1]) * (u - this->a[0]) / (this->b[0] - this->a[0]);
  }
};

// A side of a trapezoid, in one strip.
struct Side {
  double left, right; // values of v
  int winding;
  double getU(const double v, const double start, const double end) const {
    return start + (end - start) * (v - this->left) / (this->right - this->left);
  }
  SbBool crosses(const double v) const { return (this->left < v && this->right > v) || (this->left > v && this->right < v); }
};

struct Polygon {
  std::vector<SbVec2d> points;
  int uspan, vspan;
};

} // namespace

void
SoX3DNurbsTrimming::add(const Loop & loop)
{
  for (size_t i = 0; i < loop.size(); i++) {
    if (!(std::fabs(loop[i][0]) < 1e100 && std::fabs(loop[i][1]) < 1e100)) return;
  }
  if (loop.size() > 2) this->loops.push_back(loop);
}

static void
add_point(std::vector<SbVec2d> & points, const double u, const double v)
{
  const SbVec2d point(u, v);
  if (points.empty() || points.back() != point) points.push_back(point);
}

// The part of a trapezoid between two values of v.
static void
cut(const Side & low, const Side & high, const double start, const double end, const double bottom, const double top, std::vector<SbVec2d> & points)
{
  points.clear();
  if (SbMin(low.left, low.right) >= top || SbMax(high.left, high.right) <= bottom) return;
  // Where the lower side is under the top, and the higher side is over the bottom.
  double first = start, last = end;
  if (low.left > top) first = SbMax(first, low.getU(top, start, end));
  if (high.left < bottom) first = SbMax(first, high.getU(bottom, start, end));
  if (low.right > top) last = SbMin(last, low.getU(top, start, end));
  if (high.right < bottom) last = SbMin(last, high.getU(bottom, start, end));
  if (first >= last) return;
  const auto side = [&](const Side & line, const double u) {
    double v = u == start ? line.left : u == end ? line.right : line.left + (line.right - line.left) * (u - start) / (end - start);
    // Not exact where it is cut.
    if (u != start && u != end) {
      if (line.crosses(bottom) && u == line.getU(bottom, start, end)) v = bottom;
      if (line.crosses(top) && u == line.getU(top, start, end)) v = top;
    }
    return SbClamp(v, bottom, top);
  };
  add_point(points, first, side(low, first));
  if (low.crosses(bottom)) {
    const double u = low.getU(bottom, start, end);
    if (u > first && u < last) add_point(points, u, bottom);
  }
  add_point(points, last, side(low, last));
  add_point(points, last, side(high, last));
  if (high.crosses(top)) {
    const double u = high.getU(top, start, end);
    if (u > first && u < last) add_point(points, u, top);
  }
  add_point(points, first, side(high, first));
  while (points.size() > 1 && points.back() == points.front()) points.pop_back();
  if (points.size() < 3) points.clear();
}

void
SoX3DNurbsTrimming::triangulate(const SoX3DNurbsNet & net, const SoX3DNurbsSamples & usamples, const SoX3DNurbsSamples & vsamples,
                                std::vector<SoX3DNurbsPlace> & places, std::vector<int> & triangles) const
{
  const SoX3DNurbsBasis & ubasis = net.getBasis(0), & vbasis = net.getBasis(1);
  const double ufirst = ubasis.getFirst(), ulast = ubasis.getLast(), vfirst = vbasis.getFirst(), vlast = vbasis.getLast();

  std::vector<Line> lines;
  std::vector<double> breaks;
  for (size_t i = 0; i < usamples.samples.size(); i++) breaks.push_back(usamples.samples[i].u);
  double largest = 0.0;
  for (size_t i = 0; i < this->loops.size(); i++) {
    const Loop & loop = this->loops[i];
    double area = 0.0;
    for (size_t j = 0; j < loop.size(); j++) {
      const SbVec2d & a = loop[j], & b = loop[(j + 1) % loop.size()];
      const SbVec2d p = a - loop[0], q = b - loop[0];
      area += p[0] * q[1] - p[1] * q[0];
      if (a[0] > ufirst && a[0] < ulast) breaks.push_back(a[0]);
      if (a[0] == b[0]) continue;
      Line line = { a, b, 1 };
      if (a[0] > b[0]) {
        std::swap(line.a, line.b);
        line.winding = -1;
      }
      if (line.b[0] > ufirst && line.a[0] < ulast) lines.push_back(line);
    }
    if (std::fabs(area) > std::fabs(largest)) largest = area;
  }
  std::sort(breaks.begin(), breaks.end());
  breaks.erase(std::unique(breaks.begin(), breaks.end()), breaks.end());
  std::sort(lines.begin(), lines.end(), [](const Line & a, const Line & b) { return a.a[0] < b.a[0]; });
  // If the outermost contour is clockwise, it is a hole in the whole surface.
  const int outside = largest < 0.0 ? 1 : 0;

  std::vector<Polygon> polygons;
  std::map<double, std::vector<double> > edges; // the vertices on each border between strips
  std::vector<Line> active;
  std::vector<Side> sides;
  size_t next = 0, numcorners = 0;
  for (size_t i = 0; i + 1 < breaks.size() && numcorners < MAXTRIANGLES; i++) {
    const double start = breaks[i], end = breaks[i + 1];
    active.erase(std::remove_if(active.begin(), active.end(), [&](const Line & line) { return line.b[0] <= start; }), active.end());
    for (; next < lines.size() && lines[next].a[0] <= start; next++) {
      if (lines[next].b[0] > start) active.push_back(lines[next]);
    }
    sides.clear();
    for (size_t j = 0; j < active.size(); j++) {
      const Side side = { active[j].getV(start), active[j].getV(end), active[j].winding };
      sides.push_back(side);
    }
    std::sort(sides.begin(), sides.end(), [](const Side & a, const Side & b) {
      const double x = a.left + a.right, y = b.left + b.right;
      return x < y || (x == y && a.winding > b.winding);
    });
    const Side bottom = { vfirst, vfirst, 1 }, top = { vlast, vlast, -1 };
    sides.push_back(top);
    int winding = outside;
    Side low = bottom;
    const int uspan = ubasis.findSpan((start + end) / 2.0);
    for (size_t j = 0; j < sides.size(); j++) {
      const int previous = winding;
      const SbBool finished = j + 1 == sides.size();
      winding += sides[j].winding;
      if (previous <= 0 && winding > 0) low = sides[j];
      if (previous <= 0 || (winding > 0 && !finished)) continue;
      Side high = sides[j];
      high.left = SbMax(high.left, low.left);
      high.right = SbMax(high.right, low.right);
      const double least = SbMin(low.left, low.right), greatest = SbMax(high.left, high.right);
      const auto isbelow = [&](const std::pair<int, int> & step, const double v) { return vsamples.samples[step.second].u <= v; };
      for (std::vector<std::pair<int, int> >::const_iterator step = std::lower_bound(vsamples.steps.begin(), vsamples.steps.end(), least, isbelow);
           step != vsamples.steps.end() && vsamples.samples[step->first].u < greatest; ++step) {
        Polygon polygon;
        polygon.uspan = uspan;
        polygon.vspan = vsamples.samples[step->second].span;
        cut(low, high, start, end, vsamples.samples[step->first].u, vsamples.samples[step->second].u, polygon.points);
        if (polygon.points.empty()) continue;
        for (size_t k = 0; k < polygon.points.size(); k++) {
          const SbVec2d & point = polygon.points[k];
          if (point[0] == start || point[0] == end) edges[point[0]].push_back(point[1]);
        }
        numcorners += polygon.points.size();
        polygons.push_back(polygon);
      }
    }
  }
  if (numcorners >= MAXTRIANGLES) SoDebugError::postWarning("SoX3DNurbsTrimmedSurface", "The contours are too complex. A part of the surface is missing.");
  for (std::map<double, std::vector<double> >::iterator it = edges.begin(); it != edges.end(); ++it) {
    std::sort(it->second.begin(), it->second.end());
    it->second.erase(std::unique(it->second.begin(), it->second.end()), it->second.end());
  }

  // Vertices of neighbours are shared, except where the surface can have an edge.
  typedef std::pair<std::pair<double, double>, std::pair<int, int> > Key;
  std::map<Key, int> vertices;
  const auto add = [&](const SbVec2d & point, const Polygon & polygon) {
    SoX3DNurbsPlace place = { point[0], point[1], polygon.uspan, polygon.vspan };
    if (place.uspan > 0 && place.u == ubasis.getStart(place.uspan) && !ubasis.isSharp(place.uspan)) place.uspan--;
    if (place.vspan > 0 && place.v == vbasis.getStart(place.vspan) && !vbasis.isSharp(place.vspan)) place.vspan--;
    const Key key(std::make_pair(place.u, place.v), std::make_pair(place.uspan, place.vspan));
    const std::pair<std::map<Key, int>::iterator, bool> inserted = vertices.insert(std::make_pair(key, int(places.size())));
    if (inserted.second) places.push_back(place);
    return inserted.first->second;
  };
  std::vector<int> corners;
  for (size_t i = 0; i < polygons.size(); i++) {
    const Polygon & polygon = polygons[i];
    const size_t num = polygon.points.size();
    corners.clear();
    SbVec2d sum(0.0, 0.0);
    for (size_t j = 0; j < num; j++) {
      const SbVec2d & a = polygon.points[j], & b = polygon.points[(j + 1) % num];
      corners.push_back(add(a, polygon));
      sum += a;
      if (a[0] != b[0]) continue;
      const std::map<double, std::vector<double> >::const_iterator edge = edges.find(a[0]);
      if (edge == edges.end()) continue;
      // The vertices of the neighbour in between.
      const std::vector<double> & values = edge->second;
      const size_t first = std::upper_bound(values.begin(), values.end(), SbMin(a[1], b[1])) - values.begin();
      const size_t last = std::lower_bound(values.begin(), values.end(), SbMax(a[1], b[1])) - values.begin();
      for (size_t k = first; k < last; k++) {
        corners.push_back(add(SbVec2d(a[0], a[1] < b[1] ? values[k] : values[last - 1 - (k - first)]), polygon));
      }
    }
    const size_t numpoints = corners.size();
    if (numpoints <= 4) {
      for (size_t j = 1; j + 1 < numpoints; j++) {
        triangles.push_back(corners[0]);
        triangles.push_back(corners[j]);
        triangles.push_back(corners[j + 1]);
      }
      continue;
    }
    const int center = add(sum / double(num), polygon);
    for (size_t j = 0; j < numpoints; j++) {
      triangles.push_back(center);
      triangles.push_back(corners[j]);
      triangles.push_back(corners[(j + 1) % numpoints]);
    }
  }
}

#endif // HAVE_X3D
