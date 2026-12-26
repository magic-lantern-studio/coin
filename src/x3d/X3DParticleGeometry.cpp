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

#include "x3d/SoX3DParticleGeometryP.h"

#include <algorithm>
#include <map>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DColor.h>
#include <Inventor/X3Dnodes/SoX3DColorRGBA.h>
#include <Inventor/X3Dnodes/SoX3DText.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/bundles/SoMaterialBundle.h>
#include <Inventor/bundles/SoTextureCoordinateBundle.h>
#include <Inventor/caches/SoBoundingBoxCache.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/details/SoLineDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/elements/SoViewportRegionElement.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "coindefs.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DHSVP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DParticleGeometry);

void
SoX3DParticleGeometry::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DParticleGeometry);
}

SoX3DParticleGeometry::SoX3DParticleGeometry(void)
  : children(NULL), type(QUAD), transparent(FALSE), ramp(FALSE)
{
  this->children = new SoChildList(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DParticleGeometry);
}

SoX3DParticleGeometry::~SoX3DParticleGeometry()
{
  delete this->children;
}

void
SoX3DParticleGeometry::updateChildren(void)
{
  this->childlist.invalidate();
  this->childlist.update(*this->children, this->system.geometries);
}

// The last key which is not after the time, or -1.
static int
find_key(const float * keys, const int num, const float time)
{
  return int(std::upper_bound(keys, keys + num, time) - keys) - 1;
}

void
SoX3DParticleGeometry::update(const Type newtype, SoNode * colorramp, const SoMFFloat & colorkey, SoNode * texcoordramp, const SoMFFloat & texcoordkey)
{
  this->type = newtype;
  this->updateChildren();
  const std::vector<SoX3DParticle> & particles = this->system.particles;

  // Colors.
  const SoMFColor * rgb = colorramp && colorramp->isOfType(SoX3DColor::getClassTypeId()) ? &static_cast<SoX3DColor *>(colorramp)->color : NULL;
  const SoMFColorRGBA * rgba = colorramp && colorramp->isOfType(SoX3DColorRGBA::getClassTypeId()) ? &static_cast<SoX3DColorRGBA *>(colorramp)->color : NULL;
  int num = SbMin(colorkey.getNum(), rgb ? rgb->getNum() : (rgba ? rgba->getNum() : 0));
  this->colors.resize(num ? particles.size() : 0);
  this->transparent = FALSE;
  const float * keys = num ? colorkey.getValues(0) : NULL;
  const auto getColor = [&](const int i, float & alpha) {
    alpha = rgba ? (*rgba)[i][3] : 1.0f;
    return rgba ? SbColor((*rgba)[i][0], (*rgba)[i][1], (*rgba)[i][2]) : (*rgb)[i];
  };
  for (size_t i = 0; i < this->colors.size(); i++) {
    const float age = particles[i].age;
    const int key = find_key(keys, num, age);
    float alpha, nextalpha;
    SbColor color = getColor(SbMax(key, 0), alpha);
    if (key >= 0 && key + 1 < num && keys[key + 1] > keys[key]) {
      const float weight = (age - keys[key]) / (keys[key + 1] - keys[key]);
      const SbColor next = getColor(key + 1, nextalpha);
      if (weight > 0.0f) color = so_x3d_interpolate_hsv(color, next, weight);
      alpha += (nextalpha - alpha) * weight;
    }
    this->colors[i] = color.getPackedValue(1.0f - SbClamp(alpha, 0.0f, 1.0f));
    if ((this->colors[i] & 0xff) != 0xff) this->transparent = TRUE;
  }

  // Texture coordinates. Without a ramp, each particle has the whole texture.
  const int each = this->type == LINE ? 2 : 4;
  const SoMFVec2f * points = texcoordramp && texcoordramp->isOfType(SoX3DTextureCoordinate::getClassTypeId()) &&
    (this->type == LINE || this->type == QUAD || this->type == TRIANGLE) ? &static_cast<SoX3DTextureCoordinate *>(texcoordramp)->point : NULL;
  num = points ? SbMin(points->getNum() / each, texcoordkey.getNum()) : 0;
  this->ramp = num > 0;
  this->stages.assign(particles.size(), 0);
  if (this->ramp) {
    this->texcoords.assign(points->getValues(0), points->getValues(0) + num * each);
    for (size_t i = 0; i < particles.size(); i++) {
      this->stages[i] = SbMax(find_key(texcoordkey.getValues(0), num, particles[i].age), 0) * each;
    }
  }
  else {
    static const SbVec2f whole[] = { SbVec2f(0.0f, 0.0f), SbVec2f(1.0f, 0.0f), SbVec2f(1.0f, 1.0f), SbVec2f(0.0f, 1.0f) };
    this->texcoords.assign(whole, whole + 4);
  }
}

// Sprites are parallel to the screen.
SoX3DParticleGeometry::Axes
SoX3DParticleGeometry::getAxes(SoState * state) const
{
  Axes axes = { SbVec3f(1.0f, 0.0f, 0.0f), SbVec3f(0.0f, 1.0f, 0.0f) };
  if (this->type != SPRITE || !state->isElementEnabled(SoViewingMatrixElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return axes;
  SbMatrix matrix = SoModelMatrixElement::get(state);
  matrix.multRight(SoViewingMatrixElement::get(state));
  if (matrix.det3() == 0.0f) return axes;
  matrix = matrix.inverse();
  Axes result;
  matrix.multDirMatrix(axes.right, result.right);
  matrix.multDirMatrix(axes.up, result.up);
  const float width = result.right.length(), height = result.up.length();
  if (!(width > 0.0f) || !(height > 0.0f)) return axes;
  result.right /= width;
  result.up /= height;
  return result;
}

// Counterclockwise, from the lower left one.
void
SoX3DParticleGeometry::getCorners(const SoX3DParticle & particle, const Axes & axes, SbVec3f corners[4])
{
  const SbVec3f x = axes.right * (particle.size[0] * 0.5f), y = axes.up * (particle.size[1] * 0.5f);
  corners[0] = particle.position - x - y;
  corners[1] = particle.position + x - y;
  corners[2] = particle.position + x + y;
  corners[3] = particle.position - x + y;
}

// The first one is where it came from. A particle which does not move has no line.
SbBool
SoX3DParticleGeometry::getEnds(const SoX3DParticle & particle, SbVec3f ends[2])
{
  const float speed = particle.velocity.length();
  if (!(speed > 0.0f)) return FALSE;
  const SbVec3f half = particle.velocity * (particle.size[1] * 0.5f / speed);
  ends[0] = particle.position - half;
  ends[1] = particle.position + half;
  return TRUE;
}

// Sets everything except the shape hints. Returns whether the colors are used.
SbBool
SoX3DParticleGeometry::setupState(SoAction * action)
{
  static const SbColor black(0.0f, 0.0f, 0.0f);
  SoState * state = action->getState();
  if (!this->hasFaces() && !this->ramp && state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) {
    SoMultiTextureEnabledElement::disableAll(state);
  }
  if (this->type != GEOMETRY) this->setupTextureCoordinates(action);
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex())) return FALSE;

  const SbBool usecolors = !this->colors.empty() && SoX3DTextureUnits::useColors(action);
  if (usecolors) {
    SoLazyElement::setPacked(state, this, int(this->colors.size()), &this->colors[0], this->transparent);
  }
  else if (!this->hasFaces() && SoLazyElement::getLightModel(state) != SoLazyElement::BASE_COLOR) {
    // Only leaves the emissive color, as for other lines.
    SoLazyElement::setAmbient(state, &black);
    SoLazyElement::setSpecular(state, &black);
    if (!SoOverrideElement::getDiffuseColorOverride(state)) SoLazyElement::setDiffuse(state, this, 1, &black, this->packer.get());
  }
  return usecolors;
}

void
SoX3DParticleGeometry::setupTextureCoordinates(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureCoordinateElement::getClassStackIndex())) return;
  const int last = SoX3DTextureUnits::getLast(state);
  for (int unit = 0; unit <= last; unit++) {
    if (SoX3DTextureUnits::is3D(state, unit)) {
      this->setupTexture3(action, unit, FALSE); // two dimensions are not enough
      continue;
    }
    if (action->isOfType(SoGLRenderAction::getClassTypeId())) SoGLMultiTextureCoordinateElement::setTexGen(state, this, unit, NULL);
    SoMultiTextureCoordinateElement::set2(state, this, unit, int(this->texcoords.size()), &this->texcoords[0]);
  }
}

// Whether the geometry of particles has its own transparency.
SbBool
SoX3DParticleGeometry::isGeometryTransparent(void) const
{
  for (SoNode * node : this->system.geometries) {
    if (!node) continue;
    if (node->isOfType(SoX3DText::getClassTypeId())) return TRUE;
    const SoField * field = node->getField("color");
    if (!field || !field->isOfType(SoSFNode::getClassTypeId())) continue;
    const SoNode * color = static_cast<const SoSFNode *>(field)->getValue();
    if (color && color->isOfType(SoX3DColorRGBA::getClassTypeId())) return TRUE;
  }
  return FALSE;
}

// The farthest one is first, as what is behind a transparent one must be drawn before.
std::vector<int>
SoX3DParticleGeometry::getOrder(SoState * state) const
{
  const std::vector<SoX3DParticle> & particles = this->system.particles;
  SbMatrix matrix = SoModelMatrixElement::get(state);
  matrix.multRight(SoViewingMatrixElement::get(state));
  std::vector<std::pair<float, int> > places(particles.size());
  for (size_t i = 0; i < particles.size(); i++) {
    const SbVec3f & p = particles[i].position;
    const float place = p[0] * matrix[0][2] + p[1] * matrix[1][2] + p[2] * matrix[2][2];
    places[i] = std::make_pair(std::isfinite(place) ? place : 0.0f, int(i));
  }
  std::sort(places.begin(), places.end());
  std::vector<int> order(places.size());
  for (size_t i = 0; i < places.size(); i++) order[i] = places[i].second;
  return order;
}

// Applies the action to the geometry of each particle.
void
SoX3DParticleGeometry::traverseGeometry(SoAction * action, const std::vector<int> & order, const SbBool usecolors)
{
  SoState * state = action->getState();
  const std::vector<SoX3DParticle> & particles = this->system.particles;
  const SbBool matrices = state->isElementEnabled(SoModelMatrixElement::getClassStackIndex());
  for (size_t i = 0; i < particles.size() && !action->hasTerminated(); i++) {
    const int index = order.empty() ? int(i) : order[i];
    SoNode * node = this->system.geometries.empty() ? NULL : this->system.geometries[particles[index].geometry];
    if (!node) continue;
    state->push();
    if (matrices) {
      SoModelMatrixElement::translateBy(state, this, particles[index].position);
      SbDPMatrix offset;
      if (SoX3DGeo::getOffset(node, offset)) SoX3DGeo::apply(state, this, offset);
    }
    if (usecolors) {
      const uint32_t & color = this->colors[index];
      SoLazyElement::setPacked(state, node, 1, &color, (color & 0xff) != 0xff);
    }
    // The path has the node, for the details of picked points.
    const SoAction::PathCode code = action->getCurPathCode();
    action->pushCurPath(particles[index].geometry, node);
    if (action->getCurPathCode() != SoAction::OFF_PATH) action->traverse(node);
    action->popCurPath(code);
    state->pop();
  }
}

// Doc in parent
void
SoX3DParticleGeometry::GLRender(SoGLRenderAction * action)
{
  const std::vector<SoX3DParticle> & particles = this->system.particles;
  SoState * state = action->getState();
  // They are different in the next frame.
  SoGLCacheContextElement::shouldAutoCache(state, SoGLCacheContextElement::DONT_AUTO_CACHE);
  if (particles.empty()) return;

  state->push();
  const SbBool usecolors = this->setupState(action);
  if (this->hasFaces() && this->type != GEOMETRY) this->setupShapeHints(state, TRUE, FALSE);

  SbBool draw;
  if (this->type == GEOMETRY && !usecolors && this->isGeometryTransparent()) {
    // The whole system must be drawn later, instead of each particle.
    static const uint32_t translucent = 0xffffff80;
    state->push();
    SoLazyElement::setPacked(state, this, 1, &translucent, TRUE);
    draw = this->shouldGLRender(action);
    state->pop();
  }
  else draw = this->shouldGLRender(action);

  if (draw) {
    const std::vector<int> order = this->getOrder(state);
    if (this->type == GEOMETRY) this->traverseGeometry(action, order, usecolors);
    else {
      const Axes axes = this->getAxes(state);
      SoMaterialBundle mb(action);
      SoTextureCoordinateBundle tb(action, TRUE);
      const SbBool textures = tb.needCoordinates() && (this->hasFaces() || this->ramp);
      SbVec3f normal = axes.right.cross(axes.up);
      if (normal.length() > 0.0f) normal.normalize();
      mb.sendFirst();
      if (!mb.isColorOnly() || tb.isFunction()) glNormal3fv(normal.getValue());

      glBegin(this->type == POINT ? GL_POINTS : (this->type == LINE ? GL_LINES : GL_TRIANGLES));
      for (const int index : order) {
        const SoX3DParticle & particle = particles[index];
        if (usecolors) mb.send(index, TRUE);
        SbVec3f points[4];
        if (this->type == POINT) glVertex3fv(particle.position.getValue());
        else if (this->type == LINE) {
          if (!getEnds(particle, points)) continue;
          for (int i = 0; i < 2; i++) {
            if (textures) tb.send(this->stages[index] + i, points[i], normal);
            glVertex3fv(points[i].getValue());
          }
        }
        else {
          static const int corners[] = { 0, 1, 2, 0, 2, 3 };
          getCorners(particle, axes, points);
          for (const int corner : corners) {
            if (textures) tb.send(this->stages[index] + corner, points[corner], normal);
            glVertex3fv(points[corner].getValue());
          }
        }
      }
      glEnd();
    }
  }
  state->pop();
}

// Doc in parent
void
SoX3DParticleGeometry::callback(SoCallbackAction * action)
{
  if (this->system.particles.empty()) return;
  SoState * state = action->getState();
  state->push();
  const SbBool usecolors = this->setupState(action);
  if (this->type == GEOMETRY) this->traverseGeometry(action, std::vector<int>(), usecolors);
  else {
    if (this->hasFaces()) this->setupShapeHints(state, TRUE, FALSE);
    inherited::callback(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DParticleGeometry::rayPick(SoRayPickAction * action)
{
  // The others can not be picked, see ISO/IEC 19775-1, 40.2.5.
  if (this->system.particles.empty()) return;
  if (this->type == GEOMETRY) this->traverseGeometry(action, std::vector<int>(), FALSE);
  else if (this->type == QUAD || this->type == TRIANGLE) {
    SoState * state = action->getState();
    state->push();
    this->setupTextureCoordinates(action);
    this->setupShapeHints(state, TRUE, FALSE);
    inherited::rayPick(action);
    state->pop();
  }
}

// Doc in parent
void
SoX3DParticleGeometry::getBoundingBox(SoGetBoundingBoxAction * action)
{
  inherited::getBoundingBox(action);
  if (!this->hasFaces()) SoBoundingBoxCache::setHasLinesOrPoints(action->getState());
}

// Doc in parent
void
SoX3DParticleGeometry::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  const int num = int(this->system.particles.size());
  if (num == 0 || !this->shouldPrimitiveCount(action)) return;
  if (this->type == GEOMETRY) this->traverseGeometry(action, std::vector<int>(), FALSE);
  else if (this->type == POINT) action->addNumPoints(num);
  else if (this->type == LINE) action->addNumLines(num);
  else action->addNumTriangles(num * 2);
}

// Doc in parent
void
SoX3DParticleGeometry::generatePrimitives(SoAction * action)
{
  if (this->type == GEOMETRY) return;
  SoState * state = action->getState();
  const SbBool usecolors = !this->colors.empty() && SoX3DTextureUnits::useColors(action);
  const Axes axes = this->getAxes(state);
  SbVec3f normal = axes.right.cross(axes.up);
  if (normal.length() > 0.0f) normal.normalize();
  SoTextureCoordinateBundle tb(action, FALSE);

  SoPrimitiveVertex vertex;
  SoPointDetail pointdetail;
  SoLineDetail linedetail;
  SoFaceDetail facedetail;
  vertex.setDetail(&pointdetail);
  vertex.setNormal(normal);
  if (this->type == POINT) this->beginShape(action, POINTS);
  else if (this->type == LINE) this->beginShape(action, LINES, &linedetail);
  else this->beginShape(action, TRIANGLES, &facedetail);
  for (size_t i = 0; i < this->system.particles.size(); i++) {
    static const int faces[] = { 0, 1, 2, 0, 2, 3 }, ends[] = { 0, 1 };
    const SoX3DParticle & particle = this->system.particles[i];
    SbVec3f points[4];
    int num = 6;
    if (this->type == POINT) {
      points[0] = particle.position;
      num = 1;
    }
    else if (this->type == LINE) {
      if (!getEnds(particle, points)) continue;
      num = 2;
    }
    else getCorners(particle, axes, points);
    pointdetail.setCoordinateIndex(int(i));
    pointdetail.setMaterialIndex(int(i));
    linedetail.setLineIndex(int(i));
    facedetail.setFaceIndex(int(i));
    vertex.setMaterialIndex(usecolors ? int(i) : 0);
    for (int j = 0; j < num; j++) {
      const int corner = num == 6 ? faces[j] : ends[j];
      vertex.setPoint(points[corner]);
      if (this->hasFaces() || this->ramp) {
        const int index = this->stages[i] + corner;
        pointdetail.setTextureCoordIndex(index);
        if (tb.isFunction() && tb.needCoordinates()) vertex.setTextureCoords(tb.get(points[corner], normal));
        else vertex.setTextureCoords(this->texcoords[index]);
      }
      this->shapeVertex(&vertex);
    }
  }
  this->endShape();
}

// Doc in parent
void
SoX3DParticleGeometry::computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center)
{
  std::map<int, SbBox3f> boxes; // of the geometry nodes
  Axes axes = { SbVec3f(1.0f, 0.0f, 0.0f), SbVec3f(0.0f, 1.0f, 0.0f) };
  for (const SoX3DParticle & particle : this->system.particles) {
    SbVec3f points[4];
    int num = 0;
    switch (this->type) {
    case POINT:
      points[num++] = particle.position;
      break;
    case LINE:
      if (getEnds(particle, points)) num = 2;
      break;
    case QUAD:
    case TRIANGLE:
      getCorners(particle, axes, points);
      num = 4;
      break;
    case SPRITE: {
      // It can be turned in any direction.
      const float size = particle.size.length() * 0.5f;
      points[num++] = particle.position - SbVec3f(size, size, size);
      points[num++] = particle.position + SbVec3f(size, size, size);
      break;
    }
    case GEOMETRY: {
      const auto entry = boxes.insert(std::make_pair(particle.geometry, SbBox3f()));
      SbBox3f & shape = entry.first->second;
      SoNode * node = this->system.geometries.empty() ? NULL : this->system.geometries[particle.geometry];
      if (entry.second && node) {
        SoState * state = action->getState();
        SoGetBoundingBoxAction boxaction(state->isElementEnabled(SoViewportRegionElement::getClassStackIndex()) ?
                                         SoViewportRegionElement::get(state) : SbViewportRegion(100, 100));
        boxaction.apply(node);
        shape = boxaction.getBoundingBox();
        SbDPMatrix offset;
        if (!shape.isEmpty() && SoX3DGeo::getOffset(node, offset)) shape.transform(SoX3DGeo::toFloat(offset));
      }
      if (shape.isEmpty()) break;
      points[num++] = particle.position + shape.getMin();
      points[num++] = particle.position + shape.getMax();
      break;
    }
    }
    for (int i = 0; i < num; i++) box.extendBy(points[i]);
  }
  if (!box.isEmpty()) center = box.getCenter();
}

#endif // HAVE_X3D
