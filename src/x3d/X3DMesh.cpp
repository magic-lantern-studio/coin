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

#include "x3d/SoX3DDeformerP.h"
#include "x3d/SoX3DMeshP.h"

#include <climits>
#include <cmath>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbTesselator.h>
#include <Inventor/X3Dnodes/SoX3DColor.h>
#include <Inventor/X3Dnodes/SoX3DColorRGBA.h>
#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateDouble.h>
#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>
#include <Inventor/X3Dnodes/SoX3DNurbsTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate3D.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate4D.h>
#include <Inventor/errors/SoDebugError.h>

static SbBool
is_valid(const int index, const int num)
{
  return index >= 0 && index < num;
}

static void
post_bad_index(const char * what)
{
  SoDebugError::postWarning("SoX3DMesh", "%s index out of range in X3D geometry", what);
}

SoX3DMesh::Source::Source(void)
  : coords(NULL), normals(NULL), numcoords(0), numcolors(0), numnormals(0), numtexcoords(0)
{
}

static int
count_texcoords(SoNode * node)
{
  if (!node) return 0;
  if (node->isOfType(SoX3DTextureCoordinate::getClassTypeId())) {
    return static_cast<SoX3DTextureCoordinate *>(node)->point.getNum();
  }
  if (node->isOfType(SoX3DTextureCoordinate3D::getClassTypeId())) {
    return static_cast<SoX3DTextureCoordinate3D *>(node)->point.getNum();
  }
  if (node->isOfType(SoX3DTextureCoordinate4D::getClassTypeId())) {
    return static_cast<SoX3DTextureCoordinate4D *>(node)->point.getNum();
  }
  if (node->isOfType(SoX3DMultiTextureCoordinate::getClassTypeId())) {
    // The indices are used for all of them.
    const SoMFNode & nodes = static_cast<SoX3DMultiTextureCoordinate *>(node)->texCoord;
    int num = nodes.getNum() ? INT_MAX : 0;
    for (int i = 0; i < nodes.getNum(); i++) {
      SoNode * child = nodes[i];
      // They can not be nested.
      const SbBool nested = child && child->isOfType(node->getTypeId());
      num = SbMin(num, nested ? 0 : count_texcoords(child));
    }
    return num;
  }
  if (node->isOfType(SoX3DNurbsTextureCoordinate::getClassTypeId())) return 0; // only for NURBS surfaces
  // Other nodes generate the coordinates, so any index can be used.
  return INT_MAX;
}

SoX3DMesh::Source::Source(SoNode * coord, SoNode * color, SoNode * normal, SoNode * texcoord)
  : coords(NULL), normals(NULL), numcoords(0), numcolors(0), numnormals(0), numtexcoords(0)
{
  if (coord && coord->isOfType(SoX3DCoordinate::getClassTypeId())) {
    const SoMFVec3f & point = static_cast<SoX3DCoordinate *>(coord)->point;
    this->numcoords = point.getNum();
    this->coords = point.getValues(0);
  }
  else if (coord && coord->isOfType(SoX3DCoordinateDouble::getClassTypeId())) {
    SoX3DCoordinateDouble * node = static_cast<SoX3DCoordinateDouble *>(coord);
    this->numcoords = node->point.getNum();
    this->coords = node->getPoints();
  }
  else if (coord && coord->isOfType(SoX3DGeoCoordinate::getClassTypeId())) {
    SoX3DGeoCoordinate * node = static_cast<SoX3DGeoCoordinate *>(coord);
    this->numcoords = node->point.getNum();
    this->coords = node->getPoints();
  }
  this->coords = SoX3DDeformer::getCoords(coord, this->coords, this->numcoords);
  if (color && color->isOfType(SoX3DColor::getClassTypeId())) {
    this->numcolors = static_cast<SoX3DColor *>(color)->color.getNum();
  }
  else if (color && color->isOfType(SoX3DColorRGBA::getClassTypeId())) {
    this->numcolors = static_cast<SoX3DColorRGBA *>(color)->color.getNum();
  }
  if (normal && normal->isOfType(SoX3DNormal::getClassTypeId())) {
    const SoMFVec3f & vector = static_cast<SoX3DNormal *>(normal)->vector;
    this->numnormals = vector.getNum();
    this->normals = SoX3DDeformer::getNormals(normal, vector.getValues(0), this->numnormals);
  }
  if (texcoord) {
    this->numtexcoords = count_texcoords(texcoord);
  }
}

bool
SoX3DMesh::Source::operator==(const Source & other) const
{
  return this->coords == other.coords && this->normals == other.normals &&
    this->numcoords == other.numcoords && this->numcolors == other.numcolors &&
    this->numnormals == other.numnormals && this->numtexcoords == other.numtexcoords;
}

void
SoX3DMesh::begin(const Source & sourcearg, const SbBool ccwarg)
{
  this->source = sourcearg;
  this->ccw = ccwarg;
  this->badindex = FALSE;
  this->numfaces = 0;
  this->coords.assign(sourcearg.coords, sourcearg.coords + sourcearg.numcoords);
  this->normals.assign(sourcearg.normals, sourcearg.normals + sourcearg.numnormals);
  this->corners.clear();
  this->faces.clear();
  this->texcoords.clear();
  this->polygons.clear();
  this->starts.assign(1, 0);
  this->polygonfaces.clear();
  this->polygonconvex.clear();
}

void
SoX3DMesh::addFace(const Corner * facecorners, const int num, const SbBool convexface)
{
  const int face = this->numfaces++;
  if (num < 3) return;
  for (int i = 0; i < num; i++) {
    if (!is_valid(facecorners[i].coord, this->source.numcoords)) {
      if (!this->badindex) post_bad_index("coordinate");
      this->badindex = TRUE;
      return; // leave out the face
    }
  }
  for (int i = 0; i < num; i++) {
    Corner corner = facecorners[i];
    SbBool ok = TRUE;
    if (!is_valid(corner.color, this->source.numcolors)) {
      ok = this->source.numcolors == 0;
      corner.color = 0;
    }
    if (!is_valid(corner.normal, this->source.numnormals)) {
      ok = ok && this->source.numnormals == 0;
      corner.normal = 0;
    }
    if (this->source.numtexcoords == 0) corner.texcoord = corner.coord;
    else if (!is_valid(corner.texcoord, this->source.numtexcoords)) {
      ok = FALSE;
      corner.texcoord = 0;
    }
    if (!ok && !this->badindex) {
      post_bad_index("color, normal or texture coordinate");
      this->badindex = TRUE;
    }
    this->polygons.push_back(corner);
  }
  this->starts.push_back(int(this->polygons.size()));
  this->polygonfaces.push_back(face);
  this->polygonconvex.push_back(convexface);
}

void
SoX3DMesh::addTriangle(const int a, const int b, const int c)
{
  const Corner facecorners[] = { { a, a, a, a }, { b, b, b, b }, { c, c, c, c } };
  this->addFace(facecorners, 3);
}

void
SoX3DMesh::addQuad(const int a, const int b, const int c, const int d)
{
  const Corner facecorners[] = { { a, a, a, a }, { b, b, b, b }, { c, c, c, c }, { d, d, d, d }, { a, a, a, a } };
  // It is split at its first corner. If that would be outside, the next one is right.
  int first = 0;
  const int num = this->source.numcoords;
  if (is_valid(a, num) && is_valid(b, num) && is_valid(c, num) && is_valid(d, num)) {
    const SbVec3f & origin = this->coords[a];
    const SbVec3f diagonal = this->coords[c] - origin;
    const SbVec3f normals[] = { (this->coords[b] - origin).cross(diagonal), diagonal.cross(this->coords[d] - origin) };
    if (normals[0].dot(normals[1]) < 0.0f) first = 1;
  }
  this->addFace(facecorners + first, 4, TRUE);
}

void
SoX3DMesh::end(const SbBool normalpervertex, const float creaseangle, const SbBool convex)
{
  if (this->source.numnormals == 0) this->generateNormals(normalpervertex, creaseangle);
  this->triangulate(convex);
  if (this->source.numtexcoords == 0) this->generateTextureCoordinates();

  // Only needed while building.
  std::vector<Corner>().swap(this->polygons);
  std::vector<int>().swap(this->starts);
  std::vector<int>().swap(this->polygonfaces);
  std::vector<char>().swap(this->polygonconvex);
}

void
SoX3DMesh::generateNormals(const SbBool pervertex, const float creaseangle)
{
  const int num = int(this->polygonfaces.size());
  std::vector<SbVec3f> facenormals(num);
  for (int i = 0; i < num; i++) {
    // Newell's method, which also works for concave polygons.
    const int start = this->starts[i], end = this->starts[i + 1];
    const SbVec3f & origin = this->coords[this->polygons[start].coord];
    SbVec3f sum(0.0f, 0.0f, 0.0f);
    for (int j = start + 1; j + 1 < end; j++) {
      sum += (this->coords[this->polygons[j].coord] - origin).cross(
        this->coords[this->polygons[j + 1].coord] - origin);
    }
    if (sum.sqrLength() > 0.0f) sum.normalize();
    facenormals[i] = this->ccw ? sum : -sum;
  }

  if (!pervertex || creaseangle <= 0.0f) {
    for (int i = 0; i < num; i++) {
      for (int j = this->starts[i]; j < this->starts[i + 1]; j++) this->polygons[j].normal = i;
    }
    this->normals.swap(facenormals);
    return;
  }

  const size_t numcoords = this->coords.size();
  if (creaseangle >= float(M_PI)) {
    // All faces which share a vertex are used.
    this->normals.assign(numcoords, SbVec3f(0.0f, 0.0f, 0.0f));
    for (int i = 0; i < num; i++) {
      for (int j = this->starts[i]; j < this->starts[i + 1]; j++) {
        this->polygons[j].normal = this->polygons[j].coord;
        this->normals[this->polygons[j].coord] += facenormals[i];
      }
    }
    for (size_t i = 0; i < numcoords; i++) {
      if (this->normals[i].sqrLength() > 0.0f) this->normals[i].normalize();
    }
    return;
  }

  // Find the faces around each coordinate.
  std::vector<int> first(numcoords + 1, 0);
  for (size_t i = 0; i < this->polygons.size(); i++) first[this->polygons[i].coord + 1]++;
  for (size_t i = 0; i < numcoords; i++) first[i + 1] += first[i];
  std::vector<int> fill(first), around(this->polygons.size());
  for (int i = 0; i < num; i++) {
    for (int j = this->starts[i]; j < this->starts[i + 1]; j++) {
      around[fill[this->polygons[j].coord]++] = i;
    }
  }
  const float limit = std::cos(creaseangle);
  this->normals.resize(this->polygons.size());
  for (int i = 0; i < num; i++) {
    for (int j = this->starts[i]; j < this->starts[i + 1]; j++) {
      const int coord = this->polygons[j].coord;
      SbVec3f sum(0.0f, 0.0f, 0.0f);
      for (int k = first[coord]; k < first[coord + 1]; k++) {
        if (around[k] == i || facenormals[around[k]].dot(facenormals[i]) > limit) {
          sum += facenormals[around[k]];
        }
      }
      if (sum.sqrLength() > 0.0f) sum.normalize();
      this->normals[j] = sum;
      this->polygons[j].normal = j;
    }
  }
}

static void
tesselator_cb(void * v0, void * v1, void * v2, void * data)
{
  std::vector<SoX3DMesh::Corner> * corners = static_cast<std::vector<SoX3DMesh::Corner> *>(data);
  corners->push_back(*static_cast<SoX3DMesh::Corner *>(v0));
  corners->push_back(*static_cast<SoX3DMesh::Corner *>(v1));
  corners->push_back(*static_cast<SoX3DMesh::Corner *>(v2));
}

void
SoX3DMesh::triangulate(const SbBool convex)
{
  SbTesselator tesselator(tesselator_cb, &this->corners);
  for (size_t i = 0; i < this->polygonfaces.size(); i++) {
    const int start = this->starts[i], end = this->starts[i + 1];
    if (convex || this->polygonconvex[i] || end - start == 3) {
      for (int j = start + 1; j + 1 < end; j++) {
        this->corners.push_back(this->polygons[start]);
        this->corners.push_back(this->polygons[j]);
        this->corners.push_back(this->polygons[j + 1]);
      }
    }
    else {
      tesselator.beginPolygon(TRUE);
      for (int j = start; j < end; j++) {
        tesselator.addVertex(this->coords[this->polygons[j].coord], &this->polygons[j]);
      }
      tesselator.endPolygon();
    }
    this->faces.resize(this->corners.size() / 3, this->polygonfaces[i]);
  }
}

// The longest dimension of the bounding box gives S, from 0 to 1, and the next
// longest gives T, with the same scale. If they are equal, X is used before Y
// and Y before Z. (SoTextureCoordinateBundle orders equal dimensions
// differently, for compatibility with Open Inventor.)
void
SoX3DMesh::generateTextureCoordinates(void)
{
  SbBox3f box;
  this->extendBox(box);
  if (box.isEmpty()) return;
  const SbVec3f origin = box.getMin();
  const SbVec3f size = box.getMax() - origin;
  int s = 0;
  for (int i = 1; i < 3; i++) if (size[i] > size[s]) s = i;
  int t = s == 0 ? 1 : 0;
  for (int i = t + 1; i < 3; i++) if (i != s && size[i] > size[t]) t = i;

  const float scale = size[s] > 0.0f ? 1.0f / size[s] : 1.0f;
  this->texcoords.resize(this->coords.size());
  for (size_t i = 0; i < this->coords.size(); i++) {
    const SbVec3f v = (this->coords[i] - origin) * scale;
    this->texcoords[i].setValue(v[s], v[t]);
  }
}

void
SoX3DMesh::extendBox(SbBox3f & box) const
{
  for (size_t i = 0; i < this->corners.size(); i++) {
    box.extendBy(this->coords[this->corners[i].coord]);
  }
}

void
SoX3DPolylines::begin(const SoX3DMesh::Source & sourcearg)
{
  this->source = sourcearg;
  this->badindex = FALSE;
  this->coords.assign(sourcearg.coords, sourcearg.coords + sourcearg.numcoords);
  this->vertices.clear();
  this->ends.clear();
}

void
SoX3DPolylines::add(const Vertex * linevertices, const int num)
{
  // Lines which are left out are still counted, to keep the line numbers.
  SbBool ok = TRUE;
  for (int i = 0; i < num && ok; i++) {
    ok = is_valid(linevertices[i].coord, this->source.numcoords);
  }
  if (!ok && !this->badindex) {
    post_bad_index("coordinate");
    this->badindex = TRUE;
  }
  for (int i = 0; i < num && ok; i++) {
    Vertex vertex = linevertices[i];
    if (!is_valid(vertex.color, this->source.numcolors)) {
      if (this->source.numcolors && !this->badindex) {
        post_bad_index("color");
        this->badindex = TRUE;
      }
      vertex.color = 0;
    }
    this->vertices.push_back(vertex);
  }
  this->ends.push_back(int(this->vertices.size()));
}

void
SoX3DPolylines::extendBox(SbBox3f & box) const
{
  for (size_t i = 0; i < this->vertices.size(); i++) {
    box.extendBy(this->coords[this->vertices[i].coord]);
  }
}

#endif // HAVE_X3D
