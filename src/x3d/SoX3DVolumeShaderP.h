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

#ifndef COIN_SOX3DVOLUMESHADERP_H
#define COIN_SOX3DVOLUMESHADERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <string>
#include <vector>

#include <Inventor/SbBasic.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec3f.h>

#include "x3d/SoX3DGLSLProgramP.h"
#include "x3d/SoX3DVolumeTexturesP.h"

class SbColor4f;
class SoGLRenderAction;
class SoNode;

// The shader which draws a volume. The nodes with the data and those with the styles
// add their part of the source code when it is drawn. Values of fields which are only
// numbers are uniform variables, so the code is only compiled again for other nodes.
//
// The code of a style has the color and opacity in "vec4 c", and changes them. "Voxel v"
// has more about the voxel:
//   vec3 t         texture coordinates
//   vec3 position  in the coordinate system of the node
//   vec3 viewer    direction to the viewer
//   vec4 data      what is in the texture
//   vec3 normal    unit vector to where the values are smaller, or 0 0 0
//   float slope    difference to the next voxel
class SoX3DVolumeShader {
public:
  SoX3DVolumeShader(const SbVec3f & dimensions);

  // ---- for the nodes with the data
  // Returns FALSE if the node has no image. Then nothing is drawn.
  SbBool setVoxels(SoNode * voxels);
  SbBool isReady(void) const { return !this->volumes.empty(); }
  SbVec3s getSize(void) const { return this->volumes[0].size; }
  // Adds to the code which has to return the color of "Voxel v".
  void addCode(const std::string & code) { this->shade += code; }
  // Returns the code which applies a style to a voxel, and returns its color. The style
  // can be NULL.
  std::string getStyle(SoNode * style);
  // Only surfaces are drawn. They have a first value, and more in the same distances if
  // the step is not 0. The styles are numbers for which "int surface" is compared.
  void setSurfaces(const std::vector<float> & values, const std::vector<int> & styles, const float tolerance, SoNode * gradients);

  // ---- for the styles
  void add(const std::string & code) { this->code += code; }
  // Applies a composable style to "c", which can be one for another volume.
  void addStyle(SoNode * style);
  // Returns the name of a variable.
  std::string addNumber(const float value);
  std::string addColor(const SbColor4f & color);
  std::string addColors(const std::vector<SbColor4f> & colors);
  // Returns the name of a sampler, or an empty string if there is no image.
  std::string addTexture(SoNode * node, int & numcomponents, std::string & size, const SbBool nearest = FALSE);
  // Returns the normal of a voxel, which can be from a node with normals.
  std::string getNormal(SoNode * surfacenormals);
  // Has the slope and the normal in the voxel.
  void needGradient(void) { this->volumes[this->current].gradient = TRUE; }
  // The functions for lights can be used.
  void needLights(void) { this->lights = TRUE; }
  // Has values which are 0 also drawn.
  void needAll(void) { this->all = TRUE; }
  // The number of components of the current volume.
  int getNumComponents(void) const { return this->volumes[this->current].numcomponents; }
  // The function for the first color of the current volume.
  std::string getFirstColor(void) const { return "first" + std::to_string(this->current); }
  // Adds code for another volume, and returns the name of the function which has it. The
  // function has "Voxel v" of the current volume. It returns an empty string if there is
  // no image.
  std::string addVolume(SoNode * voxels, SoNode * style);

  // ---- drawing
  struct Renderer {
    Renderer(void) : numerrors(0) { }
    SoX3DVolumeTextures textures;
    SoX3DGLSLProgram program;
    std::string source;
    int numerrors;
  };
  void render(SoGLRenderAction * action, SoNode * node, Renderer & renderer);

private:
  struct Uniform {
    std::string name;
    int width; // 0 is an integer
    std::vector<float> values;
  };
  struct Texture {
    std::string name;
    SoNode * node;
    SbBool nearest;
  };
  struct Volume {
    std::string sampler;
    int numcomponents;
    SbVec3s size;
    SbBool gradient;
  };

  void set(const std::string & name, const int width, const float * values, const size_t num = 1);
  void setWhole(const std::string & name, const int value);
  std::string getName(const char * prefix) { return prefix + std::to_string(this->numnames++); }
  int makeVolume(SoNode * voxels);
  std::string makeFunction(SoNode * style);
  std::string getProjection(SoNode * style);
  std::string getVolumeCode(const int index) const;
  std::string getSource(const int fog, const SbBool usedepth) const;
  int getNumFlat(void) const;

  const SbVec3f dimensions;
  std::vector<Uniform> uniforms;
  std::vector<Texture> textures;
  std::vector<Volume> volumes;
  std::string functions, code, shade, globals, last;
  std::string surfacegradients;
  int numsurfaces; // -1 if there are no surfaces
  int current, depth, numnames;
  SbBool lights, all;
};

#endif // !COIN_SOX3DVOLUMESHADERP_H
