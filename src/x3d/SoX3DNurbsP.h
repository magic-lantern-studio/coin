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

#ifndef COIN_SOX3DNURBSP_H
#define COIN_SOX3DNURBSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <utility>
#include <vector>

#include <Inventor/SbVec2d.h>
#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3d.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/SbVec4f.h>

class SoMFDouble;
class SoMFNode;
class SoNode;
class SoSensor;
class SoX3DMesh;
class SoX3DNormal;
class SoX3DCoordinate;
class SoX3DNurbsSet;
class SoX3DNurbsSurfaceGeometryNode;
class SoX3DTextureCoordinate;

// The basis functions of a curve, or of one direction of a surface. The spans are the
// intervals between different knots, inside the range where the curve is defined.
class SoX3DNurbsBasis {
public:
  // A single control point, for the second direction of curves.
  SoX3DNurbsBasis(void);

  // Returns FALSE, with a warning, if it can not be used. If there are no valid knots, uniform ones
  // from first to last are used. Joined is for a closed curve, whose last control point is the first one.
  SbBool set(const char * name, const int numpoints, const int curveorder, const SoMFDouble & knot, const SbBool joined,
             const double first = 0.0, const double last = 1.0);

  int getNum(void) const { return this->num; } // with those which are used again at the end
  int getNumPoints(void) const { return this->numpoints; }
  int getPoint(const int i) const { return i < this->numpoints ? i : i - this->numpoints + 1; }
  int getOrder(void) const { return this->order; }

  double getFirst(void) const { return this->knots[this->order - 1]; }
  double getLast(void) const { return this->knots[this->num]; }
  int getNumSpans(void) const { return int(this->spans.size()); }
  double getStart(const int span) const { return this->knots[this->spans[span]]; }
  double getEnd(const int span) const { return this->knots[this->spans[span] + 1]; }
  // Whether the direction can change where the span starts.
  SbBool isSharp(const int span) const;
  int findSpan(const double u) const;

  // The first control point for the span, and the factors of it and those after it.
  int get(const int span, const double u, double * values, double * slopes) const;

  static const int MAXORDER = 32;

private:
  int order, numpoints, num;
  std::vector<double> knots;
  std::vector<int> spans; // the knots they start at
};

// A curve or a surface with its control points.
class SoX3DNurbsNet {
public:
  struct Value {
    Value(void) { v[0] = v[1] = v[2] = v[3] = 0.0; }
    SbVec3d get(void) const { return SbVec3d(v[0], v[1], v[2]); }
    double v[4];
  };
  typedef std::vector<Value> Values;

  // These return FALSE if there is nothing to draw.
  SbBool setCurve(const char * name, const Values & points, const std::vector<double> & weight, const int order, const SoMFDouble & knot, const SbBool closed);
  SbBool setSurface(const char * name, const Values & points, const std::vector<double> & weight, const int udimension, const int vdimension,
                    const int uorder, const int vorder, const SoMFDouble & uknot, const SoMFDouble & vknot, const SbBool uclosed, const SbBool vclosed,
                    const SoX3DNurbsNet * host = NULL);
  // Other values for the same control points.
  SbBool setValues(const SoX3DNurbsNet & host, const Values & points);

  // The node types with curves and surfaces.
  SbBool set(SoNode * node);
  static void getPoints(SoNode * coord, Values & points, SbVec3d & offset);

  void get(const int uspan, const double u, const int vspan, const double v, Value & value, Value & du, Value & dv) const;
  SbVec3d getNormal(const int uspan, const double u, const int vspan, const double v, const SbVec3d & du, const SbVec3d & dv) const;

  const SoX3DNurbsBasis & getBasis(const int i) const { return this->basis[i]; }
  // A control point, with the weight at the end.
  std::vector<double> getPoint(const int i, const int j) const;

  // How many steps there are in each span, for the value of a tessellation field.
  static int getSteps(const SoX3DNurbsBasis & basis, const int tessellation, const SbBool surface, const double scale = 1.0);

private:
  struct Point {
    double v[4]; // times the weight
    double w;
  };
  void setPoints(const Values & points, const std::vector<double> & weight);

  SoX3DNurbsBasis basis[2];
  std::vector<Point> points; // also with those which are used again
  std::vector<double> weights;
  double size;
};

// Where a direction is evaluated. If the surface can have an edge at a knot, there are two
// samples, with the same place.
class SoX3DNurbsSamples {
public:
  SoX3DNurbsSamples(const SoX3DNurbsBasis & basis, const int steps);

  struct Sample {
    double u;
    int span;
    int same; // the first sample at this place
  };
  std::vector<Sample> samples;
  std::vector<std::pair<int, int> > steps;
};

// The points of a curve node.
class SoX3DNurbsPath {
public:
  // Returns FALSE if there are none.
  SbBool set(SoNode * node, const SbBool surface);

  struct Point {
    SbVec3d place, direction; // which is not normalized
    double u;
    int same;
  };
  std::vector<Point> points;
  std::vector<std::pair<int, int> > steps;
  SbBool closed;

  // How far each point is from the first one along the curve, from 0 to 1.
  std::vector<double> getDistances(void) const;
};

// A place in the parameter space of a surface.
struct SoX3DNurbsPlace {
  double u, v;
  int uspan, vspan;
};

// The parts of a surface inside its trimming contours.
class SoX3DNurbsTrimming {
public:
  typedef std::vector<SbVec2d> Loop;

  void add(const Loop & loop);
  SbBool isEmpty(void) const { return this->loops.empty(); }
  // Triangles which have vertices at all of the samples and the contours.
  void triangulate(const SoX3DNurbsNet & net, const SoX3DNurbsSamples & u, const SoX3DNurbsSamples & v,
                   std::vector<SoX3DNurbsPlace> & places, std::vector<int> & triangles) const;

private:
  std::vector<Loop> loops;
};

// The triangles of a surface, with the nodes which are used to draw them.
class SoX3DNurbsShape {
public:
  SoX3DNurbsShape(void);
  ~SoX3DNurbsShape();

  void clear(void);
  void set(const SoX3DNurbsNet & net, int usteps, int vsteps, const SoX3DNurbsTrimming & trimming, SoNode * texcoord);

  // The axes of a cross section at a point of the path.
  struct Frame { SbVec3d origin, x, y; };
  void sweep(const SoX3DNurbsPath & section, const SoX3DNurbsPath & path, const std::vector<Frame> & frames, const SbBool isreversed);

  // Whether the front is on the other side of the triangles.
  SbBool isReversed(void) const { return this->reversed; }
  void addTo(SoX3DMesh & mesh) const;

  SoX3DCoordinate * coord;
  SoX3DNormal * normal;
  SoNode * texcoord;

private:
  SoX3DNurbsShape(const SoX3DNurbsShape &); // not implemented
  SoX3DNurbsShape & operator=(const SoX3DNurbsShape &);
  void setTexCoord(SoNode * node);
  void setVertices(const std::vector<SbVec3f> & places, const std::vector<SbVec3f> & normals);
  void addTriangle(const std::vector<SbVec3f> & places, const int a, const int b, const int c);

  std::vector<int> triangles;
  SbBool reversed;
};

// The steps for the surfaces in an SoX3DNurbsSet. Those which have the same control points
// along a border get the same steps there.
class SoX3DNurbsSeams {
public:
  SoX3DNurbsSeams(const SoX3DNurbsSet * node);
  ~SoX3DNurbsSeams();

  void invalidate(void) { this->valid = FALSE; }
  // The surfaces whose steps have changed must be drawn again.
  void notifyChanged(void);
  // Returns FALSE if the surface is not in a set.
  static SbBool getSteps(SoX3DNurbsSurfaceGeometryNode * surface, int steps[2]);

private:
  struct Steps { int num[2]; };
  typedef std::map<SoX3DNurbsSurfaceGeometryNode *, Steps> Members;
  void update(void);
  void clear(Members & list);

  const SoX3DNurbsSet * master;
  SbBool valid;
  Members members, changed;
};

#endif // !COIN_SOX3DNURBSP_H
