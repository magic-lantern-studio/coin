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

/*!
  \class SoX3DTextureCoordinateGenerator SoX3DTextureCoordinateGenerator.h Inventor/X3Dnodes/SoX3DTextureCoordinateGenerator.h
  \brief The SoX3DTextureCoordinateGenerator class is the X3D TextureCoordinateGenerator node.

  \ingroup coin_X3Dnodes

  Computes texture coordinates from the points and normals of the geometry. See
  ISO/IEC 19775-1, 18.4.8.
*/

/*!
  \var SoSFNode SoX3DTextureCoordinateGenerator::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DTextureCoordinateGenerator::mode
  "SPHERE", "CAMERASPACENORMAL", "CAMERASPACEPOSITION",
  "CAMERASPACEREFLECTIONVECTOR", "SPHERE-LOCAL", "COORD", "COORD-EYE", "NOISE",
  "NOISE-EYE", "SPHERE-REFLECT" or "SPHERE-REFLECT-LOCAL".
*/

/*!
  \var SoMFFloat SoX3DTextureCoordinateGenerator::parameter
  Scale and translation for noise. For "SPHERE-REFLECT" and
  "SPHERE-REFLECT-LOCAL", the index of refraction, and for the latter also the
  position of the eye.
*/

#include <Inventor/X3Dnodes/SoX3DTextureCoordinateGenerator.h>

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec4f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPerThreadP.h"
#include "x3d/SoX3DTextureUnitsP.h"

// Solid noise as described by Ken Perlin, with a hash function instead of a
// permutation table. The result is between -1 and 1.
static float
gradient(const int x, const int y, const int z, const SbVec3f & d)
{
  uint32_t hash = (uint32_t(x) * 73856093u) ^ (uint32_t(y) * 19349663u) ^ (uint32_t(z) * 83492791u);
  hash ^= hash >> 13;
  hash *= 0x5bd1e995u;
  hash ^= hash >> 15;
  hash &= 15;
  const float u = hash < 8 ? d[0] : d[1];
  const float v = hash < 4 ? d[1] : (hash == 12 || hash == 14 ? d[0] : d[2]);
  return ((hash & 1) ? -u : u) + ((hash & 2) ? -v : v);
}

static float
noise(const SbVec3f & point)
{
  int cell[3];
  SbVec3f d, fade;
  for (int i = 0; i < 3; i++) {
    const float whole = std::floor(point[i]);
    if (!(std::fabs(whole) < 1e9f)) return 0.0f; // also if it is not a number
    cell[i] = int(whole);
    d[i] = point[i] - whole;
    fade[i] = d[i] * d[i] * d[i] * (d[i] * (d[i] * 6.0f - 15.0f) + 10.0f);
  }
  float sum = 0.0f;
  for (int i = 0; i < 8; i++) {
    const int x = i & 1, y = (i >> 1) & 1, z = i >> 2;
    const float weight = (x ? fade[0] : 1.0f - fade[0]) * (y ? fade[1] : 1.0f - fade[1]) *
      (z ? fade[2] : 1.0f - fade[2]);
    sum += weight * gradient(cell[0] + x, cell[1] + y, cell[2] + z,
                             d - SbVec3f(float(x), float(y), float(z)));
  }
  return sum;
}

class SoX3DTextureCoordinateGeneratorP {
public:
  enum Mode {
    SPHERE, CAMERASPACENORMAL, CAMERASPACEPOSITION, CAMERASPACEREFLECTIONVECTOR,
    SPHERE_LOCAL, COORD, COORD_EYE, NOISE, NOISE_EYE, SPHERE_REFLECT, SPHERE_REFLECT_LOCAL,
    NUM_MODES
  };

  // What is needed to compute the coordinates for a shape.
  struct Setup {
    Mode mode;
    SbBool eyespace;
    SbMatrix matrix;
    SbMatrix normalmatrix;
    float parameter[6];
    SbVec4f result;
  };
  SoX3DPerThread<Setup> setup;

  static Mode findMode(const SbString & name);
  static const SbVec4f & generate(void * userdata, const SbVec3f & point, const SbVec3f & normal);
};

SoX3DTextureCoordinateGeneratorP::Mode
SoX3DTextureCoordinateGeneratorP::findMode(const SbString & name)
{
  static const char * names[NUM_MODES] = {
    "SPHERE", "CAMERASPACENORMAL", "CAMERASPACEPOSITION", "CAMERASPACEREFLECTIONVECTOR",
    "SPHERE-LOCAL", "COORD", "COORD-EYE", "NOISE", "NOISE-EYE", "SPHERE-REFLECT",
    "SPHERE-REFLECT-LOCAL"
  };
  for (int i = 0; i < NUM_MODES; i++) if (name == names[i]) return Mode(i);

  static SbBool first = TRUE;
  if (first) {
    first = FALSE;
    SoDebugError::postWarning("SoX3DTextureCoordinateGenerator",
                              "Unknown mode \"%s\", using \"SPHERE\".", name.getString());
  }
  return SPHERE;
}

// Reflects the direction towards a point, or refracts it if there is an index
// of refraction.
static SbVec3f
reflect(const SbVec3f & direction, const SbVec3f & normal, const float index)
{
  const float d = direction.dot(normal);
  if (index > 0.0f) {
    const float ratio = 1.0f / index;
    const float k = 1.0f - ratio * ratio * (1.0f - d * d);
    if (k >= 0.0f) return direction * ratio - normal * (ratio * d + std::sqrt(k));
  }
  return direction - normal * (2.0f * d);
}

const SbVec4f &
SoX3DTextureCoordinateGeneratorP::generate(void * userdata, const SbVec3f & point,
                                           const SbVec3f & normal)
{
  Setup * setup = static_cast<Setup *>(userdata);
  const float * parameter = setup->parameter;
  SbVec3f p = point;
  SbVec3f n = normal;
  if (setup->eyespace) {
    setup->matrix.multVecMatrix(point, p);
    setup->normalmatrix.multDirMatrix(normal, n);
  }
  (void) n.normalize();

  SbVec3f result;
  switch (setup->mode) {
  case SPHERE:
  case SPHERE_LOCAL:
    result.setValue(n[0] * 0.5f + 0.5f, n[1] * 0.5f + 0.5f, 0.0f);
    break;
  case CAMERASPACENORMAL:
    result = n;
    break;
  case NOISE:
  case NOISE_EYE:
    for (int i = 0; i < 3; i++) p[i] = p[i] * parameter[i] + parameter[i + 3];
    result.setValue(noise(p), noise(p + SbVec3f(171.0f, 171.0f, 171.0f)),
                    noise(p + SbVec3f(363.0f, 363.0f, 363.0f)));
    break;
  case CAMERASPACEREFLECTIONVECTOR:
  case SPHERE_REFLECT:
  case SPHERE_REFLECT_LOCAL:
    if (setup->mode == SPHERE_REFLECT_LOCAL) {
      p -= SbVec3f(parameter[1], parameter[2], parameter[3]);
    }
    (void) p.normalize();
    result = reflect(p, n, setup->mode == CAMERASPACEREFLECTIONVECTOR ? 0.0f : parameter[0]);
    break;
  default: // the point itself
    result = p;
    break;
  }
  setup->result.setValue(result[0], result[1], result[2], 1.0f);
  return setup->result;
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DTextureCoordinateGenerator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureCoordinateGenerator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureCoordinateGenerator);
}

/*!
  Constructor.
*/
SoX3DTextureCoordinateGenerator::SoX3DTextureCoordinateGenerator(void)
{
  PRIVATE(this) = new SoX3DTextureCoordinateGeneratorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureCoordinateGenerator);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureCoordinateGenerator();
}

/*!
  Destructor.
*/
SoX3DTextureCoordinateGenerator::~SoX3DTextureCoordinateGenerator()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DTextureCoordinateGenerator::doAction(SoAction * action)
{
  typedef SoX3DTextureCoordinateGeneratorP Generator;

  SoState * state = action->getState();
  Generator::Setup * setup = PRIVATE(this)->setup.get();
  setup->mode = Generator::findMode(this->mode.getValue());

  const SbBool isnoise = setup->mode == Generator::NOISE || setup->mode == Generator::NOISE_EYE;
  for (int i = 0; i < 6; i++) {
    setup->parameter[i] = i < this->parameter.getNum() ? this->parameter[i] :
      (isnoise && i < 3 ? 1.0f : 0.0f);
  }

  setup->eyespace = setup->mode != Generator::SPHERE_LOCAL && setup->mode != Generator::COORD &&
    setup->mode != Generator::NOISE && setup->mode != Generator::SPHERE_REFLECT_LOCAL;
  if (setup->eyespace) {
    // Reading the elements also makes render caches depend on them.
    setup->matrix = SoModelMatrixElement::get(state);
    if (state->isElementEnabled(SoViewingMatrixElement::getClassStackIndex())) {
      setup->matrix.multRight(SoViewingMatrixElement::get(state));
    }
    setup->normalmatrix = setup->matrix.det3() != 0.0f ?
      setup->matrix.inverse().transpose() : setup->matrix;
  }

  const int unit = SoX3DTextureUnits::get(state);
  if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
    SoGLMultiTextureCoordinateElement::setTexGen(state, this, unit, NULL, NULL,
                                                 Generator::generate, setup);
  }
  else {
    SoMultiTextureCoordinateElement::setFunction(state, this, unit, Generator::generate, setup);
  }
}

// Doc in parent
void
SoX3DTextureCoordinateGenerator::GLRender(SoGLRenderAction * action)
{
  SoX3DTextureCoordinateGenerator::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinateGenerator::callback(SoCallbackAction * action)
{
  SoX3DTextureCoordinateGenerator::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinateGenerator::pick(SoPickAction * action)
{
  SoX3DTextureCoordinateGenerator::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
