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

#ifndef COIN_SOX3DMESHP_H
#define COIN_SOX3DMESHP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>

class SbBox3f;
class SoNode;

// Triangles made from the fields of a composed geometry node. All indices are
// checked when the mesh is built, so it can be used without further checks
// whatever the scene contains.
class SoX3DMesh {
public:
  struct Corner {
    int coord;
    int color;
    int normal;
    int texcoord;
  };

  // How many values the property nodes have. The mesh must be rebuilt when
  // this changes.
  struct Source {
    Source(void);
    Source(SoNode * coord, SoNode * color, SoNode * normal, SoNode * texcoord);
    bool operator==(const Source & other) const;
    const SbVec3f * coords;
    const SbVec3f * normals;
    int numcoords;
    int numcolors;
    int numnormals;
    int numtexcoords;
  };

  void begin(const Source & source, const SbBool ccw);
  // Adds a face with \a num corners. Color, normal and texture coordinate
  // indices are only used if there are such nodes. If \a convexface is TRUE,
  // this is known about the face also if it is not for all of them.
  void addFace(const Corner * corners, const int num, const SbBool convexface = FALSE);
  // Adds a triangle where all the properties use the same index.
  void addTriangle(const int a, const int b, const int c);
  // The same for a quadrilateral, which does not have to be convex.
  void addQuad(const int a, const int b, const int c, const int d);
  void end(const SbBool normalpervertex, const float creaseangle, const SbBool convex);

  int getNumTriangles(void) const { return int(this->faces.size()); }
  void extendBox(SbBox3f & box) const;

  Source source;
  std::vector<SbVec3f> coords;
  std::vector<SbVec3f> normals;
  std::vector<Corner> corners; // three for each triangle
  std::vector<int> faces;      // the face each triangle belongs to
  std::vector<SbVec2f> texcoords; // default ones for the coordinates, if none are given

private:
  void generateNormals(const SbBool pervertex, const float creaseangle);
  void triangulate(const SbBool convex);
  void generateTextureCoordinates(void);

  SbBool ccw;
  SbBool badindex;
  int numfaces;
  std::vector<Corner> polygons; // all corners of all faces
  std::vector<int> starts;      // the first corner of each face, and the end
  std::vector<int> polygonfaces;
  std::vector<char> polygonconvex;
};

// The same for lines and points.
class SoX3DPolylines {
public:
  struct Vertex {
    int coord;
    int color;
  };

  void begin(const SoX3DMesh::Source & source);
  void add(const Vertex * vertices, const int num);
  void extendBox(SbBox3f & box) const;

  int getNumLines(void) const { return int(this->ends.size()); }

  SoX3DMesh::Source source;
  std::vector<SbVec3f> coords;
  std::vector<Vertex> vertices;
  std::vector<int> ends; // one past the last vertex of each line

private:
  SbBool badindex;
};

#endif // !COIN_SOX3DMESHP_H
