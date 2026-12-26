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

// Tests for the X3D nodes, fields and type information. Usage: CoinX3DTest <case>

#ifdef _WIN32
// Otherwise, the headers of Windows have macros with the names min and max.
#ifndef NOMINMAX
#define NOMINMAX
#endif // !NOMINMAX
#endif // _WIN32

#include <algorithm>
#include <array>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <stdexcept>
#include <functional>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#if defined(HAVE_X3D_DIS) && !defined(_WIN32)
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif // HAVE_X3D_DIS && !_WIN32
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/events/SoKeyboardEvent.h>
#include <Inventor/events/SoLocation2Event.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/SoOffscreenRenderer.h>
#include <Inventor/SoOutput.h>
#include <Inventor/SoPath.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/actions/SoWriteAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoLineWidthElement.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoMultiTextureImageElement.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>
#include <Inventor/elements/SoSoundElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/errors/SoReadError.h>
#include <Inventor/details/SoTextDetail.h>
#include <Inventor/sensors/SoSensorManager.h>
#include <Inventor/system/gl.h>
#include <Inventor/SbTime.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/misc/SoAudioDevice.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/nodes/SoCone.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoCylinder.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoEnvironment.h>
#include <Inventor/nodes/SoInfo.h>
#include <Inventor/nodes/SoMaterial.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoFragmentShader.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoShaderProgram.h>
#include <Inventor/nodes/SoSphere.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/nodes/SoTexture2.h>
#include <Inventor/nodes/SoTextureCoordinate2.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoTranslation.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoNodeSensor.h>

#include <Inventor/C/tidbits.h>
#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>
#include <Inventor/X3Dnodes/SoX3DAudioData.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DMovieDecoder.h>
#include <Inventor/X3Dnodes/SoX3DBrowser.h>
#include <Inventor/X3Dnodes/SoX3DNodes.h>
#include <Inventor/X3Dnodes/SoX3DScriptEngine.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/X3Dnodes/SoToX3DAction.h>
#include <Inventor/X3Dnodes/SoX3DWriteAction.h>

#ifdef _WIN32
#include "WindowRenderer.h"
#define SoOffscreenRenderer WindowRenderer
// Macros from the headers of Windows.
#undef near
#undef far
#undef small
#include <direct.h>
#define RMDIR _rmdir
#else // !_WIN32
#include <sys/stat.h>
#include <unistd.h>
#define RMDIR rmdir
#endif // !_WIN32

namespace {

// Also makes the directories which it is in. It can exist already.
bool
makeDirectory(const std::string & name)
{
  const size_t slash = name.rfind('/');
  if (slash != std::string::npos && !makeDirectory(name.substr(0, slash))) return false;
#ifdef _WIN32
  return _mkdir(name.c_str()) == 0 || errno == EEXIST;
#else // !_WIN32
  return mkdir(name.c_str(), 0777) == 0 || errno == EEXIST;
#endif // !_WIN32
}

struct Skip { };

void check(bool ok, const std::string & what)
{
  if (!ok) throw std::runtime_error(what);
}

bool near(const SbVec3f & a, const SbVec3f & b) { return (a - b).length() < 1e-4f; }

// *************************************************************************

void testTypeInfo()
{
  check(SoX3DTypeInfo::getNumNodes() == 233, "number of node types");
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) {
    const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::getNode(i);
    check(SoX3DTypeInfo::find(info->name) == info, std::string("find ") + info->name);
    check(info->conformsTo("X3DNode"), std::string("X3DNode ") + info->name);
    check(info->findField("metadata") != NULL, std::string("metadata ") + info->name);
  }
  check(!SoX3DTypeInfo::find("NoSuchNode") && !SoX3DTypeInfo::find(""), "unknown name");

  // Several abstract types for one node.
  const SoX3DTypeInfo::NodeInfo * anchor = SoX3DTypeInfo::find("Anchor");
  check(anchor->conformsTo("X3DGroupingNode") && anchor->conformsTo("X3DUrlObject") &&
        anchor->conformsTo("X3DBoundedObject") && !anchor->conformsTo("X3DGeometryNode"),
        "Anchor types");
  check(!strcmp(anchor->component, "Networking") && anchor->level == 2 &&
        !strcmp(anchor->containerfield, "children"), "Anchor component");

  // Places where the object model is corrected from the ISO text.
  const SoX3DTypeInfo::FieldInfo * f = SoX3DTypeInfo::find("Extrusion")->findField("creaseAngle");
  check(!strcmp(f->type, "SFFloat") && f->access == SoX3DTypeInfo::INITIALIZE_ONLY, "creaseAngle");
  f = SoX3DTypeInfo::find("FontStyle")->findField("style");
  check(f && !strcmp(f->defaultvalue, "PLAIN"), "FontStyle.style");

  f = SoX3DTypeInfo::find("Material")->findField("transparency");
  check(!strcmp(f->minvalue, "0") && !strcmp(f->maxvalue, "1") &&
        !f->minexclusive && !f->maxexclusive, "range");

  const SoType box = SoX3DBox::getClassTypeId();
  check(SoX3DTypeInfo::find(box) == SoX3DTypeInfo::find("Box"), "find by type");
  check(SoX3DTypeInfo::conformsTo(box, "X3DGeometryNode"), "conforms by type");
  check(!SoX3DTypeInfo::conformsTo(SoCube::getClassTypeId(), "X3DNode"), "non-X3D type");
}

// Every implemented node must have exactly the fields of the specification,
// apart from the caching fields inherited from SoSeparator.
void testNodes()
{
  SoTypeList types;
  SoType::getAllDerivedFrom(SoNode::getClassTypeId(), types);
  int tested = 0;
  for (int i = 0; i < types.getLength(); i++) {
    const std::string name = types[i].getName().getString();
    if (name.compare(0, 3, "X3D") != 0 || !types[i].canCreateInstance()) continue;
    if (name == "X3DScene" || name == "X3DCamera" || name == "X3DParticleGeometry") continue; // not of the standard
    const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(name.c_str() + 3);
    check(info != NULL, name + " is not an X3D node");
    tested++;

    SoNode * node = static_cast<SoNode *>(types[i].createInstance());
    node->ref();
    for (int j = 0; j < info->numfields; j++) {
      const SoX3DTypeInfo::FieldInfo & spec = info->fields[j];
      const std::string label = name + "." + spec.name;
      SoField * field = node->getField(spec.name);
      check(field != NULL, label + " is missing");
      const std::string type = !strcmp(spec.type, "SFMatrix4f") ? "SFMatrix" :
        !strcmp(spec.type, "MFMatrix4f") ? "MFMatrix" : spec.type;
      check(type == field->getTypeId().getName().getString(), label + " has the wrong type");
      static const int fieldtypes[] = {
        SoField::NORMAL_FIELD, SoField::EVENTIN_FIELD,
        SoField::EVENTOUT_FIELD, SoField::EXPOSED_FIELD };
      check(field->getFieldType() == fieldtypes[spec.access], label + " has the wrong access type");
      if (!spec.defaultvalue) {
        // Outputs which have not been sent.
        check(type != "SFBool" || !static_cast<SoSFBool *>(field)->getValue(), label + " is not FALSE");
        check(type != "SFTime" || static_cast<SoSFTime *>(field)->getValue() == SbTime::zero(),
              label + " is not zero");
        check(type != "SFFloat" || static_cast<SoSFFloat *>(field)->getValue() == 0, label + " is not 0");
        continue;
      }
      check(field->isDefault(), label + " is not default");
      if (type == "SFNode") {
        check(static_cast<SoSFNode *>(field)->getValue() == NULL, label + " is not NULL");
        continue;
      }
      std::string text = spec.defaultvalue;
      if (type == "SFString") text = "\"" + text + "\"";
      if (type.compare(0, 2, "MF") == 0) text = "[" + text + "]";
      if (type == "SFBool") text = text == "true" ? "TRUE" : "FALSE";
      SoField * expected = static_cast<SoField *>(field->getTypeId().createInstance());
      check(expected->set(text.c_str()) && expected->isSame(*field), label + " has the wrong default");
      delete expected;
    }

    SoFieldList fields;
    node->getFields(fields);
    const SoNode * separator = new SoSeparator;
    separator->ref();
    for (int j = 0; j < fields.getLength(); j++) {
      SbName fieldname;
      check(node->getFieldName(fields[j], fieldname), "field name");
      check(info->findField(fieldname.getString()) || separator->getField(fieldname),
            name + "." + fieldname.getString() + " is not an X3D field");
    }
    separator->unref();
    node->unref();
  }
  check(tested >= 4, "too few X3D nodes");
}

// *************************************************************************

template <class Field> void
roundTrip(const char * text)
{
  Field field, copy;
  const std::string label = field.getTypeId().getName().getString();
  check(field.set(text), label + " read");
  SbString written;
  field.get(written);
  check(copy.set(written.getString()), label + " reread '" + written.getString() + "'");
  check(field == copy, label + " round trip");
  copy = field;
  check(field.isSame(copy), label + " copy");
}

void testFields()
{
  roundTrip<SoSFMatrix3f>("1 2 3 4 5 6 7 8 9.5");
  roundTrip<SoSFMatrix3d>("1 2 3 4 5 6 7 8 0.1234567890123");
  roundTrip<SoSFMatrix4d>("1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 0.1234567890123");
  roundTrip<SoMFMatrix3f>("[1 2 3 4 5 6 7 8 9, 9 8 7 6 5 4 3 2 1]");
  roundTrip<SoMFMatrix3d>("[1 2 3 4 5 6 7 8 9, 9 8 7 6 5 4 3 2 1]");
  roundTrip<SoMFMatrix4d>("[1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1, 2 0 0 0 0 2 0 0 0 0 2 0 0 0 0 2]");
  roundTrip<SoMFMatrix3f>("[]");
  roundTrip<SoMFImage>("[1 2 3 0xff0000 0x00ff01, 0 0 0, 3 1 1 1 2 3, 1 1 4 0xfedcba98]");

  SoSFMatrix3f m;
  check(m.set("1 2 3 4 5 6 7 8 9") && m.getValue()[1][2] == 6.0f, "row-major order");

  SoMFImage images;
  check(images.set("[1 2 3 0xff0000 0x00ff01]") && images.getNum() == 1, "image");
  SbVec2s size;
  int nc;
  const unsigned char * pixels = images[0].getValue(size, nc);
  check(size == SbVec2s(1, 2) && nc == 3 && pixels[0] == 0xff && pixels[4] == 0xff &&
        pixels[5] == 1, "image content");
}

// *************************************************************************

int numevents;
void countEvent(void *, SoSensor *) { numevents++; }

void testGroup()
{
  SoX3DGroup * group = new SoX3DGroup;
  group->ref();
  SoX3DBox * a = new SoX3DBox, * b = new SoX3DBox, * c = new SoX3DBox;
  group->addChild(a);
  group->addChild(b);
  check(group->children.getNum() == 2 && group->getChildren()->getLength() == 2, "addChild");

  // Paths through unrelated children must survive changes.
  SoPath * path = new SoPath(group);
  path->ref();
  path->append(1);
  check(path->getTail() == b, "path");
  group->insertChild(c, 0);
  check(group->getChildren()->getLength() == 3 && (*group->getChildren())[0] == c &&
        path->getLength() == 2 && path->getTail() == b && path->getIndex(1) == 2,
        "path after insert");
  group->removeChild(a);
  check(group->getChildren()->getLength() == 2 && path->getLength() == 2 &&
        path->getIndex(1) == 1, "path after remove");
  numevents = 0;
  SoNodeSensor sensor(countEvent, NULL);
  sensor.setPriority(0);
  sensor.attach(group);
  b->size.setValue(1, 1, 1);
  check(numevents == 1, "one notification when a child changes");
  sensor.detach();
  group->removeChild(b);
  check(group->getChildren()->getLength() == 1 && path->getLength() == 1, "path is truncated");
  path->unref();

  // Events, which are handled at once.
  a = new SoX3DBox;
  a->ref();
  SoNode * twice[] = { a, c };
  group->addChildren.setValues(0, 2, const_cast<const SoNode **>(twice));
  check(group->getNumChildren() == 2 && group->findChild(a) == 1, "addChildren");
  group->removeChildren.setValue(c);
  check(group->getNumChildren() == 1 && group->getChild(0) == a, "removeChildren");
  // A change of a node which is still in the event is not another event.
  group->addChild(c);
  c->metadata = new SoX3DMetadataFloat;
  check(group->getNumChildren() == 2, "still there after a change");
  group->removeChild(c);

  // NULL is allowed in the field.
  group->children.set1Value(1, static_cast<SoNode *>(NULL));
  check(group->getChildren()->getLength() == 2, "NULL child");
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  bbox.apply(group);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(1, 1, 1)), "bbox with NULL child");

  SoX3DGroup * copy = static_cast<SoX3DGroup *>(group->copy());
  copy->ref();
  check(copy->getNumChildren() == 2 && copy->getChild(0) != a &&
        copy->getChild(0)->isOfType(SoX3DBox::getClassTypeId()) &&
        copy->getChildren()->getLength() == 2 && copy->getChild(1) == NULL, "copy");
  copy->unref();

  group->removeAllChildren();
  check(group->getNumChildren() == 0 && group->getChildren()->getLength() == 0, "removeAllChildren");
  bbox.apply(group);
  check(bbox.getBoundingBox().isEmpty(), "cached bbox after removal");
  a->unref();

  // State is restored after the group.
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoTranslation * translation = new SoTranslation;
  translation->translation.setValue(10, 0, 0);
  group->addChild(translation);
  root->addChild(group);
  root->addChild(new SoX3DBox);
  bbox.apply(root);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(1, 1, 1)), "state is restored");
  root->unref();
  group->unref();
}

std::string write(SoNode * root, SbBool binary, std::vector<char> & buffer)
{
  SoOutput out;
  buffer.assign(1, 0);
  out.setBuffer(malloc(1000), 1000, realloc);
  out.setBinary(binary);
  SoWriteAction action(&out);
  action.apply(root);
  void * data;
  size_t size;
  out.getBuffer(data, size);
  buffer.assign(static_cast<char *>(data), static_cast<char *>(data) + size);
  free(data);
  return std::string(buffer.begin(), buffer.end());
}

void testIO()
{
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor.setValue(1, 0, 0);
  root->addChild(material);
  SoX3DBox * box = new SoX3DBox;
  box->size.setValue(1, 2, 3);
  root->addChild(box);
  SoX3DGroup * inner = new SoX3DGroup;
  inner->addChild(box); // used twice
  root->addChild(inner);
  root->addChild(new SoX3DPositionInterpolator);

  for (int binary = 0; binary < 2; binary++) {
    std::vector<char> buffer;
    const std::string text = write(root, binary, buffer);
    if (!binary) {
      size_t defs = 0;
      for (size_t p = text.find("DEF"); p != std::string::npos; p = text.find("DEF", p + 1)) defs++;
      check(defs == 1 && text.find("USE") != std::string::npos,
            "only the shared node should have a DEF:\n" + text);
    }
    SoInput in;
    in.setBuffer(&buffer[0], buffer.size());
    SoSeparator * scene = SoDB::readAll(&in);
    check(scene != NULL, "read");
    scene->ref();
    // readAll() does not add a root node when there already is a separator.
    check(scene->isOfType(SoX3DGroup::getClassTypeId()), "root type");
    SoX3DGroup * copy = static_cast<SoX3DGroup *>(scene);
    check(copy->getNumChildren() == 4 && copy->getChildren()->getLength() == 4, "children");
    check(static_cast<SoX3DBox *>(copy->getChild(1))->size.getValue() == SbVec3f(1, 2, 3) &&
          static_cast<SoX3DGroup *>(copy->getChild(2))->getChild(0) == copy->getChild(1), "USE");
    scene->unref();
  }
  root->unref();
}

// *************************************************************************

int numtriangles;
void countTriangle(void * counter, SoCallbackAction *, const SoPrimitiveVertex *,
                   const SoPrimitiveVertex *, const SoPrimitiveVertex *)
{
  (*static_cast<int *>(counter))++;
}

void testBox()
{
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DBox * box = new SoX3DBox;
  box->size.setValue(2, 4, 6);
  root->addChild(box);

  const SbViewportRegion viewport(100, 100);
  SoGetBoundingBoxAction bbox(viewport);
  bbox.apply(root);
  check(near(bbox.getBoundingBox().getMin(), SbVec3f(-1, -2, -3)) &&
        near(bbox.getBoundingBox().getMax(), SbVec3f(1, 2, 3)), "bounding box");

  SoRayPickAction pick(viewport);
  pick.setRay(SbVec3f(0.5f, 0.5f, 10), SbVec3f(0, 0, -1));
  pick.apply(root);
  const SoPickedPoint * point = pick.getPickedPoint();
  check(point && near(point->getPoint(), SbVec3f(0.5f, 0.5f, 3)) &&
        near(point->getNormal(), SbVec3f(0, 0, 1)) && point->getPath()->getTail() == box, "pick");
  pick.setRay(SbVec3f(5, 0, 10), SbVec3f(0, 0, -1));
  pick.apply(root);
  check(!pick.getPickedPoint(), "pick outside");

  SoGetPrimitiveCountAction count(viewport);
  count.apply(root);
  check(count.getTriangleCount() == 12, "primitive count");
  SoCallbackAction callback;
  callback.addTriangleCallback(SoX3DBox::getClassTypeId(), countTriangle, &numtriangles);
  callback.apply(root);
  check(numtriangles == 12, "generated triangles");

  SoSearchAction search;
  search.setType(SoX3DGeometryNode::getClassTypeId());
  search.apply(root);
  check(search.getPath() && search.getPath()->getTail() == box, "search");
  root->unref();
}

SoCallbackAction::Response checkMaterial(void *, SoCallbackAction * action, const SoNode *)
{
  SbColor ambient, diffuse, specular, emission;
  float shininess, transparency;
  action->getMaterial(ambient, diffuse, specular, emission, shininess, transparency);
  check(near(diffuse, SbVec3f(1, 0.5f, 0)) && near(ambient, SbVec3f(0.5f, 0.25f, 0)) &&
        near(specular, SbVec3f(0, 0, 1)) && near(emission, SbVec3f(0, 1, 0)), "colors");
  check(std::fabs(shininess - 1) < 1e-4f && std::fabs(transparency - 0.25f) < 0.01f,
        "shininess (clamped) and transparency");
  numtriangles = -1;
  return SoCallbackAction::CONTINUE;
}

void testMaterial()
{
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor.setValue(1, 0.5f, 0);
  material->ambientIntensity.setValue(0.5f);
  material->specularColor.setValue(0, 0, 1);
  material->emissiveColor.setValue(0, 1, 0);
  material->shininess.setValue(3);
  material->transparency.setValue(0.25f);
  root->addChild(material);
  root->addChild(new SoX3DBox);
  SoCallbackAction action;
  action.addPreCallback(SoX3DBox::getClassTypeId(), checkMaterial, NULL);
  action.apply(root);
  check(numtriangles == -1, "callback was called");
  root->unref();
}

void testInterpolator()
{
  SoX3DPositionInterpolator * node = new SoX3DPositionInterpolator;
  node->ref();
  SoFieldSensor sensor(countEvent, NULL);
  sensor.setPriority(0);
  sensor.attach(&node->value_changed);

  node->set_fraction.setValue(0.5f);
  check(numevents == 0, "no event without keys");

  const float keys[] = { 0, 0.5f, 0.5f, 1 };
  const SbVec3f values[] = {
    SbVec3f(0, 0, 0), SbVec3f(1, 0, 0), SbVec3f(0, 10, 0), SbVec3f(0, 20, 0) };
  node->key.setValues(0, 4, keys);
  node->keyValue.setValues(0, 4, values);
  check(numevents == 0, "no event when only keys change");

  const struct { float fraction; SbVec3f value; } expected[] = {
    { -1, SbVec3f(0, 0, 0) }, { 0, SbVec3f(0, 0, 0) }, { 0.25f, SbVec3f(0.5f, 0, 0) },
    { 0.5f, SbVec3f(0, 10, 0) }, { 0.75f, SbVec3f(0, 15, 0) },
    { 1, SbVec3f(0, 20, 0) }, { 2, SbVec3f(0, 20, 0) } };
  for (int i = 0; i < 7; i++) {
    node->set_fraction.setValue(expected[i].fraction);
    check(near(node->value_changed.getValue(), expected[i].value) && numevents == i + 1,
          "value at " + std::to_string(expected[i].fraction));
  }
  node->set_fraction.setValue(2);
  check(numevents == 8, "an event is sent also when the value is the same");

  node->keyValue.setNum(2);
  node->set_fraction.setValue(1);
  check(near(node->value_changed.getValue(), SbVec3f(1, 0, 0)), "more keys than values");

  // Routes, in and out.
  node->keyValue.setValues(0, 4, values);
  SoSFFloat source;
  SoTranslation * target = new SoTranslation;
  target->ref();
  check(node->set_fraction.connectFrom(&source), "connect in");
  SoDB::createRoute(node, "value_changed", target, "translation");
  source.setValue(0.75f);
  check(near(target->translation.getValue(), SbVec3f(0, 15, 0)), "route");

  numevents = 0;
  SoX3DPositionInterpolator * copy = static_cast<SoX3DPositionInterpolator *>(node->copy());
  copy->ref();
  copy->set_fraction.setValue(0.25f);
  check(near(copy->value_changed.getValue(), SbVec3f(0.5f, 0, 0)) && numevents == 0, "copy");
  copy->unref();
  target->unref();
  node->unref();
}

// *************************************************************************

std::string eventText(const SbVec3f & v);

SbVec3f pixel(SoOffscreenRenderer & renderer, int x, int y)
{
  const unsigned char * p = renderer.getBuffer() + 3 * (y * 100 + x);
  return SbVec3f(p[0], p[1], p[2]) / 255.0f;
}

// Animate a box with a material in a group, using only standard nodes for
// the rest of the scene.
void testRender()
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoOrthographicCamera * camera = new SoOrthographicCamera;
  camera->position.setValue(0, 0, 10);
  camera->height.setValue(10);
  camera->nearDistance.setValue(1);
  camera->farDistance.setValue(20);
  root->addChild(camera);
  SoDirectionalLight * light = new SoDirectionalLight;
  root->addChild(light);
  SoX3DGroup * group = new SoX3DGroup;
  root->addChild(group);
  SoTranslation * translation = new SoTranslation;
  group->addChild(translation);
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor.setValue(1, 0, 0);
  material->ambientIntensity.setValue(0);
  group->addChild(material);
  SoX3DBox * box = new SoX3DBox;
  group->addChild(box);
  SoX3DPositionInterpolator * animation = new SoX3DPositionInterpolator;
  group->addChild(animation);
  const float keys[] = { 0, 1 };
  const SbVec3f positions[] = { SbVec3f(-3, 0, 0), SbVec3f(3, 0, 0) };
  animation->key.setValues(0, 2, keys);
  animation->keyValue.setValues(0, 2, positions);
  SoDB::createRoute(animation, "value_changed", translation, "translation");

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  const SbVec3f red(1, 0, 0), black(0, 0, 0);
  for (int frame = 0; frame < 5; frame++) {
    const float fraction = frame * 0.25f;
    animation->set_fraction.setValue(fraction);
    if (!renderer.render(root)) {
      root->unref();
      throw Skip();
    }
    const int x = 50 + int(10 * (6 * fraction - 3));
    check(near(pixel(renderer, x, 50), red), "box is drawn at " + std::to_string(fraction));
    check(near(pixel(renderer, x < 50 ? 95 : 5, 50), black), "background");
  }

  // From the inside, only a box which is not solid can be seen.
  translation->translation.setValue(0, 0, 0);
  camera->position.setValue(0, 0, 0);
  camera->nearDistance.setValue(0.1f);
  check(renderer.render(root) && near(pixel(renderer, 50, 50), black), "solid box from inside");
  box->solid.setValue(FALSE);
  check(renderer.render(root), "render an open box");
  std::string colors;
  for (int x = 42; x <= 58; x += 4) {
    for (int y = 42; y <= 58; y += 4) colors += eventText(pixel(renderer, x, y));
  }
  check(near(pixel(renderer, 50, 50), red), "open box from inside: " + colors);

  // Same image as the Open Inventor equivalent.
  box->solid.setValue(TRUE);
  camera->position.setValue(0, 0, 10);
  camera->nearDistance.setValue(1);
  light->direction.setValue(-1, -2, -3);
  camera->pointAt(SbVec3f(0, 0, 0));
  check(renderer.render(root), "render");
  const std::vector<unsigned char> image(renderer.getBuffer(), renderer.getBuffer() + 30000);
  group->replaceChild(box, new SoCube);
  check(renderer.render(root) &&
        !memcmp(&image[0], renderer.getBuffer(), image.size()), "same image as SoCube");
  root->unref();
}

// *************************************************************************

// The round shapes and Transform must behave like the Open Inventor nodes.
void compareShapes(SoNode * a, SoNode * b, const std::string & label)
{
  SoSeparator * roots[2];
  SbBox3f boxes[2];
  int triangles[2], generated[2] = { 0, 0 };
  SbVec3f points[2];
  bool hit[2];
  for (int i = 0; i < 2; i++) {
    roots[i] = new SoSeparator;
    roots[i]->ref();
    roots[i]->addChild(i ? b : a);
    SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
    bbox.apply(roots[i]);
    boxes[i] = bbox.getBoundingBox();
    SoGetPrimitiveCountAction count;
    count.apply(roots[i]);
    triangles[i] = count.getTriangleCount();
    SoCallbackAction callback;
    callback.addTriangleCallback(SoShape::getClassTypeId(), countTriangle, &generated[i]);
    callback.apply(roots[i]);
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setRay(SbVec3f(0.1f, 5, 0.2f), SbVec3f(0, -1, 0));
    pick.apply(roots[i]);
    hit[i] = pick.getPickedPoint() != NULL;
    if (hit[i]) points[i] = pick.getPickedPoint()->getPoint();
  }
  check(near(boxes[0].getMin(), boxes[1].getMin()) &&
        near(boxes[0].getMax(), boxes[1].getMax()), label + " bounding box");
  check(triangles[0] == triangles[1], label + " primitive count");
  check(generated[0] > 0 && generated[0] == generated[1], label + " triangles");
  check(hit[0] == hit[1] && (!hit[0] || near(points[0], points[1])), label + " pick");
  roots[0]->unref();
  roots[1]->unref();
}

void testShapes()
{
  SoX3DSphere * sphere = new SoX3DSphere;
  SoSphere * ivsphere = new SoSphere;
  sphere->radius = 1.5f;
  ivsphere->radius = 1.5f;
  compareShapes(sphere, ivsphere, "Sphere");

  for (int parts = 0; parts < 4; parts++) {
    SoX3DCone * cone = new SoX3DCone;
    SoCone * ivcone = new SoCone;
    cone->bottomRadius = 0.5f;
    ivcone->bottomRadius = 0.5f;
    cone->height = 3.0f;
    ivcone->height = 3.0f;
    cone->side = (parts & 1) != 0;
    cone->bottom = (parts & 2) != 0;
    ivcone->parts = ((parts & 1) ? SoCone::SIDES : 0) | ((parts & 2) ? SoCone::BOTTOM : 0);
    if (parts) compareShapes(cone, ivcone, "Cone " + std::to_string(parts));
    else {
      cone->ref();
      SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
      bbox.apply(cone);
      check(bbox.getBoundingBox().isEmpty(), "Cone without parts is empty");
      cone->unref();
      ivcone->ref();
      ivcone->unref();
    }
  }
  for (int parts = 1; parts < 8; parts++) {
    SoX3DCylinder * cylinder = new SoX3DCylinder;
    SoCylinder * ivcylinder = new SoCylinder;
    cylinder->radius = 0.5f;
    ivcylinder->radius = 0.5f;
    cylinder->height = 3.0f;
    ivcylinder->height = 3.0f;
    cylinder->side = (parts & 1) != 0;
    cylinder->top = (parts & 2) != 0;
    cylinder->bottom = (parts & 4) != 0;
    ivcylinder->parts = ((parts & 1) ? SoCylinder::SIDES : 0) |
      ((parts & 2) ? SoCylinder::TOP : 0) | ((parts & 4) ? SoCylinder::BOTTOM : 0);
    compareShapes(cylinder, ivcylinder, "Cylinder " + std::to_string(parts));
  }
}

void testTransform()
{
  const SbVec3f translation(1, 2, 3), scale(1, 2, 0.5f), center(0.5f, -1, 2);
  const SbRotation rotation(SbVec3f(1, 2, 3), 0.7f), orientation(SbVec3f(0, 1, 1), 0.4f);

  SoX3DTransform * transform = new SoX3DTransform;
  transform->translation = translation;
  transform->rotation = rotation;
  transform->scale = scale;
  transform->scaleOrientation = orientation;
  transform->center = center;
  SoX3DBox * box = new SoX3DBox;
  transform->addChild(box);

  SoSeparator * ivroot = new SoSeparator;
  SoTransform * ivtransform = new SoTransform;
  ivtransform->translation = translation;
  ivtransform->rotation = rotation;
  ivtransform->scaleFactor = scale;
  ivtransform->scaleOrientation = orientation;
  ivtransform->center = center;
  ivroot->addChild(ivtransform);
  ivroot->addChild(new SoCube);
  compareShapes(transform, ivroot, "Transform");

  // The transformation applies to the children only, once.
  SoSeparator * root = new SoSeparator;
  root->ref();
  transform = new SoX3DTransform;
  transform->translation.setValue(10, 0, 0);
  box = new SoX3DBox;
  transform->addChild(box);
  root->addChild(transform);
  SoX3DSphere * after = new SoX3DSphere;
  root->addChild(after);
  SoPath * paths[2];
  SoSearchAction search;
  search.setNode(box);
  search.apply(root);
  check(search.getPath() != NULL, "search through Transform");
  paths[0] = search.getPath();
  paths[0]->ref();
  search.setNode(after);
  search.apply(root);
  paths[1] = search.getPath();
  paths[1]->ref();
  for (int i = 0; i < 2; i++) {
    SoGetMatrixAction matrix(SbViewportRegion(100, 100));
    matrix.apply(paths[i]);
    SbVec3f point;
    matrix.getMatrix().multVecMatrix(SbVec3f(0, 0, 0), point);
    check(near(point, SbVec3f(i ? 0.0f : 10.0f, 0, 0)), "matrix");
    matrix.getInverse().multVecMatrix(point, point);
    check(near(point, SbVec3f(0, 0, 0)), "inverse matrix");
    SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
    bbox.apply(paths[i]);
    check(near(bbox.getBoundingBox().getCenter(), SbVec3f(i ? 0.0f : 10.0f, 0, 0)), "path bounding box");
    paths[i]->unref();
  }
  root->unref();
}

struct Captured {
  int numcoords, numnormals, numtexcoords, numcolors;
  SbColor color;
  float transparency;
  SbVec4f texcoord;
};

SoCallbackAction::Response capture(void * data, SoCallbackAction * action, const SoNode *)
{
  Captured * c = static_cast<Captured *>(data);
  SoState * state = action->getState();
  c->numcoords = action->getNumCoordinates();
  c->numnormals = action->getNumNormals();
  c->numtexcoords = action->getNumTextureCoordinates();
  c->numcolors = SoLazyElement::getInstance(state)->getNumDiffuse();
  c->color = SoLazyElement::getDiffuse(state, c->numcolors - 1);
  c->transparency = SoLazyElement::getTransparency(state, c->numcolors - 1);
  action->getTextureMatrix().multVecMatrix(SbVec4f(1, 0, 0, 1), c->texcoord);
  return SoCallbackAction::CONTINUE;
}

void testProperties()
{
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DCoordinate * coordinate = new SoX3DCoordinate;
  coordinate->point.setNum(4);
  root->addChild(coordinate);
  SoX3DNormal * normal = new SoX3DNormal;
  normal->vector.setNum(3);
  root->addChild(normal);
  SoX3DTextureCoordinate * texcoord = new SoX3DTextureCoordinate;
  texcoord->point.setNum(5);
  root->addChild(texcoord);
  SoX3DTextureTransform * transform = new SoX3DTextureTransform;
  root->addChild(transform);
  SoX3DMaterial * material = new SoX3DMaterial;
  material->transparency = 0.25f;
  root->addChild(material);
  SoX3DColor * color = new SoX3DColor;
  color->color.set1Value(0, 1, 0, 0);
  color->color.set1Value(1, 0, 1, 0);
  root->addChild(color);
  SoX3DBox * box = new SoX3DBox;
  root->addChild(box);

  Captured c;
  SoCallbackAction action;
  action.addPreCallback(SoX3DBox::getClassTypeId(), capture, &c);

  // Translate (1, 0) to (3, 0), rotate it to (0, 3), then scale to (0, 6).
  transform->translation.setValue(2, 0);
  transform->rotation = float(M_PI) / 2;
  transform->scale.setValue(1, 2);
  action.apply(root);
  check(c.numcoords == 4 && c.numnormals == 3 && c.numtexcoords == 5, "coordinates, normals");
  check(c.numcolors == 2 && c.color == SbColor(0, 1, 0), "Color");
  check(std::fabs(c.transparency - 0.25f) < 0.01f, "Color keeps the material's transparency");
  check(near(SbVec3f(c.texcoord[0], c.texcoord[1], 0), SbVec3f(0, 6, 0)), "TextureTransform");
  // About (1, 1): (1, 0) is moved to (3, 0), and is then at (3, 0) + (1, 1).
  transform->center.setValue(1, 1);
  action.apply(root);
  check(near(SbVec3f(c.texcoord[0], c.texcoord[1], 0), SbVec3f(-2, 7, 0)), "TextureTransform center");

  SoX3DColorRGBA * rgba = new SoX3DColorRGBA;
  rgba->color.set1Value(0, SbColor4f(1, 0, 0, 1));
  rgba->color.set1Value(1, SbColor4f(0, 0, 1, 0.5f));
  root->replaceChild(color, rgba);
  action.apply(root);
  check(c.numcolors == 2 && near(c.color, SbVec3f(0, 0, 1)) &&
        std::fabs(c.transparency - 0.5f) < 0.01f, "ColorRGBA");
  rgba->color.set1Value(1, SbColor4f(0, 1, 0, 1));
  action.apply(root);
  check(near(c.color, SbVec3f(0, 1, 0)) && c.transparency < 0.01f, "ColorRGBA changed");
  root->unref();
}

void testInterpolators()
{
  const float keys[] = { 0, 1 };

  SoX3DScalarInterpolator * scalar = new SoX3DScalarInterpolator;
  scalar->ref();
  scalar->key.setValues(0, 2, keys);
  scalar->keyValue.set1Value(0, 10);
  scalar->keyValue.set1Value(1, 20);
  scalar->set_fraction = 0.25f;
  check(scalar->value_changed.getValue() == 12.5f, "ScalarInterpolator");
  scalar->unref();

  SoX3DOrientationInterpolator * orientation = new SoX3DOrientationInterpolator;
  orientation->ref();
  orientation->key.setValues(0, 2, keys);
  orientation->keyValue.set1Value(0, SbRotation(SbVec3f(0, 0, 1), 0.1f));
  orientation->keyValue.set1Value(1, SbRotation(SbVec3f(0, 0, 1), 2 * float(M_PI) - 0.3f));
  orientation->set_fraction = 0.5f;
  check(orientation->value_changed.getValue().equals(SbRotation(SbVec3f(0, 0, 1), -0.1f), 1e-4f) ||
        orientation->value_changed.getValue().equals(SbRotation(SbVec3f(0, 0, 1), 2 * float(M_PI) - 0.1f), 1e-4f),
        "OrientationInterpolator takes the shortest path");
  orientation->unref();

  static const float colors[][9] = {
    { 1, 0, 0,  0, 1, 0,  1, 1, 0 },          // by way of yellow
    { 1, 0, 0,  1, 0, 1,  1, 0, 0.5f },       // hue wraps around
    { 0, 0, 0,  0, 0, 1,  0, 0, 0.5f },       // black has no hue
    { 1, 1, 1,  0, 0, 1,  0.5f, 0.5f, 1 } };  // neither has white
  for (int i = 0; i < 4; i++) {
    SoX3DColorInterpolator * color = new SoX3DColorInterpolator;
    color->ref();
    color->key.setValues(0, 2, keys);
    color->keyValue.set1Value(0, SbColor(colors[i]));
    color->keyValue.set1Value(1, SbColor(colors[i] + 3));
    color->set_fraction = 0.5f;
    check(near(color->value_changed.getValue(), SbVec3f(colors[i] + 6)),
          "ColorInterpolator " + std::to_string(i));
    color->unref();
  }

  const SbVec3f values[] = { SbVec3f(1, 0, 0), SbVec3f(0, 1, 0), SbVec3f(0, 1, 0), SbVec3f(0, 3, 0) };
  SoX3DCoordinateInterpolator * coordinate = new SoX3DCoordinateInterpolator;
  coordinate->ref();
  coordinate->key.setValues(0, 2, keys);
  coordinate->keyValue.setValues(0, 4, values);
  numevents = 0;
  SoFieldSensor sensor(countEvent, NULL);
  sensor.setPriority(0);
  sensor.attach(&coordinate->value_changed);
  coordinate->set_fraction = 0.5f;
  check(coordinate->value_changed.getNum() == 2 &&
        near(coordinate->value_changed[0], SbVec3f(0.5f, 0.5f, 0)) &&
        near(coordinate->value_changed[1], SbVec3f(0, 2, 0)), "CoordinateInterpolator");
  check(numevents == 1, "CoordinateInterpolator sends one event");
  coordinate->set_fraction = 1.0f;
  check(near(coordinate->value_changed[1], SbVec3f(0, 3, 0)), "CoordinateInterpolator end");
  coordinate->keyValue.setNum(1); // too few
  coordinate->set_fraction = 0.5f;
  coordinate->key.setNum(0);
  coordinate->set_fraction = 0.6f;
  check(numevents == 2, "no event without values");
  sensor.detach();
  coordinate->unref();

  SoX3DNormalInterpolator * normal = new SoX3DNormalInterpolator;
  normal->ref();
  normal->key.setValues(0, 2, keys);
  normal->keyValue.setValues(0, 2, values);
  normal->set_fraction = 1.0f / 3.0f;
  check(normal->value_changed.getNum() == 1 &&
        near(normal->value_changed[0], SbVec3f(std::sqrt(3.0f) / 2, 0.5f, 0)), "NormalInterpolator");
  normal->keyValue.set1Value(1, SbVec3f(-1, 0, 0)); // opposite
  normal->set_fraction = 0.5f;
  check(std::fabs(normal->value_changed[0].length() - 1) < 1e-4f &&
        std::fabs(normal->value_changed[0][0]) < 1e-4f, "NormalInterpolator opposite normals");
  normal->unref();
}

// *************************************************************************

struct Triangles {
  std::vector<SbVec3f> points, normals;
  std::vector<SbColor> colors;
  std::vector<SbVec4f> texcoords;
  std::vector<int> faces;
  int lines, numpoints, thin; // thin: triangles which are only a line, or almost
};

void addVertices(Triangles * t, SoCallbackAction * action, const SoPrimitiveVertex * const * v, int num)
{
  for (int i = 0; i < num; i++) {
    SbColor ambient, diffuse, specular, emissive;
    float shininess, transparency;
    action->getMaterial(ambient, diffuse, specular, emissive, shininess, transparency,
                        v[i]->getMaterialIndex());
    t->points.push_back(v[i]->getPoint());
    t->normals.push_back(v[i]->getNormal());
    t->texcoords.push_back(v[i]->getTextureCoords());
    t->colors.push_back(num == 3 ? diffuse : diffuse + emissive);
  }
}
void addTriangle(void * data, SoCallbackAction * action, const SoPrimitiveVertex * a,
                 const SoPrimitiveVertex * b, const SoPrimitiveVertex * c)
{
  const SoPrimitiveVertex * v[] = { a, b, c };
  const SbVec3f ab = b->getPoint() - a->getPoint(), ac = c->getPoint() - a->getPoint();
  if (ab.cross(ac).length() <= 2e-5f * SbMax(ab.sqrLength(), ac.sqrLength())) static_cast<Triangles *>(data)->thin++;
  addVertices(static_cast<Triangles *>(data), action, v, 3);
}
void addLine(void * data, SoCallbackAction * action, const SoPrimitiveVertex * a, const SoPrimitiveVertex * b)
{
  const SoPrimitiveVertex * v[] = { a, b };
  addVertices(static_cast<Triangles *>(data), action, v, 2);
  static_cast<Triangles *>(data)->lines++;
}
void addPoint(void * data, SoCallbackAction * action, const SoPrimitiveVertex * a)
{
  addVertices(static_cast<Triangles *>(data), action, &a, 1);
  static_cast<Triangles *>(data)->numpoints++;
}

Triangles getTriangles(SoNode * node)
{
  Triangles t;
  t.lines = t.numpoints = t.thin = 0;
  SoCallbackAction action;
  action.addTriangleCallback(SoShape::getClassTypeId(), addTriangle, &t);
  action.addLineSegmentCallback(SoShape::getClassTypeId(), addLine, &t);
  action.addPointCallback(SoShape::getClassTypeId(), addPoint, &t);
  action.apply(node);
  return t;
}

SbVec3f triangleNormal(const Triangles & t, size_t i)
{
  SbVec3f n = (t.points[i * 3 + 1] - t.points[i * 3]).cross(t.points[i * 3 + 2] - t.points[i * 3]);
  n.normalize();
  return n;
}

SoX3DCoordinate * makeCoords(const float (* values)[3], int num)
{
  SoX3DCoordinate * coordinate = new SoX3DCoordinate;
  coordinate->point.setValues(0, num, values);
  return coordinate;
}

SoX3DColor * makeColors(int num)
{
  static const float values[][3] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 }, { 1, 1, 0 }, { 0, 1, 1 }, { 1, 0, 1 } };
  SoX3DColor * color = new SoX3DColor;
  color->color.setValues(0, num, values);
  return color;
}

void testFaceSet()
{
  // Two unit squares with a 90 degree angle, sharing the edge 1-2.
  static const float coords[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 }, { 1, 0, -1 }, { 1, 1, -1 } };
  static const int32_t indices[] = { 0, 1, 2, 3, -1, 1, 4, 5, 2 }; // no -1 at the end
  const SbVec3f z(0, 0, 1), x(1, 0, 0);
  SoX3DIndexedFaceSet * set = new SoX3DIndexedFaceSet;
  set->ref();
  set->coord = makeCoords(coords, 6);
  set->coordIndex.setValues(0, 9, indices);
  Triangles t = getTriangles(set);
  check(t.points.size() == 12, "two squares");
  for (size_t i = 0; i < 12; i++) {
    check(near(t.normals[i], i < 6 ? z : x), "flat normals");
    check(near(triangleNormal(t, i / 3), i < 6 ? z : x), "orientation");
  }
  SoGetPrimitiveCountAction count;
  count.apply(set);
  check(count.getTriangleCount() == 4, "primitive count");

  // The crease angle is compared to the angle between the faces.
  set->creaseAngle = 1.5f;
  check(near(getTriangles(set).normals[1], z), "crease angle too small");
  set->creaseAngle = 1.6f;
  t = getTriangles(set);
  for (size_t i = 0; i < 12; i++) {
    const bool shared = t.points[i][0] == 1 && t.points[i][2] == 0;
    const SbVec3f smooth(std::sqrt(0.5f), 0, std::sqrt(0.5f));
    check(near(t.normals[i], shared ? smooth : i < 6 ? z : x), "smooth normals");
  }
  set->ccw = FALSE;
  set->creaseAngle = 0.0f;
  check(near(getTriangles(set).normals[0], -z), "clockwise");
  set->ccw = TRUE;

  // Colors by coordIndex, by colorIndex, and for each face.
  set->color = makeColors(6);
  t = getTriangles(set);
  check(t.colors[0] == SbColor(1, 0, 0) && t.colors[7] == SbColor(0, 1, 1), "color for each vertex");
  static const int32_t colorindices[] = { 5, 5, 5, 5, -1, 4, 4, 4, 4 };
  set->set_colorIndex.setValues(0, 9, colorindices);
  check(set->colorIndex.getNum() == 9 && set->colorIndex[0] == 5, "set_colorIndex");
  t = getTriangles(set);
  check(t.colors[0] == SbColor(1, 0, 1) && t.colors[11] == SbColor(0, 1, 1), "colorIndex");
  set->colorPerVertex = FALSE;
  set->colorIndex.setNum(0);
  t = getTriangles(set);
  check(t.colors[5] == SbColor(1, 0, 0) && t.colors[6] == SbColor(0, 1, 0), "color for each face");
  static const int32_t facecolors[] = { 3, 2 };
  set->colorIndex.setValues(0, 2, facecolors);
  t = getTriangles(set);
  check(t.colors[5] == SbColor(1, 1, 0) && t.colors[6] == SbColor(0, 0, 1), "colorIndex for each face");

  // Given normals.
  SoX3DNormal * normal = new SoX3DNormal;
  normal->vector.set1Value(0, 0, 1, 0);
  normal->vector.set1Value(1, 0, -1, 0);
  set->normal = normal;
  set->normalPerVertex = FALSE;
  t = getTriangles(set);
  check(near(t.normals[0], SbVec3f(0, 1, 0)) && near(t.normals[6], SbVec3f(0, -1, 0)), "normal for each face");
  normal->vector.set1Value(1, 1, 0, 0);
  check(near(getTriangles(set).normals[6], x), "changed normal");
  set->normal = NULL;

  // Texture coordinates given, and default ones from the bounding box.
  SoX3DTextureCoordinate * texcoord = new SoX3DTextureCoordinate;
  texcoord->point.set1Value(0, 0.25f, 0.5f);
  texcoord->ref();
  set->texCoord = texcoord;
  static const int32_t zeros[] = { 0, 0, 0, 0, -1, 0, 0, 0, 0 };
  set->texCoordIndex.setValues(0, 9, zeros);
  SoSeparator * textured = new SoSeparator; // they are only used with a texture
  textured->ref();
  SoTexture2 * texture = new SoTexture2;
  const unsigned char pixels[] = { 0, 255 };
  texture->image.setValue(SbVec2s(2, 1), 1, pixels);
  textured->addChild(texture);
  textured->addChild(set);
  check(getTriangles(textured).texcoords[4] == SbVec4f(0.25f, 0.5f, 0, 1), "texCoordIndex");
  set->texCoord = NULL;
  t = getTriangles(textured);
  for (size_t i = 0; i < t.points.size(); i++) {
    // All sides are 1, so X and Y are used.
    check(near(SbVec3f(t.texcoords[i][0], t.texcoords[i][1], 0),
               SbVec3f(t.points[i][0], t.points[i][1], 0)), "default texture coordinates");
  }
  // The other direction is relative to the longest one.
  static const float flat[][3] = { { 0, 1, 0 }, { 0, 1, 4 }, { 0, 3, 4 }, { 0, 3, 0 } };
  static const int32_t flatindices[] = { 0, 1, 2, 3 };
  SoX3DIndexedFaceSet * flatset = new SoX3DIndexedFaceSet;
  textured->addChild(flatset);
  textured->removeChild(set);
  flatset->coord = makeCoords(flat, 4);
  flatset->coordIndex.setValues(0, 4, flatindices);
  check(near(SbVec3f(getTriangles(textured).texcoords[2].getValue()), SbVec3f(1, 0.5f, 0)),
        "default texture coordinates ratio");
  set->texCoord = texcoord;
  textured->unref();

  // Bad indices must not crash, and only affect the bad faces.
  set->coordIndex.set1Value(7, 1000000);
  set->colorIndex.set1Value(0, 12345);
  set->texCoordIndex.set1Value(0, 77);
  t = getTriangles(set);
  check(t.points.size() == 6, "face with a bad index is left out");
  set->coordIndex.set1Value(7, 5);
  static_cast<SoX3DCoordinate *>(set->coord.getValue())->point.setNum(4);
  check(getTriangles(set).points.size() == 6, "fewer coordinates");
  set->coord = NULL;
  check(getTriangles(set).points.empty(), "no coordinates");
  set->unref();
  texcoord->unref();

  // An L shape. Its area shows whether it is triangulated correctly.
  static const float concave[][3] = { { 0, 0, 0 }, { 2, 0, 0 }, { 2, 1, 0 }, { 1, 1, 0 }, { 1, 2, 0 }, { 0, 2, 0 } };
  static const int32_t concaveindices[] = { 4, 5, 0, 1, 2, 3, -1 };
  set = new SoX3DIndexedFaceSet;
  set->ref();
  set->coord = makeCoords(concave, 6);
  set->coordIndex.setValues(0, 7, concaveindices);
  set->convex = FALSE;
  t = getTriangles(set);
  float area = 0;
  for (size_t i = 0; i < t.points.size(); i += 3) {
    check(near(triangleNormal(t, i / 3), z), "concave orientation");
    area += (t.points[i + 1] - t.points[i]).cross(t.points[i + 2] - t.points[i]).length() / 2;
  }
  check(t.points.size() == 12 && std::fabs(area - 3) < 1e-4f, "concave face");
  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(1.5f, 1.5f, 5), SbVec3f(0, 0, -1));
  pick.apply(set);
  check(!pick.getPickedPoint(), "pick outside a concave face");
  pick.setRay(SbVec3f(0.5f, 1.5f, 5), SbVec3f(0, 0, -1));
  pick.apply(set);
  check(pick.getPickedPoint() && near(pick.getPickedPoint()->getNormal(), z), "pick a concave face");
  set->unref();
}

void testTriangleSets()
{
  // All six give the same square. The strip needs another coordinate order.
  static const float quad[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 } };
  static const float zigzag[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 1, 1, 0 } };
  static const float separate[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 }, { 9, 9, 9 } };
  static const int32_t triangles[] = { 0, 1, 2, 0, 2, 3, 1 };
  static const int32_t one[] = { 0, 1, 2, 3, -1 };

  SoX3DComposedGeometryNode * sets[6];
  SoX3DTriangleSet * set = new SoX3DTriangleSet;
  set->coord = makeCoords(separate, 7);
  sets[0] = set;
  SoX3DIndexedTriangleSet * indexed = new SoX3DIndexedTriangleSet;
  indexed->coord = makeCoords(quad, 4);
  indexed->set_index.setValues(0, 7, triangles);
  sets[1] = indexed;
  SoX3DTriangleFanSet * fan = new SoX3DTriangleFanSet;
  fan->coord = makeCoords(quad, 4);
  fan->fanCount = 4;
  sets[2] = fan;
  SoX3DIndexedTriangleFanSet * indexedfan = new SoX3DIndexedTriangleFanSet;
  indexedfan->coord = makeCoords(quad, 4);
  indexedfan->index.setValues(0, 5, one);
  sets[3] = indexedfan;
  SoX3DTriangleStripSet * strip = new SoX3DTriangleStripSet;
  strip->coord = makeCoords(zigzag, 4);
  strip->stripCount = 4;
  sets[4] = strip;
  SoX3DIndexedTriangleStripSet * indexedstrip = new SoX3DIndexedTriangleStripSet;
  indexedstrip->coord = makeCoords(zigzag, 4);
  indexedstrip->index.setValues(0, 4, one);
  sets[5] = indexedstrip;

  for (int i = 0; i < 6; i++) {
    const std::string name = sets[i]->getTypeId().getName().getString();
    sets[i]->ref();
    sets[i]->color = makeColors(6);
    Triangles t = getTriangles(sets[i]);
    check(t.points.size() == 6, name + " triangles");
    for (int j = 0; j < 2; j++) {
      check(near(triangleNormal(t, j), SbVec3f(0, 0, 1)), name + " orientation");
      check(near(t.normals[j * 3], SbVec3f(0, 0, 1)), name + " normal");
    }
    check(t.colors[0] == SbColor(1, 0, 0) && t.colors[1] == SbColor(0, 1, 0), name + " color");
    SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
    bbox.apply(sets[i]);
    check(near(bbox.getBoundingBox().getMax(), SbVec3f(1, 1, 0)), name + " bounding box");
    sets[i]->unref();
  }

  // Several fans and strips, and invalid counts.
  static const float line[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 5, 0, 0 }, { 6, 0, 0 }, { 5, 1, 0 } };
  static const int32_t two[] = { 0, 1, 2, -1, -1, 3, 4, 5 };
  strip = new SoX3DTriangleStripSet;
  strip->ref();
  strip->coord = makeCoords(line, 6);
  strip->stripCount.set1Value(0, 3);
  strip->stripCount.set1Value(1, 3);
  check(getTriangles(strip).points.size() == 6, "two strips");
  strip->stripCount.set1Value(1, 0x7fffffff);
  check(getTriangles(strip).points.size() == 3, "strip which is too long");
  strip->stripCount.set1Value(0, -5);
  check(getTriangles(strip).points.empty(), "negative count");
  strip->unref();
  indexedfan = new SoX3DIndexedTriangleFanSet;
  indexedfan->ref();
  indexedfan->coord = makeCoords(line, 6);
  indexedfan->index.setValues(0, 8, two);
  check(getTriangles(indexedfan).points.size() == 6, "two fans");
  indexedfan->unref();
}

void testLines()
{
  static const float coords[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 2, 2, 0 } };
  static const int32_t indices[] = { 0, 1, 2, -1, 2, 3 };
  SoX3DShape * shape = new SoX3DShape;
  shape->ref();
  SoX3DAppearance * appearance = new SoX3DAppearance;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->emissiveColor.setValue(0, 0.5f, 1);
  appearance->material = material;
  shape->appearance = appearance;

  SoX3DIndexedLineSet * set = new SoX3DIndexedLineSet;
  set->coord = makeCoords(coords, 4);
  set->set_coordIndex.setValues(0, 6, indices);
  shape->geometry = set;
  Triangles t = getTriangles(shape);
  check(t.lines == 3 && t.points.size() == 6, "IndexedLineSet");
  check(near(t.colors[0], SbVec3f(0, 0.5f, 1)), "lines use the emissive color");
  material->emissiveColor.setValue(0, 0, 0);
  SoX3DColor * colors = makeColors(4);
  set->color = colors;
  t = getTriangles(shape);
  check(near(t.colors[1], colors->color[1]) && near(t.colors[5], colors->color[3]),
        "line color for each vertex");
  set->colorPerVertex = FALSE;
  t = getTriangles(shape);
  check(t.colors[3] == SbColor(1, 0, 0) && t.colors[4] == SbColor(0, 1, 0), "color for each line");
  set->coordIndex.set1Value(1, 99);
  check(getTriangles(shape).lines == 1, "line with a bad index is left out");

  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(1.5f, 1.5f, 5), SbVec3f(0, 0, -1));
  pick.setRadius(1);
  pick.apply(shape);
  check(pick.getPickedPoint() != NULL, "pick a line");

  SoX3DLineSet * lineset = new SoX3DLineSet;
  lineset->coord = makeCoords(coords, 4);
  lineset->vertexCount.set1Value(0, 2);
  lineset->vertexCount.set1Value(1, 2);
  shape->geometry = lineset;
  t = getTriangles(shape);
  check(t.lines == 2 && near(t.points[2], SbVec3f(1, 1, 0)), "LineSet");
  SoGetPrimitiveCountAction count;
  count.apply(shape);
  check(count.getLineCount() == 2, "line count");
  lineset->vertexCount.set1Value(1, 3);
  check(getTriangles(shape).lines == 1, "LineSet with too few coordinates");

  SoX3DPointSet * points = new SoX3DPointSet;
  points->coord = makeCoords(coords, 4);
  points->color = makeColors(4);
  shape->geometry = points;
  t = getTriangles(shape);
  check(t.numpoints == 4 && t.colors[2] == SbColor(0, 0, 1), "PointSet");
  shape->unref();
}

void testShapeNode()
{
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DShape * shape = new SoX3DShape;
  root->addChild(shape);
  check(getTriangles(root).points.empty(), "Shape without geometry");
  SoX3DAppearance * appearance = new SoX3DAppearance;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor.setValue(1, 0, 0);
  SoX3DBox * box = new SoX3DBox;
  box->ref(); // these are taken out of the scene and put back
  appearance->ref();
  shape->geometry = box;
  check(near(getTriangles(root).colors[0], SbVec3f(1, 1, 1)), "white without appearance");
  shape->appearance = appearance;
  check(near(getTriangles(root).colors[0], SbVec3f(1, 1, 1)), "white without material");
  appearance->material = material;
  check(near(getTriangles(root).colors[0], SbVec3f(1, 0, 0)), "color from the material");

  // Paths go through the fields, and survive other changes.
  SoSearchAction search;
  search.setNode(material);
  search.apply(root);
  // The length only includes nodes down to the first which is not a group.
  check(search.getPath() && search.getPath()->containsNode(material) &&
        search.getPath()->getLength() == 3, "search for the material");
  search.reset();
  search.setNode(box);
  search.apply(root);
  check(search.getPath() && search.getPath()->getLength() == 3, "search for the geometry");
  SoPath * path = search.getPath();
  path->ref();
  shape->appearance = NULL;
  check(path->getLength() == 3 && path->getTail() == box && path->getIndex(2) == 0, "path is adjusted");
  shape->geometry = new SoX3DSphere;
  check(path->getLength() == 2, "path is truncated");
  path->unref();
  shape->geometry = box;
  shape->appearance = appearance;

  // The material does not affect the next shape.
  SoX3DShape * other = new SoX3DShape;
  other->geometry = box; // shared
  root->addChild(other);
  Triangles t = getTriangles(root);
  check(t.points.size() == 72 && near(t.colors[0], SbVec3f(1, 0, 0)) &&
        near(t.colors[71], SbVec3f(1, 1, 1)), "shapes are separate");

  SoX3DGroup * copy = static_cast<SoX3DGroup *>(root->copy());
  copy->ref();
  material->diffuseColor.setValue(0, 1, 0);
  check(near(getTriangles(copy).colors[0], SbVec3f(1, 0, 0)) &&
        near(getTriangles(root).colors[0], SbVec3f(0, 1, 0)), "copy is separate");
  copy->unref();
  root->unref();
  box->unref();
  appearance->unref();
}

// Draws each geometry in the middle of the image.
void testRenderShapes()
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoOrthographicCamera * camera = new SoOrthographicCamera;
  camera->position.setValue(0, 0, 10);
  camera->nearDistance = 1;
  camera->farDistance = 20;
  camera->height = 4;
  root->addChild(camera);
  root->addChild(new SoDirectionalLight);
  SoX3DShape * shapes[2];
  SoX3DMaterial * materials[2];
  for (int i = 0; i < 2; i++) {
    SoX3DTransform * transform = new SoX3DTransform;
    transform->translation.setValue(i ? 1.0f : -1.0f, 0, 0);
    root->addChild(transform);
    shapes[i] = new SoX3DShape;
    transform->addChild(shapes[i]);
    SoX3DAppearance * appearance = new SoX3DAppearance;
    materials[i] = new SoX3DMaterial;
    materials[i]->ref();
    materials[i]->ambientIntensity = 0;
    appearance->material = materials[i];
    shapes[i]->appearance = appearance;
  }
  const SbVec3f red(1, 0, 0), green(0, 1, 0), white(1, 1, 1), black(0, 0, 0);
  materials[0]->diffuseColor.setValue(red);
  materials[1]->diffuseColor.setValue(green);

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);

  static const float coords[][3] = { { -0.5f, -0.5f, 0 }, { 0.5f, -0.5f, 0 }, { 0.5f, 0.5f, 0 }, { -0.5f, 0.5f, 0 } };
  static const int32_t indices[] = { 0, 1, 2, 3, -1 };
  SoX3DIndexedFaceSet * set = new SoX3DIndexedFaceSet;
  set->coord = makeCoords(coords, 4);
  set->coordIndex.setValues(0, 5, indices);
  SoNode * geometry[] = { new SoX3DBox, new SoX3DSphere, new SoX3DCylinder, new SoX3DCone, set };
  geometry[0]->set("size 1 1 1");
  geometry[1]->set("radius 0.6");
  geometry[2]->set("radius 0.6 height 1");
  geometry[3]->set("bottomRadius 0.6 height 1");
  for (int i = 0; i < 5; i++) {
    // The same geometry node is used with two materials.
    const std::string name = geometry[i]->getTypeId().getName().getString();
    shapes[0]->geometry = geometry[i];
    shapes[1]->geometry = geometry[i];
    for (int frame = 0; frame < 4; frame++) { // also from the render caches
      if (!renderer.render(root)) {
        for (int j = 0; j < 2; j++) materials[j]->unref();
        root->unref();
        throw Skip();
      }
      const SbVec3f a = pixel(renderer, 25, 50), b = pixel(renderer, 75, 50);
      check(a[0] > 0.5f && a[1] == 0 && b[1] > 0.5f && b[0] == 0, name + " with two materials");
      check(near(pixel(renderer, 50, 50), black) && near(pixel(renderer, 25, 10), black), name + " size");
    }
  }

  // Back faces, seen when the winding is reversed.
  set->ccw = FALSE;
  check(renderer.render(root) && near(pixel(renderer, 25, 50), black), "back face is culled");
  set->solid = FALSE;
  check(renderer.render(root) && pixel(renderer, 25, 50)[0] > 0.9f, "back face is lit if not solid");
  set->ccw = TRUE;

  set->color = makeColors(4);
  set->colorPerVertex = FALSE;
  check(renderer.render(root) && near(pixel(renderer, 75, 50), red), "color replaces the material");
  shapes[0]->appearance = NULL;
  set->color = NULL;
  check(renderer.render(root) && near(pixel(renderer, 25, 50), white), "white and unlit");

  // One line set used with two materials. Without lights, to see that they
  // are not needed.
  static const float line[][3] = { { -0.6f, 0.02f, 0 }, { 0.6f, 0.02f, 0 } };
  root->removeChild(1);
  SoX3DLineSet * lines = new SoX3DLineSet;
  lines->coord = makeCoords(line, 2);
  lines->vertexCount = 2;
  shapes[0]->geometry = lines;
  shapes[1]->geometry = lines;
  SoX3DAppearance * appearance = new SoX3DAppearance;
  appearance->material = materials[0];
  shapes[0]->appearance = appearance;
  materials[0]->emissiveColor.setValue(red);
  materials[1]->emissiveColor.setValue(green);
  for (int frame = 0; frame < 4; frame++) {
    check(renderer.render(root), "render lines");
    check(near(pixel(renderer, 25, 50), red) && near(pixel(renderer, 75, 50), green),
          "lines with two materials");
  }
  lines->color = makeColors(1);
  check(renderer.render(root) && near(pixel(renderer, 75, 50), red), "line color");
  for (int i = 0; i < 2; i++) materials[i]->unref();
  root->unref();
}

// *************************************************************************
// Textures

// What the state has when a shape is reached.
struct TextureState {
  bool enabled[3];
  SbVec2s size[3];
  int components[3];
  SoMultiTextureImageElement::Wrap wraps[3], wrapt[3];
  SbMatrix matrix[3];
};

SoCallbackAction::Response storeTextures(void * data, SoCallbackAction * action, const SoNode *)
{
  TextureState * t = static_cast<TextureState *>(data);
  SoState * state = action->getState();
  for (int i = 0; i < 3; i++) {
    t->enabled[i] = SoMultiTextureEnabledElement::get(state, i) ? true : false;
    SoMultiTextureImageElement::getImage(state, i, t->size[i], t->components[i]);
    t->wraps[i] = SoMultiTextureImageElement::getWrapS(state, i);
    t->wrapt[i] = SoMultiTextureImageElement::getWrapT(state, i);
    t->matrix[i] = SoMultiTextureMatrixElement::get(state, i);
  }
  return SoCallbackAction::CONTINUE;
}

TextureState getTextures(SoNode * node)
{
  TextureState t;
  SoCallbackAction action;
  action.addPreCallback(SoShape::getClassTypeId(), storeTextures, &t);
  action.apply(node);
  return t;
}

SoX3DPixelTexture * makePixels(int width, int height, int components, const std::vector<int> & pixels)
{
  std::vector<unsigned char> bytes(pixels.begin(), pixels.end());
  SoX3DPixelTexture * texture = new SoX3DPixelTexture;
  texture->image.setValue(SbVec2s(short(width), short(height)), components, &bytes[0]);
  return texture;
}

int filesread;
SbBool readTestImage(const SbString & filename, SbImage * image, void *)
{
  const std::string name = filename.getString();
  const std::string ending = "test image.x3dtest";
  if (name.size() < ending.size() ||
      name.compare(name.size() - ending.size(), ending.size(), ending) != 0) return FALSE;
  filesread++;
  const unsigned char bytes[] = { 1, 2, 3, 4, 5, 6 };
  image->setValue(SbVec2s(2, 1), 3, bytes);
  return TRUE;
}

void testTextures()
{
  SoX3DShape * shape = new SoX3DShape;
  shape->ref();
  SoX3DAppearance * appearance = new SoX3DAppearance;
  shape->appearance = appearance;
  shape->geometry = new SoX3DBox;
  check(!getTextures(shape).enabled[0], "no texture");

  SoX3DPixelTexture * pixels = new SoX3DPixelTexture;
  appearance->texture = pixels;
  check(!getTextures(shape).enabled[0], "empty PixelTexture");
  check(pixels->set("image 2 3 1 0 1 2 3 4 5 repeatT FALSE"), "set a PixelTexture");
  TextureState t = getTextures(shape);
  check(t.enabled[0] && t.size[0] == SbVec2s(2, 3) && t.components[0] == 1, "PixelTexture");
  check(t.wraps[0] == SoMultiTextureImageElement::REPEAT &&
        t.wrapt[0] == SoMultiTextureImageElement::CLAMP, "repeatS and repeatT");
  SoX3DTextureProperties * properties = new SoX3DTextureProperties;
  pixels->textureProperties = properties;
  properties->boundaryModeS = "CLAMP_TO_BOUNDARY";
  t = getTextures(shape);
  check(t.wraps[0] == SoMultiTextureImageElement::CLAMP_TO_BORDER &&
        t.wrapt[0] == SoMultiTextureImageElement::REPEAT, "properties replace repeatS and repeatT");

  // An image file, in the current directory.
  const char * filename = "x3d test image.x3dtest";
  FILE * file = fopen(filename, "wb");
  check(file != NULL, "write a file");
  fclose(file);
  SbImage::addReadImageCB(readTestImage, NULL);
  SoX3DImageTexture * image = new SoX3DImageTexture;
  appearance->texture = image;
  check(!getTextures(shape).enabled[0], "ImageTexture without a file");
  const char * urls[] = { "http://localhost/test image.x3dtest", "missing test image.x3dtest",
                          "x3d%20test%20image.x3dtest", "x3d test image.x3dtest" };
  image->url.setValues(0, 4, urls);
  t = getTextures(shape);
  check(t.enabled[0] && t.size[0] == SbVec2s(2, 1) && t.components[0] == 3, "ImageTexture");
  (void) getTextures(shape);
  check(filesread == 1, "the file is read once");
  SoNode * copy = image->copy();
  copy->ref();
  check(static_cast<SoX3DImageTexture *>(copy)->getImage() == image->getImage(), "copy an ImageTexture");
  copy->unref();
  image->url = "missing.x3dtest";
  check(!getTextures(shape).enabled[0], "missing file");
  SbImage::removeReadImageCB(readTestImage, NULL);
  remove(filename);

  // Several textures.
  SoX3DMultiTexture * multi = new SoX3DMultiTexture;
  appearance->texture = multi;
  multi->texture.set1Value(0, makePixels(1, 1, 3, { 1, 2, 3 }));
  multi->texture.set1Value(1, makePixels(1, 2, 1, { 1, 2 }));
  multi->texture.set1Value(2, makePixels(3, 1, 1, { 1, 2, 3 }));
  multi->mode.set1Value(0, "MODULATE");
  multi->mode.set1Value(1, "OFF");
  t = getTextures(shape);
  check(t.enabled[0] && !t.enabled[1] && t.enabled[2] && t.size[0] == SbVec2s(1, 1) &&
        t.size[2] == SbVec2s(3, 1), "MultiTexture");
  SoX3DTextureTransform * transform = new SoX3DTextureTransform;
  transform->translation.setValue(3, 4);
  appearance->textureTransform = transform;
  t = getTextures(shape);
  check(t.matrix[0][3][0] == 3 && t.matrix[2] == t.matrix[0], "one transform for all textures");
  SoX3DMultiTextureTransform * transforms = new SoX3DMultiTextureTransform;
  transforms->textureTransform.set1Value(0, transform);
  transforms->textureTransform.set1Value(1, new SoX3DTextureTransform);
  appearance->textureTransform = transforms;
  t = getTextures(shape);
  check(t.matrix[0][3][0] == 3 && t.matrix[1] == SbMatrix::identity() &&
        t.matrix[2] == SbMatrix::identity(), "MultiTextureTransform");
  SoGetMatrixAction matrix(SbViewportRegion(100, 100));
  SoSearchAction search;
  search.setNode(shape->geometry.getValue());
  search.apply(shape);
  matrix.apply(search.getPath());
  check(matrix.getTextureMatrix()[3][0] == 3, "get the texture matrix");

  search.setNode(multi->texture[1]);
  search.apply(shape);
  SoPath * path = search.getPath();
  check(path && path->containsNode(multi) && path->containsNode(multi->texture[1]), "search for a texture");
  path->ref();
  multi->texture.set1Value(0, makePixels(1, 1, 1, { 1 }));
  check(path->containsNode(multi->texture[1]), "path after another texture has changed");
  multi->texture.deleteValues(1, 1);
  check(!path->containsNode(multi->texture[1]), "path after the texture is removed");
  path->unref();
  copy = shape->copy();
  copy->ref();
  t = getTextures(copy);
  check(t.enabled[0] && !t.enabled[1] && t.size[0] == SbVec2s(1, 1), "copy a MultiTexture");
  copy->unref();
  shape->unref();
}

void testTexCoords()
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  // These are not for the X3D shape.
  SoTextureCoordinate2 * outer = new SoTextureCoordinate2;
  outer->point.setValue(9, 9);
  root->addChild(outer);
  SoRotation * rotation = new SoRotation;
  root->addChild(rotation);
  SoX3DShape * shape = new SoX3DShape;
  root->addChild(shape);
  SoX3DAppearance * appearance = new SoX3DAppearance;
  shape->appearance = appearance;
  appearance->texture = makePixels(1, 1, 1, { 255 });
  static const float coords[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 } };
  SoX3DTriangleSet * set = new SoX3DTriangleSet;
  set->coord = makeCoords(coords, 3);
  shape->geometry = set;
  check(getTriangles(root).texcoords[1] == SbVec4f(1, 0, 0, 1), "default ones, not those outside the shape");

  SoX3DTextureCoordinateGenerator * generator = new SoX3DTextureCoordinateGenerator;
  set->texCoord = generator;
  const struct { const char * mode; SbVec4f expected; } modes[] = {
    { "SPHERE", SbVec4f(0.5f, 0.5f, 0, 1) },
    { "SPHERE-LOCAL", SbVec4f(0.5f, 0.5f, 0, 1) },
    { "CAMERASPACENORMAL", SbVec4f(0, 0, 1, 1) },
    { "COORD", SbVec4f(1, 0, 0, 1) },
    { "COORD-EYE", SbVec4f(1, 0, 0, 1) },
    { "CAMERASPACEPOSITION", SbVec4f(1, 0, 0, 1) },
    { "CAMERASPACEREFLECTIONVECTOR", SbVec4f(1, 0, 0, 1) },
    { "SPHERE-REFLECT", SbVec4f(1, 0, 0, 1) }
  };
  for (const auto & m : modes) {
    generator->mode = m.mode;
    check(getTriangles(root).texcoords[1].equals(m.expected, 1e-4f), std::string("mode ") + m.mode);
  }
  // Eye space modes follow the shape, and the others do not. A quarter of a
  // turn around y takes the normal from z to x.
  rotation->rotation.setValue(SbVec3f(0, 1, 0), float(M_PI) / 2);
  generator->mode = "SPHERE";
  check(getTriangles(root).texcoords[1].equals(SbVec4f(1, 0.5f, 0, 1), 1e-4f), "SPHERE when rotated");
  generator->mode = "COORD-EYE";
  check(getTriangles(root).texcoords[1].equals(SbVec4f(0, 0, -1, 1), 1e-4f), "COORD-EYE when rotated");
  generator->mode = "SPHERE-LOCAL";
  check(getTriangles(root).texcoords[1].equals(SbVec4f(0.5f, 0.5f, 0, 1), 1e-4f), "SPHERE-LOCAL when rotated");

  // From an eye above the point, straight down: reflected back up, and not
  // changed by refraction.
  generator->mode = "SPHERE-REFLECT-LOCAL";
  const float parameters[] = { 0, 1, 0, 5 };
  generator->parameter.setValues(0, 4, parameters);
  check(getTriangles(root).texcoords[1].equals(SbVec4f(0, 0, 1, 1), 1e-4f), "SPHERE-REFLECT-LOCAL");
  generator->parameter.set1Value(0, 1.5f);
  check(getTriangles(root).texcoords[1].equals(SbVec4f(0, 0, -1, 1), 1e-4f), "refraction");
  // Snell's law, at 45 degrees.
  generator->parameter.set1Value(1, -4);
  const SbVec4f refracted = getTriangles(root).texcoords[1];
  check(std::fabs(refracted[0] - std::sqrt(0.5f) / 1.5f) < 1e-4f && refracted[2] < 0, "angle of refraction");

  generator->mode = "NOISE";
  const float noise[] = { 3.3f, 1, 1, 0.4f, 0.3f, 0.2f };
  generator->parameter.setValues(0, 6, noise);
  const Triangles a = getTriangles(root);
  generator->parameter.set1Value(3, 0.401f);
  const Triangles b = getTriangles(root);
  check(a.texcoords[0] != a.texcoords[1] && std::fabs(a.texcoords[0][0]) <= 1, "noise varies");
  check(a.texcoords[0] != b.texcoords[0] && a.texcoords[0].equals(b.texcoords[0], 0.01f), "noise is smooth");

  // The first of several.
  SoX3DMultiTextureCoordinate * multi = new SoX3DMultiTextureCoordinate;
  SoX3DTextureCoordinate * first = new SoX3DTextureCoordinate;
  const float points[][2] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
  first->point.setValues(0, 3, points);
  multi->texCoord.set1Value(0, first);
  multi->texCoord.set1Value(1, generator);
  set->texCoord = multi;
  check(getTriangles(root).texcoords[1] == SbVec4f(3, 4, 0, 1), "MultiTextureCoordinate");
  // Too few in the second one. The indices are the same, so this must not
  // read outside of it.
  SoX3DTextureCoordinate * second = new SoX3DTextureCoordinate;
  second->point.setValue(7, 8);
  multi->texCoord.set1Value(1, second);
  check(getTriangles(root).texcoords[0] == SbVec4f(1, 2, 0, 1), "too few texture coordinates");
  multi->texCoord.set1Value(1, multi);
  check(getTriangles(root).points.size() == 3, "nested MultiTextureCoordinate");
  multi->texCoord.setNum(0);
  check(getTriangles(root).texcoords[1] == SbVec4f(1, 0, 0, 1), "empty MultiTextureCoordinate");
  root->unref();
}

void testRenderTextures()
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoOrthographicCamera * camera = new SoOrthographicCamera;
  camera->position.setValue(0, 0, 10);
  camera->nearDistance = 1;
  camera->farDistance = 20;
  camera->height = 2;
  root->addChild(camera);
  root->addChild(new SoDirectionalLight);
  SoX3DShape * shape = new SoX3DShape;
  root->addChild(shape);
  SoX3DAppearance * appearance = new SoX3DAppearance;
  shape->appearance = appearance;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->ref();
  material->ambientIntensity = 0;
  material->diffuseColor.setValue(1, 0.6f, 0);
  appearance->material = material;
  static const float coords[][3] = { { -1, -1, 0 }, { 1, -1, 0 }, { 1, 1, 0 }, { -1, 1, 0 } };
  static const int32_t indices[] = { 0, 1, 2, 3, -1 };
  SoX3DIndexedFaceSet * set = new SoX3DIndexedFaceSet;
  set->coord = makeCoords(coords, 4);
  set->coordIndex.setValues(0, 5, indices);
  shape->geometry = set;

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  renderer.getGLRenderAction()->setTransparencyType(SoGLRenderAction::BLEND);
  if (!renderer.render(root)) {
    material->unref();
    root->unref();
    throw Skip();
  }
  const auto expect = [&](float r, float g, float b, const std::string & what) {
    for (int frame = 0; frame < 3; frame++) { // also from the render caches
      check(renderer.render(root), "render");
      const SbVec3f color = pixel(renderer, 30, 60);
      check((color - SbVec3f(r, g, b)).length() < 0.02f,
            what + ": " + std::to_string(color[0]) + " " + std::to_string(color[1]) + " " +
            std::to_string(color[2]));
    }
  };
  // The tables in ISO/IEC 19775-1, 17.2.2.
  SoNode * gray = makePixels(1, 1, 1, { 128 });
  SoNode * grayalpha = makePixels(1, 1, 2, { 255, 128 });
  SoNode * rgb = makePixels(1, 1, 3, { 0, 128, 255 });
  SoNode * rgba = makePixels(1, 1, 4, { 0, 255, 255, 128 });
  SoNode * const all[] = { gray, grayalpha, rgb, rgba };
  for (SoNode * node : all) node->ref();
  expect(1, 0.6f, 0, "no texture");
  appearance->texture = gray;
  expect(0.5f, 0.3f, 0, "intensity");
  appearance->texture = grayalpha;
  expect(0.5f, 0.3f, 0, "intensity and alpha");
  appearance->texture = rgb;
  expect(0, 0.5f, 1, "RGB replaces the diffuse color");
  appearance->texture = rgba;
  expect(0, 0.5f, 0.5f, "RGBA");
  material->transparency = 0.5f;
  expect(0, 0.5f, 0.5f, "RGBA replaces the transparency");
  appearance->texture = rgb;
  expect(0, 0.25f, 0.5f, "RGB with transparency");
  material->transparency = 0;
  SoX3DColor * colors = new SoX3DColor;
  colors->ref();
  colors->color.setValue(1, 0, 0);
  set->color = colors;
  set->colorPerVertex = FALSE;
  expect(0, 0.5f, 1, "RGB replaces the color node");
  appearance->texture = gray;
  expect(0.5f, 0, 0, "intensity with a color node");
  appearance->material = NULL;
  expect(0.5f, 0, 0, "unlit intensity with a color node");
  appearance->texture = rgb;
  expect(0, 0.5f, 1, "unlit RGB with a color node");
  set->color = NULL;
  expect(0, 0.5f, 1, "unlit RGB");
  appearance->texture = gray;
  expect(0.5f, 0.5f, 0.5f, "unlit intensity");

  // Position of the pixels, without filtering.
  SoX3DPixelTexture * four = makePixels(2, 2, 3, { 255, 0, 0,  0, 255, 0,  0, 0, 255,  255, 255, 255 });
  four->ref();
  four->textureProperties = new SoX3DTextureProperties;
  appearance->texture = four;
  check(renderer.render(root) && near(pixel(renderer, 45, 45), SbVec3f(1, 0, 0)) &&
        near(pixel(renderer, 55, 45), SbVec3f(0, 1, 0)) && near(pixel(renderer, 45, 55), SbVec3f(0, 0, 1)) &&
        near(pixel(renderer, 55, 55), SbVec3f(1, 1, 1)), "pixel positions and nearest filter");
  SoX3DTextureTransform * transform = new SoX3DTextureTransform;
  transform->translation.setValue(0.5f, 0);
  appearance->textureTransform = transform;
  check(renderer.render(root) && near(pixel(renderer, 45, 45), SbVec3f(0, 1, 0)), "TextureTransform");
  appearance->textureTransform = NULL;
  four->textureProperties = NULL;
  check(renderer.render(root) && !near(pixel(renderer, 45, 45), SbVec3f(1, 0, 0)), "linear filter");
  SoX3DTextureCoordinateGenerator * generator = new SoX3DTextureCoordinateGenerator;
  set->texCoord = generator;
  generator->mode = "COORD"; // the center is a corner of the texture
  four->textureProperties = new SoX3DTextureProperties;
  check(renderer.render(root) && near(pixel(renderer, 55, 55), SbVec3f(1, 0, 0)) &&
        near(pixel(renderer, 45, 55), SbVec3f(0, 1, 0)), "generated texture coordinates");
  // Moves the camera, which must also change what is in the caches.
  generator->mode = "COORD-EYE";
  for (int i = 0; i < 3; i++) check(renderer.render(root) && near(pixel(renderer, 55, 55), SbVec3f(1, 0, 0)), "eye space");
  camera->position.setValue(-0.5f, 0, 10);
  check(renderer.render(root) && near(pixel(renderer, 55, 55), SbVec3f(1, 0, 0)), "eye space when the camera moves");
  camera->position.setValue(0, 0, 10);
  set->texCoord = NULL;

  // a is the texture and b the color of the material.
  appearance->material = material;
  material->diffuseColor.setValue(1, 0.6f, 0.2f);
  SoX3DMultiTexture * multi = new SoX3DMultiTexture;
  SoNode * a = makePixels(1, 1, 3, { 51, 102, 204 }); // 0.2 0.4 0.8
  multi->texture.setValue(a);
  multi->color.setValue(0.5f, 0.5f, 1);
  multi->alpha = 0.25f;
  appearance->texture = multi;
  const struct { const char * mode, * source, * function; float r, g, b; } modes[] = {
    { "MODULATE", "", "", 0.2f, 0.24f, 0.16f },
    { "MODULATE2X", "", "", 0.4f, 0.48f, 0.32f },
    { "MODULATE4X", "", "", 0.8f, 0.96f, 0.64f },
    { "REPLACE", "", "", 0.2f, 0.4f, 0.8f },
    { "SELECTARG1", "", "", 0.2f, 0.4f, 0.8f },
    { "SELECTARG2", "", "", 1, 0.6f, 0.2f },
    { "ADD", "", "", 1, 1, 1 },
    { "ADDSIGNED", "", "", 0.7f, 0.5f, 0.5f },
    { "ADDSIGNED2X", "", "", 1, 1, 1 },
    { "SUBTRACT", "", "", 0, 0, 0.6f },
    { "ADDSMOOTH", "", "", 1, 0.76f, 0.84f },
    { "BLENDDIFFUSEALPHA", "", "", 0.2f, 0.4f, 0.8f },
    { "BLENDTEXTUREALPHA", "", "", 0.2f, 0.4f, 0.8f },
    { "BLENDFACTORALPHA", "", "", 0.8f, 0.55f, 0.35f },
    { "BLENDCURRENTALPHA", "", "", 0.2f, 0.4f, 0.8f },
    { "OFF", "", "", 1, 0.6f, 0.2f },
    { "MODULATE, REPLACE", "", "", 0.2f, 0.24f, 0.16f },
    { "MODULATE", "DIFFUSE", "", 0.2f, 0.24f, 0.16f },
    { "MODULATE", "FACTOR", "", 0.1f, 0.2f, 0.8f },
    { "SELECTARG2", "", "COMPLEMENT", 0, 0.4f, 0.8f },
    { "MODULATE", "FACTOR", "ALPHAREPLICATE", 0.05f, 0.1f, 0.2f }
  };
  for (const auto & m : modes) {
    multi->mode = m.mode;
    multi->source = m.source;
    multi->function = m.function;
    expect(m.r, m.g, m.b, std::string(m.mode) + " " + m.source + " " + m.function);
  }
  // DOTPRODUCT3 of two vectors along z.
  material->diffuseColor.setValue(0.5f, 0.5f, 1);
  multi->texture.setValue(makePixels(1, 1, 3, { 128, 128, 255 }));
  multi->mode = "DOTPRODUCT3";
  multi->source.setNum(0);
  multi->function.setNum(0);
  expect(1, 1, 1, "DOTPRODUCT3");

  // Two textures. A color node is not ignored here.
  multi->mode.setNum(0);
  multi->texture.set1Value(0, rgb);
  multi->texture.set1Value(1, gray);
  material->diffuseColor.setValue(1, 1, 1);
  expect(0, 0.25f, 0.5f, "two textures");
  set->color = colors;
  colors->color.setValue(1, 1, 0);
  expect(0, 0.25f, 0, "two textures and a color node");
  set->color = NULL;
  // Each with its own coordinates.
  multi->texture.set1Value(0, makePixels(1, 1, 3, { 255, 255, 255 }));
  multi->texture.set1Value(1, four);
  SoX3DMultiTextureCoordinate * texcoords = new SoX3DMultiTextureCoordinate;
  SoX3DTextureCoordinate * same = new SoX3DTextureCoordinate;
  same->point.setNum(4);
  for (int i = 0; i < 4; i++) same->point.set1Value(i, SbVec2f(0.75f, 0.25f));
  texcoords->texCoord.set1Value(0, new SoX3DTextureCoordinateGenerator);
  texcoords->texCoord.set1Value(1, same);
  set->texCoord = texcoords;
  expect(0, 1, 0, "texture coordinates for the second texture");
  // The same texture nodes combined in another way.
  SoX3DShape * other = new SoX3DShape;
  SoX3DAppearance * otherappearance = new SoX3DAppearance;
  SoX3DMultiTexture * othermulti = new SoX3DMultiTexture;
  othermulti->texture = multi->texture;
  othermulti->mode.set1Value(0, "MODULATE");
  othermulti->mode.set1Value(1, "SELECTARG2");
  otherappearance->texture = othermulti;
  otherappearance->material = material;
  other->appearance = otherappearance;
  other->geometry = set;
  root->addChild(other);
  SoX3DTransform * front = new SoX3DTransform;
  front->translation.setValue(1, 0, 1); // the right half
  front->addChild(other);
  root->replaceChild(other, front);
  for (int frame = 0; frame < 3; frame++) {
    check(renderer.render(root) && near(pixel(renderer, 30, 60), SbVec3f(0, 1, 0)) &&
          near(pixel(renderer, 80, 60), SbVec3f(1, 1, 1)), "textures shared by two shapes");
  }
  for (SoNode * node : all) node->unref();
  colors->unref();
  four->unref();
  material->unref();
  root->unref();
}

// *************************************************************************
// Lights, bindable nodes and time

int maxlights;
SoCallbackAction::Response countLights(void * shape, SoCallbackAction * action, const SoNode * node)
{
  if (node == shape) maxlights = SoLightElement::getLights(action->getState()).getLength();
  return SoCallbackAction::CONTINUE;
}

int getNumLights(SoNode * root, SoNode * shape)
{
  maxlights = -1;
  SoCallbackAction action;
  action.addPreCallback(shape->getTypeId(), countLights, shape);
  action.apply(root);
  return maxlights;
}

void testLights()
{
  // A light after the shape, in a group with another group.
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  SoX3DTransform * transform = new SoX3DTransform;
  root->addChild(transform);
  SoX3DShape * shape = new SoX3DShape;
  transform->addChild(shape);
  SoX3DMaterial * material = new SoX3DMaterial;
  material->ambientIntensity = 0.5f;
  SoX3DAppearance * appearance = new SoX3DAppearance;
  appearance->material = material;
  material->diffuseColor.setValue(1, 1, 1);
  shape->appearance = appearance;
  SoX3DBox * box = new SoX3DBox;
  shape->geometry = box;
  SoX3DDirectionalLight * light = new SoX3DDirectionalLight;
  light->ref();
  transform->addChild(light);
  check(getNumLights(root, box) == 1, "light after the shape, once");
  transform->removeChild(light);
  SoX3DGroup * other = new SoX3DGroup;
  other->addChild(light);
  root->addChild(other);
  check(getNumLights(root, box) == 0, "light in another group");
  root->addChild(light);
  check(getNumLights(root, box) == 1, "light in a parent group");
  transform->addChild(light);
  check(getNumLights(root, box) == 1, "the same light twice");
  transform->translation.setValue(1, 0, 0);
  check(getNumLights(root, box) == 2, "the same light in two coordinate systems");
  light->on = FALSE;
  check(getNumLights(root, box) == 0, "light which is off");
  light->on = TRUE;
  transform->removeChild(light);
  transform->translation.setValue(0, 0, 0);

  SoSeparator * scene = new SoSeparator;
  scene->ref();
  SoOrthographicCamera * camera = new SoOrthographicCamera;
  camera->position.setValue(0, 0, 10);
  camera->nearDistance = 1;
  camera->farDistance = 20;
  camera->height = 1;
  scene->addChild(camera);
  SoEnvironment * environment = new SoEnvironment;
  environment->ambientIntensity = 0; // the default is not zero
  scene->addChild(environment);
  scene->addChild(root);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  const auto expect = [&](float r, float g, float b, const std::string & what) {
    for (int frame = 0; frame < 3; frame++) {
      check(renderer.render(scene), "render");
      const SbVec3f color = pixel(renderer, 50, 50);
      check((color - SbVec3f(r, g, b)).length() < 0.02f, what + ": " + std::to_string(color[0]) +
            " " + std::to_string(color[1]) + " " + std::to_string(color[2]));
    }
  };
  if (!renderer.render(scene)) {
    light->unref();
    scene->unref();
    root->unref();
    throw Skip();
  }
  expect(1, 1, 1, "light from the front");
  light->color.setValue(1, 0.5f, 0);
  light->intensity = 0.5f;
  expect(0.5f, 0.25f, 0, "color and intensity");
  light->ambientIntensity = 0.4f;
  expect(0.7f, 0.35f, 0, "ambient intensity");
  light->direction.setValue(0, 0, 1);
  expect(0.2f, 0.1f, 0, "light from behind");
  transform->rotation.setValue(SbVec3f(0, 1, 0), float(M_PI));
  root->removeChild(light);
  transform->addChild(light);
  expect(0.7f, 0.35f, 0, "the light is in the coordinate system of the group");
  light->unref();
  scene->unref();
  root->unref();
}

struct Events {
  std::string text;
};
template <class Field> std::string eventText(const Field & field);
template <> std::string eventText(const SoSFString & field) { return field.getValue().getString(); }
std::string eventText(const SbVec3f & v)
{
  char buffer[96];
  // Rounded, and without a sign for zero.
  const auto round = [](float x) { return double(std::round(x * 1000) / 1000 + 0.0f); };
  snprintf(buffer, sizeof(buffer), "(%g %g %g)", round(v[0]), round(v[1]), round(v[2]));
  return buffer;
}
template <> std::string eventText(const SoSFVec3f & field) { return eventText(field.getValue()); }
template <> std::string eventText(const SoSFInt32 & field) { return std::to_string(field.getValue()); }
template <> std::string eventText(const SoSFBool & field) { return field.getValue() ? "TRUE" : "FALSE"; }
template <> std::string eventText(const SoSFFloat & field)
{
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%g", double(field.getValue()));
  return buffer;
}
template <> std::string eventText(const SoSFTime & field)
{
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%.10g", field.getValue().getValue());
  return buffer;
}

// Records the events of a field.
template <class Field> class Recorder {
public:
  Recorder(Events & destination, Field & source, const char * label)
    : events(destination), field(source), name(label), sensor(changed, this)
  {
    this->sensor.setPriority(0);
    this->sensor.attach(&source);
  }
private:
  static void changed(void * closure, SoSensor *) {
    Recorder * r = static_cast<Recorder *>(closure);
    r->events.text += (r->events.text.empty() ? "" : " ") + r->name + "=" + eventText(r->field);
  }
  Events & events;
  Field & field;
  std::string name;
  SoFieldSensor sensor;
};

void testBindable()
{
  SoX3DViewpoint * viewpoint = new SoX3DViewpoint;
  viewpoint->ref();
  Events events;
  Recorder<SoSFBool> bound(events, viewpoint->isBound, "isBound");
  viewpoint->set_bind = TRUE;
  viewpoint->set_bind = TRUE;
  check(events.text == "isBound=TRUE" && viewpoint->bindTime.getValue().getValue() > 0, "bind");
  SoX3DViewpoint * copy = static_cast<SoX3DViewpoint *>(viewpoint->copy());
  copy->ref();
  check(!copy->isBound.getValue(), "a copy is not bound");
  copy->unref();
  viewpoint->set_bind = FALSE;
  check(events.text == "isBound=TRUE isBound=FALSE", "unbind");

  viewpoint->position.setValue(1, 0, 5);
  viewpoint->centerOfRotation.setValue(1, 0, -5);
  viewpoint->orientation.setValue(SbVec3f(0, 1, 0), 0.5f);
  viewpoint->fieldOfView = 1;
  SbMatrix matrix;
  matrix.setTransform(SbVec3f(10, 0, 0), SbRotation(SbVec3f(0, 1, 0), 0.25f), SbVec3f(2, 2, 2));
  SoPerspectiveCamera * camera = new SoPerspectiveCamera;
  camera->ref();
  viewpoint->setupCamera(camera, matrix);
  SbVec3f expected;
  matrix.multVecMatrix(SbVec3f(1, 0, 5), expected);
  check(near(camera->position.getValue(), expected), "camera position");
  check(camera->orientation.getValue().equals(SbRotation(SbVec3f(0, 1, 0), 0.75f), 1e-5f), "camera orientation");
  check(camera->heightAngle.getValue() == 1 && std::fabs(camera->focalDistance.getValue() - 20) < 1e-3f,
        "camera angle and focal distance");
  camera->unref();
  viewpoint->unref();
}

void setTime(double now)
{
  static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"))->setValue(SbTime(now));
}

void testTime()
{
  SoDB::setRealTimeInterval(SbTime::zero()); // the test sets the time
  setTime(1000);
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  SoX3DTimeSensor * sensor = new SoX3DTimeSensor;
  sensor->ref();
  Recorder<SoSFBool> r1(events, sensor->isActive, "active");
  Recorder<SoSFBool> r2(events, sensor->isPaused, "paused");
  Recorder<SoSFTime> r3(events, sensor->cycleTime, "cycle");
  Recorder<SoSFFloat> r4(events, sensor->fraction_changed, "fraction");
  Recorder<SoSFTime> r5(events, sensor->time, "time");
  setTime(1001);
  expect("", "nothing by default");

  // One cycle.
  sensor->cycleInterval = SbTime(4.0);
  sensor->startTime = SbTime(1002.0);
  setTime(1001.5);
  expect("", "before it starts");
  setTime(1003);
  expect("active=TRUE cycle=1002 fraction=0.25 time=1003", "start");
  setTime(1004);
  expect("fraction=0.5 time=1004", "running");
  check(sensor->elapsedTime.getValue().getValue() == 2.0, "elapsed time");
  setTime(1007);
  expect("fraction=1 time=1006 active=FALSE", "end of the cycle");
  setTime(1008);
  expect("", "after the end");
  // A cycle which is shorter than the time between updates.
  sensor->cycleInterval = SbTime(0.25);
  sensor->startTime = SbTime(1008.5);
  setTime(1009);
  expect("active=TRUE cycle=1008.5 fraction=1 time=1008.75", "short cycle");
  setTime(1009.5);
  expect("active=FALSE", "end of a short cycle");

  // A loop with a stop time.
  sensor->cycleInterval = SbTime(2.0);
  sensor->loop = TRUE;
  sensor->stopTime = SbTime(1015.0);
  sensor->startTime = SbTime(1010.0);
  setTime(1010);
  expect("active=TRUE cycle=1010 fraction=0 time=1010", "start of a loop");
  setTime(1012);
  expect("cycle=1012 fraction=1 time=1012", "the end of a cycle has fraction 1");
  setTime(1013);
  expect("fraction=0.5 time=1013", "second cycle");
  setTime(1014.5);
  expect("cycle=1014 fraction=0.25 time=1014.5", "third cycle");
  setTime(1016);
  expect("fraction=0.5 time=1015 active=FALSE", "stop time");
  setTime(1017);
  expect("", "after the stop time");

  // What is ignored while active.
  sensor->startTime = SbTime(1018.0);
  setTime(1018);
  events.text.clear();
  sensor->startTime = SbTime(1019.0);
  sensor->cycleInterval = SbTime(5.0);
  check(sensor->startTime.getValue().getValue() == 1018 && sensor->cycleInterval.getValue().getValue() == 2,
        "fields which can not be changed");
  sensor->stopTime = SbTime(1000.0);
  setTime(1018.5);
  expect("fraction=0.25 time=1018.5", "stop time before the start time");
  sensor->loop = FALSE;
  setTime(1019);
  expect("fraction=0.5 time=1019", "loop turned off");
  setTime(1021);
  expect("fraction=1 time=1020 active=FALSE", "stops at the end of the cycle");

  // Restart as the standard describes.
  sensor->loop = TRUE;
  sensor->startTime = SbTime(1022.0);
  setTime(1023);
  events.text.clear();
  sensor->stopTime = SbTime(1023.0);
  expect("active=FALSE", "stop now");
  sensor->startTime = SbTime(1023.5);
  setTime(1024);
  expect("active=TRUE cycle=1023.5 fraction=0.25 time=1024", "restart");

  // Pause for 10 seconds.
  sensor->pauseTime = SbTime(1024.5);
  setTime(1025);
  expect("fraction=0.5 time=1024.5 paused=TRUE", "pause");
  setTime(1030);
  expect("", "paused");
  sensor->resumeTime = SbTime(1034.5);
  setTime(1034);
  expect("", "still paused");
  setTime(1035);
  expect("paused=FALSE fraction=0.75 time=1035", "resume");
  check(std::fabs(sensor->elapsedTime.getValue().getValue() - 1.5) < 1e-6, "elapsed time without the pause");
  setTime(1036);
  expect("cycle=1035.5 fraction=0.25 time=1036", "cycle after a pause");
  sensor->enabled = FALSE;
  expect("active=FALSE", "disable");
  setTime(1037);
  expect("", "disabled");
  sensor->pauseTime = SbTime(0.0);
  sensor->resumeTime = SbTime(0.0);
  sensor->enabled = TRUE;
  setTime(1038);
  check(sensor->isActive.getValue(), "enabled again");
  SoX3DTimeSensor * copy = static_cast<SoX3DTimeSensor *>(sensor->copy());
  copy->ref();
  check(!copy->isActive.getValue(), "copy is not active yet");
  setTime(1039);
  check(copy->isActive.getValue(), "copy is active");
  copy->unref();

  // Would have ended before it was made.
  SoX3DTimeSensor * old = new SoX3DTimeSensor;
  old->ref();
  old->startTime = SbTime(900.0);
  setTime(1040);
  check(!old->isActive.getValue(), "ended before the scene was read");
  old->cycleInterval = SbTime(0.0);
  old->loop = TRUE;
  setTime(1041);
  check(!old->isActive.getValue(), "cycle without a length");
  old->unref();

  // Drives an interpolator.
  SoX3DScalarInterpolator * interpolator = new SoX3DScalarInterpolator;
  interpolator->ref();
  const float keys[] = { 0, 1 }, values[] = { 10, 20 };
  interpolator->key.setValues(0, 2, keys);
  interpolator->keyValue.setValues(0, 2, values);
  interpolator->set_fraction.connectFrom(&sensor->fraction_changed);
  sensor->stopTime = SbTime(1042.0);
  setTime(1042);
  sensor->cycleInterval = SbTime(10.0);
  sensor->startTime = SbTime(1043.0);
  setTime(1046);
  check(std::fabs(interpolator->value_changed.getValue() - 13) < 1e-4f, "route to an interpolator");
  interpolator->unref();
  sensor->unref();
  setTime(1050); // must not use the destroyed nodes
}

// The lower left pixel tells which side it is, and the others are green.
SbBool readSideImage(const SbString & filename, SbImage * image, void *)
{
  const char * names[] = { "front", "back", "left", "right", "top", "bottom" };
  for (int i = 0; i < 6; i++) {
    if (!strstr(filename.getString(), (std::string("x3dside") + names[i] + ".x3dtest").c_str())) continue;
    unsigned char bytes[12] = { 255, 0, static_cast<unsigned char>((i + 1) * 40),
                                0, 255, 0, 0, 255, 0, 0, 255, 0 };
    image->setValue(SbVec2s(2, 2), 3, bytes);
    return TRUE;
  }
  return FALSE;
}

class Messages {
public:
  Messages() {
    SoReadError::setHandlerCallback(store, &this->errors);
    SoDebugError::setHandlerCallback(store, &this->warnings);
  }
  ~Messages() {
    SoReadError::setHandlerCallback(SoReadError::getHandlerCallback(), NULL);
    SoDebugError::setHandlerCallback(print, NULL);
    SoReadError::setHandlerCallback(print, NULL);
  }
  std::string errors, warnings;
private:
  static void store(const SoError * error, void * data) {
    *static_cast<std::string *>(data) += std::string(error->getDebugString().getString()) + "\n";
  }
  static void print(const SoError * error, void *) {
    std::cerr << error->getDebugString().getString() << '\n';
  }
};

SoX3DScene * readClassic(const std::string & nodes);
void checkWritten(SoX3DScene * scene, const std::string & what);

// Coin joins several events for a field if they are in the same notification, so
// this is for events which are processed one at a time.
void testEvents()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  {
    SoX3DBooleanFilter * filter = new SoX3DBooleanFilter;
    filter->ref();
    Recorder<SoSFBool> r1(events, filter->inputTrue, "true"), r2(events, filter->inputFalse, "false");
    Recorder<SoSFBool> r3(events, filter->inputNegate, "negate");
    filter->set_boolean = TRUE;
    expect("true=TRUE negate=FALSE", "BooleanFilter");
    filter->set_boolean = FALSE;
    expect("false=FALSE negate=TRUE", "BooleanFilter");
    filter->set_boolean = FALSE;
    expect("false=FALSE negate=TRUE", "BooleanFilter with the same value");
    filter->unref();
  }
  {
    SoX3DBooleanToggle * toggle = new SoX3DBooleanToggle;
    toggle->ref();
    Recorder<SoSFBool> r1(events, toggle->toggle, "toggle");
    toggle->set_boolean = TRUE;
    toggle->set_boolean = FALSE;
    expect("toggle=TRUE", "BooleanToggle");
    toggle->set_boolean = TRUE;
    expect("toggle=FALSE", "BooleanToggle");
    toggle->unref();
  }
  {
    SoX3DBooleanTrigger * trigger = new SoX3DBooleanTrigger;
    trigger->ref();
    SoX3DIntegerTrigger * integer = new SoX3DIntegerTrigger;
    integer->ref();
    SoX3DTimeTrigger * time = new SoX3DTimeTrigger;
    time->ref();
    integer->integerKey = 7;
    integer->set_boolean.connectFrom(&trigger->triggerTrue, FALSE, TRUE);
    time->set_boolean.connectFrom(&trigger->triggerTrue, FALSE, TRUE);
    Recorder<SoSFBool> r1(events, trigger->triggerTrue, "true");
    Recorder<SoSFInt32> r2(events, integer->triggerValue, "value");
    const double before = SbTime::getTimeOfDay().getValue();
    trigger->set_triggerTime = SbTime(5);
    expect("true=TRUE value=7", "triggers");
    const double sent = time->triggerTime.getValue().getValue();
    check(sent >= before && sent <= SbTime::getTimeOfDay().getValue(), "TimeTrigger");
    integer->set_boolean.disconnect();
    integer->set_boolean = FALSE;
    expect("value=7", "IntegerTrigger with FALSE");
    // A copy does not send an event.
    SoX3DIntegerTrigger * copy = static_cast<SoX3DIntegerTrigger *>(integer->copy());
    copy->ref();
    copy->integerKey = 8;
    copy->set_boolean = TRUE;
    check(copy->triggerValue.getValue() == 8, "copy of a trigger");
    expect("", "the original of the copy");
    copy->unref();
    trigger->unref();
    integer->unref();
    time->unref();
  }
  {
    SoX3DIntegerSequencer * sequencer = new SoX3DIntegerSequencer;
    sequencer->ref();
    static const float keys[] = { 0, 0.25f, 0.5f };
    static const int32_t values[] = { 10, 20, 30 };
    sequencer->key.setValues(0, 3, keys);
    sequencer->keyValue.setValues(0, 3, values);
    Recorder<SoSFInt32> r1(events, sequencer->value_changed, "value");
    for (int i = -1; i <= 10; i++) sequencer->set_fraction = i / 10.0f;
    expect("value=10 value=20 value=30", "one event for each interval");
    sequencer->next = TRUE;
    sequencer->next = FALSE;
    sequencer->next = TRUE;
    sequencer->previous = TRUE;
    sequencer->previous = TRUE;
    sequencer->previous = FALSE;
    expect("value=10 value=20 value=10 value=30", "next and previous");
    sequencer->keyValue.setNum(1);
    sequencer->previous = TRUE;
    expect("value=10", "fewer values than before");
    sequencer->keyValue.setNum(0);
    sequencer->previous = TRUE;
    sequencer->next = TRUE;
    sequencer->set_fraction = 0;
    expect("", "no values");
    sequencer->unref();

    SoX3DBooleanSequencer * booleans = new SoX3DBooleanSequencer;
    booleans->ref();
    booleans->keyValue.set1Value(0, FALSE);
    booleans->keyValue.set1Value(1, TRUE);
    Recorder<SoSFBool> r2(events, booleans->value_changed, "value");
    booleans->next = TRUE;
    booleans->next = TRUE;
    expect("value=FALSE value=TRUE", "BooleanSequencer");
    booleans->unref();
  }
  {
    // A loop of two filters would never end if each output could send again.
    SoX3DBooleanFilter * a = new SoX3DBooleanFilter, * b = new SoX3DBooleanFilter;
    a->ref();
    b->ref();
    b->set_boolean.connectFrom(&a->inputNegate, FALSE, TRUE);
    a->set_boolean.connectFrom(&b->inputNegate, FALSE, TRUE);
    Recorder<SoSFBool> r1(events, a->inputNegate, "a"), r2(events, b->inputNegate, "b");
    Messages messages;
    a->set_boolean = TRUE;
    expect("a=FALSE b=TRUE", "loop");
    a->set_boolean = FALSE;
    expect("a=TRUE b=FALSE", "loop with the next event");
    check(messages.warnings.empty() && messages.errors.empty(), "messages for a loop");
    a->set_boolean.disconnect();
    b->set_boolean.disconnect();
    a->unref();
    b->unref();
  }
  {
    // A long chain, where all events have the time of the first one.
    std::vector<SoX3DTimeTrigger *> times;
    std::vector<SoX3DBooleanTrigger *> booleans;
    for (int i = 0; i < 100; i++) {
      times.push_back(new SoX3DTimeTrigger);
      booleans.push_back(new SoX3DBooleanTrigger);
      times[i]->ref();
      booleans[i]->ref();
      booleans[i]->set_triggerTime.connectFrom(&times[i]->triggerTime, FALSE, TRUE);
      if (i > 0) times[i]->set_boolean.connectFrom(&booleans[i - 1]->triggerTrue, FALSE, TRUE);
    }
    times[0]->set_boolean = TRUE;
    const SbTime first = times[0]->triggerTime.getValue();
    check(first != SbTime::zero() && times[99]->triggerTime.getValue() == first, "one time in a cascade");
    SbTime::sleep(2);
    times[0]->set_boolean = TRUE;
    check(times[99]->triggerTime.getValue() > first, "another time in the next cascade");

    // Events from a time sensor have its time.
    SoDB::setRealTimeInterval(SbTime::zero());
    setTime(1000);
    SoX3DTimeSensor * sensor = new SoX3DTimeSensor;
    sensor->ref();
    sensor->startTime = SbTime(1001);
    times[0]->set_boolean.connectFrom(&sensor->isActive, FALSE, TRUE);
    setTime(1001.5);
    check(sensor->isActive.getValue() && times[99]->triggerTime.getValue() == SbTime(1001.5),
          "events from a time sensor");
    for (int i = 0; i < 100; i++) {
      times[i]->unref();
      booleans[i]->unref();
    }
    sensor->unref();
  }
  {
    // Viewpoints which bind each other.
    SoX3DViewpoint * a = new SoX3DViewpoint, * b = new SoX3DViewpoint;
    a->ref();
    b->ref();
    b->set_bind.connectFrom(&a->isBound, FALSE, TRUE);
    a->set_bind.connectFrom(&b->isBound, FALSE, TRUE);
    Messages messages;
    a->set_bind = TRUE;
    check(a->isBound.getValue() && b->isBound.getValue() && messages.warnings.empty(), "loop with binding");
    check(a->bindTime.getValue() == b->bindTime.getValue(), "same time for binding");
    a->set_bind.disconnect();
    b->set_bind.disconnect();
    a->unref();
    b->unref();
  }
}

void testSwitch()
{
  SoX3DSwitch * node = new SoX3DSwitch;
  node->ref();
  SoX3DBox * boxes[3];
  for (int i = 0; i < 3; i++) {
    boxes[i] = new SoX3DBox;
    boxes[i]->size.setValue(float(2 * i + 2), 2, 2);
    node->addChild(boxes[i]);
  }
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(0.5f, 0.5f, 10), SbVec3f(0, 0, -1));
  for (int i = -2; i < 5; i++) {
    node->whichChoice = i;
    const bool valid = i >= 0 && i < 3;
    check(node->getChosenChild() == (valid ? boxes[i] : NULL), "getChosenChild");
    bbox.apply(node);
    check(valid ? near(bbox.getBoundingBox().getMax(), SbVec3f(float(i + 1), 1, 1)) :
          bbox.getBoundingBox().isEmpty(), "bounding box of the choice");
    pick.apply(node);
    check(valid ? pick.getPickedPoint() && pick.getPickedPoint()->getPath()->getTail() == boxes[i] :
          !pick.getPickedPoint(), "pick the choice");
    SoGetPrimitiveCountAction count;
    count.apply(node);
    check(count.getTriangleCount() == (valid ? 12 : 0), "primitive count of the choice");
    SoSearchAction search;
    search.setType(SoX3DBox::getClassTypeId());
    search.setInterest(SoSearchAction::ALL);
    search.apply(node);
    check(search.getPaths().getLength() == (valid ? 1 : 0), "search");
    search.setSearchingAll(TRUE);
    search.apply(node);
    check(search.getPaths().getLength() == 3, "search all");
  }

  // Paths, inside a group.
  SoX3DGroup * root = new SoX3DGroup;
  root->ref();
  root->addChild(node);
  SoPath * path = new SoPath(root);
  path->ref();
  path->append(0);
  path->append(1);
  node->whichChoice = 1;
  bbox.apply(path);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(2, 1, 1)), "path to the choice");
  node->whichChoice = 0;
  bbox.apply(path);
  check(bbox.getBoundingBox().isEmpty(), "path to another child");
  path->unref();

  // Lights in it, both for the group and all of the scene.
  SoX3DDirectionalLight * light = new SoX3DDirectionalLight;
  SoX3DGroup * lit = new SoX3DGroup;
  lit->addChild(light);
  SoX3DBox * inside = new SoX3DBox;
  lit->addChild(inside);
  node->addChild(lit);
  SoX3DBox * outside = new SoX3DBox;
  root->addChild(outside);
  node->whichChoice = 3;
  check(getNumLights(root, inside) == 1 && getNumLights(root, outside) == 0, "light in a switch");
  SoX3DScene * scene = new SoX3DScene;
  scene->ref();
  scene->addChild(root);
  light->global = TRUE;
  check(getNumLights(scene, outside) == 1, "global light in a switch");
  node->whichChoice = 0;
  check(getNumLights(scene, outside) == 0, "global light which is not used");
  node->whichChoice = 3;
  check(getNumLights(scene, outside) == 1, "global light which is used again");
  scene->unref();
  root->unref();
  node->unref();
}

void testElevationGrid()
{
  SoX3DElevationGrid * grid = new SoX3DElevationGrid;
  grid->ref();
  check(getTriangles(grid).points.empty(), "empty grid");
  grid->xDimension = 3;
  grid->zDimension = 2;
  grid->xSpacing = 2;
  grid->zSpacing = 3;
  static const float heights[] = { 0, 0, 0, 0, 1, 0 };
  grid->set_height.setValues(0, 6, heights);
  check(grid->height.getNum() == 6, "set_height");
  Triangles t = getTriangles(grid);
  // From the first corner to the opposite one, in the order of the standard.
  static const float expected[][3] = {
    { 0, 0, 0 }, { 0, 0, 3 }, { 2, 1, 3 }, { 0, 0, 0 }, { 2, 1, 3 }, { 2, 0, 0 },
    { 2, 0, 0 }, { 2, 1, 3 }, { 4, 0, 3 }, { 2, 0, 0 }, { 4, 0, 3 }, { 4, 0, 0 } };
  check(t.points.size() == 12, "two quadrilaterals");
  for (int i = 0; i < 4; i++) {
    // Any of the corners can be the first.
    bool same = false;
    for (int j = 0; j < 3; j++) {
      bool all = true;
      for (int k = 0; k < 3; k++) all = all && near(t.points[3 * i + (j + k) % 3], SbVec3f(expected[3 * i + k]));
      same = same || all;
    }
    check(same, "triangle " + std::to_string(i));
    check(triangleNormal(t, i)[1] > 0, "the front is up");
  }
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  bbox.apply(grid);
  check(near(bbox.getBoundingBox().getMin(), SbVec3f(0, 0, 0)) &&
        near(bbox.getBoundingBox().getMax(), SbVec3f(4, 1, 3)), "bounding box");
  grid->ccw = FALSE;
  check(triangleNormal(getTriangles(grid), 0)[1] < 0 || getTriangles(grid).normals[0][1] < 0, "clockwise");
  grid->ccw = TRUE;

  // Pick from above, and not from below as it is solid.
  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(1.9f, 10, 2.9f), SbVec3f(0, -1, 0));
  pick.apply(grid);
  check(pick.getPickedPoint() != NULL, "pick from above");

  // Colors and normals.
  grid->color = makeColors(6);
  t = getTriangles(grid);
  for (size_t i = 0; i < t.points.size(); i++) {
    const int index = int(t.points[i][0] / 2 + 3 * (t.points[i][2] / 3) + 0.5f);
    check(t.colors[i] == getTriangles(grid).colors[i] &&
          t.colors[i] == static_cast<SoX3DColor *>(grid->color.getValue())->color[index], "color for each vertex");
  }
  grid->colorPerVertex = FALSE;
  t = getTriangles(grid);
  check(t.colors[0] == SbColor(1, 0, 0) && t.colors[6] == SbColor(0, 1, 0), "color for each quadrilateral");
  SoX3DNormal * normal = new SoX3DNormal;
  normal->vector.set1Value(0, 0, 0, 1);
  normal->vector.set1Value(1, 1, 0, 0);
  grid->normal = normal;
  grid->normalPerVertex = FALSE;
  t = getTriangles(grid);
  check(near(t.normals[0], SbVec3f(0, 0, 1)) && near(t.normals[6], SbVec3f(1, 0, 0)), "normal for each quadrilateral");
  grid->normal = NULL;
  grid->normalPerVertex = TRUE;
  grid->creaseAngle = 3;
  t = getTriangles(grid);
  SbVec3f shared;
  int found = 0;
  for (size_t i = 0; i < t.points.size(); i++) {
    if (!near(t.points[i], SbVec3f(2, 0, 0))) continue;
    check(found++ == 0 || near(shared, t.normals[i]), "smooth normals");
    shared = t.normals[i];
  }

  SoSeparator * textured = new SoSeparator;
  textured->ref();
  SoTexture2 * texture = new SoTexture2;
  const unsigned char pixels[] = { 0, 255 };
  texture->image.setValue(SbVec2s(2, 1), 1, pixels);
  textured->addChild(texture);
  textured->addChild(grid);
  t = getTriangles(textured);
  for (size_t i = 0; i < t.points.size(); i++) {
    check(near(SbVec3f(t.texcoords[i][0], t.texcoords[i][1], 0),
               SbVec3f(t.points[i][0] / 4, t.points[i][2] / 3, 0)), "default texture coordinates");
  }
  textured->unref();

  // Changes, and dimensions which do not match.
  grid->height.set1Value(0, 5.0f);
  bbox.apply(grid);
  check(bbox.getBoundingBox().getMax()[1] == 5, "changed height");
  SoX3DElevationGrid * copy = static_cast<SoX3DElevationGrid *>(grid->copy());
  copy->ref();
  check(getTriangles(copy).points.size() == 12, "copy");
  copy->unref();
  {
    Messages messages;
    grid->zDimension = 2147483647;
    check(getTriangles(grid).points.size() == 12, "too few heights");
    check(messages.warnings.find("There are only 6 heights") != std::string::npos, messages.warnings);
  }
  grid->xDimension = 2147483647;
  check(getTriangles(grid).points.empty(), "too few heights for a row");
  grid->xDimension = -1;
  grid->zDimension = -1;
  check(getTriangles(grid).points.empty(), "negative dimensions");
  grid->xDimension = 1;
  grid->zDimension = 6;
  check(getTriangles(grid).points.empty(), "one column");
  grid->unref();
}

void testPointLights()
{
  // A white square facing the camera, 2 from the light.
  SoSeparator * scene = new SoSeparator;
  scene->ref();
  SoOrthographicCamera * camera = new SoOrthographicCamera;
  camera->position.setValue(0, 0, 10);
  camera->nearDistance = 1;
  camera->farDistance = 20;
  camera->height = 4;
  scene->addChild(camera);
  SoEnvironment * environment = new SoEnvironment;
  environment->ambientIntensity = 0;
  scene->addChild(environment);
  SoX3DGroup * root = new SoX3DGroup;
  scene->addChild(root);
  SoX3DShape * shape = new SoX3DShape;
  SoX3DAppearance * appearance = new SoX3DAppearance;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor.setValue(1, 1, 1);
  material->ambientIntensity = 1;
  appearance->material = material;
  shape->appearance = appearance;
  // Fine enough for the lighting to be right between the vertices.
  SoX3DElevationGrid * grid = new SoX3DElevationGrid;
  grid->xDimension = 81;
  grid->zDimension = 81;
  grid->xSpacing = 0.05f;
  grid->zSpacing = 0.05f;
  grid->height.setNum(81 * 81);
  float * heights = grid->height.startEditing();
  std::fill(heights, heights + 81 * 81, 0.0f);
  grid->height.finishEditing();
  shape->geometry = grid;
  SoX3DTransform * transform = new SoX3DTransform;
  transform->rotation.setValue(SbVec3f(1, 0, 0), float(M_PI) / 2); // up is towards the camera
  transform->translation.setValue(-2, 2, 0);
  transform->addChild(shape);
  root->addChild(transform);

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  if (!renderer.render(scene)) {
    scene->unref();
    throw Skip();
  }
  const auto expect = [&](int x, float value, const std::string & what) {
    for (int frame = 0; frame < 2; frame++) {
      check(renderer.render(scene), "render");
      const float red = pixel(renderer, x, 50)[0];
      check(std::fabs(red - value) < 0.03f, what + ": " + std::to_string(red) + " instead of " + std::to_string(value));
    }
  };
  // What is lit by a light 2 in front, at 1 from the middle.
  const float side = std::cos(std::atan(0.5f));
  expect(50, 0, "no light");
  SoX3DPointLight * point = new SoX3DPointLight;
  point->location.setValue(0, 0, 2);
  root->addChild(point); // after the shape
  expect(50, 1, "PointLight");
  expect(75, side, "PointLight at the side");
  point->attenuation.setValue(0, 1, 0);
  expect(50, 0.5f, "linear attenuation");
  point->attenuation.setValue(0, 0, 1);
  expect(50, 0.25f, "quadratic attenuation");
  point->attenuation.setValue(2, 0, 0);
  expect(50, 0.5f, "constant attenuation");
  point->attenuation.setValue(0, 0, 0);
  expect(50, 1, "no attenuation");
  point->intensity = 0.25f;
  point->ambientIntensity = 0.5f;
  expect(50, 0.75f, "intensity and ambient intensity");
  point->on = FALSE;
  expect(50, 0, "PointLight which is off");
  root->removeChild(point);

  SoX3DSpotLight * spot = new SoX3DSpotLight;
  spot->location.setValue(0, 0, 2);
  root->addChild(spot);
  const float angle = std::atan(0.5f); // 1 from the middle
  spot->beamWidth = 0.7f;
  spot->cutOffAngle = 0.7f;
  expect(50, 1, "SpotLight");
  expect(75, side, "inside the beam");
  expect(95, 0, "outside the cut off angle");
  spot->beamWidth = 2; // the same as the cut off angle
  expect(75, side, "beam width larger than the cut off angle");
  spot->beamWidth = angle - 0.3f;
  spot->cutOffAngle = angle + 0.3f;
  expect(50, 1, "the middle of the light");
  expect(75, side / 2, "between the angles");
  spot->attenuation.setValue(0, 1, 0);
  expect(50, 0.5f, "attenuation of a SpotLight");
  spot->attenuation.setValue(1, 0, 0);
  spot->direction.setValue(1, 0, -2);
  expect(75, side, "direction");
  spot->direction.setValue(0, 0, 1);
  spot->ambientIntensity = 0.5f;
  expect(50, 0, "ambient light outside the cone");
  scene->unref();

  // They are for all of the scene by default.
  SoX3DScene * x3d = readClassic("Group { children [ PointLight { } SpotLight { } ] } Shape { geometry DEF BOX Box { } }");
  check(x3d && getNumLights(x3d, x3d->getNamedNode("BOX")) == 2, "global by default");
  x3d->unref();
}

// *************************************************************************
// Sensors for what the user does

// A scene seen from 0 0 10, with 0.1 for each pixel and 0 0 in the middle.
class User {
public:
  User(const std::string & nodes, bool perspective = false) : root(new SoSeparator), time(100)
  {
    this->root->ref();
    if (perspective) this->camera = new SoPerspectiveCamera;
    else {
      SoOrthographicCamera * orthographic = new SoOrthographicCamera;
      orthographic->height = 10;
      this->camera = orthographic;
    }
    this->camera->position.setValue(0, 0, 10);
    this->camera->nearDistance = 1;
    this->camera->farDistance = 100;
    this->root->addChild(this->camera);
    this->scene = readClassic(nodes);
    check(this->scene != NULL, "scene for events");
    this->root->addChild(this->scene);
    this->scene->unref(); // that of readClassic()
  }
  ~User() { this->root->unref(); }
  template <class Node> Node * get(const char * name)
  {
    SoNode * node = this->scene->getNamedNode(name);
    check(node && node->isOfType(Node::getClassTypeId()), std::string("no node ") + name);
    return static_cast<Node *>(node);
  }
  bool send(SoEvent & event, float x, float y)
  {
    event.setTime(SbTime(this->time += 1));
    event.setPosition(SbVec2s(short(50 + x * 10), short(50 + y * 10)));
    SoHandleEventAction action(SbViewportRegion(100, 100));
    action.setEvent(&event);
    action.apply(this->root);
    return action.isHandled() != 0;
  }
  bool move(float x, float y)
  {
    SoLocation2Event event;
    return this->send(event, x, y);
  }
  bool button(float x, float y, bool down, SoMouseButtonEvent::Button which = SoMouseButtonEvent::BUTTON1)
  {
    SoMouseButtonEvent event;
    event.setButton(which);
    event.setState(down ? SoButtonEvent::DOWN : SoButtonEvent::UP);
    return this->send(event, x, y);
  }
  bool key(SoKeyboardEvent::Key key, bool down = true, char character = 0)
  {
    SoKeyboardEvent event;
    event.setKey(key);
    event.setState(down ? SoButtonEvent::DOWN : SoButtonEvent::UP);
    if (character) event.setPrintableCharacter(character);
    return this->send(event, 0, 0);
  }
  SoSeparator * root;
  SoCamera * camera;
  SoX3DScene * scene;
  double time;
};

void testTouch()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  {
    User user("DEF G Transform { translation 1 0 0 scale 2 2 2 children [ Shape { geometry Box { size 1 1 1 } } DEF T TouchSensor { } ] }"
              "Transform { translation -3 0 0 children Shape { geometry Box { } } }");
    SoX3DTouchSensor * touch = user.get<SoX3DTouchSensor>("T");
    Recorder<SoSFBool> r1(events, touch->isOver, "over"), r2(events, touch->isActive, "active");
    Recorder<SoSFTime> r3(events, touch->touchTime, "touch");
    check(!user.move(4, 4) && !user.move(1, 0) && !user.move(1.5f, 0.5f), "moving is not handled");
    expect("over=TRUE", "pointer over the geometry");
    check(near(touch->hitPoint_changed.getValue(), SbVec3f(0.25f, 0.25f, 0.5f)), "hitPoint_changed");
    check(near(touch->hitNormal_changed.getValue(), SbVec3f(0, 0, 1)), "hitNormal_changed");
    user.move(-3, 0);
    expect("over=FALSE", "pointer over other geometry");
    check(!user.button(-3, 0, true) && !user.button(-3, 0, false), "click on other geometry");
    check(user.button(1, 0, true), "press is handled");
    expect("over=TRUE active=TRUE", "press without moving there first");
    check(user.button(1, 0, false), "release is handled");
    expect("active=FALSE touch=" + std::to_string(int(user.time)), "click");
    user.button(1, 0, true);
    check(user.move(-3, 0), "moving while active is handled");
    user.button(-3, 0, false);
    expect("active=TRUE over=FALSE active=FALSE", "release somewhere else");
    user.button(-3, 0, true);
    user.move(1, 0);
    user.button(1, 0, false);
    expect("over=TRUE", "press somewhere else");
    user.button(1, 0, true, SoMouseButtonEvent::BUTTON2);
    user.button(1, 0, false, SoMouseButtonEvent::BUTTON2);
    expect("", "other button");
    user.button(1, 0, true);
    touch->enabled = FALSE;
    expect("active=TRUE active=FALSE over=FALSE", "disabled while active");
    user.move(1.1f, 0);
    touch->enabled = TRUE;
    user.move(1, 0);
    user.button(1, 0, false);
    expect("", "enabled while the button is pressed");
    user.button(1, 0, true);
    expect("over=TRUE active=TRUE", "pressed again");
    // The sensor is removed by its own event, and destroyed when released.
    SoX3DTransform * group = user.get<SoX3DTransform>("G");
    group->removeChild(touch);
    user.move(1.2f, 0);
    user.button(1.2f, 0, false);
    events.text.clear();
    check(!user.button(1, 0, true), "removed sensor");
    expect("", "removed sensor");
  }
  {
    // Which of several sensors are used.
    User user("DEF OUTER TouchSensor { } Group { children [ DEF A TouchSensor { } DEF B TouchSensor { } DEF P PlaneSensor { } "
              "Group { children Transform { translation -2 0 0 children Shape { geometry Box { } } } } ] }"
              "Transform { translation 2 0 0 children Shape { geometry Box { } } }");
    SoX3DTouchSensor * outer = user.get<SoX3DTouchSensor>("OUTER"), * a = user.get<SoX3DTouchSensor>("A"), * b = user.get<SoX3DTouchSensor>("B");
    SoX3DPlaneSensor * plane = user.get<SoX3DPlaneSensor>("P");
    user.button(-2, 0, true);
    check(a->isActive.getValue() && b->isActive.getValue() && plane->isActive.getValue() && !outer->isActive.getValue() &&
          !outer->isOver.getValue(), "all sensors of the innermost group");
    user.move(2, 0);
    check(!a->isOver.getValue() && !outer->isOver.getValue() && a->isActive.getValue(), "no events for others while active");
    user.button(2, 0, false);
    user.move(2, 0);
    check(outer->isOver.getValue() && !a->isActive.getValue(), "root sensor");
    a->enabled = FALSE;
    user.button(-2, 0, true);
    check(!a->isActive.getValue() && b->isActive.getValue(), "one is disabled");
    user.button(-2, 0, false);
    b->enabled = FALSE;
    plane->enabled = FALSE;
    user.button(-2, 0, true);
    check(outer->isActive.getValue(), "all of the innermost are disabled");
    user.button(-2, 0, false);
  }
  {
    // One sensor in two places, and texture coordinates without a texture.
    User user("Transform { translation -2 0 0 children [ DEF T TouchSensor { } DEF S Shape { geometry IndexedFaceSet {"
              " coordIndex [ 0 1 2 3 ] coord Coordinate { point [ -1 -1 0, 1 -1 0, 1 1 0, -1 1 0 ] } } } ] }"
              "Transform { translation 2 0 0 children [ USE T USE S ] }");
    SoX3DTouchSensor * touch = user.get<SoX3DTouchSensor>("T");
    Recorder<SoSFBool> r1(events, touch->isOver, "over");
    user.move(-2, 0);
    check(near(touch->hitPoint_changed.getValue(), SbVec3f(0, 0, 0)), "first place");
    user.move(2.5f, 0.5f);
    check(near(touch->hitPoint_changed.getValue(), SbVec3f(0.5f, 0.5f, 0)), "second place");
    expect("over=TRUE", "from one place to the other");
    check((touch->hitTexCoord_changed.getValue() - SbVec2f(0.75f, 0.75f)).length() < 1e-4f, "hitTexCoord_changed");
  }
  {
    // Two scenes where one is in the other, and a copy.
    User user("DEF T TouchSensor { } Shape { geometry Box { } }");
    SoX3DTouchSensor * touch = user.get<SoX3DTouchSensor>("T");
    user.button(0, 0, true);
    SoX3DScene * copy = static_cast<SoX3DScene *>(user.scene->copy());
    copy->ref();
    SoX3DTouchSensor * touchcopy = static_cast<SoX3DTouchSensor *>(copy->getNamedNode("T"));
    check(touch->isActive.getValue() && !touchcopy->isActive.getValue() && !touchcopy->isOver.getValue(), "copy is not active");
    copy->unref();
    user.button(0, 0, false);
    SoX3DScene * outer = readClassic("DEF T TouchSensor { }");
    outer->addChild(user.scene);
    user.root->replaceChild(user.scene, outer);
    user.button(0, 0, true);
    check(touch->isActive.getValue() && !static_cast<SoX3DTouchSensor *>(outer->getNamedNode("T"))->isOver.getValue(),
          "scene in a scene");
    user.button(0, 0, false);
    outer->unref();
    user.scene = outer;
  }
}

void testDrag()
{
  {
    User user("DEF T Transform { children [ DEF P PlaneSensor { } Shape { geometry Box { } } ] }");
    SoX3DPlaneSensor * plane = user.get<SoX3DPlaneSensor>("P");
    user.button(0.5f, 0.5f, true);
    check(plane->translation_changed.getValue() == SbVec3f(0, 0, 0), "nothing is sent before it moves");
    user.move(2, 1);
    check(near(plane->trackPoint_changed.getValue(), SbVec3f(2, 1, 1)), "trackPoint_changed");
    check(near(plane->translation_changed.getValue(), SbVec3f(1.5f, 0.5f, 0)), "translation_changed");
    check(plane->offset.getValue() == SbVec3f(0, 0, 0), "offset during the drag");
    user.button(2, 1, false);
    check(near(plane->offset.getValue(), SbVec3f(1.5f, 0.5f, 0)), "offset after the drag");
    user.button(0, 0, true);
    user.button(0, 0, false);
    check(near(plane->offset.getValue(), SbVec3f(1.5f, 0.5f, 0)), "offset after a click");
    plane->autoOffset = FALSE;
    plane->minPosition.setValue(-1, 5);
    plane->maxPosition.setValue(1, 4); // Y is not limited
    user.button(0, 0, true);
    user.move(3, 3);
    check(near(plane->translation_changed.getValue(), SbVec3f(1, 3.5f, 0)), "limited translation");
    check(near(plane->trackPoint_changed.getValue(), SbVec3f(3, 3, 1)), "trackPoint_changed is not limited");
    plane->minPosition.setValue(0, 0);
    plane->maxPosition.setValue(0, 10);
    user.move(3, 2);
    check(near(plane->translation_changed.getValue(), SbVec3f(0, 2.5f, 0)), "line");
    user.button(3, 3, false);
    check(near(plane->offset.getValue(), SbVec3f(1.5f, 0.5f, 0)), "without autoOffset");

    // The coordinate system is the one from when the button was pressed, so
    // geometry which is moved by the sensor follows the pointer.
    plane->maxPosition.setValue(-1, -1);
    plane->offset.setValue(0, 0, 0);
    plane->autoOffset = TRUE;
    SoX3DTransform * transform = user.get<SoX3DTransform>("T");
    transform->scale.setValue(0.5f, 0.5f, 0.5f);
    transform->rotation.setValue(SbVec3f(0, 0, 1), float(M_PI) / 2);
    user.button(0, 0, true);
    user.move(1, 0);
    check(near(plane->translation_changed.getValue(), SbVec3f(0, -2, 0)), "rotated and scaled group");
    transform->rotation.setValue(SbVec3f(0, 0, 1), 0);
    user.move(1, 0);
    check(near(plane->translation_changed.getValue(), SbVec3f(0, -2, 0)), "the group is changed during the drag");
    user.button(0, 0, false);
  }
  {
    // On a floor, in perspective.
    User user("DEF P PlaneSensor { axisRotation 1 0 0 -1.5707963 } Transform { translation 0 -2 0 children Shape { geometry Box { size 20 2 20 } } }", true);
    SoX3DPlaneSensor * plane = user.get<SoX3DPlaneSensor>("P");
    user.button(0, -2, true);
    user.move(1, -3);
    const SbVec3f moved = plane->translation_changed.getValue();
    check(std::fabs(moved[1]) < 1e-3f && moved[2] > 1 && moved[0] > 0.1f, "plane which is rotated: " + eventText(moved));
    check(std::fabs(plane->trackPoint_changed.getValue()[1] + 1) < 1e-3f, "point on the floor");
    user.move(1, 3);
    check(plane->translation_changed.getValue() == moved, "above the horizon");
    user.button(1, 3, false);
  }
  const SbVec3f z(0, 0, 1);
  SbVec3f v;
  {
    User user("DEF S SphereSensor { } Shape { geometry Sphere { } }");
    SoX3DSphereSensor * sphere = user.get<SoX3DSphereSensor>("S");
    user.button(0, 0, true);
    user.move(0.5f, 0);
    const float depth = std::sqrt(0.75f);
    check(near(sphere->trackPoint_changed.getValue(), SbVec3f(0.5f, 0, depth)), "point on the sphere");
    sphere->rotation_changed.getValue().multVec(z, v);
    check(near(v, SbVec3f(0.5f, 0, depth)), "SphereSensor");
    user.button(0.5f, 0, false);
    check(sphere->offset.getValue().equals(sphere->rotation_changed.getValue(), 1e-5f), "offset of a SphereSensor");
    user.button(0, 0, true);
    user.move(0, 3);
    check(near(sphere->trackPoint_changed.getValue(), SbVec3f(0, 1, 0)), "outside of the sphere");
    // First the one before, and then a quarter of a turn around X.
    sphere->rotation_changed.getValue().multVec(z, v);
    check(near(v, SbVec3f(0.5f, depth, 0)), "rotation after an offset: " + eventText(v));
    user.button(0, 3, false);
  }
  {
    // Seen from the inside, the point moves with the pointer on the far side.
    User user("DEF S SphereSensor { } Shape { geometry Sphere { radius 5 } }");
    SoX3DSphereSensor * sphere = user.get<SoX3DSphereSensor>("S");
    user.camera->position.setValue(0, 0, 1);
    user.button(0, 0, true);
    user.move(3, 0);
    check(near(sphere->trackPoint_changed.getValue(), SbVec3f(3, 0, -4)), "sphere from the inside: " +
          eventText(sphere->trackPoint_changed.getValue()));
    user.button(3, 0, false);
  }
  {
    User user("DEF C CylinderSensor { } Shape { geometry Cylinder { } }");
    SoX3DCylinderSensor * cylinder = user.get<SoX3DCylinderSensor>("C");
    SbVec3f axis;
    float angle;
    user.button(0, 0.5f, true);
    user.move(0.5f, 0);
    cylinder->rotation_changed.getValue(axis, angle);
    check(near(axis, SbVec3f(0, 1, 0)) && std::fabs(angle - float(M_PI) / 6) < 1e-3f, "CylinderSensor");
    check(near(cylinder->trackPoint_changed.getValue(), SbVec3f(0.5f, 0, std::sqrt(0.75f))), "point on the cylinder");
    user.move(4, 0);
    cylinder->rotation_changed.getValue(axis, angle);
    check(std::fabs(angle - float(M_PI) / 2) < 1e-3f, "outside of the cylinder");
    user.button(4, 0, false);
    check(std::fabs(cylinder->offset.getValue() - float(M_PI) / 2) < 1e-3f, "offset of a CylinderSensor");
    cylinder->minAngle = 0;
    cylinder->maxAngle = 1.7f;
    user.button(0, 0, true);
    user.move(0.5f, 0);
    user.button(0.5f, 0, false);
    check(std::fabs(cylinder->offset.getValue() - 1.7f) < 1e-3f, "limited angle");
  }
  {
    User user("DEF C CylinderSensor { axisRotation 1 0 0 1.5707963 } Shape { geometry Box { size 4 4 1 } }");
    SoX3DCylinderSensor * cylinder = user.get<SoX3DCylinderSensor>("C");
    user.button(1, 0, true);
    user.move(0, 1);
    cylinder->rotation_changed.getValue().multVec(SbVec3f(1, 0, 0), v);
    check(near(v, SbVec3f(0, 1, 0)), "disk: " + eventText(v));
    check(near(cylinder->trackPoint_changed.getValue(), SbVec3f(0, 1, 0.5f)), "point on the disk");
    user.move(-1, 0);
    user.move(0, -1);
    user.move(1, 0);
    user.move(0, 1);
    user.button(0, 1, false);
    check(std::fabs(cylinder->offset.getValue() - 2.5f * float(M_PI)) < 1e-3f, "more than a turn: " +
          std::to_string(cylinder->offset.getValue()));
  }
}

std::string fetched;
void fetch(const SbString & url, void * closure, SoX3DAnchor * anchor)
{
  fetched += std::string(url.getString()) + " " + anchor->parameter[0].getString() + (closure == &fetched ? "" : " closure") + "\n";
}

void testAnchor()
{
  User user("DEF FIRST Viewpoint { } DEF SECOND Viewpoint { position 0 0 20 } "
            "DEF A Anchor { url \"#SECOND\" children Shape { geometry Box { } } }"
            "Transform { translation 3 0 0 children [ DEF T TouchSensor { } "
            "  DEF B Anchor { url [ \"\" \"other.x3d#V\" ] parameter \"target=x\" children Shape { geometry Box { } } } ] }");
  SoX3DViewpoint * first = user.get<SoX3DViewpoint>("FIRST"), * second = user.get<SoX3DViewpoint>("SECOND");
  check(user.scene->getBoundViewpoint() == first, "first viewpoint");
  check(user.button(0, 0, true) && !second->isBound.getValue(), "press");
  user.button(3, 3, false);
  check(first->isBound.getValue(), "released somewhere else");
  user.button(0, 0, true);
  user.button(0, 0, false);
  check(second->isBound.getValue() && user.scene->getBoundViewpoint() == second, "link to a viewpoint");

  SoX3DTouchSensor * touch = user.get<SoX3DTouchSensor>("T");
  user.button(3, 0, true);
  user.button(3, 0, false);
  check(fetched.empty() && !touch->isOver.getValue(), "without a callback");
  SoX3DAnchor::setFetchURLCallBack(fetch, &fetched);
  user.button(3, 0, true);
  user.button(3, 0, false);
  check(fetched == "other.x3d#V target=x\n", "callback: " + fetched);
  user.get<SoX3DAnchor>("B")->url.setNum(0);
  user.button(3, 0, true);
  check(touch->isActive.getValue(), "an anchor without a link is not used");
  user.button(3, 0, false);
  SoX3DAnchor::setFetchURLCallBack(NULL, NULL);
}

void testKeys()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  typedef SoKeyboardEvent Key;
  {
    User user("Switch { children DEF K KeySensor { } }");
    SoX3DKeySensor * sensor = user.get<SoX3DKeySensor>("K");
    Recorder<SoSFBool> r1(events, sensor->isActive, "active"), r2(events, sensor->shiftKey, "shift");
    Recorder<SoSFBool> r3(events, sensor->controlKey, "control"), r4(events, sensor->altKey, "alt");
    Recorder<SoSFString> r5(events, sensor->keyPress, "press"), r6(events, sensor->keyRelease, "release");
    Recorder<SoSFInt32> r7(events, sensor->actionKeyPress, "action"), r8(events, sensor->actionKeyRelease, "end");
    check(user.key(Key::A) && user.key(Key::A, false), "handled");
    expect("active=TRUE press=a active=FALSE release=a", "character");
    user.key(Key::LEFT_SHIFT);
    user.key(Key::A, true, 'A');
    user.key(Key::A, true, 'A');
    user.key(Key::LEFT_SHIFT, false);
    user.key(Key::A, false, 'a');
    expect("active=TRUE shift=TRUE press=A press=A shift=FALSE active=FALSE release=a", "shift and repeated key");
    user.key(Key::RIGHT_CONTROL);
    user.key(Key::RIGHT_CONTROL, false);
    user.key(Key::LEFT_ALT);
    user.key(Key::LEFT_ALT, false);
    expect("active=TRUE control=TRUE active=FALSE control=FALSE active=TRUE alt=TRUE active=FALSE alt=FALSE", "other modifiers");
    const Key::Key keys[] = { Key::F1, Key::F12, Key::HOME, Key::END, Key::PAGE_UP, Key::PAGE_DOWN,
                              Key::UP_ARROW, Key::DOWN_ARROW, Key::LEFT_ARROW, Key::RIGHT_ARROW };
    const int numbers[] = { 1, 12, 13, 14, 15, 16, 17, 18, 19, 20 };
    for (int i = 0; i < 10; i++) {
      user.key(keys[i]);
      user.key(keys[i], false);
      const std::string number = std::to_string(numbers[i]);
      expect("active=TRUE action=" + number + " active=FALSE end=" + number, "action key");
    }
    user.key(Key::O, true, char(0xf8));
    check(!strcmp(sensor->keyPress.getValue().getString(), "\xc3\xb8"), "UTF-8");
    events.text.clear();
    sensor->enabled = FALSE;
    expect("active=FALSE", "disabled while a key is pressed");
    check(!user.key(Key::B), "disabled sensor does not use keys");
    expect("", "disabled");
  }
  {
    User user("DEF S StringSensor { }");
    SoX3DStringSensor * sensor = user.get<SoX3DStringSensor>("S");
    Recorder<SoSFBool> r1(events, sensor->isActive, "active");
    Recorder<SoSFString> r2(events, sensor->enteredText, "text"), r3(events, sensor->finalText, "final");
    user.key(Key::BACKSPACE);
    user.key(Key::LEFT_SHIFT);
    user.key(Key::F1);
    expect("", "keys which are not characters");
    user.key(Key::H, true, 'H');
    user.key(Key::H, false, 'H');
    user.key(Key::O, true, char(0xf8));
    user.key(Key::BACKSPACE);
    user.key(Key::I);
    user.key(Key::PERIOD);
    user.key(Key::RETURN);
    expect("active=TRUE text=H text=H\xc3\xb8 text=H text=Hi text=Hi. final=Hi. active=FALSE", "StringSensor");
    check(sensor->enteredText.getValue().getLength() == 0, "text is empty afterwards");
    sensor->deletionAllowed = FALSE;
    user.key(Key::A);
    user.key(Key::BACKSPACE);
    expect("active=TRUE text=a", "no deletion");
    sensor->enabled = FALSE;
    sensor->enabled = TRUE;
    user.key(Key::B);
    expect("active=FALSE active=TRUE text=b", "disabled and enabled");
  }
}

void testEnvironmental()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  User user("DEF V Viewpoint { centerOfRotation 0 1 0 } DEF I NavigationInfo { type \"FLY\" }"
            "Transform { translation 5 0 0 children DEF T Transform { rotation 0 1 0 1.5707963 children ["
            "  DEF P ProximitySensor { size 2 4 6 } DEF Z ProximitySensor { size 0 100 100 } ] } }"
            "DEF G Group { children DEF S VisibilitySensor { center 0 0 -5 size 2 2 2 } } Shape { geometry Box { } }", true);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  const auto look = [&](float x, float y, float z, float turn) {
    user.camera->position.setValue(x, y, z);
    user.camera->orientation.setValue(SbVec3f(0, 1, 0), turn);
    if (!renderer.render(user.root)) throw Skip();
    SoDB::getSensorManager()->processDelayQueue(TRUE);
  };
  SoX3DProximitySensor * sensor = user.get<SoX3DProximitySensor>("P");
  SoX3DVisibilitySensor * visibility = user.get<SoX3DVisibilitySensor>("S");
  // The viewer is used to seeing the scene, but the box is small.
  visibility->enabled = FALSE;
  look(0, 0, 10, 0);
  Recorder<SoSFBool> r1(events, sensor->isActive, "active");
  Recorder<SoSFVec3f> r2(events, sensor->position_changed, "position");
  Recorder<SoSFVec3f> r3(events, sensor->centerOfRotation_changed, "center");
  Recorder<SoSFTime> r4(events, sensor->enterTime, "enter"), r5(events, sensor->exitTime, "exit");
  const auto without = [&](const char * name) { // the time is not known
    const size_t start = events.text.find(name);
    if (start == std::string::npos) return;
    const size_t end = events.text.find(' ', start);
    events.text.erase(start, end == std::string::npos ? end : end + 1 - start);
    if (!events.text.empty() && events.text.back() == ' ') events.text.pop_back();
  };
  // The box is 6 along X and 2 along Z, around 5 0 0.
  look(0, 0, 0, 0);
  expect("", "outside");
  look(3, 1, 0.5f, 0);
  without("enter=");
  expect("active=TRUE position=(-0.5 1 -2)", "enter");
  check(sensor->enterTime.getValue().getValue() > 1e9, "enterTime");
  check(sensor->orientation_changed.getValue().equals(SbRotation(SbVec3f(0, 1, 0), -float(M_PI) / 2), 1e-4f), "orientation_changed");
  look(3, 1, 0.5f, 0);
  expect("", "nothing has changed");
  look(3, 1, 0.5f, 0.5f);
  expect("", "turned");
  check(sensor->orientation_changed.getValue().equals(SbRotation(SbVec3f(0, 1, 0), 0.5f - float(M_PI) / 2), 1e-4f), "turned orientation");
  user.get<SoX3DNavigationInfo>("I")->type = "LOOKAT";
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  expect("center=(0 1 -5)", "center of rotation");
  user.get<SoX3DViewpoint>("V")->centerOfRotation.setValue(0, 2, 0);
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  expect("center=(0 2 -5)", "changed center of rotation");
  user.get<SoX3DTransform>("T")->translation.setValue(0, 0.5f, 0);
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  expect("position=(-0.5 0.5 -2) center=(0 1.5 -5)", "the sensor is moved");
  look(30, 0, 0, 0);
  without("exit=");
  expect("active=FALSE position=(0 -0.5 25)", "exit");
  look(5, 0, 0, 0);
  events.text.clear();
  sensor->enabled = FALSE;
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  without("exit=");
  expect("active=FALSE", "disabled");
  sensor->enabled = TRUE;
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  check(sensor->isActive.getValue(), "enabled while inside");
  user.get<SoX3DTransform>("T")->removeChild(sensor);
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  check(!sensor->isActive.getValue(), "removed while inside");
  user.scene->addChild(sensor);
  look(0, 0, 0, 0);
  check(sensor->isActive.getValue(), "added in another place");
  check(!user.get<SoX3DProximitySensor>("Z")->isActive.getValue(), "box without volume");

  // The time when the viewer passed the side of the box.
  look(0, 0, 5, 0);
  look(0, 0, 5.001f, 0);
  const double before = SbTime::getTimeOfDay().getValue();
  look(0, 0, 1, 0); // from outside at 3
  const double after = SbTime::getTimeOfDay().getValue();
  const double enter = sensor->enterTime.getValue().getValue();
  check(sensor->isActive.getValue() && enter > before - 0.25 && enter <= after, "interpolated time");

  visibility->enabled = TRUE;
  Recorder<SoSFBool> r6(events, visibility->isActive, "visible");
  events.text.clear();
  look(20, 0, 10, 0);
  events.text.clear();
  look(0, 0, 10, 0);
  check(visibility->isActive.getValue(), "visible");
  look(0, 0, 10, float(M_PI));
  check(!visibility->isActive.getValue(), "behind");
  look(0, 0, 10, 0.7f);
  check(!visibility->isActive.getValue(), "to the side");
  look(0, 0, -5, 0);
  check(visibility->isActive.getValue(), "inside the box");
  look(0, 0, 10, 0.35f);
  check(visibility->isActive.getValue(), "partly in view");
  // A second place for it.
  SoX3DTransform * other = new SoX3DTransform;
  other->translation.setValue(100, 0, 0);
  other->addChild(visibility);
  user.scene->addChild(other);
  look(100, 0, 10, 0);
  check(visibility->isActive.getValue(), "visible in the other place");
}

void testBackground()
{
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoPerspectiveCamera * camera = new SoPerspectiveCamera;
  camera->position.setValue(3, 4, 5); // it follows the camera
  camera->nearDistance = 5; // and is not clipped
  camera->farDistance = 6;
  camera->heightAngle = float(M_PI) / 2;
  root->addChild(camera);
  SoRotation * rotation = new SoRotation;
  root->addChild(rotation);
  SoX3DBackground * background = new SoX3DBackground;
  root->addChild(background);
  const SbColor red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), white(1, 1, 1);
  const SbColor sky[] = { red, red, green };
  const float skyangles[] = { 1.5f, 1.5f };
  background->skyColor.setValues(0, 3, sky);
  background->skyAngle.setValues(0, 2, skyangles);

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  if (!renderer.render(root)) {
    root->unref();
    throw Skip();
  }
  check(near(pixel(renderer, 50, 90), red) && near(pixel(renderer, 50, 10), green), "sky");
  const SbColor ground[] = { blue, blue };
  background->groundColor.setValues(0, 2, ground);
  background->groundAngle = 1.0f;
  // The bottom edge of the image is 45 degrees down.
  check(renderer.render(root) && near(pixel(renderer, 50, 2), blue) &&
        near(pixel(renderer, 50, 40), green), "ground to an angle");
  background->groundAngle = float(M_PI) / 2;
  check(renderer.render(root) && near(pixel(renderer, 50, 40), blue) &&
        near(pixel(renderer, 50, 60), red), "ground to the horizon");
  rotation->rotation.setValue(SbVec3f(0, 0, 1), float(M_PI));
  check(renderer.render(root) && near(pixel(renderer, 50, 60), blue), "rotated by the parents");
  rotation->rotation.setValue(SbRotation::identity());
  background->transparency = 0.5f;
  check(renderer.render(root) && std::fabs(pixel(renderer, 50, 60)[0] - 0.5f) < 0.02f, "transparency");
  background->transparency = 0;

  // Interpolated between straight up and the horizon. The middle of the image
  // to the top edge is 45 degrees.
  background->groundColor.setNum(0);
  background->groundAngle.setNum(0);
  background->skyColor.set1Value(1, green);
  background->skyAngle.setNum(1);
  background->skyAngle.set1Value(0, float(M_PI) / 2);
  check(renderer.render(root) && std::fabs(pixel(renderer, 50, 99)[0] - 0.5f) < 0.03f &&
        std::fabs(pixel(renderer, 50, 51)[1] - 1.0f) < 0.03f, "interpolated colors");

  // In front of the background, and before it in the scene.
  SoSeparator * object = new SoSeparator;
  SoTranslation * translation = new SoTranslation;
  translation->translation.setValue(3, 4, -1.5f);
  object->addChild(translation);
  SoX3DShape * shape = new SoX3DShape;
  shape->geometry = new SoX3DBox;
  object->addChild(shape);
  root->insertChild(object, 1);
  for (int frame = 0; frame < 3; frame++) {
    check(renderer.render(root) && near(pixel(renderer, 50, 50), white) &&
          near(pixel(renderer, 50, 40), green), "object in front of the background");
  }

  // An orthographic camera.
  SoOrthographicCamera * orthographic = new SoOrthographicCamera;
  root->replaceChild(camera, orthographic);
  root->removeChild(object);
  orthographic->nearDistance = 1;
  orthographic->farDistance = 2;
  check(renderer.render(root) && pixel(renderer, 50, 99)[0] > 0.1f &&
        pixel(renderer, 50, 40)[1] == 1, "orthographic camera");

  // Images. The one for each side has another color in the lower left corner.
  SbImage::addReadImageCB(readSideImage, NULL);
  const char * names[] = { "front", "back", "left", "right", "top", "bottom" };
  SoMFString * urls[] = { &background->frontUrl, &background->backUrl, &background->leftUrl,
                          &background->rightUrl, &background->topUrl, &background->bottomUrl };
  for (int i = 0; i < 6; i++) {
    const std::string name = std::string("x3dside") + names[i] + ".x3dtest";
    fclose(fopen(name.c_str(), "wb"));
    urls[i]->setValue(name.c_str());
  }
  SoPerspectiveCamera * wide = new SoPerspectiveCamera;
  wide->heightAngle = 1.4f;
  root->replaceChild(orthographic, wide);
  const float right = float(M_PI) / 2;
  const SbRotation views[] = {
    SbRotation::identity(), SbRotation(SbVec3f(0, 1, 0), float(M_PI)),
    SbRotation(SbVec3f(0, 1, 0), right), SbRotation(SbVec3f(0, 1, 0), -right),
    SbRotation(SbVec3f(1, 0, 0), right), SbRotation(SbVec3f(1, 0, 0), -right)
  };
  for (int i = 0; i < 6; i++) {
    wide->orientation = views[i];
    check(renderer.render(root), "render");
    const SbVec3f corner = pixel(renderer, 5, 5);
    check(near(corner, SbVec3f(1, 0, (i + 1) * 40 / 255.0f)), std::string("image for the side ") + names[i]);
    check(near(pixel(renderer, 95, 5), SbVec3f(0, 1, 0)) && near(pixel(renderer, 5, 95), SbVec3f(0, 1, 0)),
          std::string("orientation of ") + names[i]);
  }
  SbImage::removeReadImageCB(readSideImage, NULL);
  for (int i = 0; i < 6; i++) remove((std::string("x3dside") + names[i] + ".x3dtest").c_str());
  root->unref();
}

// *************************************************************************
// Readers

// Collects the messages while it exists.

// Returns the scene with a reference, or NULL.
SoX3DScene * readText(const std::string & text)
{
  SoInput in;
  in.setBuffer(text.data(), text.length());
  check(SoX3DDB::isX3DFile(&in), "not recognized as X3D: " + text.substr(0, 60));
  SoX3DScene * scene = SoX3DDB::readAll(&in);
  if (scene) scene->ref();
  return scene;
}

const std::string classicHeader = "#X3D V3.3 utf8\nPROFILE Interchange\n";
const std::string xmlHeader = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<X3D version='3.3' profile='Interchange'>";

SoX3DScene * readClassic(const std::string & nodes) { return readText(classicHeader + nodes); }
SoX3DScene * readXml(const std::string & nodes)
{
  return readText(xmlHeader + "<Scene>" + nodes + "</Scene></X3D>");
}

// A file has the axis and angle of rotations, which are rounded.
bool sameValue(const SoField & a, const SoField & b)
{
  if (a.isSame(b)) return true;
  if (a.getTypeId() != b.getTypeId()) return false;
  if (a.isOfType(SoSFRotation::getClassTypeId())) {
    return static_cast<const SoSFRotation &>(a).getValue().equals(static_cast<const SoSFRotation &>(b).getValue(), 1e-6f);
  }
  if (!a.isOfType(SoMFRotation::getClassTypeId())) return false;
  const SoMFRotation & ra = static_cast<const SoMFRotation &>(a), & rb = static_cast<const SoMFRotation &>(b);
  bool same = ra.getNum() == rb.getNum();
  for (int i = 0; same && i < ra.getNum(); i++) same = ra[i].equals(rb[i], 1e-6f);
  return same;
}

// Compares the X3D fields of two nodes, and the nodes in them.
void compareNodes(SoNode * a, SoNode * b, const std::string & where, std::map<SoNode *, SoNode *> & seen)
{
  if (!a || !b) {
    check(a == b, where + ": only one is NULL");
    return;
  }
  check(a->getTypeId() == b->getTypeId(), where + ": different types");
  // A node with several uses is the same node in both.
  if (seen.count(a)) {
    check(seen[a] == b, where + ": not the same instance");
    return;
  }
  seen[a] = b;
  check(a->getName() == b->getName(), where + ": different names");
  if (a->isOfType(SoX3DScene::getClassTypeId())) {
    check(static_cast<SoGroup *>(a)->getNumChildren() == static_cast<SoGroup *>(b)->getNumChildren(),
          where + ": different number of root nodes");
    for (int i = 0; i < static_cast<SoGroup *>(a)->getNumChildren(); i++) {
      compareNodes(static_cast<SoGroup *>(a)->getChild(i), static_cast<SoGroup *>(b)->getChild(i),
                   where + "/" + std::to_string(i), seen);
    }
    return;
  }
  const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(a->getTypeId());
  std::vector<std::string> names;
  for (int i = 0; i < info->numfields; i++) names.push_back(info->fields[i].name);
  if (a->isOfType(SoX3DScript::getClassTypeId())) {
    const SoX3DScript * sa = static_cast<SoX3DScript *>(a), * sb = static_cast<SoX3DScript *>(b);
    check(sa->getNumUserFields() == sb->getNumUserFields(), where + ": different number of fields");
    for (int i = 0; i < sa->getNumUserFields(); i++) {
      names.push_back(sa->getUserField(i)->name);
      check(names.back() == sb->getUserField(i)->name, where + ": different fields");
    }
  }
  for (size_t i = 0; i < names.size(); i++) {
    SoField * fa = a->getField(names[i].c_str()), * fb = b->getField(names[i].c_str());
    const std::string label = where + "/" + info->name + "." + names[i];
    SoFieldList ca, cb;
    check(fa->getConnections(ca) == fb->getConnections(cb), label + ": different routes");
    for (int j = 0; j < ca.getLength(); j++) {
      SbName na, nb;
      ca[j]->getContainer()->getFieldName(ca[j], na);
      cb[j]->getContainer()->getFieldName(cb[j], nb);
      check(na == nb && ca[j]->getContainer()->getName() == cb[j]->getContainer()->getName(),
            label + ": routes from other fields");
    }
    if (fa->isOfType(SoSFNode::getClassTypeId())) {
      compareNodes(static_cast<SoSFNode *>(fa)->getValue(), static_cast<SoSFNode *>(fb)->getValue(), label, seen);
    }
    else if (fa->isOfType(SoMFNode::getClassTypeId())) {
      const SoMFNode & ma = *static_cast<SoMFNode *>(fa), & mb = *static_cast<SoMFNode *>(fb);
      check(ma.getNum() == mb.getNum(), label + ": different number of nodes");
      for (int j = 0; j < ma.getNum(); j++) compareNodes(ma[j], mb[j], label, seen);
    }
    else check(sameValue(*fa, *fb), label + ": different values");
  }
}

void compareScenes(SoX3DScene * a, SoX3DScene * b)
{
  check(a && b, "scenes are read");
  std::map<SoNode *, SoNode *> seen;
  compareNodes(a, b, "", seen);
  check(!strcmp(a->getProfile().getString(), b->getProfile().getString()) &&
        !strcmp(a->getVersion().getString(), b->getVersion().getString()), "profile and version");
  check(a->getNumMeta() == b->getNumMeta() && a->getNumComponents() == b->getNumComponents() &&
        a->getNumUnits() == b->getNumUnits(), "header statements");
  for (int i = 0; i < a->getNumMeta(); i++) {
    check(a->getMetaName(i) == b->getMetaName(i) && a->getMetaContent(i) == b->getMetaContent(i), "META");
  }
}

std::string writeX3D(SoNode * node, SoX3DWriteAction::Encoding encoding)
{
  SoOutput out;
  out.setBuffer(malloc(1000), 1000, realloc);
  SoX3DWriteAction action(&out);
  action.setEncoding(encoding);
  action.apply(node);
  void * data;
  size_t size;
  out.getBuffer(data, size);
  const std::string result(static_cast<char *>(data), size);
  free(data);
  return result;
}

std::string replaceAll(std::string text, const std::string & from, const std::string & to)
{
  for (size_t i = 0; (i = text.find(from, i)) != std::string::npos; i += to.length()) text.replace(i, from.length(), to);
  return text;
}

// Sets every field of every node in both encodings.
void testReadFields()
{
  // Values for the types, as in Inventor files.
  const std::map<std::string, std::string> values = {
    { "SFBool", "" }, { "MFBool", "[TRUE, FALSE, TRUE]" }, { "SFInt32", "17" }, { "MFInt32", "[-1, 0, 2147483647, -2147483648]" },
    { "SFFloat", "0.3125" }, { "MFFloat", "[1e-3, -2.5E+2, .5, 3.]" },
    { "SFDouble", "0.1" }, { "MFDouble", "[0.1, 3.141592653589793, 1e300, 123456789012345678901]" },
    { "SFTime", "12.25" }, { "MFTime", "[1, 2.5]" },
    { "SFString", "\"a # b, c\"" }, { "MFString", "[\"first # one\", \"say \\\"hi\\\"\", \"\"]" },
    { "SFVec2f", "1 -2" }, { "MFVec2f", "[1 2, 3 4.5]" }, { "SFVec3f", "1 2 3" }, { "MFVec3f", "[1 2 3, 4 5 6]" },
    { "SFVec4f", "1 2 3 4" }, { "MFVec4f", "[1 2 3 4, 5 6 7 8]" }, { "SFMatrix4f", "1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16" },
    { "MFVec2d", "[1 2, 3 4.5]" }, { "SFVec3d", "1 2 3" }, { "MFVec3d", "[1 2 3, 4 5 6]" },
    { "SFColor", "0.25 0.5 1" }, { "MFColor", "[0 0.5 1, 1 0 0]" }, { "SFColorRGBA", "1 0.5 0 0.25" }, { "MFColorRGBA", "[0 0.5 1 0.25, 1 0 0 1]" },
    { "SFRotation", "0 0 1 0.5" }, { "MFRotation", "[0 0 1 0.5, 1 0 0 -2]" },
    { "SFImage", "2 2 3 0xff0000 0x00ff00 0x0000FF 0x102030" },
    { "SFMatrix3f", "1 2 3 4 5 6 7 8 9" }, { "MFMatrix3f", "[1 2 3 4 5 6 7 8 9, 9 8 7 6 5 4 3 2 1]" }, { "MFMatrix4f", "[1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16]" }
  };
  SoTypeList types;
  SoType::getAllDerivedFrom(SoNode::getClassTypeId(), types);
  int tested = 0;
  for (int i = 0; i < types.getLength(); i++) {
    const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(types[i]);
    if (!info || !types[i].canCreateInstance()) continue;
    std::string classic, xml;
    std::vector<std::pair<std::string, std::string> > expected;
    for (int j = 0; j < info->numfields; j++) {
      const SoX3DTypeInfo::FieldInfo & field = info->fields[j];
      const std::string type = field.type;
      if (type.substr(2) == "Node" || field.access == SoX3DTypeInfo::INPUT_ONLY ||
          field.access == SoX3DTypeInfo::OUTPUT_ONLY) continue;
      check(values.count(type) == 1, "no test value for " + type);
      std::string value = values.find(type)->second;
      if (type == "SFBool") value = strcmp(field.defaultvalue, "true") == 0 ? "FALSE" : "TRUE"; // the other one
      expected.push_back(std::make_pair(field.name, value));
      classic += std::string("  ") + field.name + " " + value + " # comment\n";
      if (type == "SFBool" || type == "MFBool") {
        value = replaceAll(replaceAll(value, "TRUE", "true"), "FALSE", "false");
      }
      if (type == "SFString") value = value.substr(1, value.length() - 2);
      if (type[0] == 'M') value = value.substr(1, value.length() - 2); // brackets
      xml += std::string(" ") + field.name + "='" + value + "'";
    }
    // Those which are not root nodes can be in a script.
    const bool root = info->conformsTo("X3DChildNode");
    Messages messages;
    std::string classicnode = std::string("DEF N ") + info->name + " {\n" + classic + "}";
    std::string xmlnode = std::string("<") + info->name + " DEF='N'" + xml + "/>";
    if (!root) {
      classicnode = "Script { inputOutput SFNode n " + classicnode + " }";
      xmlnode = "<Script><field name='n' type='SFNode' accessType='inputOutput'/>" + replaceAll(xmlnode, " DEF", " containerField='n' DEF") + "</Script>";
    }
    SoX3DScene * a = readClassic(classicnode), * b = readXml(xmlnode);
    check(a && b && messages.errors.empty(), std::string(info->name) + " is not read: " + messages.errors);
    // This one is not allowed in version 3.3.
    check(messages.warnings.empty() || std::string(info->name) == "GeoOrigin", messages.warnings);
    SoNode * nodes[] = { a->getNamedNode("N"), b->getNamedNode("N") };
    check(nodes[0] && nodes[1], std::string(info->name) + " has no name");
    for (size_t j = 0; j < expected.size(); j++) {
      SoField * field = static_cast<SoField *>(nodes[0]->getField(expected[j].first.c_str())->getTypeId().createInstance());
      if (field->isOfType(SoMFColorRGBA::getClassTypeId())) {
        // Coin does not read the fourth component of these.
        const float colors[][4] = { { 0, 0.5f, 1, 0.25f }, { 1, 0, 0, 1 } };
        static_cast<SoMFColorRGBA *>(field)->setValues(0, 2, colors);
      }
      else check(field->set(expected[j].second.c_str()), "expected value of " + expected[j].first);
      for (int k = 0; k < 2; k++) {
        SbString text;
        nodes[k]->getField(expected[j].first.c_str())->get(text);
        check(field->isSame(*nodes[k]->getField(expected[j].first.c_str())), std::string(info->name) + "." +
              expected[j].first + (k ? " in XML" : " in Classic VRML") + ": " + text.getString());
      }
      delete field;
    }
    a->unref();
    b->unref();
    tested++;
  }
  check(tested == 233, "number of node types: " + std::to_string(tested));
}

const char * const classicScene = R"x3d(#X3D V3.3 utf8 made by hand
PROFILE Interchange
COMPONENT Geometry3D:2 #/* a comment
  with two lines */# COMPONENT Rendering:3
UNIT angle degree 0.017453292519943295
META "title" "Test \"scene\""
META "creator" "Coin"

DEF INFO WorldInfo { title "World" info [ "one" "two" ] }
Background { skyColor 0.2 0.3 0.4 }
DEF VIEW Viewpoint { position 1,2,3 orientation 0 1 0 90 fieldOfView 45 description "Front" }
DEF T Transform {
  translation 1 2 3
  rotation 0 0 1 180
  metadata MetadataSet { name "set" value [ MetadataFloat { name "f" value [ 1 2 ] } MetadataString { name "s" value "x" } ] }
  children [
    DEF S Shape {
      appearance DEF A Appearance {
        material DEF M Material { diffuseColor 1 0 0 transparency 0.5 }
        texture MultiTexture { mode [ "MODULATE" "ADD" ] texture [
          PixelTexture { image 1 1 3 0xff8000 textureProperties TextureProperties { anisotropicDegree 2 } }
          ImageTexture { url [ ] repeatS FALSE } ] }
        textureTransform TextureTransform { rotation 90 }
      }
      geometry IndexedFaceSet {
        coord DEF C Coordinate { point [ 0 0 0, 1 0 0, 1 1 0, 0 1 0 ] }
        coordIndex [ 0 1 2 3 -1 ]
        color ColorRGBA { color [ 1 0 0 1 0 1 0 1 0 0 1 1 1 1 1 0.5 ] }
        creaseAngle 30
        solid FALSE
      }
    }
    Group { children USE S }
    Shape { appearance USE A geometry TriangleSet { coord USE C } }
    DirectionalLight { direction 0 -1 0 global TRUE }
  ]
  ROUTE CLOCK.fraction_changed TO MOVE.set_fraction # both are defined later
}
DEF CLOCK TimeSensor { cycleInterval 5 loop TRUE }
DEF MOVE PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0 10 0 0 ] }
DEF TURN OrientationInterpolator { key 0 keyValue 0 1 0 90 }
ROUTE MOVE.value_changed TO T.set_translation
ROUTE T.translation_changed TO T.center
ROUTE TURN.value_changed TO T.rotation
)x3d";

const char * const xmlScene = R"x3d(<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE X3D PUBLIC "ISO//Web3D//DTD X3D 3.3//EN" "http://www.web3d.org/specifications/x3d-3.3.dtd">
<X3D profile='Interchange' version='3.3' xmlns:xsd='http://www.w3.org/2001/XMLSchema-instance'
     xsd:noNamespaceSchemaLocation='http://www.web3d.org/specifications/x3d-3.3.xsd'>
  <head>
    <component name='Geometry3D' level='2'/>
    <component name='Rendering' level='3'/>
    <unit category='angle' name='degree' conversionFactor='0.017453292519943295'/>
    <meta name='title' content='Test "scene"'/>
    <meta name='creator' content='Coin'/>
  </head>
  <Scene>
    <!-- a comment -->
    <WorldInfo DEF='INFO' title='World' info='"one" "two"'/>
    <Background skyColor='0.2 0.3 0.4'/>
    <Viewpoint DEF='VIEW' position='1 2 3' orientation='0 1 0 90' fieldOfView='45' description='Front'/>
    <Transform DEF='T' translation='1 2 3' rotation='0 0 1 180'>
      <MetadataSet name='set'>
        <MetadataFloat name='f' value='1 2' containerField='value'/>
        <MetadataString name='s' value='"x"' containerField='value'/>
      </MetadataSet>
      <Shape DEF='S'>
        <Appearance DEF='A'>
          <Material DEF='M' diffuseColor='1 0 0' transparency='0.5'/>
          <MultiTexture mode='"MODULATE" "ADD"'>
            <PixelTexture image='1 1 3 0xff8000'><TextureProperties anisotropicDegree='2'/></PixelTexture>
            <ImageTexture url='' repeatS='false'/>
          </MultiTexture>
          <TextureTransform rotation='90'/>
        </Appearance>
        <IndexedFaceSet coordIndex='0 1 2 3 -1' creaseAngle='30' solid='false'>
          <Coordinate DEF='C' point='0 0 0, 1 0 0, 1 1 0, 0 1 0'/>
          <ColorRGBA color='1 0 0 1 0 1 0 1 0 0 1 1 1 1 1 0.5'/>
        </IndexedFaceSet>
      </Shape>
      <Group><Shape USE='S'/></Group>
      <Shape>
        <Appearance USE='A'/>
        <TriangleSet><Coordinate USE='C'/></TriangleSet>
      </Shape>
      <DirectionalLight direction='0 -1 0' global='true'/>
      <ROUTE fromNode='CLOCK' fromField='fraction_changed' toNode='MOVE' toField='set_fraction'/>
    </Transform>
    <TimeSensor DEF='CLOCK' cycleInterval='5' loop='true'/>
    <PositionInterpolator DEF='MOVE' key='0 1' keyValue='0 0 0 10 0 0'/>
    <OrientationInterpolator DEF='TURN' key='0' keyValue='0 1 0 90'/>
    <ROUTE fromNode='MOVE' fromField='value_changed' toNode='T' toField='set_translation'/>
    <ROUTE fromNode='T' fromField='translation_changed' toNode='T' toField='center'/>
    <ROUTE fromNode='TURN' fromField='value_changed' toNode='T' toField='rotation'/>
  </Scene>
</X3D>
)x3d";

void testReadScene()
{
  SoX3DScene * scenes[2];
  for (int i = 0; i < 2; i++) {
    Messages messages;
    scenes[i] = readText(i ? xmlScene : classicScene);
    check(scenes[i] != NULL, messages.errors);
    check(messages.errors.empty() && messages.warnings.empty(), messages.errors + messages.warnings);
  }
  compareScenes(scenes[0], scenes[1]);

  SoX3DScene * scene = scenes[0];
  check(scene->getNumMeta() == 2 && scene->getMetaContent(0) == "Test \"scene\"", "META");
  check(scene->getProfile() == "Interchange" && scene->getVersion() == "3.3", "PROFILE");
  check(scene->getNumComponents() == 2 && scene->getComponentName(1) == "Rendering" &&
        scene->getComponentLevel(1) == 3, "COMPONENT");
  check(scene->getNumUnits() == 1 && scene->getUnitName(0) == "degree", "UNIT");
  check(scene->getNumChildren() == 7, "root nodes");
  SoX3DTransform * transform = static_cast<SoX3DTransform *>(scene->getNamedNode("T"));
  check(transform && transform->children.getNum() == 4 && transform->getName() == "T", "DEF");
  check(transform->rotation.getValue().equals(SbRotation(SbVec3f(0, 0, 1), float(M_PI)), 1e-5f), "angle unit");
  SoX3DViewpoint * viewpoint = static_cast<SoX3DViewpoint *>(scene->getNamedNode("VIEW"));
  check(std::fabs(viewpoint->fieldOfView.getValue() - M_PI / 4) < 1e-5, "angle unit for a float");
  check(static_cast<SoX3DGroup *>(transform->children[1])->children[0] == transform->children[0], "USE");
  // Routes send nothing until there is an event.
  check(near(transform->translation.getValue(), SbVec3f(1, 2, 3)) &&
        near(transform->center.getValue(), SbVec3f(0, 0, 0)), "values before the first event");

  SoDB::setRealTimeInterval(SbTime::zero());
  SoX3DTimeSensor * sensor = static_cast<SoX3DTimeSensor *>(scene->getNamedNode("CLOCK"));
  setTime(SbTime::getTimeOfDay().getValue() + 100);
  check(sensor->isActive.getValue(), "the clock runs");
  check(std::fabs(transform->translation.getValue()[0] - 10 * sensor->fraction_changed.getValue()) < 1e-4 &&
        near(transform->center.getValue(), transform->translation.getValue()), "routes");

  // A copy has everything too.
  scene->ref();
  SoX3DScene * copy = static_cast<SoX3DScene *>(scenes[1]->copy());
  copy->ref();
  check(copy->getNumMeta() == 2 && copy->getNamedNode("T") == copy->getChild(3), "copy");
  copy->unref();
  scene->unref();
  scenes[0]->unref();
  scenes[1]->unref();
}

void expectError(const std::string & text, const std::string & message)
{
  Messages messages;
  SoX3DScene * scene = readText(text);
  check(!scene, "read without error: " + text);
  check(messages.errors.find(message) != std::string::npos,
        "wrong error: \"" + messages.errors + "\" instead of \"" + message + "\"");
}

// The scene is read, but with a warning.
void expectWarning(const std::string & text, const std::string & message, int numroots = 1)
{
  Messages messages;
  SoX3DScene * scene = readText(text);
  check(scene != NULL, "not read: " + text + "\n" + messages.errors);
  const int num = scene->getNumChildren();
  scene->unref();
  check(message.empty() ? messages.warnings.empty() : messages.warnings.find(message) != std::string::npos,
        "wrong warning: \"" + messages.warnings + "\" instead of \"" + message + "\"");
  check(num == numroots, text + ": " + std::to_string(num) + " root nodes");
}

void testReadErrors()
{
  const std::string c = classicHeader;
  expectError("#X3D V3.3 ascii\n", "first line");
  expectError(c + "Group {", ":3: Expected \"}\" instead of the end of the file");
  expectError(c + "\nGroup {\n children [ Box }", ":5: Expected");
  expectError(c + "Group { foo 1 }", "Group has no field \"foo\"");
  expectError(c + "Group { addChildren [ ] }", "is for events");
  expectError(c + "Viewpoint { position 1 2 }", "Expected a number instead of \"}\"");
  expectError(c + "Viewpoint { position 1 2 nan }", "Expected a number instead of \"nan\"");
  expectError(c + "Viewpoint { position 1 2 1e99 }", "too large");
  expectError(c + "Viewpoint { position 1 2 1e }", "Expected a number");
  expectError(c + "Viewpoint { position 1 2 3x }", "Expected a number");
  expectError(c + "Viewpoint { position 1 2 1e999999999999 }", "too large");
  expectError(c + "Viewpoint { jump true }", "Expected TRUE or FALSE instead of \"true\"");
  expectError(c + "WorldInfo { title \"abc }", "no quote at the end");
  expectError(c + "WorldInfo { info [ \"a\" ", "Expected \"]\"");
  expectError(c + "Group { #/* no end", "Expected \"}\"");
  expectError(c + "Group { } #/* no end", "at the end of a comment");
  expectError(c + "ROUTE A.b C.d", "Expected \"TO\"");
  expectError(c + "Group { } }", "Expected a name instead of \"}\"");
  expectError(c + "Shape { geometry IndexedFaceSet { coordIndex [ 0 1.5 ] } }", "Expected an integer");
  expectError(c + "Shape { geometry IndexedFaceSet { coordIndex [ 3000000000 ] } }", "too large");
  expectError(c + "Shape { appearance Appearance { texture PixelTexture { image 2 2 5 0 } } }", "size of an image");
  expectError(c + "Shape { appearance Appearance { texture PixelTexture { image 30000 30000 4 0 } } }", "Expected an integer");
  expectError(c + "Script { inputOutput SFFoo x 1 }", "not a type");
  expectError(c + "Unknown { { }", "no \"}\"");

  expectWarning(c + "Group { } Foo { a [ { \"}\" } ] b 1 }", "There is no node type \"Foo\"");
  expectWarning(c + "Group { children [ Box { } ] }", "Box can not be in the field \"children\" of Group");
  expectWarning(c + "Box { } Group { }", "Box can not be a root node");
  expectWarning(c + "USE A Group { }", "no node with the name \"A\"");
  expectWarning(c + "DEF A Group { children USE A }", "can not be used inside itself");
  expectWarning(c + "DEF A Group { } DEF A Group { }", "more than one node", 2);
  expectWarning(c + "DEF A Group { } ROUTE A.x TO A.children", "has no field \"x\"");
  expectWarning(c + "DEF A Group { } ROUTE A.children TO A.bboxSize", "can not receive events");
  expectWarning(c + "DEF A TimeSensor { } ROUTE A.time TO A.loop", "do not have the same type");
  expectWarning(c + "DEF A TimeSensor { } ROUTE A.time TO B.loop", "no node with the name \"B\"");
  // Prototypes
  expectError(c + "PROTO P [ inputOutput SFFoo a 1 ] { Group { } }", "\"SFFoo\" is not a type of field");
  expectError(c + "PROTO P [ foo SFBool a TRUE ] { Group { } }", "access type of a field instead of \"foo\"");
  expectError(c + "PROTO P [ inputOutput SFBool a ] { Group { } }", "Expected TRUE or FALSE");
  expectError(c + "PROTO P [ ] { Group { }", "Expected \"}\"");
  expectError(c + "PROTO P [ ] { Group { } } P { b 1 }", "P has no field \"b\"");
  expectError(c + "PROTO P [ inputOnly SFBool a ] { Group { } } P { a TRUE }", "is for events");
  expectWarning(c + "PROTO P [ ] { } P { } Group { }", "no node in the prototype P");
  expectWarning(c + "PROTO P [ ] { P { } Group { } } P { } Group { }", "no node type \"P\"", 2);
  expectWarning(c + "PROTO P [ ] { Group { } } PROTO P [ ] { Transform { } } P { }", "already a prototype P");
  expectWarning(c + "PROTO P [ inputOutput SFBool a TRUE inputOutput SFBool a FALSE ] { Group { } } P { }", "more than one field \"a\"");
  expectWarning(c + "PROTO P [ ] { Group { children IS a } } P { }", "P has no field \"a\"");
  expectWarning(c + "PROTO P [ inputOutput SFBool a TRUE ] { TimeSensor { foo IS a } } P { }", "TimeSensor has no field \"foo\"");
  expectWarning(c + "PROTO P [ inputOutput SFBool a TRUE ] { TimeSensor { cycleInterval IS a } } P { }", "do not have the same type");
  expectWarning(c + "PROTO P [ inputOnly SFVec3f a ] { Group { bboxSize IS a } } P { }", "access types which fit");
  expectWarning(c + "PROTO P [ inputOutput SFVec3f a 1 1 1 ] { Box { size IS a } } Shape { geometry P { } }", "access types which fit");
  expectWarning(c + "Group { bboxSize IS a }", "IS can only be used in a prototype");
  expectWarning(c + "PROTO P [ ] { Box { } } P { } Group { }", "Box can not be a root node");
  expectWarning(c + "PROTO P [ ] { Box { } } Shape { appearance P { } }", "Box can not be in the field \"appearance\"");
  expectWarning(c + "PROTO P [ inputOutput SFBool a TRUE ] { Group { } } DEF X P { } DEF T TimeSensor { } ROUTE X.b TO T.loop", "no field \"b\"", 2);
  expectWarning(c + "PROTO P [ inputOnly SFBool a ] { Group { } } DEF X P { } DEF T TimeSensor { } ROUTE X.a TO T.loop", "can not send events", 2);
  expectWarning(c + "EXTERNPROTO P [ inputOutput SFFloat a ] \"p.x3dv\" P { a 1 } P { } Group { }", "prototype P could not be found");
  expectWarning(c + "Group { children [ EXTERNPROTO P [ ] [ \"p.x3dv\" ] P { } Group { } ] }", "prototype P could not be found");
  {
    // What is wrong in a prototype is only reported once.
    Messages once;
    readClassic("PROTO P [ ] { Group { children USE A } } P { } P { } P { }")->unref();
    check(once.warnings.find('\n') == once.warnings.length() - 1, "messages for instances: " + once.warnings);
  }
  expectWarning(c + "IMPORT I.a AS b Group { }", "no Inline node with the name \"I\"");
  expectWarning(c + "EXPORT c AS d Group { }", "no node with the name \"c\"");
  expectWarning(c + "DEF I Inline { } IMPORT I.a EXPORT a", "is imported, and can not be exported");
  expectWarning(c + "DEF I Inline { } IMPORT I.a Group { children USE a }", "is imported, and can not be used with USE", 2);
  expectWarning(c + "Inline { url \"none.x3d\" }", "Could not read the file \"none.x3d\"");
  expectWarning(c + "PROTO P [ ] { Group { } IMPORT I.a } P { }", "IMPORT in a prototype is not supported yet");
  expectWarning(c + "Script { inputOnly SFTime a inputOutput SFVec3f a 1 2 3 initializeOnly SFBool url TRUE }", "already has a field \"a\"");
  expectWarning("#X3D V4.0 utf8\nPROFILE Core Group { }", "only 3.0 to 3.3");
  expectWarning("#X3D V3.3 utf8\nPROFILE Foo Group { }", "no profile \"Foo\"");
  expectWarning("#X3D V3.3 utf8\nGroup { }", "no PROFILE statement");
  {
    Messages messages;
    SoX3DScene * scene = readText("#X3D V3.3 utf8\nPROFILE Core COMPONENT NURBS:4 COMPONENT Geospatial:2 COMPONENT H-Anim:1 COMPONENT ParticleSystems:3 COMPONENT RigidBodyPhysics:2 COMPONENT DIS:2 Group { }");
    if (scene) scene->unref();
    check(messages.warnings.empty(), "supported components: " + messages.warnings);
  }
  {
    Messages messages;
    User user("COMPONENT EnvironmentalEffects:4 COMPONENT CubeMapTexturing:3 Group { }");
    check(messages.warnings.empty(), "all levels: " + messages.warnings);
  }
  expectWarning("#X3D V3.3 utf8\nPROFILE Core COMPONENT Foo:1 Group { }", "no component \"Foo\"");
  expectWarning("#X3D V3.3 utf8\nPROFILE Core UNIT foo f 1 Group { }", "no category \"foo\"");
  expectWarning("#X3D V3.3 utf8\r\nPROFILE Core\r\nGroup { }\r\n", "");
  expectWarning("#X3D V3.3 utf8\rPROFILE Core\rGroup { }", "");

  const std::string x = "<X3D version='3.3' profile='Interchange'>\n<Scene>\n", end = "</Scene></X3D>";
  expectError(x + "<Group>" + end, ":3: XML error: mismatched tag");
  expectError(x, "XML error");
  expectError("<?xml version='1.0'?><html/>", "not an X3D file");
  expectError("<?xml version='1.0'?><!DOCTYPE X3D [<!ENTITY a 'b'>]>" + x + end, "entity \"a\" is declared");
  expectWarning("<?xml version='1.0'?><!DOCTYPE X3D [<!ENTITY % a 'b'>]>" + x + "<Group/>" + end, "");
  expectWarning("\xef\xbb\xbf" + x + "<Group/>" + end, "");
  expectWarning(x + "<Group foo='1' class='a' id='b' style='c'/>" + end, "Group has no field \"foo\"");
  expectWarning(x + "<Viewpoint position='1 2'/>" + end, "instead of the end of the value");
  expectWarning(x + "<Viewpoint position='1 2 x'/>" + end, "Expected a number");
  expectWarning(x + "<Viewpoint position='1 2 3 4'/>" + end, "something after the value");
  expectWarning(x + "<Viewpoint jump='maybe'/>" + end, "Expected true or false");
  expectWarning(x + "<Viewpoint jump='TRUE'/>" + end, "");
  expectWarning(x + "<Shape><Color color='1 1 1, 0 0 '/></Shape>" + end, "not a multiple of 3");
  expectWarning(x + "<Shape><Box/><Sphere/></Shape>" + end, "can only have one node");
  expectWarning(x + "<Group><Box/></Group>" + end, "Box can not be in Group");
  expectWarning(x + "<Shape><Box containerField='children'/></Shape>" + end, "Shape has no field \"children\"");
  expectWarning(x + "<ProtoDeclare name='P'><ProtoBody><Group/></ProtoBody></ProtoDeclare><ProtoInstance name='P'/>" + end, "");
  expectWarning(x + "<ProtoInstance name='P'/><Group/>" + end, "no prototype \"P\"");
  expectWarning(x + "<ProtoDeclare/><ProtoInstance/><Group/>" + end, "must have a name");
  expectWarning(x + "<ProtoDeclare name='P'><Group/></ProtoDeclare><Group/>" + end, "\"Group\" can not be here");
  expectWarning(x + "<ProtoDeclare name='P'><ProtoInterface><field name='a' type='SFBool'/></ProtoInterface>"
                "<ProtoBody><Group/></ProtoBody></ProtoDeclare><Group/>" + end, "a type and accessType");
  expectWarning(x + "<ProtoDeclare name='P'><ProtoBody><Group/></ProtoBody></ProtoDeclare>"
                "<ProtoInstance name='P'><fieldValue name='a' value='1'/></ProtoInstance>" + end, "P has no field \"a\"");
  expectWarning(x + "<ProtoDeclare name='P'><ProtoBody><Group><IS><connect/></IS></Group></ProtoBody></ProtoDeclare><Group/>" + end, "a nodeField and a protoField");
  expectWarning(x + "<IMPORT inlineDEF='a'/><Group/>" + end, "IMPORT element are not complete");
  expectWarning(x + "<Foo><Bar/></Foo><Group/>" + end, "no node type \"Foo\"");
  expectWarning(x + "<Group><field name='a' type='SFTime' accessType='inputOnly'/></Group>" + end, "Group can not have other fields");
  expectWarning(x + "<Script><field name='a' type='SFTime'/></Script>" + end, "must have a name, and a type and accessType");
  expectWarning(x + "<ROUTE fromNode='a'/><Group/>" + end, "must have the attribute");
  expectWarning("<X3D><head><component name='a'/></head></X3D>", "name and a level", 0);

  // Backslashes, which are different in SFString fields in XML.
  const char * slashes[] = { "WorldInfo { title \"a\\\\b\\\"\" info \"a\\\\b\\\"\" }",
                             "<WorldInfo title='a\\b&quot;' info='\"a\\\\b\\\"\"'/>" };
  for (int i = 0; i < 2; i++) {
    SoX3DScene * info = i ? readXml(slashes[i]) : readClassic(slashes[i]);
    check(info != NULL, "strings");
    const SoX3DWorldInfo * node = static_cast<SoX3DWorldInfo *>(info->getChild(0));
    check(node->title.getValue() == "a\\b\"" && node->info[0] == "a\\b\"",
          std::string("strings: ") + node->title.getValue().getString() + " " + node->info[0].getString());
    info->unref();
  }

  // Limits
  const SoX3DDB::Limits old = SoX3DDB::getLimits();
  std::string deep = c, deepxml = x, many = c + "DEF G0 Group { }";
  for (int i = 0; i < 600; i++) deep += "Group { children ";
  for (int i = 0; i < 600; i++) deepxml += "<Group>";
  expectError(deep, "deeper than the limit of 500");
  expectError(deepxml, "deeper than the limit of 500");
  for (int i = 1; i < 40; i++) {
    const std::string last = "USE G" + std::to_string(i - 1) + " ";
    many += "DEF G" + std::to_string(i) + " Group { children [ " + last + last + "] }\n";
  }
  expectError(many, "more than the limit of 1e+09 nodes");
  // The same with prototypes, which would need the memory too.
  std::string protos = c + "PROTO P0 [ ] { Group { } }", values = c + "PROTO P [ ] { Shape { geometry IndexedFaceSet { coordIndex [";
  for (int i = 1; i < 40; i++) {
    const std::string last = " P" + std::to_string(i - 1) + " { }";
    protos += "PROTO P" + std::to_string(i) + " [ ] { Group { children [" + last + last + " ] } }\n";
  }
  SoX3DDB::Limits small = old;
  small.prototypesize = 1e4;
  SoX3DDB::setLimits(small);
  expectError(protos + "P39 { }", "made from prototypes is larger than the limit");
  SoX3DDB::setLimits(old);
  std::string chain = c + "PROTO P0 [ ] { Group { } }";
  for (int i = 1; i < 2000; i++) chain += "PROTO P" + std::to_string(i) + " [ ] { P" + std::to_string(i - 1) + " { } }\n";
  expectError(chain + "P1999 { }", "Prototypes are nested deeper than the limit of 500");
  expectWarning(chain + "P400 { }", "");
  std::string nested = c;
  for (int i = 0; i < 600; i++) nested += "PROTO P [ ] { ";
  expectError(nested, "nested deeper than the limit of 500");
  {
    SoX3DDB::setLimits(small);
    for (int i = 0; i < 10000; i++) values += "0 1 2 -1 ";
    values += "] } } }";
    for (int i = 0; i < 40; i++) values += " P { }";
    expectError(values, "made from prototypes is larger than the limit");
    SoX3DDB::setLimits(old);
  }
  SoX3DDB::Limits limits = old;
  limits.bytes = 100;
  SoX3DDB::setLimits(limits);
  expectError(c + std::string(200, ' '), "larger than the limit");
  SoX3DDB::setLimits(old);
  // Only the time to use it is a problem, and not the time to find the lights.
  limits = old;
  limits.instances = 1e30;
  SoX3DDB::setLimits(limits);
  Messages messages;
  SoX3DScene * scene = readText(many);
  check(scene && !scene->getBoundViewpoint(), "groups which are used many times");
  scene->unref();
  SoX3DDB::setLimits(old);
}

SoCallbackAction::Response countNode(void * number, SoCallbackAction *, const SoNode *)
{
  ++*static_cast<int *>(number);
  return SoCallbackAction::CONTINUE;
}

SoNode * named(SoX3DScene * scene, const char * name)
{
  SoNode * node = scene->getNamedNode(name);
  check(node != NULL, std::string("no node ") + name);
  return node;
}

void testPrototypes()
{
  // The same in both encodings.
  const char * classic =
    "PROTO Look [ inputOutput SFColor color 1 0 0 inputOnly SFFloat shine outputOnly SFColor out initializeOnly SFString name \"x\" ] {\n"
    "  Appearance { material DEF M Material { diffuseColor IS color set_shininess IS shine } }\n"
    "  DEF C ColorInterpolator { value_changed IS out }\n"
    "}\n"
    "PROTO Thing [ inputOutput SFVec3f position 1 2 3 inputOutput SFColor color 0 1 0\n"
    "  inputOutput SFNode shape Sphere { radius 4 } inputOutput MFNode more [ Shape { } DEF G Group { } ]\n"
    "  inputOnly SFFloat fraction outputOnly SFVec3f moved ] {\n"
    "  PROTO Inner [ inputOutput MFNode nodes [ ] ] { Group { children IS nodes } }\n"
    "  DEF T Transform { translation IS position children [\n"
    "    Shape { appearance Look { color IS color } geometry IS shape }\n"
    "    Inner { nodes IS more }\n"
    "  ] }\n"
    "  DEF P PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0, 2 0 0 ] set_fraction IS fraction value_changed IS moved }\n"
    "  ROUTE P.value_changed TO T.set_scale\n"
    "}\n"
    "DEF A Thing { }\n"
    "DEF B Thing { position 7 8 9 color 0 0 1 shape DEF BOX Box { } more [ ] }\n"
    "DEF C Thing { more Transform { } }\n"
    "DEF S ScalarInterpolator { key [ 0 1 ] keyValue [ 0 1 ] }\n"
    "DEF T Transform { children USE B }\n"
    "ROUTE S.value_changed TO A.fraction\n"
    "ROUTE A.moved TO B.position\n"
    "ROUTE B.position_changed TO C.set_position\n"
    "ROUTE A.moved TO T.translation\n"
    "Shape { appearance DEF L Look { color 1 1 0 } }\n"
    "ROUTE L.color_changed TO B.color\n"
    "ROUTE S.value_changed TO L.shine\n";
  const char * xml =
    "<ProtoDeclare name='Look'><ProtoInterface>\n"
    "  <field name='color' type='SFColor' accessType='inputOutput' value='1 0 0'/><field name='shine' type='SFFloat' accessType='inputOnly'/>\n"
    "  <field name='out' type='SFColor' accessType='outputOnly'/><field name='name' type='SFString' accessType='initializeOnly' value='x'/>\n"
    "</ProtoInterface><ProtoBody>\n"
    "  <Appearance><Material DEF='M'><IS><connect nodeField='diffuseColor' protoField='color'/><connect nodeField='set_shininess' protoField='shine'/></IS></Material></Appearance>\n"
    "  <ColorInterpolator DEF='C'><IS><connect nodeField='value_changed' protoField='out'/></IS></ColorInterpolator>\n"
    "</ProtoBody></ProtoDeclare>\n"
    "<ProtoDeclare name='Thing'><ProtoInterface>\n"
    "  <field name='position' type='SFVec3f' accessType='inputOutput' value='1 2 3'/><field name='color' type='SFColor' accessType='inputOutput' value='0 1 0'/>\n"
    "  <field name='shape' type='SFNode' accessType='inputOutput'><Sphere radius='4'/></field>\n"
    "  <field name='more' type='MFNode' accessType='inputOutput'><Shape/><Group DEF='G'/></field>\n"
    "  <field name='fraction' type='SFFloat' accessType='inputOnly'/><field name='moved' type='SFVec3f' accessType='outputOnly'/>\n"
    "</ProtoInterface><ProtoBody>\n"
    "  <ProtoDeclare name='Inner'><ProtoInterface><field name='nodes' type='MFNode' accessType='inputOutput'/></ProtoInterface>\n"
    "    <ProtoBody><Group><IS><connect nodeField='children' protoField='nodes'/></IS></Group></ProtoBody></ProtoDeclare>\n"
    "  <Transform DEF='T'><IS><connect nodeField='translation' protoField='position'/></IS>\n"
    "    <Shape><IS><connect nodeField='geometry' protoField='shape'/></IS>\n"
    "      <ProtoInstance name='Look' containerField='appearance'><IS><connect nodeField='color' protoField='color'/></IS></ProtoInstance></Shape>\n"
    "    <ProtoInstance name='Inner'><IS><connect nodeField='nodes' protoField='more'/></IS></ProtoInstance>\n"
    "  </Transform>\n"
    "  <PositionInterpolator DEF='P' key='0 1' keyValue='0 0 0, 2 0 0'><IS><connect nodeField='set_fraction' protoField='fraction'/>"
    "<connect nodeField='value_changed' protoField='moved'/></IS></PositionInterpolator>\n"
    "  <ROUTE fromNode='P' fromField='value_changed' toNode='T' toField='set_scale'/>\n"
    "</ProtoBody></ProtoDeclare>\n"
    "<ProtoInstance name='Thing' DEF='A'/>\n"
    "<ProtoInstance name='Thing' DEF='B'><fieldValue name='position' value='7 8 9'/><fieldValue name='color' value='0 0 1'/>\n"
    "  <fieldValue name='shape'><Box DEF='BOX'/></fieldValue><fieldValue name='more'/></ProtoInstance>\n"
    "<ProtoInstance name='Thing' DEF='C'><fieldValue name='more'><Transform/></fieldValue></ProtoInstance>\n"
    "<ScalarInterpolator DEF='S' key='0 1' keyValue='0 1'/>\n"
    "<Transform DEF='T'><ProtoInstance name='Thing' USE='B'/></Transform>\n"
    "<ROUTE fromNode='S' fromField='value_changed' toNode='A' toField='fraction'/>\n"
    "<ROUTE fromNode='A' fromField='moved' toNode='B' toField='position'/>\n"
    "<ROUTE fromNode='B' fromField='position_changed' toNode='C' toField='set_position'/>\n"
    "<ROUTE fromNode='A' fromField='moved' toNode='T' toField='translation'/>\n"
    "<Shape><ProtoInstance name='Look' DEF='L'><fieldValue name='color' value='1 1 0'/></ProtoInstance></Shape>\n"
    "<ROUTE fromNode='L' fromField='color_changed' toNode='B' toField='color'/>\n"
    "<ROUTE fromNode='S' fromField='value_changed' toNode='L' toField='shine'/>\n";
  Messages messages;
  SoX3DScene * scenes[] = { readClassic(classic), readXml(xml) };
  check(messages.errors.empty() && messages.warnings.empty(), messages.errors + messages.warnings);
  compareScenes(scenes[0], scenes[1]);
  for (int i = 0; i < 2; i++) {
    SoX3DScene * scene = scenes[i];
    SoX3DTransform * a = static_cast<SoX3DTransform *>(named(scene, "A")), * b = static_cast<SoX3DTransform *>(named(scene, "B"));
    SoX3DTransform * c = static_cast<SoX3DTransform *>(named(scene, "C")), * t = static_cast<SoX3DTransform *>(named(scene, "T"));
    check(scene->getNumChildren() == 6 && scene->getChild(0) == a, "an instance is its first node");
    check(!scene->getNamedNode("M") && !scene->getNamedNode("G") && !scene->getNamedNode("P"), "names are only in the prototype");
    check(a->translation.getValue() == SbVec3f(1, 2, 3) && b->translation.getValue() == SbVec3f(7, 8, 9), "values");
    SoX3DShape * shapes[] = { static_cast<SoX3DShape *>(a->getChild(0)), static_cast<SoX3DShape *>(b->getChild(0)), static_cast<SoX3DShape *>(c->getChild(0)) };
    SoX3DMaterial * materials[3];
    for (int j = 0; j < 3; j++) {
      materials[j] = static_cast<SoX3DMaterial *>(static_cast<SoX3DAppearance *>(shapes[j]->appearance.getValue())->material.getValue());
    }
    check(materials[0]->diffuseColor.getValue() == SbColor(0, 1, 0) && materials[1]->diffuseColor.getValue() == SbColor(0, 0, 1),
          "value which is passed on");
    check(shapes[0]->geometry.getValue()->isOfType(SoX3DSphere::getClassTypeId()) && shapes[1]->geometry.getValue() == named(scene, "BOX"),
          "nodes as values");
    check(shapes[0]->geometry.getValue() != shapes[2]->geometry.getValue(), "each instance has its own nodes");
    SoX3DGroup * groups[] = { static_cast<SoX3DGroup *>(a->getChild(1)), static_cast<SoX3DGroup *>(b->getChild(1)), static_cast<SoX3DGroup *>(c->getChild(1)) };
    check(groups[0]->getNumChildren() == 2 && groups[1]->getNumChildren() == 0 && groups[2]->getNumChildren() == 1, "lists of nodes");
    check(t->getChild(0) == b, "USE of an instance");

    // Events, through the fields of the instances.
    static_cast<SoX3DScalarInterpolator *>(named(scene, "S"))->set_fraction = 0.5f;
    const SbVec3f moved(1, 0, 0);
    check(near(a->scale.getValue(), moved), "route in a prototype");
    check(near(t->translation.getValue(), moved) && near(b->translation.getValue(), moved) && near(c->translation.getValue(), moved),
          "events between instances");
    check(near(a->translation.getValue(), SbVec3f(1, 2, 3)) && near(c->scale.getValue(), SbVec3f(1, 1, 1)), "other instances");
    SoX3DAppearance * look = static_cast<SoX3DAppearance *>(named(scene, "L"));
    check(static_cast<SoX3DMaterial *>(look->material.getValue())->shininess.getValue() == 0.5f, "set_ name in IS");
    static_cast<SoX3DMaterial *>(look->material.getValue())->diffuseColor.setValue(0.5f, 0.5f, 0.5f);
    check(materials[1]->diffuseColor.getValue() == SbColor(0.5f, 0.5f, 0.5f), "change in an instance");
  }
  SoX3DScene * copy = static_cast<SoX3DScene *>(scenes[0]->copy(TRUE));
  copy->ref();
  scenes[0]->unref();
  scenes[1]->unref();
  static_cast<SoX3DScalarInterpolator *>(named(copy, "S"))->set_fraction = 1;
  check(near(static_cast<SoX3DTransform *>(named(copy, "C"))->translation.getValue(), SbVec3f(2, 0, 0)), "events in a copy");
  copy->unref();

  // Nodes after the first one work, but are not in the scene.
  User user("PROTO P [ outputOnly SFString key ] { Shape { geometry Box { } } KeySensor { keyPress IS key } Transform { translation 5 0 0 children Shape { geometry Box { } } } }"
            "DEF P P { } DEF S StringSensor { } DEF W WorldInfo { }");
  user.key(SoKeyboardEvent::A);
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  bbox.apply(user.scene);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(1, 1, 1)), "only the first node is seen");
  check(messages.warnings.empty(), messages.warnings);
}

void writeFile(const std::string & name, const std::string & text)
{
  FILE * file = fopen(("x3dprototest/" + name).c_str(), "wb");
  check(file != NULL, "file " + name);
  fwrite(text.data(), 1, text.size(), file);
  fclose(file);
}

SoX3DScene * readFile(const char * name)
{
  SoInput in;
  check(in.openFile((std::string("x3dprototest/") + name).c_str()), std::string("open ") + name);
  SoX3DScene * scene = SoX3DDB::readAll(&in);
  if (scene) scene->ref();
  return scene;
}

void testExternalFiles()
{
  check(makeDirectory("x3dprototest/sub"), "directory");
  // Prototypes which use others, also in a loop, with files relative to each.
  writeFile("main.x3dv", std::string(classicHeader) +
    "EXTERNPROTO One [ inputOutput SFVec3f a inputOnly SFVec3f in ] [ \"none.x3d#One\" \"sub/protos.x3d#One\" ]\n"
    "EXTERNPROTO First [ ] \"sub/protos.x3d\"\nEXTERNPROTO Loop [ ] \"sub/loop.x3dv#Loop\"\nEXTERNPROTO Missing [ ] \"sub/protos.x3d#Missing\"\n"
    "EXTERNPROTO Other [ initializeOnly SFFloat x ] \"sub/protos.x3d#One\"\n"
    "DEF A One { a 1 0 0 } DEF B One { } DEF F First { } DEF V PositionInterpolator { key 0 keyValue 3 3 3 } ROUTE V.value_changed TO B.in\n");
  writeFile("sub/protos.x3d", "<X3D version='3.3' profile='Immersive'><Scene><ProtoDeclare name='Zero'><ProtoBody><Group/></ProtoBody></ProtoDeclare>"
    "<ExternProtoDeclare name='Two' url='\"two.x3dv#Two\"'><field name='b' type='SFVec3f' accessType='inputOutput'/></ExternProtoDeclare>"
    "<ProtoDeclare name='One'><ProtoInterface><field name='a' type='SFVec3f' accessType='inputOutput' value='9 9 9'/><field name='in' type='SFVec3f' accessType='inputOnly'/></ProtoInterface>"
    "<ProtoBody><ProtoInstance name='Two'><IS><connect nodeField='b' protoField='a'/><connect nodeField='b' protoField='in'/></IS></ProtoInstance></ProtoBody></ProtoDeclare>"
    "<Unknown/><Inline url='\"none.x3d\"'/></Scene></X3D>");
  writeFile("sub/two.x3dv", std::string(classicHeader) +
    "PROTO Two [ inputOutput SFVec3f b 0 0 0 ] { Transform { translation IS b children DEF T Shape { appearance Appearance { texture ImageTexture { url \"proto test image.x3dtest\" } } } } }");
  writeFile("sub/proto test image.x3dtest", "");
  writeFile("sub/loop.x3dv", std::string(classicHeader) + "EXTERNPROTO Pool [ ] \"pool.x3dv#Pool\" PROTO Loop [ ] { Group { children Pool { } } }");
  writeFile("sub/pool.x3dv", std::string(classicHeader) + "EXTERNPROTO Loop [ ] \"loop.x3dv#Loop\" PROTO Pool [ ] { Group { children Loop { } } }");
  SbImage::addReadImageCB(readTestImage, NULL);
  {
    Messages messages;
    SoX3DScene * scene = readFile("main.x3dv");
    check(scene && messages.errors.empty() && messages.warnings.empty(), "external prototypes: " + messages.errors + messages.warnings);
    SoX3DTransform * a = static_cast<SoX3DTransform *>(named(scene, "A")), * b = static_cast<SoX3DTransform *>(named(scene, "B"));
    check(a->translation.getValue() == SbVec3f(1, 0, 0) && b->translation.getValue() == SbVec3f(9, 9, 9), "values");
    check(named(scene, "F")->isOfType(SoX3DGroup::getClassTypeId()), "without a name in the URL");
    static_cast<SoX3DPositionInterpolator *>(named(scene, "V"))->set_fraction = 0;
    check(b->translation.getValue() == SbVec3f(3, 3, 3), "event to an external prototype");
    SoX3DAppearance * appearance = static_cast<SoX3DAppearance *>(static_cast<SoX3DShape *>(a->getChild(0))->appearance.getValue());
    SbVec2s size;
    int components = 0;
    static_cast<SoX3DImageTexture *>(appearance->texture.getValue())->getImage().getValue(size, components);
    check(components > 0, "texture next to the prototype");
    scene->unref();
  }
  const auto expect = [&](const std::string & nodes, const std::string & message) {
    writeFile("other.x3dv", classicHeader + nodes);
    Messages messages;
    SoX3DScene * scene = readFile("other.x3dv");
    check(scene && (message.empty() ? messages.warnings.empty() : messages.warnings.find(message) != std::string::npos),
          nodes + ": " + messages.warnings + messages.errors);
    return scene;
  };
  expect("EXTERNPROTO Loop [ ] \"sub/loop.x3dv#Loop\" Loop { }", "can not be used inside itself")->unref();
  expect("EXTERNPROTO Missing [ ] \"sub/protos.x3d#Missing\" Missing { }", "Missing could not be found")->unref();
  expect("EXTERNPROTO One [ inputOutput SFFloat a ] \"sub/protos.x3d#One\" One { a 1 }", "is not the same as in its file")->unref();

  // Inline, with names of its own.
  const std::string part = "DEF T Transform { children [ DEF S Shape { geometry Box { } } DEF P PlaneSensor { } ] } DEF V Viewpoint { position 0 0 50 }"
    "DEF K KeySensor { } PROTO Q [ inputOutput SFVec3f v 0 0 0 ] { Transform { translation IS v } } DEF Q Q { } "
    "EXPORT T AS Moved EXPORT Q EXPORT V EXPORT K ";
  writeFile("sub/part.x3dv", classicHeader + part + "Inline { url \"deep.x3d\" }");
  writeFile("sub/deep.x3d", "<X3D version='3.3' profile='Immersive'><Scene><Transform DEF='T' translation='10 0 0'><Shape><Box/></Shape></Transform><EXPORT localDEF='T' AS='Deep'/></Scene></X3D>");
  const std::string user = "DEF T PositionInterpolator { key 0 keyValue 0 4 0 } DEF I Inline { url [ \"none.x3dv\" \"sub/part.x3dv\" ] } "
    "DEF J Inline { load FALSE url \"sub/part.x3dv\" } DEF END Transform { } "
    "IMPORT I.Moved AS M IMPORT I.Q IMPORT J.Moved AS N "
    "ROUTE T.value_changed TO M.set_translation ROUTE T.value_changed TO Q.v ROUTE Q.v_changed TO N.translation ROUTE M.translation TO END.scale";
  SoX3DScene * scene = expect(user, "");
  SoX3DInline * i = static_cast<SoX3DInline *>(named(scene, "I")), * j = static_cast<SoX3DInline *>(named(scene, "J"));
  check(i->getScene() && i->getNumChildren() == 5 && !j->getScene() && j->getNumChildren() == 0, "load");
  check(scene->getBoundViewpoint() == NULL, "viewpoint in an inline file");
  SoX3DPositionInterpolator * source = static_cast<SoX3DPositionInterpolator *>(named(scene, "T"));
  SoX3DTransform * moved = static_cast<SoX3DTransform *>(named(i->getScene(), "T"));
  SoX3DTransform * end = static_cast<SoX3DTransform *>(named(scene, "END"));
  source->set_fraction = 0;
  check(moved->translation.getValue() == SbVec3f(0, 4, 0) && end->scale.getValue() == SbVec3f(0, 4, 0), "events to and from an inline file");
  check(static_cast<SoX3DTransform *>(named(i->getScene(), "Q"))->translation.getValue() == SbVec3f(0, 4, 0), "event to an exported instance");
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  bbox.apply(scene);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(11, 5, 1)), "nodes of nested files");
  // Loaded later, and removed again.
  j->load = TRUE;
  j->update();
  SoX3DTransform * later = static_cast<SoX3DTransform *>(named(j->getScene(), "T"));
  check(later != moved, "each has its own nodes");
  source->keyValue.set1Value(0, 0, 6, 0);
  source->set_fraction = 0;
  check(later->translation.getValue() == SbVec3f(0, 6, 0), "event to a file which is loaded later");
  i->load = FALSE;
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  check(!i->getScene() && i->getNumChildren() == 0, "removed");
  source->set_fraction = 0;
  i->load = TRUE;
  i->update();
  source->keyValue.set1Value(0, 0, 7, 0);
  source->set_fraction = 0;
  check(static_cast<SoX3DTransform *>(named(i->getScene(), "T"))->translation.getValue() == SbVec3f(0, 7, 0), "loaded again");

  // The file is not part of what is written, and a copy reads it again.
  std::vector<char> buffer;
  const std::string text = write(i, FALSE, buffer);
  check(text.find("part.x3dv") != std::string::npos && text.find("X3DTransform") == std::string::npos, "written: " + text);
  SoX3DScene * copy = static_cast<SoX3DScene *>(scene->copy());
  copy->ref();
  check(copy->getBoundViewpoint() == NULL, "viewpoint in a file of the copy");
  SoX3DScene * copied = static_cast<SoX3DInline *>(named(copy, "I"))->getScene();
  check(copied && copied != i->getScene() && named(copied, "V") && named(copied, "V") != named(i->getScene(), "V"), "copy");
  copy->unref();
  copy = static_cast<SoX3DScene *>(scene->copy(TRUE));
  copy->ref();
  (void) copy->getBoundViewpoint(); // reads the files
  SoX3DTransform * copyend = static_cast<SoX3DTransform *>(named(copy, "END"));
  const SbVec3f before = copyend->scale.getValue();
  source->keyValue.set1Value(0, 0, 8, 0);
  source->set_fraction = 0;
  check(end->scale.getValue() == SbVec3f(0, 8, 0) && copyend->scale.getValue() == before, "a copy does not get events from the original");
  SoX3DPositionInterpolator * copysource = static_cast<SoX3DPositionInterpolator *>(named(copy, "T"));
  copysource->keyValue.set1Value(0, 0, 9, 0);
  copysource->set_fraction = 0;
  check(copyend->scale.getValue() == SbVec3f(0, 9, 0) && end->scale.getValue() == SbVec3f(0, 8, 0), "events to and from a file in a copy");
  copy->unref();
  scene->unref();

  // Sensors and anchors in an inline file.
  {
    writeFile("sub/click.x3dv", std::string(classicHeader) + "DEF NEAR Viewpoint { } DEF FAR Viewpoint { position 0 0 99 } Anchor { url \"#FAR\" children Shape { geometry Box { } } }"
              "Transform { translation 3 0 0 children [ DEF T TouchSensor { } Shape { geometry Box { } } ] } DEF K KeySensor { }");
    User clicker("DEF FAR Viewpoint { } DEF I Inline { url \"x3dprototest/sub/click.x3dv\" }");
    SoX3DScene * inner = static_cast<SoX3DInline *>(named(clicker.scene, "I"))->getScene();
    clicker.button(0, 0, true);
    clicker.button(0, 0, false);
    check(clicker.scene->getBoundViewpoint() == inner->getNamedNode("FAR"), "names for an anchor");
    clicker.button(3, 0, true);
    check(static_cast<SoX3DTouchSensor *>(named(inner, "T"))->isActive.getValue(), "sensor in an inline file");
    clicker.button(3, 0, false);
    clicker.key(SoKeyboardEvent::A);
    check(static_cast<SoX3DKeySensor *>(named(inner, "K"))->isActive.getValue(), "key sensor in an inline file");
  }

  writeFile("self.x3dv", std::string(classicHeader) + "Group { } Inline { url \"self.x3dv\" } Inline { url \"x3dprototest/self.x3dv\" }");
  {
    Messages messages;
    scene = readFile("self.x3dv");
    check(scene && messages.warnings.find("as it is inside itself") != std::string::npos, "file in itself: " + messages.warnings);
    scene->unref();
  }
  writeFile("scene.iv", "#Inventor V2.1 ascii\nSeparator { Cube { width 8 } }\n");
  scene = expect("Inline { url \"scene.iv\" }", "");
  bbox.apply(scene);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(4, 1, 1)), "Inventor file");
  scene->unref();
  expect("DEF I Inline { url \"sub/part.x3dv\" } IMPORT I.T DEF X Transform { } ROUTE X.scale TO T.scale", "does not export a node with the name \"T\"")->unref();
  expect("DEF I Inline { url \"sub/part.x3dv\" } IMPORT I.Moved DEF X Transform { } ROUTE X.scale TO Moved.foo", "has no field \"foo\"")->unref();
  writeFile("bad.x3dv", std::string(classicHeader) + "Group {");
  {
    writeFile("other.x3dv", std::string(classicHeader) + "Inline { url [ \"bad.x3dv\" \"scene.iv\" ] }");
    Messages messages;
    scene = readFile("other.x3dv");
    check(scene && messages.errors.find("bad.x3dv:3: Expected") != std::string::npos && scene->getNumChildren() == 1 &&
          static_cast<SoX3DInline *>(scene->getChild(0))->getNumChildren() == 1, "the next file is used after an error");
    scene->unref();
  }
  SbImage::removeReadImageCB(readTestImage, NULL);
  const char * names[] = { "sub/protos.x3d", "sub/two.x3dv", "sub/proto test image.x3dtest", "sub/loop.x3dv", "sub/pool.x3dv", "sub/part.x3dv", "sub/deep.x3d",
                           "sub/click.x3dv", "main.x3dv", "other.x3dv", "self.x3dv", "scene.iv", "bad.x3dv", "sub", "" };
  for (size_t k = 0; k < sizeof(names) / sizeof(names[0]); k++) remove((std::string("x3dprototest/") + names[k]).c_str());
}

void testReadFiles()
{
  // Through SoDB, with a texture next to the file.
  check(makeDirectory("x3dreadtest"), "directory");
  FILE * file = fopen("x3dreadtest/test image.x3dtest", "wb");
  fclose(file);
  file = fopen("x3dreadtest/scene.x3dv", "wb");
  fputs("#X3D V3.3 utf8\nPROFILE Interchange\nShape { appearance Appearance {\n"
        "texture DEF TEXTURE ImageTexture { url \"test image.x3dtest\" } } }\n", file);
  fclose(file);
  file = fopen("x3dreadtest/scene.x3d", "wb");
  fputs(xmlScene, file);
  fclose(file);
  file = fopen("x3dreadtest/scene.iv", "wb");
  fputs("#Inventor V2.1 ascii\nSeparator { File { name \"scene.x3d\" } Cube { } }\n", file);
  fclose(file);

  SbImage::addReadImageCB(readTestImage, NULL);
  SoInput in;
  check(in.openFile("x3dreadtest/scene.x3dv"), "open");
  SoSeparator * root = SoDB::readAll(&in);
  in.closeFile();
  check(root && root->isOfType(SoX3DScene::getClassTypeId()), "SoDB::readAll");
  root->ref();
  SbVec2s size;
  int components = 0;
  static_cast<SoX3DImageTexture *>(static_cast<SoX3DScene *>(root)->getNamedNode("TEXTURE"))->getImage().getValue(size, components);
  check(components > 0, "texture next to the file");
  root->unref();
  SbImage::removeReadImageCB(readTestImage, NULL);

  check(in.openFile("x3dreadtest/scene.x3d"), "open");
  SoNode * node = NULL;
  check(SoDB::read(&in, node) && node && node->isOfType(SoX3DScene::getClassTypeId()), "SoDB::read");
  node->ref();
  node->unref();
  in.closeFile();

  // In an Inventor file.
  check(in.openFile("x3dreadtest/scene.iv"), "open");
  root = SoDB::readAll(&in);
  in.closeFile();
  check(root != NULL, "Inventor file");
  root->ref();
  // The File node does not show its children to a search.
  int numshapes = 0;
  SoCallbackAction count;
  count.addPreCallback(SoX3DShape::getClassTypeId(), countNode, &numshapes);
  count.apply(root);
  check(numshapes == 3, "X3D file in an Inventor file: " + std::to_string(numshapes));
  root->unref();

  // Messages have the name of the file.
  file = fopen("x3dreadtest/scene.x3dv", "wb");
  fputs("#X3D V3.3 utf8\nPROFILE Interchange\nShape {\n", file);
  fclose(file);
  {
    Messages messages;
    check(in.openFile("x3dreadtest/scene.x3dv") && !SoDB::readAll(&in), "file with an error");
    in.closeFile();
    check(messages.errors.find("x3dreadtest/scene.x3dv:4: Expected") != std::string::npos, messages.errors);
  }
  // Other files are not X3D.
  const char * others[] = { "#Inventor V2.1 ascii\nCube { }", "#X3", "<svg/>", "", "x", "#VRML V2.0 utf8\n" };
  for (size_t i = 0; i < sizeof(others) / sizeof(others[0]); i++) {
    SoInput other;
    other.setBuffer(others[i], strlen(others[i]));
    check(!SoX3DDB::isX3DFile(&other), std::string("is not X3D: ") + others[i]);
    char c = 0;
    // SoInput itself removes "#X3", as it is a comment without an end.
    check(i == 0 || i == 1 || i == 5 || !others[i][0] || (other.get(c) && c == others[i][0]), "input is not changed");
  }
  const char * names[] = { "test image.x3dtest", "scene.x3dv", "scene.x3d", "scene.iv" };
  for (int i = 0; i < 4; i++) remove((std::string("x3dreadtest/") + names[i]).c_str());
  remove("x3dreadtest");
}

void testScene()
{
  SoX3DScene * scene = readClassic(
    "DEF T Transform { translation 5 0 0 rotation 0 0 1 3.14159265 children [ DEF V1 Viewpoint { position 0 0 7 fieldOfView 1 } "
    "DEF B1 Background { skyColor 1 0 0 groundColor 0 1 0 groundAngle [ ] } "
    "DEF L DirectionalLight { global TRUE direction 0 0 -1 } ] }"
    "DEF V2 Viewpoint { position 0 0 20 } DEF V3 Viewpoint { jump FALSE }"
    "DEF B2 Background { skyColor 0 0 1 } DEF N NavigationInfo { }"
    "DEF S Shape { geometry DEF BOX Box { } appearance Appearance { material Material { diffuseColor 1 1 1 } } }");
  check(scene != NULL, "read");
  const auto node = [&](const char * name) { return static_cast<SoX3DBindableNode *>(scene->getNamedNode(name)); };
  check(scene->getBoundViewpoint() == node("V1") && scene->getBoundBackground() == node("B1") &&
        scene->getBoundNavigationInfo() == node("N"), "the first ones are bound");
  check(node("V1")->isBound.getValue() && !node("V2")->isBound.getValue(), "isBound");

  Events events;
  Recorder<SoSFBool> r1(events, node("V1")->isBound, "V1"), r2(events, node("V2")->isBound, "V2"),
    r3(events, node("V3")->isBound, "V3");
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\"");
    events.text.clear();
  };
  SoPerspectiveCamera * camera = scene->getCamera();
  check(near(camera->position.getValue(), SbVec3f(5, 0, 7)) && camera->heightAngle.getValue() == 1, "camera");
  node("V2")->set_bind = TRUE;
  expect("V1=FALSE V2=TRUE", "bind the second");
  check(node("V1")->bindTime.getValue() == node("V2")->bindTime.getValue(), "same time");
  check(scene->getBoundViewpoint() == node("V2") && near(scene->getCamera()->position.getValue(), SbVec3f(0, 0, 20)),
        "camera at the second");
  // The camera moves with the viewpoint, from where the user has moved it.
  camera->position.setValue(1, 0, 20);
  static_cast<SoX3DViewpoint *>(node("V2"))->position.setValue(0, 0, 30);
  scene->getCamera();
  check(near(camera->position.getValue(), SbVec3f(1, 0, 30)), "camera follows the viewpoint");
  static_cast<SoX3DViewpoint *>(node("V2"))->orientation.setValue(SbVec3f(0, 1, 0), float(M_PI) / 2);
  scene->getCamera();
  check(near(camera->position.getValue(), SbVec3f(0, 0, 29)), "camera turns with the viewpoint");
  node("V3")->set_bind = TRUE;
  expect("V2=FALSE V3=TRUE", "bind the third");
  scene->getCamera();
  check(near(camera->position.getValue(), SbVec3f(0, 0, 29)), "no jump");
  node("V1")->set_bind = TRUE;
  expect("V3=FALSE V1=TRUE", "bind one in the stack");
  node("V2")->set_bind = FALSE;
  expect("", "unbind one which is not bound");
  node("V1")->set_bind = FALSE;
  expect("V1=FALSE V3=TRUE", "unbind");
  node("V3")->set_bind = FALSE;
  expect("V3=FALSE", "unbind the last");
  check(!scene->getBoundViewpoint() && near(scene->getCamera()->position.getValue(), SbVec3f(0, 0, 10)), "standard viewpoint");
  node("V2")->set_bind = TRUE;
  node("V1")->set_bind = TRUE;
  events.text.clear();
  scene->getCamera();
  SoX3DTransform * transform = static_cast<SoX3DTransform *>(scene->getNamedNode("T"));
  transform->translation.setValue(6, 0, 0);
  scene->getCamera();
  check(near(camera->position.getValue(), SbVec3f(6, 0, 7)), "camera follows the parent");
  // Removing the bound node binds the next.
  SoNode * first = node("V1");
  transform->removeChild(first);
  check(scene->getBoundViewpoint() == node("V2"), "bound node is removed");
  transform->addChild(first);
  check(scene->getBoundViewpoint() == node("V2"), "added again");

  // Lights and background.
  check(getNumLights(scene, scene->getNamedNode("BOX")) == 1, "global light");
  static_cast<SoX3DDirectionalLight *>(scene->getNamedNode("L"))->global = FALSE;
  check(getNumLights(scene, scene->getNamedNode("BOX")) == 0, "light which is not global");
  static_cast<SoX3DDirectionalLight *>(scene->getNamedNode("L"))->global = TRUE;
  SoSeparator * root = new SoSeparator;
  root->ref();
  SoPerspectiveCamera * view = new SoPerspectiveCamera;
  view->position.setValue(0, 0, 10);
  root->addChild(view);
  SoEnvironment * environment = new SoEnvironment;
  environment->ambientIntensity = 0;
  root->addChild(environment);
  root->addChild(scene);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  const SbVec3f red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), white(1, 1, 1);
  if (renderer.render(root)) {
    for (int frame = 0; frame < 3; frame++) {
      check(renderer.render(root), "render");
      // The ground is up, as the transform turns the background.
      check(near(pixel(renderer, 50, 95), green) || near(pixel(renderer, 50, 95), red), "background");
      check(near(pixel(renderer, 50, 50), white), "global light: " + std::to_string(pixel(renderer, 50, 50)[0]));
    }
    node("B2")->set_bind = TRUE;
    check(renderer.render(root) && near(pixel(renderer, 50, 95), blue) && near(pixel(renderer, 50, 50), white),
          "other background");
    static_cast<SoX3DDirectionalLight *>(scene->getNamedNode("L"))->global = FALSE;
    check(renderer.render(root) && near(pixel(renderer, 50, 50), SbVec3f(0, 0, 0)), "without the light");
  }

  // The background is only drawn once, and not again for each transparent object.
  SoX3DScene * objects = readClassic(
    "Background { skyColor 0 0 1 }\n"
    "Transform { translation -2 0 0 children Shape { geometry Box { } appearance DEF A Appearance {\n"
    "  material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 transparency 0.5 } } } }\n"
    "Transform { translation 2 0 -1 children Shape { geometry Box { } appearance USE A } }\n");
  check(objects != NULL, "transparent objects");
  root = new SoSeparator;
  root->ref();
  view = new SoPerspectiveCamera;
  view->position.setValue(0, 0, 10);
  root->addChild(view);
  root->addChild(objects);
  const SoGLRenderAction::TransparencyType types[] = {
    SoGLRenderAction::BLEND, SoGLRenderAction::DELAYED_BLEND, SoGLRenderAction::SORTED_OBJECT_BLEND,
    SoGLRenderAction::SORTED_OBJECT_SORTED_TRIANGLE_BLEND
  };
  for (int i = 0; i < 4; i++) {
    renderer.getGLRenderAction()->setTransparencyType(types[i]);
    if (!renderer.render(root)) break;
    check(near(pixel(renderer, 50, 50), blue), "background with transparent objects");
    for (int x = 25; x <= 75; x += 50) {
      const SbVec3f color = pixel(renderer, x, 50);
      check(color[0] > 0.3f && color[2] > 0.1f, "transparent object, type " + std::to_string(i));
    }
  }
  root->unref();
  objects->unref();
}

// *************************************************************************

SbBox3f getBox(SoNode * node)
{
  SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
  action.apply(node);
  return action.getBoundingBox();
}

void checkBox(SoNode * node, const SbVec3f & min, const SbVec3f & max, const std::string & what)
{
  const SbBox3f box = getBox(node);
  check(!box.isEmpty() && (box.getMin() - min).length() < 1e-3f && (box.getMax() - max).length() < 1e-3f,
        what + ": " + (box.isEmpty() ? "empty" : eventText(box.getMin()) + " to " + eventText(box.getMax())));
}

void processSensors() { SoDB::getSensorManager()->processDelayQueue(TRUE); }

// The volume inside, which is only right if the surface is closed, and all of the
// triangles are counterclockwise seen from the outside.
float getVolume(const Triangles & t)
{
  float volume = 0;
  for (size_t i = 0; i + 2 < t.points.size(); i += 3) {
    volume += t.points[i].dot(t.points[i + 1].cross(t.points[i + 2])) / 6;
  }
  return volume;
}

void checkVolume(SoNode * node, float expected, const std::string & what)
{
  const float volume = getVolume(getTriangles(node));
  check(std::fabs(volume - expected) < 1e-3f * SbMax(1.0f, std::fabs(expected)),
        what + ": volume " + std::to_string(volume) + " instead of " + std::to_string(expected));
}

void testExtrusion()
{
  SoX3DExtrusion * node = new SoX3DExtrusion;
  node->ref();
  Triangles t = getTriangles(node);
  check(t.points.size() == 36, "default extrusion");
  checkBox(node, SbVec3f(-1, 0, -1), SbVec3f(1, 1, 1), "default");
  checkVolume(node, 4, "default");
  for (size_t i = 0; i < t.points.size(); i++) {
    check(near(t.normals[i], triangleNormal(t, i / 3)), "normals of flat faces");
  }
  node->beginCap = FALSE;
  check(getTriangles(node).points.size() == 30, "without the first cap");
  node->endCap = FALSE;
  check(getTriangles(node).points.size() == 24, "without caps");
  node->beginCap = TRUE;
  node->endCap = TRUE;

  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(0.3f, 5, 0.2f), SbVec3f(0, -1, 0));
  pick.apply(node);
  check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(0.3f, 1, 0.2f)) &&
        near(pick.getPickedPoint()->getNormal(), SbVec3f(0, 1, 0)), "pick the end");

  // Along x, y is turned to x.
  static const float straight[][3] = { { 0, 0, 0 }, { 2, 0, 0 }, { 5, 0, 0 } };
  node->set_spine.setValues(0, 3, straight);
  check(node->spine.getNum() == 3, "set_spine");
  static const float section[][2] = { { 1, 2 }, { 1, -2 }, { -1, -2 }, { -1, 2 }, { 1, 2 } };
  node->set_crossSection.setValues(0, 5, section);
  checkBox(node, SbVec3f(0, -1, -2), SbVec3f(5, 1, 2), "along the x axis");
  checkVolume(node, 40, "along the x axis");

  // Scales and orientations, where the last is used for the rest.
  static const float up[][3] = { { 0, 0, 0 }, { 0, 1, 0 }, { 0, 2, 0 } };
  node->spine.setValues(0, 3, up);
  node->set_scale.setValue(2, 1);
  checkBox(node, SbVec3f(-2, 0, -2), SbVec3f(2, 2, 2), "one scale");
  node->scale.set1Value(1, SbVec2f(1, 3));
  checkBox(node, SbVec3f(-2, 0, -6), SbVec3f(2, 2, 6), "two scales for three points");
  node->scale.setValue(1, 1);
  node->set_orientation.setValue(SbRotation(SbVec3f(0, 1, 0), float(M_PI) / 2));
  checkBox(node, SbVec3f(-2, 0, -1), SbVec3f(2, 2, 1), "orientation");
  node->orientation.setValue(SbRotation::identity());

  // A corner, where the cross section is halfway between both directions.
  static const float corner[][3] = { { 0, 0, 0 }, { 0, 10, 0 }, { 10, 10, 0 } };
  node->spine.setValues(0, 3, corner);
  t = getTriangles(node);
  check(getVolume(t) > 0, "corner");
  const float half = std::sqrt(0.5f);
  bool found = false;
  for (size_t i = 0; i < t.points.size(); i++) {
    found = found || near(t.points[i], SbVec3f(half, 10 - half, 2)) || near(t.points[i], SbVec3f(half, 10 - half, -2));
  }
  check(found, "cross section in a corner");

  // A cross section which is not convex and not closed; the caps are.
  static const float angle[][2] = { { 0, 0 }, { 0, 3 }, { 1, 3 }, { 1, 1 }, { 3, 1 }, { 3, 0 } };
  node->spine.setNum(2);
  node->spine.set1Value(1, 0, 2, 0);
  node->crossSection.setNum(0);
  node->crossSection.setValues(0, 6, angle);
  node->convex = FALSE;
  t = getTriangles(node);
  float area = 0;
  for (size_t i = 0; i < t.points.size(); i += 3) {
    if (std::fabs(triangleNormal(t, i / 3)[1]) < 0.9f) continue;
    area += (t.points[i + 1] - t.points[i]).cross(t.points[i + 2] - t.points[i]).length() / 2;
  }
  check(std::fabs(area - 10) < 1e-3f, "area of the caps: " + std::to_string(area));
  node->crossSection.set1Value(6, 0, 0);
  checkVolume(node, 10, "cross section which is not convex");
  node->ccw = FALSE;
  check(getTriangles(node).normals[0].dot(t.normals[0]) < 0, "clockwise");
  node->ccw = TRUE;

  // A ring, which has no visible seams.
  const int n = 48;
  node->spine.setNum(n + 1);
  node->crossSection.setNum(n + 1);
  for (int i = 0; i <= n; i++) {
    const float a = 2 * float(M_PI) * (i % n) / n;
    node->spine.set1Value(i, 5 * std::cos(a), 0, 5 * std::sin(a));
    node->crossSection.set1Value(i, std::cos(a), -std::sin(a));
  }
  node->convex = TRUE;
  node->beginCap = FALSE;
  node->endCap = FALSE;
  node->creaseAngle = 1;
  t = getTriangles(node);
  check(t.points.size() == size_t(6 * n * n), "ring");
  const float volume = 2 * float(M_PI) * float(M_PI) * 5;
  check(std::fabs(std::fabs(getVolume(t)) / volume - 1) < 0.02f, "volume of a ring: " + std::to_string(getVolume(t)));
  const float sign = getVolume(t) > 0 ? 1.0f : -1.0f;
  check(sign > 0, "the outside of a ring is the front");
  for (size_t i = 0; i < t.points.size(); i++) {
    SbVec3f center(t.points[i][0], 0, t.points[i][2]);
    center.normalize();
    SbVec3f out = t.points[i] - center * 5;
    out.normalize();
    check(out.dot(t.normals[i]) > 0.99f, "smooth normals of a ring");
  }

  // Texture coordinates.
  SoX3DExtrusion * plain = new SoX3DExtrusion;
  SoSeparator * textured = new SoSeparator;
  textured->ref();
  SoTexture2 * texture = new SoTexture2;
  const unsigned char pixels[] = { 0, 255 };
  texture->image.setValue(SbVec2s(2, 1), 1, pixels);
  textured->addChild(texture);
  textured->addChild(plain);
  t = getTriangles(textured);
  for (size_t i = 0; i < t.points.size(); i++) {
    const SbVec3f & p = t.points[i];
    const SbVec4f & c = t.texcoords[i];
    if (std::fabs(triangleNormal(t, i / 3)[1]) > 0.9f) {
      check(std::fabs(c[0] - (p[0] + 1) / 2) < 1e-4f && std::fabs(c[1] - (p[2] + 1) / 2) < 1e-4f, "texture of the caps");
    }
    else check(c[0] > -1e-4f && c[0] < 1.0001f && std::fabs(c[1] - p[1]) < 1e-4f, "texture of the sides");
  }
  textured->unref();

  SoX3DExtrusion * copy = static_cast<SoX3DExtrusion *>(node->copy());
  copy->ref();
  check(getTriangles(copy).points.size() == size_t(6 * n * n), "copy");
  copy->unref();

  // Bad values.
  node->beginCap = TRUE;
  node->endCap = TRUE;
  static const float same[][3] = { { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 2, 1 }, { 1, 1, 1 }, { 1, 1, 1 } };
  node->spine.setNum(0);
  node->spine.setValues(0, 6, same);
  t = getTriangles(node);
  for (size_t i = 0; i < t.points.size(); i++) check(t.points[i].length() < 100, "points at the same place");
  node->spine.setNum(3);
  t = getTriangles(node);
  for (size_t i = 0; i < t.points.size(); i++) check(t.points[i].length() < 100, "only one place");
  node->spine.setNum(1);
  check(getTriangles(node).points.empty(), "one point");
  node->spine.setNum(0);
  check(getTriangles(node).points.empty(), "no spine");
  node->spine.setValues(0, 3, up);
  node->crossSection.setNum(0);
  check(getTriangles(node).points.empty() && getBox(node).isEmpty(), "no cross section");
  node->unref();
}

void testGeometry2D()
{
  SoX3DShape * shape = new SoX3DShape;
  shape->ref();
  SoX3DAppearance * appearance = new SoX3DAppearance;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->emissiveColor.setValue(0, 0.5f, 1);
  appearance->material = material;
  appearance->texture = makePixels(2, 1, 1, std::vector<int>(2, 255));
  shape->appearance = appearance;

  SoX3DRectangle2D * rectangle = new SoX3DRectangle2D;
  shape->geometry = rectangle;
  checkBox(shape, SbVec3f(-1, -1, 0), SbVec3f(1, 1, 0), "default rectangle");
  rectangle->size.setValue(4, 6);
  checkBox(shape, SbVec3f(-2, -3, 0), SbVec3f(2, 3, 0), "rectangle");
  Triangles t = getTriangles(shape);
  check(t.points.size() == 6, "rectangle");
  for (size_t i = 0; i < 6; i++) {
    check(near(t.normals[i], SbVec3f(0, 0, 1)) && near(triangleNormal(t, i / 3), SbVec3f(0, 0, 1)), "front of a rectangle");
    check(near(SbVec3f(t.texcoords[i][0], t.texcoords[i][1], 0), SbVec3f(t.points[i][0] / 4 + 0.5f, t.points[i][1] / 6 + 0.5f, 0)),
          "texture of a rectangle");
  }
  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setRay(SbVec3f(1, 1, -5), SbVec3f(0, 0, 1));
  pick.apply(shape);
  check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(1, 1, 0)), "pick a rectangle from behind");

  SoX3DTriangleSet2D * triangles = new SoX3DTriangleSet2D;
  shape->geometry = triangles;
  check(getTriangles(shape).points.empty() && getBox(shape).isEmpty(), "no triangles");
  static const float corners[][2] = { { 0, 0 }, { 2, 0 }, { 0, 2 }, { 0, 0 }, { 0, -2 }, { 2, 0 }, { 9, 9 } };
  triangles->vertices.setValues(0, 6, corners);
  checkBox(shape, SbVec3f(0, -2, 0), SbVec3f(2, 2, 0), "triangles");
  triangles->vertices.setValues(0, 7, corners);
  t = getTriangles(shape);
  check(t.points.size() == 6, "vertices which are not in a triangle");
  check(triangleNormal(t, 0)[2] > 0.9f && triangleNormal(t, 1)[2] > 0.9f, "front of triangles");

  SoX3DPolyline2D * line = new SoX3DPolyline2D;
  shape->geometry = line;
  check(getTriangles(shape).lines == 0, "no line");
  line->lineSegments.setValues(0, 1, corners);
  check(getTriangles(shape).lines == 0, "line with one point");
  line->lineSegments.setValues(0, 4, corners);
  t = getTriangles(shape);
  check(t.lines == 3 && near(t.points[3], SbVec3f(0, 2, 0)) && near(t.colors[0], SbVec3f(0, 0.5f, 1)), "Polyline2D");

  SoX3DPolypoint2D * points = new SoX3DPolypoint2D;
  shape->geometry = points;
  points->point.setValues(0, 7, corners);
  t = getTriangles(shape);
  check(t.numpoints == 7 && near(t.points[6], SbVec3f(9, 9, 0)), "Polypoint2D");
  points->point.setNum(2);
  check(getTriangles(shape).numpoints == 2, "changed points");
  checkBox(shape, SbVec3f(0, 0, 0), SbVec3f(2, 0, 0), "points");
  shape->unref();
}

void testText()
{
  SoX3DText * text = new SoX3DText;
  text->ref();
  check(getTriangles(text).points.empty() && getBox(text).isEmpty(), "no text");
  text->string.setValue("HHH");
  Triangles t = getTriangles(text);
  check(t.points.size() >= 9, "text has triangles");
  for (size_t i = 0; i < t.points.size(); i++) {
    check(near(t.normals[i], SbVec3f(0, 0, 1)) && t.points[i][2] == 0,
          "front of the text, corner " + std::to_string(i) + ": " + eventText(t.points[i]) + ", normal " + eventText(t.normals[i]));
    check(triangleNormal(t, i / 3)[2] > 0, "order of the triangles");
  }
  processSensors();
  const SbBox3f one = getBox(text);
  const float width = one.getMax()[0], height = one.getMax()[1];
  check(one.getMin()[0] > -0.1f && width > 1 && width < 4, "the text begins at 0");
  check(std::fabs(one.getMin()[1]) < 0.05f && height > 0.4f && height < 1.1f, "the baseline is at 0");
  check(text->lineBounds.getNum() == 1 && std::fabs(text->lineBounds[0][1] - (height - one.getMin()[1])) < 1e-3f &&
        text->lineBounds[0][0] >= width - 0.1f, "lineBounds");
  check(text->textBounds.getValue() == text->lineBounds[0], "textBounds");
  check(std::fabs(text->origin.getValue()[1] - height) < 1e-3f && std::fabs(text->origin.getValue()[0]) < 0.1f, "origin");
  const float advance = text->textBounds.getValue()[0];

  // Two lines, in all directions.
  text->string.set1Value(1, "HHH");
  SoX3DFontStyle * style = new SoX3DFontStyle;
  style->size = 2;
  style->spacing = 1.5f;
  text->fontStyle = style;
  SbBox3f box = getBox(text);
  check(std::fabs(box.getMax()[1] - 2 * height) < 1e-2f && std::fabs(box.getMin()[1] + 3 - 2 * one.getMin()[1]) < 1e-2f &&
        std::fabs(box.getMax()[0] - 2 * width) < 1e-2f, "size and spacing");
  style->topToBottom = FALSE;
  box = getBox(text);
  check(std::fabs(box.getMax()[1] - 2 * height - 3) < 1e-2f && box.getMin()[1] > -0.1f, "from bottom to top");
  style->leftToRight = FALSE;
  box = getBox(text);
  check(box.getMax()[0] < 0.1f && box.getMin()[0] < -1.5f, "from right to left");
  style->leftToRight = TRUE;
  style->topToBottom = TRUE;

  const auto justify = [&](const char * major, const char * minor) {
    style->justify.set1Value(0, major);
    style->justify.set1Value(1, minor);
    return getBox(text);
  };
  box = justify("END", "END");
  check(std::fabs(box.getMax()[0]) < 0.2f && std::fabs(box.getMin()[1]) < 1e-3f, "END");
  box = justify("MIDDLE", "MIDDLE");
  check(std::fabs(box.getMax()[0] + box.getMin()[0]) < 0.2f && std::fabs(box.getMax()[1] + box.getMin()[1]) < 1e-3f, "MIDDLE");
  box = justify("BEGIN", "BEGIN");
  check(std::fabs(box.getMax()[1]) < 1e-3f && std::fabs(box.getMin()[0]) < 0.2f, "BEGIN");
  style->leftToRight = FALSE;
  box = justify("END", "FIRST");
  check(std::fabs(box.getMin()[0]) < 0.2f && box.getMax()[0] > 1.5f, "END from right to left");
  style->leftToRight = TRUE;
  style->horizontal = FALSE;
  box = justify("BEGIN", "FIRST");
  check(std::fabs(box.getMax()[1]) < 1e-3f && box.getMin()[1] < -4 && std::fabs(box.getMin()[0]) < 1e-3f &&
        box.getMax()[0] > 3, "vertical: " + eventText(box.getMin()) + " " + eventText(box.getMax()));
  style->topToBottom = FALSE;
  style->leftToRight = FALSE;
  box = justify("BEGIN", "FIRST");
  check(std::fabs(box.getMin()[1]) < 1e-3f && box.getMax()[1] > 4 && std::fabs(box.getMax()[0]) < 1e-3f &&
        box.getMin()[0] < -3, "vertical, in the other directions");
  text->fontStyle = NULL;

  // Lengths. There are no events for these.
  const SbVec2f bounds = text->textBounds.getValue();
  text->string.setNum(1);
  text->length.setValue(10);
  processSensors();
  box = getBox(text);
  check(std::fabs(box.getMax()[0] / width - 10 / advance) < 1e-2f && std::fabs(box.getMax()[1] - height) < 1e-3f, "length");
  check(text->textBounds.getValue() == bounds, "no event with a length");
  text->maxExtent = 5;
  check(std::fabs(getBox(text).getMax()[0] / width - 5 / advance) < 1e-2f, "maxExtent and length");
  text->length.setNum(0);
  text->maxExtent = 100;
  check(std::fabs(getBox(text).getMax()[0] - width) < 1e-3f, "maxExtent which is not reached");
  text->maxExtent = 0;

  // Details.
  text->string.setValue("");
  text->string.set1Value(1, "HH");
  SoRayPickAction pick(SbViewportRegion(100, 100));
  t = getTriangles(text);
  const SbVec3f middle = (t.points[t.points.size() - 1] + t.points[t.points.size() - 2] + t.points[t.points.size() - 3]) / 3;
  pick.setRay(middle + SbVec3f(0, 0, 5), SbVec3f(0, 0, -1));
  pick.apply(text);
  check(pick.getPickedPoint() != NULL, "pick");
  const SoDetail * detail = pick.getPickedPoint()->getDetail();
  check(detail && detail->isOfType(SoTextDetail::getClassTypeId()) &&
        static_cast<const SoTextDetail *>(detail)->getStringIndex() == 1 &&
        static_cast<const SoTextDetail *>(detail)->getCharacterIndex() == 1, "detail");
  SoGetPrimitiveCountAction count;
  count.apply(text);
  check(count.getTriangleCount() + count.getTextCount() > 0, "primitive count");

  // Not valid UTF-8, and empty lines.
  text->string.setValue("a\xff\xc3");
  getTriangles(text);
  text->string.setValue("");
  check(getTriangles(text).points.empty(), "empty line");
  text->string.setValue("\xc3\xa4\xe2\x82\xac");
  check(!getTriangles(text).points.empty(), "characters which are not in ASCII");
  SoX3DText * copy = static_cast<SoX3DText *>(text->copy());
  copy->ref();
  check(getTriangles(copy).points.size() == getTriangles(text).points.size(), "copy");
  copy->unref();
  processSensors();
  text->unref();
}

// What is in the middle of the view.
SoNode * getPicked(User & user)
{
  SoRayPickAction pick(SbViewportRegion(100, 100));
  pick.setPoint(SbVec2s(50, 50));
  pick.apply(user.root);
  return pick.getPickedPoint() ? pick.getPickedPoint()->getPath()->getTail() : NULL;
}

void testLOD()
{
  Events events;
  User user("DEF T Transform { translation 5 0 0 children DEF L LOD { center -5 0 0 range [ 10 20 30 ] children ["
            "  Transform { translation -5 0 0 children Shape { geometry DEF A Box { } } }"
            "  Transform { translation -5 0 0 children Shape { geometry DEF B Sphere { radius 3 } } }"
            "  Transform { translation -5 0 0 children DEF G Group { children [ Shape { geometry DEF C Cone { } }"
            "    DEF D DirectionalLight { global TRUE } ] } } ] } }", true);
  SoX3DLOD * lod = user.get<SoX3DLOD>("L");
  Recorder<SoSFInt32> r(events, lod->level_changed, "level");
  checkBox(user.scene, SbVec3f(-3, -3, -3), SbVec3f(3, 3, 3), "bounding box has all levels");
  static const struct { float z; const char * name; int level; } tests[] = {
    { 5, "A", 0 }, { 9.9f, "A", 0 }, { 10, "B", 1 }, { 19, "B", 1 }, { 25, "C", 2 }, { 50, "C", 2 }, { 5, "A", 0 } };
  for (const auto & test : tests) {
    user.camera->position.setValue(0, 0, test.z);
    check(getPicked(user) == user.scene->getNamedNode(test.name), std::string("level at ") + std::to_string(test.z));
  }
  // Without a camera, what was last rendered is used.
  check(lod->getCurrentChoice() == 0 && getTriangles(user.scene).points.size() == 36, "first level without a view");
  lod->range.setNum(0);
  user.camera->position.setValue(0, 0, 50);
  check(getPicked(user) == user.scene->getNamedNode("A"), "no range");
  const float ranges[] = { 10, 20, 30 };
  lod->range.setValues(0, 3, ranges);

  // The distance is measured in the coordinate system of the node.
  SoX3DTransform * transform = user.get<SoX3DTransform>("T");
  transform->translation.setValue(10, 0, 0);
  transform->scale.setValue(2, 2, 2);
  user.camera->position.setValue(0, 0, 18);
  check(getPicked(user) == user.scene->getNamedNode("A"), "scaled");
  user.camera->position.setValue(0, 0, 22);
  check(getPicked(user) == user.scene->getNamedNode("B"), "scaled, next level");
  transform->translation.setValue(5, 0, 0);
  transform->scale.setValue(1, 1, 1);

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  const auto look = [&](float z) {
    user.camera->position.setValue(0, 0, z);
    if (!renderer.render(user.root)) throw Skip();
    processSensors();
  };
  look(5);
  look(15);
  look(16);
  look(25);
  check(events.text == "level=0 level=1 level=2", "events: " + events.text);
  check(lod->getCurrentChoice() == 2, "getCurrentChoice");
  check(getNumLights(user.scene, user.scene->getNamedNode("C")) == 1, "light in the level");
  look(5);
  check(getNumLights(user.scene, user.scene->getNamedNode("A")) == 0, "light in another level");
  lod->removeAllChildren();
  look(25);
  check(getPicked(user) == NULL, "no children");
}

void testQuadSets()
{
  static const float separate[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 }, { 1, 0, 0 }, { 1, 0, -1 }, { 1, 1, -1 }, { 1, 1, 0 }, { 9, 9, 9 } };
  static const float shared[][3] = { { 0, 0, 0 }, { 1, 0, 0 }, { 1, 1, 0 }, { 0, 1, 0 }, { 1, 0, -1 }, { 1, 1, -1 } };
  static const int32_t indices[] = { 0, 1, 2, 3, 1, 4, 5, 2, 3, 3, 3 };
  SoX3DQuadSet * set = new SoX3DQuadSet;
  set->ref();
  set->coord = makeCoords(separate, 9);
  set->color = makeColors(6);
  SoX3DIndexedQuadSet * indexed = new SoX3DIndexedQuadSet;
  indexed->ref();
  indexed->coord = makeCoords(shared, 6);
  indexed->set_index.setValues(0, 11, indices);
  check(indexed->index.getNum() == 11, "set_index");
  for (int i = 0; i < 4; i++) {
    SoX3DComposedGeometryNode * node = i < 2 ? static_cast<SoX3DComposedGeometryNode *>(set) : indexed;
    node->normalPerVertex = i % 2 == 0;
    const std::string name = std::string(node->getTypeId().getName().getString()) + (i % 2 ? ", normals of faces" : "");
    const Triangles t = getTriangles(node);
    check(t.points.size() == 12, name + ": triangles");
    for (int j = 0; j < 4; j++) {
      check(near(triangleNormal(t, j), j < 2 ? SbVec3f(0, 0, 1) : SbVec3f(1, 0, 0)), name + ": orientation");
      for (int k = 3 * j; k < 3 * j + 3; k++) {
        const bool edge = i == 2 && t.points[k][0] == 1 && t.points[k][2] == 0;
        check(near(t.normals[k], edge ? SbVec3f(float(M_SQRT1_2), 0, float(M_SQRT1_2)) : triangleNormal(t, j)), name + ": normal " + eventText(t.normals[k]));
      }
    }
    checkBox(node, SbVec3f(0, 0, -1), SbVec3f(1, 1, 0), name + ": bounding box");
  }
  Triangles t = getTriangles(set);
  check(t.colors[0] == SbColor(1, 0, 0) && t.colors[1] == SbColor(0, 1, 0), "color");
  SoX3DIndexedQuadSet * copy = static_cast<SoX3DIndexedQuadSet *>(indexed->copy());
  copy->ref();
  check(getTriangles(copy).points.size() == 12, "copy");
  copy->set_index.setValues(0, 4, indices);
  copy->set_index.setNum(4);
  check(getTriangles(copy).points.size() == 6 && getTriangles(indexed).points.size() == 12, "set_index of the copy");
  copy->unref();

  // Each corner can be the one which is inside, and the area must be right.
  static const float concave[][3] = { { 0, 0, 0 }, { 4, 0, 0 }, { 1, 1, 0 }, { 0, 4, 0 } };
  indexed->coord = makeCoords(concave, 4);
  for (int i = 0; i < 8; i++) {
    int32_t corners[4];
    for (int j = 0; j < 4; j++) corners[j] = i < 4 ? (i + j) % 4 : (i + 4 - j) % 4;
    indexed->index.setValues(0, 4, corners);
    indexed->index.setNum(4);
    t = getTriangles(indexed);
    check(t.points.size() == 6, "concave");
    for (int j = 0; j < 2; j++) check(near(triangleNormal(t, j), SbVec3f(0, 0, i < 4 ? 1.0f : -1.0f)), "concave, triangle " + std::to_string(j));
  }
  const int32_t wrong[] = { 0, 1, 2, 7, 0, -1, 2, 3, 0, 1, 2, 3 };
  indexed->index.setValues(0, 12, wrong);
  Messages messages;
  check(getTriangles(indexed).points.size() == 6 && !messages.warnings.empty(), "wrong indices");
  indexed->coord = NULL;
  check(getTriangles(indexed).points.empty(), "no coordinates");
  indexed->unref();
  set->unref();
}

void testCAD()
{
  const std::string box = "Shape { geometry Box { } }";
  User user("DEF L CADLayer { name \"layer\" visible [ TRUE FALSE ] children [\n"
            "  CADAssembly { name \"assembly\" children DEF P CADPart { name \"part\" translation 5 0 0 rotation 0 0 1 1.5707963 scale 2 1 1 children [\n"
            "    DEF F CADFace { name \"face\" shape Shape { geometry DEF A Box { size 2 1 1 } } }\n"
            "    CADFace { } CADFace { shape Transform { translation 0 3 0 children Shape { geometry DEF B Sphere { } } } } ] } }\n"
            "  DEF G Group { children [ DEF LIGHT DirectionalLight { global TRUE } Shape { geometry DEF H Box { size 100 100 100 } } ] }\n"
            "  DEF SUN DirectionalLight { } Shape { geometry DEF D Box { } } ] }\nShape { geometry DEF O Box { size 0.1 0.1 0.1 } }", true);
  SoX3DCADLayer * layer = user.get<SoX3DCADLayer>("L");
  SoX3DCADFace * face = user.get<SoX3DCADFace>("F");
  SoX3DCADPart * part = user.get<SoX3DCADPart>("P");
  check(layer->isChildVisible(0) && !layer->isChildVisible(1) && layer->isChildVisible(2) && layer->isChildVisible(99), "isChildVisible");
  checkBox(part, SbVec3f(1, -2, -1), SbVec3f(5.5f, 2, 1), "part");
  checkBox(user.scene, SbVec3f(-1, -2, -1), SbVec3f(5.5f, 2, 1), "layer");
  SoNode * scene = user.scene;
  check(getNumLights(scene, named(user.scene, "A")) == 1 && getNumLights(scene, named(user.scene, "D")) == 1 &&
        getNumLights(scene, named(user.scene, "O")) == 0, "lights");
  check(getPicked(user) == named(user.scene, "D"), "pick");
  SoGetPrimitiveCountAction count;
  count.apply(layer);
  const int visible = count.getTriangleCount();
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  const auto look = [&](void) {
    user.camera->position.setValue(0, 0, 200);
    user.camera->farDistance = 1000;
    if (!renderer.render(user.root)) throw Skip();
    return pixel(renderer, 70, 50) != pixel(renderer, 5, 5);
  };
  SoSearchAction search;
  search.setType(SoX3DBox::getClassTypeId());
  search.setInterest(SoSearchAction::ALL);
  search.apply(layer);
  check(search.getPaths().getLength() == 2, "search");
  search.setSearchingAll(TRUE);
  search.apply(layer);
  check(search.getPaths().getLength() == 3, "search all");

  // A path through it.
  SoPath * path = new SoPath(layer);
  path->ref();
  path->append(1);
  SoGetBoundingBoxAction bbox(SbViewportRegion(100, 100));
  bbox.apply(path);
  check(bbox.getBoundingBox().isEmpty(), "path to a child which is hidden");
  path->truncate(1);
  path->append(3);
  bbox.apply(path);
  check(near(bbox.getBoundingBox().getMax(), SbVec3f(1, 1, 1)), "path to another child");
  path->unref();

  check(!look(), "hidden child is not drawn");
  layer->visible.set1Value(1, TRUE);
  check(getNumLights(scene, named(user.scene, "O")) == 1, "light is shown");
  checkBox(user.scene, SbVec3f(-50, -50, -50), SbVec3f(50, 50, 50), "child is shown");
  count.apply(layer);
  check(count.getTriangleCount() == visible + 12, "primitive count");
  check(look(), "child is drawn");
  layer->visible.set1Value(2, FALSE);
  check(getNumLights(scene, named(user.scene, "D")) == 1, "light is hidden");
  const SbBool none[] = { FALSE, FALSE, FALSE, FALSE };
  layer->visible.setValues(0, 4, none);
  checkBox(user.scene, SbVec3f(-0.05f, -0.05f, -0.05f), SbVec3f(0.05f, 0.05f, 0.05f), "all are hidden");
  layer->visible.setNum(0);
  checkBox(user.scene, SbVec3f(-50, -50, -50), SbVec3f(50, 50, 50), "all are shown");

  // The shape can be replaced.
  SoX3DShape * shape = new SoX3DShape;
  shape->geometry = new SoX3DSphere;
  face->shape = shape;
  checkBox(face, SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "another shape");
  check(face->getChildren()->getLength() == 1 && (*face->getChildren())[0] == shape, "children");
  SoX3DCADFace * copy = static_cast<SoX3DCADFace *>(face->copy());
  copy->ref();
  face->shape = NULL;
  check(getBox(face).isEmpty() && face->getChildren()->getLength() == 0, "no shape");
  checkBox(copy, SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "copy");
  copy->unref();

  // In all encodings, and what is not allowed.
  SoX3DScene * text = readClassic("DEF L CADLayer { visible [ FALSE ] children [ CADPart { children CADFace { shape LOD { children [ " + box + " ] } } } " + box + " ] }");
  checkBox(text, SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "LOD");
  checkWritten(text, "CAD");
  text->unref();
  // In XML the field of the shape is known from the parent.
  text = readXml("<CADAssembly><CADPart><CADFace name='a'><Shape><Box/></Shape></CADFace></CADPart></CADAssembly>");
  check(text != NULL, "XML");
  checkBox(text, SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "shape in XML");
  text->unref();
  expectWarning(classicHeader + "CADPart { children " + box + " }", "Shape can not be in the field \"children\" of CADPart");
  expectWarning(classicHeader + "CADFace { shape Group { } }", "Group can not be in the field \"shape\" of CADFace");
  check(SoX3DBrowser::getComponentLevel("CADGeometry") == 2, "component level");
}

void testBillboard()
{
  User user("DEF T Transform { children DEF B Billboard { children Transform { translation 0 0 2 children Shape { geometry DEF X Box { size 1 1 1 } } } } }", true);
  SoX3DBillboard * billboard = user.get<SoX3DBillboard>("B");
  checkBox(user.scene, SbVec3f(-2.549510f, -0.5f, -2.549510f), SbVec3f(2.549510f, 0.5f, 2.549510f), "for all directions around the y axis");
  billboard->axisOfRotation.setValue(0, 0, 0);
  const float radius = std::sqrt(0.25f + 0.25f + 6.25f);
  checkBox(user.scene, SbVec3f(-radius, -radius, -radius), SbVec3f(radius, radius, radius), "for all directions");
  billboard->axisOfRotation.setValue(0, 1, 0);

  // Where the box is, which is in front of the viewer.
  const auto expect = [&](const SbVec3f & viewer, const SbVec3f & point, const std::string & what) {
    user.camera->position = viewer;
    user.camera->pointAt(point);
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setPoint(SbVec2s(50, 50));
    pick.apply(user.root);
    check(pick.getPickedPoint() != NULL, what + ": nothing");
    const SbVec3f found = pick.getPickedPoint()->getPoint();
    check((found - point).length() < 0.05f, what + ": " + eventText(found));
  };
  expect(SbVec3f(0, 0, 10), SbVec3f(0, 0, 2.5f), "front");
  expect(SbVec3f(10, 0, 0), SbVec3f(2.5f, 0, 0), "right");
  expect(SbVec3f(0, 0, -10), SbVec3f(0, 0, -2.5f), "behind");
  expect(SbVec3f(-6, 0, 8), SbVec3f(-1.5f, 0, 2), "between");
  user.get<SoX3DTransform>("T")->rotation.setValue(SbVec3f(0, 1, 0), 1);
  expect(SbVec3f(10, 0, 0), SbVec3f(2.5f, 0, 0), "turned parent");
  user.get<SoX3DTransform>("T")->rotation.setValue(SbVec3f(0, 1, 0), 0);
  billboard->axisOfRotation.setValue(0, 0, 0);
  expect(SbVec3f(6, 8, 0), SbVec3f(1.5f, 2, 0), "to the viewer");
  billboard->axisOfRotation.setValue(1, 0, 0);
  expect(SbVec3f(0, 6, 8), SbVec3f(0, 1.5f, 2), "around the x axis");
  // The viewer is on the axis, or at the center.
  billboard->axisOfRotation.setValue(0, 0, 1);
  expect(SbVec3f(0, 0, 10), SbVec3f(0, 0, 2.5f), "on the axis");
  billboard->axisOfRotation.setValue(0, 1, 0);
  user.camera->position.setValue(0, 0, 0);
  getPicked(user);

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  user.camera->position.setValue(10, 0, 0);
  user.camera->pointAt(SbVec3f(0, 0, 0));
  if (!renderer.render(user.root)) throw Skip();
  SoSearchAction search;
  search.setNode(user.scene->getNamedNode("X"));
  search.apply(user.root);
  SoGetMatrixAction matrix(SbViewportRegion(100, 100));
  matrix.apply(search.getPath());
  SbVec3f center;
  matrix.getMatrix().multVecMatrix(SbVec3f(0, 0, 0), center);
  check(near(center, SbVec3f(2, 0, 0)), "matrix when it was rendered: " + eventText(center));
}

void testCollision()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  User user("NavigationInfo { type \"FLY\" avatarSize [ 0.5 1.6 0.75 ] }"
            "DEF T Transform { children DEF O Collision { children DEF C Collision { children ["
            "  Shape { geometry DEF X Box { } } Shape { geometry IndexedLineSet { coord Coordinate { point [ -9 -9 4, 9 9 4 ] } coordIndex [ 0 1 ] } } ] } } }", true);
  SoX3DCollision * node = user.get<SoX3DCollision>("C"), * outer = user.get<SoX3DCollision>("O");
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  const auto look = [&](float x, float z) {
    user.camera->position.setValue(x, 0, z);
    if (!renderer.render(user.root)) throw Skip();
    processSensors();
  };
  look(0, 5);
  Recorder<SoSFBool> r(events, node->isActive, "active"), r2(events, outer->isActive, "outer");
  look(0, 3);
  expect("", "far away, and lines are not in the way");
  look(0, 1.4f);
  check(node->isActive.getValue() && outer->isActive.getValue(), "both nodes: " + events.text);
  check(node->collideTime.getValue().getValue() > 1e9, "collideTime");
  events.text.clear();
  look(0, 1.3f);
  expect("", "no second event");
  user.camera->orientation.setValue(SbVec3f(0, 1, 0), 0.1f);
  look(0, 1.3f);
  expect("", "only turned");
  user.camera->orientation.setValue(SbVec3f(0, 1, 0), 0);
  look(0, 3);
  check(!node->isActive.getValue() && !outer->isActive.getValue(), "moving away");
  look(0, -3); // it goes through in one step
  check(node->isActive.getValue(), "through the box");
  look(5, -3);
  look(5, 3);
  check(!node->isActive.getValue(), "past the box");

  outer->enabled = FALSE;
  events.text.clear();
  look(0, 3);
  look(0, 1.2f);
  expect("", "the outer node is disabled");
  outer->enabled = TRUE;
  node->enabled = FALSE;
  look(0, 3);
  look(0, 1.2f);
  expect("", "the inner node is disabled");
  node->enabled = TRUE;

  // The proxy is used in place of the children, and is not visible.
  SoX3DBox * proxy = new SoX3DBox;
  SoX3DShape * shape = new SoX3DShape;
  shape->geometry = proxy;
  proxy->size.setValue(4, 4, 4);
  node->proxy = shape;
  checkBox(node, SbVec3f(-9, -9, -1), SbVec3f(9, 9, 4), "bounding box without the proxy");
  user.camera->position.setValue(0, 0, 10);
  user.camera->position.setValue(0.5f, -0.5f, 10); // past the line
  check(getPicked(user) == user.scene->getNamedNode("X"), "the proxy is not picked");
  look(0, 5);
  look(0, 2.4f);
  check(node->isActive.getValue(), "proxy");
  look(0, 5);
  check(!node->isActive.getValue(), "away from the proxy");
  node->proxy = NULL;

  user.get<SoX3DTransform>("T")->translation.setValue(0, 0, -10);
  look(0, 2);
  look(0, 0);
  check(!node->isActive.getValue(), "moved");
  look(0, -8.6f);
  check(node->isActive.getValue(), "at the new place");
  user.get<SoX3DTransform>("T")->removeAllChildren();
  look(0, -8.5f);
}

void testCollisionRemoved()
{
  // An event of another sensor removes the node in the same step.
  User user("DEF S ProximitySensor { size 4 4 4 } DEF G Group { children Collision { children Shape { geometry Box { } } } }", true);
  struct Remover {
    static void remove(void * closure, SoSensor *) { static_cast<SoX3DGroup *>(closure)->removeAllChildren(); }
  };
  SoFieldSensor sensor(Remover::remove, user.get<SoX3DGroup>("G"));
  sensor.setPriority(0);
  sensor.attach(&user.get<SoX3DProximitySensor>("S")->isActive);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  static const float places[] = { 5, 4, 1.1f, 1 };
  for (const float z : places) {
    user.camera->position.setValue(0, 0, z);
    if (!renderer.render(user.root)) throw Skip();
    processSensors();
  }
  check(user.get<SoX3DGroup>("G")->getNumChildren() == 0, "removed");
}

void testCollisions()
{
  testCollision();
  testCollisionRemoved();
}

void testFog()
{
  User user("DEF F1 Fog { color 0 0 1 visibilityRange 20 } DEF T Transform { scale 2 2 2 children DEF F2 Fog { color 1 0 0 visibilityRange 10 } }"
            "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry Box { } }", true);
  SoX3DFog * first = user.get<SoX3DFog>("F1"), * second = user.get<SoX3DFog>("F2");
  check(user.scene->getBoundFog() == first && first->isBound.getValue(), "the first is bound");
  user.camera->position.setValue(0, 0, 11);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  const auto expect = [&](const SbVec3f & color, const std::string & what) {
    if (!renderer.render(user.root)) throw Skip();
    const SbVec3f found = pixel(renderer, 50, 50);
    check((found - color).length() < 0.03f, what + ": " + eventText(found));
  };
  expect(SbVec3f(0.5f, 0.5f, 1), "linear");
  second->set_bind = TRUE;
  check(user.scene->getBoundFog() == second, "set_bind");
  expect(SbVec3f(1, 0.5f, 0.5f), "scaled");
  second->visibilityRange = 2;
  expect(SbVec3f(1, 0, 0), "hidden");
  second->visibilityRange = 0;
  expect(SbVec3f(1, 1, 1), "no fog");
  second->set_bind = FALSE;
  first->fogType = "EXPONENTIAL";
  const float visible = std::exp(-5.545f / 2);
  expect(SbVec3f(visible, visible, 1), "exponential");
  user.scene->removeChild(first);
  check(user.scene->getBoundFog() != first, "removed");
}

SoCallbackAction::Response captureLines(void * data, SoCallbackAction * action, const SoNode *)
{
  *static_cast<std::string *>(data) = std::to_string(int(action->getLineWidth())) + " " + std::to_string(int(action->getLinePattern()));
  return SoCallbackAction::CONTINUE;
}

void testLineProperties()
{
  User user("Shape { appearance Appearance { material DEF M Material { emissiveColor 1 1 1 } lineProperties DEF P LineProperties { linewidthScaleFactor 5 linetype 2 } }"
            " geometry DEF L Polyline2D { lineSegments [ -4 0, 4 0 ] } }"
            "Shape { geometry DEF N IndexedLineSet { coord Coordinate { point [ 0 3 0, 1 3 0 ] } coordIndex [ 0 1 ] } }");
  SoX3DLineProperties * properties = user.get<SoX3DLineProperties>("P");
  const auto expect = [&](SoType type, const std::string & text, const std::string & what) {
    std::string found;
    SoCallbackAction action;
    action.addPreCallback(type, captureLines, &found);
    action.apply(user.root);
    check(found == text, what + ": " + found + " instead of " + text);
  };
  const SoType line = SoX3DPolyline2D::getClassTypeId();
  expect(line, "5 " + std::to_string(0x0fff), "dashed");
  expect(SoX3DIndexedLineSet::getClassTypeId(), std::to_string(int(SoLineWidthElement::getDefault())) + " 65535", "the next shape");
  properties->linetype = 99;
  properties->linewidthScaleFactor = -1;
  expect(line, "1 65535", "values which are not supported");
  properties->linewidthScaleFactor = 5;
  properties->applied = FALSE;
  expect(line, std::to_string(int(SoLineWidthElement::getDefault())) + " 65535", "not applied");
  properties->applied = TRUE;
  properties->linetype = 1;

  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  renderer.setComponents(SoOffscreenRenderer::RGB);
  const auto count = [&]() {
    if (!renderer.render(user.root)) throw Skip();
    int height = 0;
    for (int y = 40; y < 60; y++) height += pixel(renderer, 50, y)[0] > 0.5f;
    return height;
  };
  check(std::abs(count() - 5) <= 1, "wide line: " + std::to_string(count()));
  properties->linewidthScaleFactor = 1;
  check(count() <= 2 && count() >= 1, "changed width: " + std::to_string(count()));
  properties->linetype = 3;
  count();
  int lit = 0;
  for (int x = 20; x < 80; x++) {
    float value = 0;
    for (int y = 48; y < 53; y++) value = SbMax(value, pixel(renderer, x, y)[0]);
    lit += value > 0.5f;
  }
  check(lit > 15 && lit < 45, "dotted line: " + std::to_string(lit));
}

SoX3DInline * waiting;
void fetchLater(const SbString &, void *, SoX3DInline * node) { waiting = node; }

void testLoadSensor()
{
  FILE * file = fopen("x3dloadtest.x3dv", "wb");
  check(file != NULL, "file");
  fputs((classicHeader + "Group { }\n").c_str(), file);
  fclose(file);
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    processSensors();
    processSensors();
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  {
    User user("DEF I Inline { url \"x3dloadtest.x3dv\" } DEF S LoadSensor { watchList USE I }");
    SoX3DLoadSensor * sensor = user.get<SoX3DLoadSensor>("S");
    Recorder<SoSFBool> r1(events, sensor->isActive, "active"), r2(events, sensor->isLoaded, "loaded");
    Recorder<SoSFFloat> r3(events, sensor->progress, "progress");
    expect("active=TRUE loaded=TRUE progress=1 active=FALSE", "Inline");
    check(sensor->loadTime.getValue().getValue() > 1e9, "loadTime");
    expect("", "only once");
    user.get<SoX3DInline>("I")->url.setValue("x3dloadnone.x3dv");
    {
      Messages messages;
      expect("active=TRUE loaded=FALSE active=FALSE", "file which does not exist");
    }
    user.get<SoX3DInline>("I")->load = FALSE;
    user.get<SoX3DInline>("I")->url.setValue("x3dloadtest.x3dv");
    expect("", "load is off");
    user.get<SoX3DInline>("I")->load = TRUE;
    expect("active=TRUE loaded=TRUE progress=1 active=FALSE", "load is on");
    sensor->enabled = FALSE;
    expect("", "disabled");
    sensor->enabled = TRUE;
    expect("active=TRUE loaded=TRUE progress=1 active=FALSE", "enabled again");
    sensor->watchList.set1Value(1, new SoX3DAnchor);
    expect("active=TRUE loaded=TRUE progress=1 active=FALSE", "a node without a file of its own is ignored");
    SoX3DImageTexture * texture = new SoX3DImageTexture;
    texture->url.setValue("x3dloadnone.png");
    sensor->watchList.set1Value(1, texture);
    Messages messages;
    expect("active=TRUE loaded=FALSE active=FALSE", "image which does not exist");
  }
  {
    // The application gets the files.
    waiting = NULL;
    SoX3DInline::setFetchURLCallBack(fetchLater, NULL);
    User user("DEF I Inline { url \"far.x3dv\" } DEF S LoadSensor { timeOut 0.05 watchList USE I }");
    SoX3DLoadSensor * sensor = user.get<SoX3DLoadSensor>("S");
    Recorder<SoSFBool> r1(events, sensor->isActive, "active"), r2(events, sensor->isLoaded, "loaded");
    expect("active=TRUE", "waiting");
    check(waiting == user.get<SoX3DInline>("I"), "asked for the file");
    std::this_thread::sleep_for(std::chrono::milliseconds(80)); // SbTime::sleep() is too short
    SoDB::getSensorManager()->processTimerQueue();
    expect("loaded=FALSE active=FALSE", "timeout");
    sensor->timeOut = 0.0;
    waiting->url.setValue("other.x3dv");
    expect("active=TRUE", "waiting again");
    SoX3DScene * scene = readClassic("Group { }");
    waiting->setScene(scene);
    scene->unref();
    expect("loaded=TRUE active=FALSE", "the application has the file");
    SoX3DInline::setFetchURLCallBack(NULL, NULL);
  }
  remove("x3dloadtest.x3dv");
}

std::string bytes(unsigned int value, int num)
{
  std::string result;
  for (int i = 0; i < num; i++) result += char((value >> (8 * i)) & 255);
  return result;
}

// Returns a WAV file.
std::string wav(int format, int channels, int bits, const std::string & samples, int rate = 1000)
{
  const std::string chunk = "fmt " + bytes(16, 4) + bytes(format, 2) + bytes(channels, 2) + bytes(rate, 4) +
    bytes(rate * channels * bits / 8, 4) + bytes(channels * bits / 8, 2) + bytes(bits, 2);
  // Unknown chunks are skipped, also with an odd length.
  const std::string all = "WAVE" + chunk + "junk" + bytes(3, 4) + "abc" + '\0' + "data" +
    bytes(static_cast<unsigned int>(samples.length()), 4) + samples;
  return "RIFF" + bytes(static_cast<unsigned int>(all.length()), 4) + all;
}

void writeSound(const char * name, const std::string & data)
{
  FILE * file = fopen(name, "wb");
  check(file != NULL && fwrite(data.data(), 1, data.length(), file) == data.length(), "sound file");
  fclose(file);
}

SbBool readTone(const SbString & filename, SoX3DAudioData & audio, void * closure)
{
  ++*static_cast<int *>(closure);
  if (!strstr(filename.getString(), ".mid")) return FALSE;
  const std::vector<int16_t> samples(3000);
  audio.setValue(2, 500, 1500, &samples[0]);
  return TRUE;
}

SbBool playing;
void recordPlaying(SoAction * action, SoNode *)
{
  playing = SoSoundElement::soundNodeIsPlaying(action->getState());
}

void testAudio()
{
  const char * name = "x3dtest.wav";
  // All kinds of samples.
  const struct { int format, channels, bits; std::string samples; std::vector<int> result; } cases[] = {
    { 1, 1, 8, bytes(0xff8000, 3), { -32768, 0, 32512 } },
    { 1, 2, 16, bytes(0x80007fff, 4) + bytes(0xffff0001, 4), { 32767, -32768, 1, -1 } },
    { 1, 1, 24, bytes(0x7fffff, 3) + bytes(0x800000, 3), { 32767, -32768 } },
    { 1, 1, 32, bytes(0x7fffffff, 4) + bytes(0x80000000u, 4), { 32767, -32768 } },
    { 3, 1, 32, bytes(0x3f800000, 4) + bytes(0xbf000000u, 4) + bytes(0x7fc00000, 4) + bytes(0xc2c80000u, 4), { 32767, -16383, 0, -32767 } },
    { 3, 1, 64, bytes(0, 4) + bytes(0x3fe00000, 4), { 16383 } },
    { 1, 3, 16, bytes(100, 2) + bytes(200, 2) + bytes(600, 2), { 300 } }
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    const std::string label = "samples " + std::to_string(i);
    writeSound(name, wav(cases[i].format, cases[i].channels, cases[i].bits, cases[i].samples));
    SoX3DAudioData audio;
    check(audio.readFile(name), label + " are read");
    const size_t num = audio.getNumFrames() * audio.getNumChannels();
    check(num == cases[i].result.size() && audio.getSampleRate() == 1000, label + ": number");
    for (size_t j = 0; j < num; j++) {
      check(audio.getSamples()[j] == cases[i].result[j], label + ": " + std::to_string(audio.getSamples()[j]));
    }
  }
  const std::string sound = wav(1, 1, 16, std::string(8000, '\0')); // 4 seconds
  // Files which can not be read, and all which end too early.
  const std::string bad[] = { "", "RIFF", "x" + sound, wav(2, 1, 16, "aa"), wav(1, 0, 16, "aa"), wav(1, 1, 12, "aa"),
                              wav(1, 1, 16, "aa", 0), wav(1, 1, 16, "a"), wav(1, 1, 16, "") };
  for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
    writeSound(name, bad[i]);
    SoX3DAudioData audio;
    check(!audio.readFile(name) && audio.getNumFrames() == 0 && !audio.getSamples(), "bad file " + std::to_string(i));
  }
  for (size_t i = 0; i < 70; i++) {
    writeSound(name, sound.substr(0, i));
    SoX3DAudioData audio;
    check(audio.readFile(name) == (audio.getNumFrames() > 0), "file which ends too early");
  }
  writeSound(name, sound);

  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    processSensors();
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  {
    User user("DEF C AudioClip { url [ \"none.wav\" \"x3dtest.wav\" ] pitch 2 }");
    SoX3DAudioClip * clip = user.get<SoX3DAudioClip>("C");
    Recorder<SoSFTime> r1(events, clip->duration_changed, "duration");
    Recorder<SoSFBool> r2(events, clip->isActive, "active");
    Recorder<SoSFTime> r3(events, clip->elapsedTime, "elapsed");
    expect("duration=4", "loaded");
    check(clip->getDuration() == 4.0, "duration");
    clip->startTime = SbTime(1001.0);
    setTime(1002);
    expect("active=TRUE elapsed=1", "start");
    clip->pitch = 1.0f; // is ignored
    check(clip->pitch.getValue() == 2.0f, "pitch can not be changed while active");
    setTime(1004);
    expect("elapsed=2 active=FALSE", "ends after 4 / 2 seconds");
    clip->pitch = 1.0f;
    check(clip->pitch.getValue() == 1.0f, "pitch");
    clip->loop = TRUE;
    clip->startTime = SbTime(1005.0);
    setTime(1010);
    expect("active=TRUE elapsed=5", "loop");
    // Another file, while it is active.
    Messages messages;
    clip->url.setValue("none.wav");
    expect("active=FALSE duration=-1", "file which does not exist");
    check(messages.warnings.find("Could not read the file \"none.wav\"") != std::string::npos, "warning: " + messages.warnings);
    SoX3DAudioClip * copy = static_cast<SoX3DAudioClip *>(clip->copy());
    copy->ref();
    copy->url.setValue(name);
    check(copy->getDuration() == 4.0, "copy");
    copy->unref();
  }
  {
    // Other files are read by the application.
    int calls = 0;
    SoX3DAudioClip::setReadCallBack(readTone, &calls);
    writeSound("x3dtest.mid", "?");
    SoX3DAudioClip * clip = new SoX3DAudioClip;
    clip->ref();
    clip->url.setValue("x3dtest.mid");
    check(clip->getDuration() == 3.0 && clip->getAudio().getNumChannels() == 2 && calls == 1, "read callback");
    clip->url.setValue(name);
    check(clip->getDuration() == 4.0 && calls == 1, "not used for WAV files");
    clip->unref();
    SoX3DAudioClip::setReadCallBack(NULL, NULL);
    remove("x3dtest.mid");
    Events loadevents;
    User user("DEF C AudioClip { url \"x3dtest.wav\" } DEF S LoadSensor { watchList USE C }");
    Recorder<SoSFBool> r(loadevents, user.get<SoX3DLoadSensor>("S")->isLoaded, "loaded");
    processSensors();
    processSensors();
    check(loadevents.text == "loaded=TRUE", "LoadSensor: " + loadevents.text);
  }

  // The loudness.
  SoX3DSound * node = new SoX3DSound;
  node->ref();
  node->location.setValue(1, 0, 0);
  node->direction.setValue(0, 0, 2);
  node->minFront = 10;
  node->maxFront = 30;
  node->minBack = 2;
  node->maxBack = 4;
  const auto gain = [&](float x, float y, float z) { return node->getGain(SbVec3f(x, y, z)); };
  const auto same = [](float a, float b) { return std::fabs(a - b) < 1e-4f; };
  check(same(gain(1, 0, 0), 1) && same(gain(1, 0, 9.9f), 1) && same(gain(1, 0, -1.9f), 1), "inside");
  check(same(gain(1, 0, 20), std::pow(10.0f, -0.5f)) && same(gain(1, 0, 29.999f), 0.1f), "-10 and -20 dB in front");
  check(same(gain(1, 0, -3), std::pow(10.0f, -0.5f)) && gain(1, 0, -4.1f) == 0 && gain(1, 0, 30.1f) == 0, "behind and outside");
  // To the side, the radius is 2ab / (a + b).
  check(same(gain(1 + 20.0f / 6 - 0.01f, 0, 0), 1) && gain(1 + 20.0f / 6 + 0.1f, 0, 0) < 1 &&
        gain(1, 240.0f / 34 + 0.01f, 0) == 0 && gain(1, 240.0f / 34 - 0.01f, 0) > 0.09f, "ellipsoid to the side");
  node->intensity = 0.5f;
  check(same(gain(1, 0, 0), std::pow(10.0f, -0.5f)), "intensity");
  node->intensity = 0;
  check(gain(1, 0, 0) == 0, "silent");
  node->unref();

#ifndef _WIN32
  // Playing, without a real device.
  setenv("ALSOFT_DRIVERS", "null", 1);
  setenv("COIN_OPENAL_LIBNAME", "libopenal.so.1", 0);
  setenv("COIN_SOUND_ENABLE", "1", 1);
  if (!SoAudioDevice::instance()->init("OpenAL", "")) {
    std::cerr << "no sound, only a part was tested\n";
    remove(name);
    return;
  }
  setTime(2000);
  {
    User user("DEF W Switch { whichChoice 0 children [ DEF T Transform { children DEF S Sound { source "
              "DEF C AudioClip { url \"x3dtest.wav\" loop TRUE startTime 1990 } } } ] }");
    SoSeparator * root = new SoSeparator;
    root->ref();
    root->addChild(user.scene);
    // Only some of Coin's nodes are used by this action.
    SoAudioRenderAction::addMethod(SoInfo::getClassTypeId(), recordPlaying);
    root->addChild(new SoInfo);
    const auto isPlaying = [&]() {
      processSensors();
      playing = FALSE;
      SoAudioRenderAction action;
      action.apply(root);
      return playing;
    };
    setTime(2001);
    check(isPlaying() && isPlaying(), "playing");
    user.get<SoX3DSound>("S")->spatialize = FALSE;
    check(isPlaying(), "not spatialized");
    user.get<SoX3DSwitch>("W")->whichChoice = -1;
    check(!isPlaying(), "not in the switch");
    user.get<SoX3DSwitch>("W")->whichChoice = 0;
    check(isPlaying(), "in the switch again");
    user.get<SoX3DAudioClip>("C")->pauseTime = SbTime(2002.0);
    setTime(2002.5);
    check(!isPlaying(), "paused");
    user.get<SoX3DAudioClip>("C")->resumeTime = SbTime(2003.0);
    setTime(2003.5);
    check(isPlaying(), "resumed");
    user.get<SoX3DAudioClip>("C")->stopTime = SbTime(2004.0);
    setTime(2005);
    check(!isPlaying(), "stopped");
    user.get<SoX3DAudioClip>("C")->startTime = SbTime(2006.0);
    setTime(2007);
    check(isPlaying(), "started again");
    user.get<SoX3DTransform>("T")->removeAllChildren();
    check(!isPlaying(), "removed");
    root->unref();
  }
#endif // !_WIN32
  remove(name);
}

// Runs what is in the URL after "test:", which is a function given here.
class TestEngine : public SoX3DScriptEngine {
public:
  typedef std::function<void (TestEngine &, const std::string & name, const SoField * value, double time)> Function;
  static std::map<std::string, Function> functions;
  static std::string log, failures;
  static int num;
  static SoX3DScriptEngine * make(SoX3DScript * node, void *) { return new TestEngine(node); }
  TestEngine(SoX3DScript * node) : script(node) { num++; }
  ~TestEngine() { num--; }

  SbBool load(const SbString & url, const SbString & filename) override {
    this->name = filename.getLength() ? "file" : url.getString() + 5;
    return functions.count(this->name) > 0;
  }
  void call(const std::string & what, const SoField * value, double time) {
    // Exceptions must not be thrown through the functions of Coin.
    try { functions[this->name](*this, what, value, time); }
    catch (const std::exception & e) { failures += std::string(e.what()) + " (" + this->name + ", " + what + ")\n"; }
  }
  void initialize() override { this->call("initialize", NULL, 0); }
  SbBool hasPrepareEvents() const override { return this->name == "prepare"; }
  void prepareEvents(const SbTime & time) override { this->call("prepareEvents", NULL, time.getValue()); }
  void processEvent(const char * field, const SoField & value, const SbTime & time) override {
    this->call(field, &value, time.getValue());
  }
  void eventsProcessed() override { this->call("eventsProcessed", NULL, 0); }
  void shutdown() override { this->call("shutdown", NULL, 0); }

  SoX3DFieldRef field(const char * field) { return this->script->getExecutionContext().getField(this->script, field); }
  template <class Field, class Value> void set(const char * fieldname, const Value & value) {
    Field data;
    data.setValue(value);
    check(this->field(fieldname).setValue(data), std::string("set ") + fieldname);
  }
  SoX3DScript * script;
  std::string name;
};
std::map<std::string, TestEngine::Function> TestEngine::functions;
std::string TestEngine::log, TestEngine::failures;
int TestEngine::num;

void testScript()
{
  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  SoX3DScriptEngine::registerEngine("test:", ".x3dtest", TestEngine::make, NULL);
  std::string & log = TestEngine::log;
  const auto add = [&](const std::string & text) { log += (log.empty() ? "" : " ") + text; };
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(TestEngine::failures.empty(), TestEngine::failures);
    check(log == text, what + ": \"" + log + "\" instead of \"" + text + "\"");
    log.clear();
  };
  std::map<std::string, TestEngine::Function> & functions = TestEngine::functions;
  functions["log"] = [&](TestEngine & engine, const std::string & name, const SoField * value, double time) {
    std::string text = name;
    if (value) {
      SbString string;
      const_cast<SoField *>(value)->get(string);
      text += std::string("(") + string.getString() + "," + std::to_string(int(time)) + ")";
    }
    add(text);
  };

  // The order of the calls.
  const std::string fields = "inputOnly SFInt32 a inputOutput SFFloat b 1.5 initializeOnly SFVec3f c 1 2 3 outputOnly SFInt32 d ";
  {
    User user("DEF S Script { " + fields + "url [ \"none:\" \"test:missing\" \" test:log\" ] }");
    SoX3DScript * script = user.get<SoX3DScript>("S");
    check(script->getNumUserFields() == 4 && !strcmp(script->getUserField(1)->type, "SFFloat"), "fields");
    check(static_cast<SoSFVec3f *>(script->getField("c"))->getValue() == SbVec3f(1, 2, 3), "initial value");
    check(static_cast<SoSFInt32 *>(script->getField("d"))->getValue() == 0, "output without a value");
    expect("", "not started yet");
    processSensors();
    expect("initialize", "started");
    check(script->isRunning(), "isRunning");
    static_cast<SoSFInt32 *>(script->getField("a"))->setValue(7);
    const std::string now = std::to_string(int(SbTime::getTimeOfDay().getValue()));
    check(log.compare(0, 4 + now.length() - 1, "a(7," + now.substr(0, now.length() - 1)) == 0, "event: " + log);
    check(log.find("eventsProcessed") != std::string::npos, "eventsProcessed: " + log);
    log.clear();
    script->url.setValue("test:other");
    functions["other"] = functions["log"];
    processSensors();
    expect("shutdown initialize", "another URL");
  }
  expect("shutdown", "destroyed");
  check(TestEngine::num == 0, "engines are deleted");
  {
    // An event is earlier than the sensors with a delay.
    User user("DEF S Script { " + fields + "url \"test:log\" }");
    static_cast<SoSFFloat *>(user.get<SoX3DScript>("S")->getField("b"))->setValue(2);
    check(log.compare(0, 13, "initialize b(") == 0, "initialize before the first event: " + log);
    log.clear();
    processSensors();
    expect("", "not again");
  }
  log.clear();

  // Several events with the same time, and what the script sends.
  functions["sum"] = [&](TestEngine & engine, const std::string & name, const SoField * value, double) {
    add(name);
    if (name == "a" || name == "b") {
      const int sum = static_cast<const SoSFInt32 *>(engine.field("sum").getValue())->getValue();
      engine.set<SoSFInt32>("sum", sum + static_cast<const SoSFInt32 *>(value)->getValue());
      // What has been set can be read, and only the last value is sent.
      check(static_cast<const SoSFInt32 *>(engine.field("sum").getValue())->getValue() > sum, "value which is not sent yet");
      engine.set<SoSFInt32>("early", 1);
      engine.set<SoSFInt32>("early", 2);
    }
    if (name == "eventsProcessed") {
      engine.set<SoSFInt32>("out", static_cast<const SoSFInt32 *>(engine.field("sum").getValue())->getValue());
      engine.set<SoSFInt32>("early", 3); // this has sent an event already
    }
  };
  {
    User user("DEF I IntegerTrigger { integerKey 3 } DEF J IntegerTrigger { integerKey 4 } DEF B BooleanFilter { } "
              "DEF S Script { inputOnly SFInt32 a inputOnly SFInt32 b initializeOnly SFInt32 sum 10 outputOnly SFInt32 out "
              "outputOnly SFInt32 early url \"test:sum\" } DEF W Switch { } "
              "ROUTE B.inputTrue TO I.set_boolean ROUTE B.inputTrue TO J.set_boolean "
              "ROUTE I.triggerValue TO S.a ROUTE J.triggerValue TO S.b ROUTE S.out TO W.whichChoice");
    processSensors();
    Events events;
    Recorder<SoSFInt32> r1(events, *static_cast<SoSFInt32 *>(user.get<SoX3DScript>("S")->getField("early")), "early");
    Recorder<SoSFInt32> r2(events, *static_cast<SoSFInt32 *>(user.get<SoX3DScript>("S")->getField("out")), "out");
    log.clear();
    user.get<SoX3DBooleanFilter>("B")->set_boolean = TRUE;
    expect("a b eventsProcessed", "one cascade");
    check(events.text == "early=2 out=17", "outputs: " + events.text);
    check(user.get<SoX3DSwitch>("W")->whichChoice.getValue() == 17, "route from the script");
  }
  log.clear();

  // An inputOutput field which the script sets itself does not cause an event for it,
  // and loops end.
  functions["loop"] = [&](TestEngine & engine, const std::string & name, const SoField * value, double) {
    if (name != "x") return;
    add("x" + std::to_string(int(static_cast<const SoSFFloat *>(value)->getValue())));
    engine.set<SoSFFloat>("x", static_cast<const SoSFFloat *>(value)->getValue() + 1);
  };
  {
    User user("DEF S Script { inputOutput SFFloat x 0 url \"test:loop\" } DEF T Script { inputOutput SFFloat x 0 url \"test:loop\" } "
              "ROUTE S.x TO T.x ROUTE T.x TO S.x");
    processSensors();
    static_cast<SoSFFloat *>(user.get<SoX3DScript>("S")->getField("x"))->setValue(1);
    check(log.length() < 20 && log.compare(0, 5, "x1 x2") == 0, "loop: " + log);
  }
  log.clear();

  // Other nodes, and the names in a scene.
  functions["nodes"] = [&](TestEngine & engine, const std::string & name, const SoField *, double) {
    const SoX3DExecutionContext context = engine.script->getExecutionContext();
    if (name == "initialize") {
      check(context.isValid() && !context.isPrototype() && context.getNamedNode("S") == engine.script, "context");
      SoNode * node = static_cast<const SoSFNode *>(engine.field("n").getValue())->getValue();
      check(node && context.getNodeTypeName(node) == "Transform", "node of the script");
      SoSFVec3f value;
      value.setValue(1, 2, 3);
      check(context.getField(node, "set_translation").setValue(value), "direct output");
      check(static_cast<SoX3DTransform *>(node)->translation.getValue() == SbVec3f(0, 0, 0), "is sent later");
      SoNode * box = context.createNode("Box");
      check(box != NULL, "createNode");
      box->ref();
      SoSFVec3f size;
      size.setValue(4, 5, 6);
      check(context.getField(box, "size").setValue(size), "size");
      box->unref();
      check(context.createNode("Foo") == NULL && context.createNode("X3DGroupingNode") == NULL, "types which can not be made");
      const SoX3DRoute route = context.addRoute(node, "translation", node, "scale");
      check(route.isValid() && context.getNumRoutes() == 2, "addRoute");
      SbString problem;
      check(!context.addRoute(node, "translation", node, "foo", &problem).isValid() &&
            strstr(problem.getString(), "no field \"foo\""), "wrong route");
    }
    else if (name == "off") {
      check(context.deleteRoute(context.getRoute(1)) && context.getNumRoutes() == 1, "deleteRoute");
      // This destroys the script while it is running.
      check(context.getScene() != NULL, "scene");
      context.getScene()->removeChild(engine.script);
      context.getScene()->setNamedNode("S", NULL);
    }
    else add(name);
  };
  {
    User user("DEF T Transform { } DEF S Script { inputOnly SFBool off initializeOnly SFNode n USE T "
              "directOutput TRUE url \"test:nodes\" } DEF B BooleanFilter { } ROUTE B.inputTrue TO S.off");
    processSensors();
    SoX3DTransform * transform = user.get<SoX3DTransform>("T");
    check(transform->translation.getValue() == SbVec3f(1, 2, 3) && transform->scale.getValue() == SbVec3f(1, 2, 3),
          "route the script has added");
    user.get<SoX3DBooleanFilter>("B")->set_boolean = TRUE;
    // It exists until all events with this time have been processed.
    expect("eventsProcessed shutdown", "script which removes itself");
    transform->translation.setValue(5, 5, 5);
    check(transform->scale.getValue() == SbVec3f(1, 2, 3), "deleted route");
  }
  check(TestEngine::num == 0, "engines are deleted");

  // Each instance of a prototype has a script, which sees the nodes in it. The first
  // node is not the instance from there.
  functions["instance"] = [&](TestEngine & engine, const std::string & name, const SoField *, double) {
    if (name != "initialize") return;
    const SoX3DExecutionContext context = engine.script->getExecutionContext();
    check(context.isPrototype() && context.getNamedNode("T") && !context.getNamedNode("OUTER"), "names in a prototype");
    SoNode * node = static_cast<const SoSFNode *>(engine.field("n").getValue())->getValue();
    check(node == context.getNamedNode("T") && context.getNodeTypeName(node) == "Transform", "inside of an instance");
    add(static_cast<const SoSFString *>(engine.field("s").getValue())->getValue().getString());
    SoSFVec3f value;
    value.setValue(9, 9, 9);
    check(context.getField(node, "scale").setValue(value), "field of a node in the instance");
    SoNode * inner = context.createProto("Inner");
    check(inner && context.getNodeTypeName(inner) == "Inner" && inner->isOfType(SoX3DGroup::getClassTypeId()), "createProto");
    inner->ref();
    inner->unref();
  };
  const std::string prototype = "PROTO P [ initializeOnly SFString label \"x\" inputOutput SFVec3f move 1 1 1 ] { "
    "PROTO Inner [ ] { Group { } } DEF T Transform { translation IS move } "
    "DEF S Script { initializeOnly SFString s IS label initializeOnly SFNode n USE T url \"test:instance\" } } ";
  {
    User user(prototype + "DEF OUTER P { label \"one\" } DEF Q P { label \"two\" move 2 2 2 }");
    processSensors();
    check(log == "one two" || log == "two one", "instances: " + log);
    log.clear();
    const SoX3DExecutionContext context = user.scene->getExecutionContext();
    SoNode * node = context.getNamedNode("Q");
    check(node && context.getNodeTypeName(node) == "P" && context.getNumFields(node) == 2, "outside of an instance");
    check(!context.getField(node, "scale").isValid() && context.getField(node, "move").isReadable(), "fields of an instance");
    check(static_cast<const SoSFVec3f *>(context.getField(node, "move").getValue())->getValue() == SbVec3f(2, 2, 2), "value");
    SoSFVec3f value;
    value.setValue(7, 7, 7);
    check(context.getField(node, "move").setValue(value), "set");
    check(static_cast<SoX3DTransform *>(node)->translation.getValue() == SbVec3f(7, 7, 7) &&
          static_cast<SoX3DTransform *>(node)->scale.getValue() == SbVec3f(9, 9, 9), "set in the instance");

    // A copy has its own scripts.
    SoX3DScene * copy = static_cast<SoX3DScene *>(user.scene->copy());
    copy->ref();
    processSensors();
    check(log == "one two" || log == "two one", "copied instances: " + log + TestEngine::failures);
    log.clear();
    check(TestEngine::num == 4, "engines of the copy");
    const SoX3DExecutionContext other = copy->getExecutionContext();
    check(other.getNamedNode("Q") && other.getNamedNode("Q") != node &&
          other.getNodeTypeName(other.getNamedNode("Q")) == "P", "names of the copy");
    copy->unref();
  }
  check(TestEngine::num == 0, "engines of instances are deleted");

  // A node which is moved to another scene, whose own one is destroyed.
  functions["moved"] = [&](TestEngine & engine, const std::string & name, const SoField *, double) {
    if (name == "a") add(engine.script->getExecutionContext().getScene()->getProfile().getString());
    if (name == "shutdown") add(name);
  };
  {
    User user("DEF T Transform { }");
    SoX3DScene * other = readClassic("DEF G Group { children DEF S Script { inputOnly SFBool a url \"test:moved\" } }");
    processSensors();
    other->setProfile("Core");
    SoNode * group = other->getNamedNode("G");
    SoField * field = other->getNamedNode("S")->getField("a");
    user.get<SoX3DTransform>("T")->addChild(group);
    static_cast<SoSFBool *>(field)->setValue(TRUE);
    other->unref();
    expect("Core", "script in two scenes");
    static_cast<SoSFBool *>(field)->setValue(TRUE);
    expect("Interchange", "script of the other scene");
  }
  expect("shutdown", "moved script is destroyed");

  // Nodes which contain the script, or itself.
  functions["self"] = [&](TestEngine & engine, const std::string & name, const SoField *, double) {
    if (name == "initialize") {
      check(static_cast<const SoSFNode *>(engine.field("me").getValue())->getValue() == engine.script, "itself");
      check(static_cast<const SoMFNode *>(engine.field("parents").getValue())->getNum() == 1, "node it is in");
    }
    add(name);
  };
  const char * self[] = {
    "DEF G Group { children DEF S Script { initializeOnly SFNode me USE S inputOutput MFNode parents [ USE G ] url \"test:self\" } }",
    "<Group DEF='G'><Script DEF='S'><field name='me' type='SFNode' accessType='initializeOnly'><Script USE='S'/></field>"
    "<field name='parents' type='MFNode' accessType='inputOutput'><Group USE='G'/></field><![CDATA[\n test:self]]></Script></Group>"
  };
  for (int i = 0; i < 2; i++) {
    Messages messages;
    SoX3DScene * scene = i ? readXml(self[i]) : readClassic(self[i]);
    check(scene && messages.warnings.empty(), "script with itself: " + messages.warnings);
    SoNode * group = scene->getNamedNode("G");
    processSensors();
    group->touch();
    int destroyed = 0;
    SoNodeSensor sensor;
    sensor.setDeleteCallback([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &destroyed);
    sensor.attach(group);
    scene->unref();
    check(destroyed == 1, "nodes in a loop are destroyed");
    expect("initialize shutdown", "script with itself");
  }

  // Every frame.
  functions["prepare"] = [&](TestEngine &, const std::string & name, const SoField *, double time) {
    if (name == "prepareEvents") add(std::to_string(int(time)));
  };
  {
    User user("DEF S Script { url \"test:prepare\" }");
    processSensors();
    setTime(1001);
    setTime(1002);
    expect("1001 1002", "prepareEvents");
  }

  // Files, and what is wrong.
  writeSound("x3dscript.x3dtest", "?");
  functions["file"] = functions["log"];
  {
    User user("DEF S Script { url \"x3dscript.x3dtest?a=1\" }");
    processSensors();
    expect("initialize", "file");
  }
  remove("x3dscript.x3dtest");
  log.clear();
  {
    Messages messages;
    User user("Script { url \"perl: print\" } Script { url \"test:none\" }");
    processSensors();
    check(messages.warnings.find("There is no script engine for \"perl: print\"") != std::string::npos &&
          messages.warnings.find("The script \"test:none\" could not be run") != std::string::npos, "warnings: " + messages.warnings);
  }
  {
    // Without a scene.
    SoX3DScript * script = new SoX3DScript;
    script->ref();
    check(script->addField(SoX3DTypeInfo::INPUT_ONLY, "SFBool", "a") != NULL, "addField");
    check(!script->addField(SoX3DTypeInfo::INPUT_ONLY, "SFBool", "a") && !script->addField(SoX3DTypeInfo::INPUT_ONLY, "SFFoo", "b") &&
          !script->addField(SoX3DTypeInfo::INPUT_ONLY, "SFBool", "url"), "fields which are not added");
    script->url.setValue("test:log");
    processSensors();
    static_cast<SoSFBool *>(script->getField("a"))->setValue(TRUE);
    check(log.compare(0, 18, "initialize a(TRUE,") == 0, "script without a scene: " + log);
    script->unref();
  }
  check(TestEngine::num == 0, "engines are deleted at the end");
  check(TestEngine::failures.empty(), TestEngine::failures);
}

// Shows several scenes one after another.
// Nodes in files of Inline nodes are not bound when the scene is read, but can be later.
void testInlineBinding()
{
  setTime(1000);
  const std::string c = "#X3D V3.3 utf8\nPROFILE Full\n";
  const std::string nodes = "Viewpoint { position 0 0 50 } NavigationInfo { type \"FLY\" } Background { skyColor 1 0 0 } Fog { visibilityRange 5 }\n";
  check(makeDirectory("x3dprototest"), "directory");
  writeFile("binding_inner.x3dv", c + "DEF V Viewpoint { description \"in\" position 0 0 50 } DEF N NavigationInfo { } DEF B Background { } DEF F Fog { } "
            "EXPORT V EXPORT N EXPORT B EXPORT F\n");
  writeFile("binding_outer.x3dv", c + "Inline { url \"binding_inner.x3dv\" }\n");
  const auto read = [&](const std::string & text) {
    writeFile("binding.x3dv", c + text);
    SoX3DScene * scene = readFile("binding.x3dv");
    check(scene != NULL, text);
    processSensors();
    return scene;
  };
  const auto count = [](SoX3DScene * scene) {
    return int(scene->getBoundViewpoint() != NULL) + int(scene->getBoundNavigationInfo() != NULL) +
      int(scene->getBoundBackground() != NULL) + int(scene->getBoundFog() != NULL);
  };
  SoX3DScene * scene = read("Inline { url \"binding_outer.x3dv\" }");
  check(count(scene) == 0, "only in nested files");
  check(near(scene->getCamera()->position.getValue(), SbVec3f(0, 0, 10)), "the camera has the default");
  scene->unref();

  // Those of the scene itself, which can also be in a prototype, are bound even if they are later.
  for (const std::string own : { "Group { children [ " + nodes + " ] }", "PROTO P [ ] { Group { children [ " + nodes + " ] } } P { }" }) {
    scene = read("Inline { url \"binding_outer.x3dv\" } " + own);
    check(count(scene) == 4, "after an Inline node");
    check(near(scene->getCamera()->position.getValue(), SbVec3f(0, 0, 50)) && scene->getBoundNavigationInfo()->type[0] == "FLY" &&
          scene->getBoundFog()->visibilityRange.getValue() == 5, "the nodes of the scene");
    scene->unref();
  }

  // They can be bound by events, and with the browser.
  scene = read("DEF I Inline { url \"binding_inner.x3dv\" } IMPORT I.V IMPORT I.N IMPORT I.B IMPORT I.F");
  check(count(scene) == 0, "imported");
  const SoX3DExecutionContext context = scene->getExecutionContext();
  for (const char * name : { "V", "N", "B", "F" }) static_cast<SoX3DBindableNode *>(context.getImportedNode(name))->set_bind = TRUE;
  processSensors();
  check(count(scene) == 4, "bound with set_bind");
  check(near(scene->getCamera()->position.getValue(), SbVec3f(0, 0, 50)), "bound viewpoint of the file");
  for (const char * name : { "V", "N", "B", "F" }) static_cast<SoX3DBindableNode *>(context.getImportedNode(name))->set_bind = FALSE;
  processSensors();
  check(count(scene) == 0, "not bound again");
  for (int i = 0; i < 2; i++) {
    SoX3DBrowser browser;
    browser.replaceWorld(scene);
    processSensors();
    check(scene->getBoundViewpoint() == NULL, "not bound by the browser");
    if (i == 0) browser.nextViewpoint();
    else browser.previousViewpoint();
    processSensors();
    check(scene->getBoundViewpoint() == context.getImportedNode("V"), "next or previous viewpoint");
    static_cast<SoX3DBindableNode *>(context.getImportedNode("V"))->set_bind = FALSE;
  }

  // Nodes which are made from a string or a file are also not bound when they are added.
  SoX3DBrowser browser;
  for (int i = 0; i < 2; i++) {
    SoX3DScene * made = NULL;
    if (i == 0) {
      made = SoX3DBrowser::createX3DFromString(("Group { children [ " + nodes + " ] }").c_str());
    }
    else {
      SoMFString file;
      file.setValue("x3dprototest/made.x3dv");
      writeFile("made.x3dv", c + "PROTO P [ ] { Group { children [ " + nodes + " ] } } P { }");
      made = browser.createX3DFromURL(file);
    }
    check(made != NULL, "made scene");
    made->ref();
    SoX3DScene * target = new SoX3DScene;
    target->ref();
    if (i == 0) target->addChild(made->getChild(0));
    else {
      check(count(made) == 4, "the made scene has its own");
      SoNode * node = made->getChild(0);
      node->ref();
      made->removeChild(0);
      target->addChild(node);
      node->unref();
    }
    processSensors();
    check(count(target) == 0, "made nodes");
    SoX3DViewpoint * own = new SoX3DViewpoint;
    target->addChild(own);
    processSensors();
    check(target->getBoundViewpoint() == own && count(target) == 1, "after made nodes");
    target->unref();
    made->unref();

    // But a scene which is made can be the world.
    if (i == 0) made = SoX3DBrowser::createX3DFromString(nodes.c_str());
    else {
      SoMFString file;
      file.setValue("x3dprototest/made.x3dv");
      made = browser.createX3DFromURL(file);
    }
    browser.replaceWorld(made);
    processSensors();
    check(count(made) == 4, "a made scene as the world");
  }

  // The first one which is added to the scene itself.
  SoX3DViewpoint * added = new SoX3DViewpoint;
  scene->addChild(added);
  processSensors();
  check(scene->getBoundViewpoint() == added, "added later");
  scene->removeChild(added);
  processSensors();
  check(scene->getBoundViewpoint() == NULL, "removed");

  // It does not replace one which was bound by an event.
  SoX3DBindableNode * inlined = static_cast<SoX3DBindableNode *>(context.getImportedNode("V"));
  inlined->set_bind = TRUE;
  scene->addChild(new SoX3DViewpoint);
  processSensors();
  check(scene->getBoundViewpoint() == inlined, "added after an event");
  scene->unref();
}

// Services which are not used by the other tests.
void testServices()
{
  setTime(1000);
  const std::string c = "#X3D V3.3 utf8\nPROFILE Full\n";
  check(makeDirectory("x3dprototest"), "directory");
  writeFile("services_inner.x3dv", c + "META \"title\" \"inner\" DEF T Transform { translation 1 2 3 } DEF G Group { } EXPORT T AS Out EXPORT G\n");
  writeFile("services_proto.x3dv", c + "PROTO P [ inputOutput SFFloat size 3 ] { Shape { geometry Sphere { } } }\n");
  writeFile("services.x3dv", c + "EXTERNPROTO P [ inputOutput SFFloat size ] \"services_proto.x3dv\" EXTERNPROTO Missing [ ] \"services_missing.x3dv\"\n"
            "DEF I Inline { url \"services_inner.x3dv\" } DEF O Group { }\n");

  SoX3DBrowser browser;
  check(browser.getDescription() == "", "no description");
  browser.setDescription("A description");
  check(browser.getDescription() == "A description", "setDescription");

  SoInput in;
  check(in.openFile("x3dprototest/services.x3dv"), "openFile");
  SoX3DScene * scene = SoX3DBrowser::createX3DFromStream(&in);
  check(scene != NULL, "createX3DFromStream");
  scene->ref();
  processSensors();
  const SoX3DExecutionContext context = scene->getExecutionContext();
  const std::string url = context.getWorldURL().getString();
  check(url.size() >= 13 && url.substr(url.size() - 13) == "services.x3dv", "getWorldURL: " + url);
  const char bad[] = "#X3D V3.3 utf8\nPROFILE Full\nGroup {";
  {
    Messages messages;
    SoInput buffer;
    buffer.setBuffer(const_cast<char *>(bad), strlen(bad));
    check(SoX3DBrowser::createX3DFromStream(&buffer) == NULL && !messages.errors.empty(), "createX3DFromStream with an error");
  }

  // Imported nodes.
  SoNode * inlinenode = context.getNamedNode("I");
  check(context.getImportedNode("X") == NULL, "not imported");
  check(context.updateImportedNode(inlinenode, "Out", "X"), "updateImportedNode");
  SoNode * node = context.getImportedNode("X");
  check(node && node->isOfType(SoX3DTransform::getClassTypeId()) &&
        static_cast<SoX3DTransform *>(node)->translation.getValue() == SbVec3f(1, 2, 3), "imported node");
  check(context.updateImportedNode(inlinenode, "G", "X") && context.getImportedNode("X") &&
        context.getImportedNode("X")->isOfType(SoX3DGroup::getClassTypeId()), "another node with the same name");
  check(!context.updateImportedNode(context.getNamedNode("O"), "Out", "Y"), "import from a Group");
  context.removeImportedNode("X");
  check(context.getImportedNode("X") == NULL, "removeImportedNode");

  // External prototypes.
  SoX3DProtoDeclaration proto = context.getExternProtoDeclaration("P");
  check(proto.isValid() && proto.isExternProto() && proto.getNumURLs() == 1 && proto.getURL(0) == "services_proto.x3dv", "declaration");
  check(proto.getLoadState() == SoX3DProtoDeclaration::NOT_STARTED, "not loaded");
  check(context.loadProto(proto) && proto.getLoadState() == SoX3DProtoDeclaration::COMPLETE, "loadProto");
  SoNode * instance = context.createProto(proto);
  check(instance != NULL, "createProto");
  instance->ref();
  instance->unref();
  {
    Messages messages;
    SoX3DProtoDeclaration missing = context.getExternProtoDeclaration("Missing");
    check(!context.loadProto(missing) && missing.getLoadState() == SoX3DProtoDeclaration::FAILED, "loadProto without a file");
  }

  // Metadata.
  scene->addMeta("a", "1");
  scene->addMeta("a", "2");
  scene->setMeta("a", "3");
  scene->setMeta("b", "4");
  std::string all;
  for (int i = 0; i < scene->getNumMeta(); i++) all += std::string(scene->getMetaName(i).getString()) + scene->getMetaContent(i).getString() + " ";
  check(all == "a3 a2 b4 ", "setMeta: " + all);
  scene->removeMeta("a");
  check(scene->getNumMeta() == 1 && scene->getMetaName(0) == "b", "removeMeta");
  scene->unref();
}

void testBrowser()
{
  setTime(1000);
  std::vector<SoX3DBrowser::Event> events;
  std::string printed;
  SoX3DBrowser browser;
  browser.addBrowserListener([](SoX3DBrowser *, SoX3DBrowser::Event event, void * closure) {
    static_cast<std::vector<SoX3DBrowser::Event> *>(closure)->push_back(event);
  }, &events);
  browser.setPrintCallBack([](const SbString & text, void * closure) {
    *static_cast<std::string *>(closure) += text.getString();
  }, &printed);
  check(browser.getCurrentScene() == NULL && browser.getSceneGraph()->getNumChildren() == 1, "no scene");
  SoX3DScene * scene = SoX3DBrowser::createX3DFromString("DEF A Viewpoint { position 1 0 0 } DEF B Viewpoint { position 2 0 0 } "
                                                         "DEF C Viewpoint { position 3 0 0 } DEF T Transform { }");
  check(scene != NULL, "createX3DFromString");
  scene->ref();
  browser.replaceWorld(scene);
  check(browser.getCurrentScene() == scene && events.size() == 1 && events[0] == SoX3DBrowser::INITIALIZED, "replaceWorld");
  check(SoX3DBrowser::find(scene) == &browser, "find");
  processSensors();
  const auto bound = [&]() {
    processSensors();
    const SoX3DExecutionContext context = browser.getCurrentScene()->getExecutionContext();
    return std::string(context.getNodeName(browser.getCurrentScene()->getBoundViewpoint()).getString());
  };
  check(bound() == "A", "first viewpoint: " + bound());
  browser.nextViewpoint();
  check(bound() == "B", "nextViewpoint");
  browser.lastViewpoint();
  check(bound() == "C", "lastViewpoint");
  browser.nextViewpoint();
  check(bound() == "A", "nextViewpoint at the end");
  browser.previousViewpoint();
  check(bound() == "C", "previousViewpoint at the start");
  browser.firstViewpoint();
  check(bound() == "A", "firstViewpoint");
  check(browser.changeViewpoint("B") && bound() == "B" && !browser.changeViewpoint("T") && !browser.changeViewpoint("X"), "changeViewpoint");

  // All which is set has the same time.
  const SoX3DExecutionContext context = scene->getExecutionContext();
  SoX3DTransform * transform = static_cast<SoX3DTransform *>(context.getNamedNode("T"));
  SoSFVec3f value;
  value.setValue(1, 2, 3);
  browser.beginUpdate();
  check(context.getField(transform, "translation").setValue(value), "setValue");
  check(transform->translation.getValue() == SbVec3f(0, 0, 0) &&
        static_cast<const SoSFVec3f *>(context.getField(transform, "translation").getValue())->getValue() == SbVec3f(1, 2, 3), "beginUpdate");
  browser.endUpdate();
  check(transform->translation.getValue() == SbVec3f(1, 2, 3), "endUpdate");
  browser.endUpdate(); // has no effect

  // Files.
  Messages messages;
  SoMFString url;
  url.set1Value(0, "x3dmissing.x3dv");
  url.set1Value(1, "x3dbrowser.x3dv#W");
  events.clear();
  check(!browser.loadURL(url, SoMFString()) && events.size() == 2 && events[0] == SoX3DBrowser::URL_ERROR, "missing file");
  writeSound("x3dbrowser.x3dv", "#X3D V3.3 utf8\nPROFILE Immersive\nDEF V Viewpoint { } DEF W Viewpoint { }");
  events.clear();
  check(browser.loadURL(url, SoMFString()), "loadURL");
  remove("x3dbrowser.x3dv");
  check(browser.getCurrentScene() != scene && bound() == "W", "scene and viewpoint from loadURL");
  check(events.size() == 3 && events[1] == SoX3DBrowser::SHUTDOWN && events[2] == SoX3DBrowser::INITIALIZED, "events of loadURL");
  url.setNum(1);
  url.set1Value(0, "#V");
  check(browser.loadURL(url, SoMFString()) && bound() == "V", "only a viewpoint");
  browser.setLoadURLCallBack([](SoX3DBrowser *, const SoMFString & urls, const SoMFString & parameters, void * closure) -> SbBool {
    *static_cast<std::string *>(closure) = std::string(urls[0].getString()) + parameters[0].getString();
    return TRUE;
  }, &printed);
  SoMFString parameter;
  parameter.setValue("target=x");
  check(browser.loadURL(url, parameter) && printed == "#Vtarget=x", "setLoadURLCallBack");

  // What is supported.
  check(SoX3DBrowser::isProfileSupported("Interactive") && !SoX3DBrowser::isProfileSupported("Foo"), "isProfileSupported");
  check(SoX3DBrowser::isProfileSupported("MPEG4Interactive") && SoX3DBrowser::isProfileSupported("MedicalInterchange"), "names of profiles");
#ifdef HAVE_X3D_PHYSICS
  const SbBool physics = TRUE;
#else // !HAVE_X3D_PHYSICS
  const SbBool physics = FALSE;
#endif // !HAVE_X3D_PHYSICS
#ifdef HAVE_X3D_DIS
  const SbBool dis = TRUE;
#else // !HAVE_X3D_DIS
  const SbBool dis = FALSE;
#endif // !HAVE_X3D_DIS
  check(SoX3DBrowser::getComponentLevel("RigidBodyPhysics") == (physics ? 2 : 0), "level of RigidBodyPhysics");
  check(SoX3DBrowser::getComponentLevel("DIS") == (dis ? 2 : 0), "level of DIS");
  check(SoX3DBrowser::isProfileSupported("Full") == (physics && dis && SoX3DBrowser::isProfileSupported("Immersive")), "Full profile");
  check(SoX3DBrowser::getComponentLevel("Grouping") >= 2 && SoX3DBrowser::getComponentLevel("Foo") == 0, "getComponentLevel");
  check(!strcmp(SoX3DBrowser::getName().getString(), "Coin") && SoX3DBrowser::getVersion().getLength() > 0, "name");
  SoX3DScene * empty = SoX3DBrowser::createScene("Core");
  browser.replaceWorld(empty);
  check(browser.getCurrentScene() == empty && !strcmp(empty->getProfile().getString(), "Core"), "createScene");
  browser.replaceWorld(NULL);
  check(browser.getCurrentScene() == NULL, "no scene again");
  const char * const texts[][2] = {
    { "Group { }", "Immersive" }, { "PROFILE Interchange Group { }", "Interchange" }, { " # PROFILE Core\n#\n\n PROFILE Interactive Group { }", "Interactive" },
    { "# only a comment", "Immersive" }, { "#", "Immersive" }, { "", "Immersive" }
  };
  for (size_t i = 0; i < sizeof(texts) / sizeof(texts[0]); i++) {
    Messages messages;
    SoX3DScene * created = SoX3DBrowser::createX3DFromString(texts[i][0]);
    check(created && created->getProfile() == texts[i][1] && messages.warnings.empty(),
          std::string("createX3DFromString \"") + texts[i][0] + "\" " + messages.warnings + messages.errors);
    created->ref();
    created->unref();
  }
  scene->unref();
}

#ifdef HAVE_X3D_SCRIPTING
// All which failed in the scripts, as those do not depend on each other.
std::string scriptfailures;

// Runs a function of a script, which can use check() and the names in the scene.
void runScript(const std::string & what, const std::string & code, const std::string & scene = "", const std::string & fields = "",
               const std::string & after = "", const std::string & warning = "")
{
  Messages messages;
  std::string printed;
  SoX3DBrowser browser;
  browser.setPrintCallBack([](const SbString & text, void * closure) {
    *static_cast<std::string *>(closure) += text.getString();
  }, &printed);
  std::string escaped;
  for (size_t i = 0; i < code.length(); i++) {
    if (code[i] == '"' || code[i] == '\\') escaped += '\\';
    escaped += code[i];
  }
  const std::string text = "#X3D V3.3 utf8\nPROFILE Immersive\nMETA \"title\" \"test\"\n" + scene + " DEF SCRIPT Script { directOutput TRUE " + fields +
    " url \"ecmascript:"
    "function check(ok, what) { if (!ok) print('failed: ' + what + '; '); }"
    "function equal(a, b, what) { if (String(a) !== String(b)) print('failed: ' + what + ' ' + a + ' instead of ' + b + '; '); }"
    "function near(a, b, what) { [...b].forEach((x, i) => { if (!(Math.abs(a[i] - x) < 1e-5)) print('failed: ' + what + ' ' + a + '; '); }); }"
    "function fails(call, what) { try { call(); } catch (e) { return; } print('failed: no error ' + what + '; '); }"
    "function node(name) { return Browser.currentScene.getNamedNode(name); }\n" + escaped + "\" } " + after;
  SoX3DScene * made = readText(text);
  check(made != NULL, what + " is not read: " + messages.errors);
  browser.replaceWorld(made);
  made->unref();
  processSensors();
  for (int i = 1; i <= 2; i++) {
    setTime(1000 + i);
    processSensors();
  }
  browser.replaceWorld(NULL);
  if (printed != "ok") scriptfailures += what + ": " + printed + "\n";
  if (warning.empty() ? !messages.warnings.empty() : messages.warnings.find(warning) == std::string::npos) {
    scriptfailures += what + ": warnings: " + messages.warnings + "\n";
  }
}

void testEcmaScript()
{
  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  check(SoX3DScriptEngine::isSupported("ecmascript:") && SoX3DBrowser::isProfileSupported("Immersive") &&
        SoX3DBrowser::getComponentLevel("Scripting") == 1, "scripting is supported");

  runScript("vectors", R"JS(
function initialize() {
  const a = new SFVec3f(1, 2, 3), b = new SFVec3f(4, 5, 6);
  equal(a.add(b), '5 7 9', 'add'); equal(b.subtract(a), '3 3 3', 'subtract');
  equal(a.multiply(2), '2 4 6', 'multiply'); equal(a.multiple(2), '2 4 6', 'multiple'); equal(a.divide(2), '0.5 1 1.5', 'divide');
  equal(a.dot(b), 32, 'dot'); equal(a.cross(b), '-3 6 -3', 'cross'); equal(a.negate(), '-1 -2 -3', 'negate');
  equal(new SFVec3d(3, 4, 0).length(), 5, 'length'); near(new SFVec3f(3, 4, 0).normalize(), [0.6, 0.8, 0], 'normalize');
  equal(new SFVec3f(0, 0, 0).normalize(), '0 0 0', 'normalize zero');
  a.x = 7; a[1] = 8; equal(a, '7 8 3', 'set'); equal(a.z + a[0], 10, 'get');
  equal(new SFVec2f(), '0 0', 'default'); equal(new SFVec2d(0.1, 1e-7), '0.1 1e-7', 'double'); equal(new SFVec4f(1, 2, 3, 4).w, 4, 'w');
  check(a.equals(new SFVec3f(7, 8, 3)) && !a.equals(b) && !a.equals(null), 'equals'); check(a instanceof SFVec3f, 'instanceof');
  equal([...a].length, 3, 'iterator'); fails(() => a.add(1), 'type'); fails(() => { a.x = 'foo'; }, 'number');
  equal(a.getType() === X3DConstants.SFVec3f, true, 'getType');
  const c = new SFColor(0.1, 0.5, 0.9); equal(c, '0.1 0.5 0.9', 'color');
  c.setHSV(...[0, 1, 1]); equal(c, '1 0 0', 'red'); c.setHSV(1 / 3, 1, 0.5); near(c, [0, 0.5, 0], 'green'); c.setHSV(0.75, 0.5, 1);
  near(c, [0.75, 0.5, 1], 'violet'); near(c.getHSV(), [0.75, 0.5, 1], 'getHSV'); equal(new SFColor(0.2, 0.2, 0.2).getHSV()[1], 0, 'gray');
  equal(new SFColorRGBA(1, 0, 0, 0.5).a, 0.5, 'alpha');
  print('ok');
})JS");

  runScript("rotations", R"JS(
function initialize() {
  equal(new SFRotation(), '0 1 0 0', 'default'); equal(new SFRotation(new SFVec3f(1, 0, 0), 2), '1 0 0 2', 'axis');
  const z = new SFRotation(0, 0, 1, Math.PI / 2), x = new SFRotation(1, 0, 0, Math.PI / 2);
  near(z.multiVec(new SFVec3f(1, 0, 0)), [0, 1, 0], 'multiVec');
  near(new SFRotation(new SFVec3f(1, 0, 0), new SFVec3f(0, 5, 0)), [0, 0, 1, Math.PI / 2], 'between');
  near(new SFRotation(new SFVec3f(1, 0, 0), new SFVec3f(-1, 0, 0)).multiVec(new SFVec3f(1, 0, 0)), [-1, 0, 0], 'opposite');
  near(z.multiply(x).multiVec(new SFVec3f(1, 0, 0)), [0, 0, 1], 'multiply');
  near(z.inverse().multiVec(new SFVec3f(0, 1, 0)), [1, 0, 0], 'inverse');
  near(z.slerp(new SFRotation(0, 0, 1, 0), 0.5), [0, 0, 1, Math.PI / 4], 'slerp');
  equal(z.slerp(x, 1), x, 'slerp end'); equal(z.slerp(x, 0), z, 'slerp start');
  z.setAxis(new SFVec3f(0, 1, 0)); near(z, [0, 1, 0, Math.PI / 2], 'setAxis'); equal(z.getAxis(), '0 1 0', 'getAxis');
  // the same as in a scene
  const t = node('T'); t.rotation = z.multiply(x);
  near(t.rotation, z.multiply(x), 'rotation of a node');
  print('ok');
})JS", "DEF T Transform { }");

  runScript("matrices", R"JS(
function initialize() {
  const m = new X3DMatrix4(); equal(m, '1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1', 'identity');
  m.setTransform(new SFVec3f(1, 2, 3), new SFRotation(0, 0, 1, Math.PI / 2), new SFVec3f(2, 3, 4));
  near([m[3][0], m[3][1], m[3][2]], [1, 2, 3], 'translation'); near([+m[0], m[12], m[13]], [0, 1, 2], 'one index');
  near(m.multVecMatrix(new SFVec3f(1, 0, 0)), [1, 4, 3], 'multVecMatrix');
  near(m.inverse().multVecMatrix(m.multVecMatrix(new SFVec3f(5, 6, 7))), [5, 6, 7], 'inverse');
  near(m.transpose().multMatrixVec(new SFVec3f(1, 0, 0)), [1, 4, 3], 'transpose');
  const t = new SFVec3f(), r = new SFRotation(), s = new SFVec3f(); m.getTransform(t, r, s);
  near(t, [1, 2, 3], 'getTransform t'); near(r, [0, 0, 1, Math.PI / 2], 'getTransform r'); near(s, [2, 3, 4], 'getTransform s');
  m.getTransform(null, r);
  const move = new X3DMatrix4(); move.setTransform(new SFVec3f(1, 0, 0));
  near(move.multLeft(m).multVecMatrix(new SFVec3f(1, 0, 0)), [2, 4, 3], 'multLeft');
  near(move.multRight(m).multVecMatrix(new SFVec3f(1, 0, 0)), [1, 6, 3], 'multRight');
  m[1][2] = 9; m[15] = 2; equal(m[6] + m[3][3], 11, 'set'); fails(() => new X3DMatrix4(0).inverse().foo(), 'function');
  fails(() => new X3DMatrix3(1, 0, 0, 1, 0, 0).inverse(), 'singular');
  const n = new X3DMatrix3(); n.setTransform(new SFVec2f(1, 2), Math.PI / 2, new SFVec2f(2, 2));
  near(n.multVecMatrix(new SFVec2f(1, 0)), [1, 4], 'matrix3'); const angle = new SFVec3f(); n.getTransform(null, angle); near(angle, [0, 0, Math.PI / 2], 'angle');
  matrix[2][0] = 5; equal(matrix, '1 0 0 0 1 0 5 0 1', 'field'); matrices[1] = new X3DMatrix4(); equal(matrices.length, 2, 'list');
  print('ok');
})JS", "", "initializeOnly SFMatrix3f matrix 1 0 0 0 1 0 0 0 1 initializeOnly MFMatrix4d matrices [ ]");

  runScript("lists", R"JS(
function initialize() {
  const a = new MFFloat(1, 2, 3); a[5] = 0.5; equal(a.length, 6, 'length'); equal(a, '[ 1, 2, 3, 0, 0, 0.5 ]', 'toString');
  a.length = 2; equal(a, '[ 1, 2 ]', 'shorter'); equal(a[7], undefined, 'missing'); check(!(7 in a) && 1 in a, 'in');
  equal(new MFVec3f([new SFVec3f(1, 2, 3), new SFVec3f()])[1], '0 0 0', 'array');
  const s = new MFString('a"b', 'c'); s.push('d'); equal(s, '[ "a\\"b", "c", "d" ]', 'strings'); equal(s.indexOf('d'), 2, 'indexOf');
  equal(s.map((x) => x + x)[1], 'cc', 'map'); let text = ''; for (const x of s) text += x; equal(text, 'a"bcd', 'for of');
  let keys = ''; for (const i in a) keys += i; equal(keys, '01', 'for in');
  // values are references
  points[1].x = 9; equal(points, '[ 1 2 3, 9 5 6 ]', 'element'); const p = points; p[2] = new SFVec3f(7, 7, 7); equal(points.length, 3, 'reference');
  const copy = new MFVec3f(...points); copy[0].x = 100; equal(points[0].x, 1, 'copy');
  points = [new SFVec3f(1, 1, 1)]; equal(p.length, 1, 'assigned'); points[2] = [4, 4, 4]; equal(points, '[ 1 1 1, 0 0 0, 4 4 4 ]', 'gap');
  points.reverse(); equal(points[0], '4 4 4', 'reverse'); vec.y = 5; equal(vec, '0 5 0', 'part'); vec = new SFVec3f(1, 2, 3); equal(vec.z, 3, 'whole');
  image = new SFImage(2, 1, 3, new MFInt32(0xff0000, 0x00ff00)); equal(image, '2 1 3 0xff0000 0xff00', 'image');
  image.array[1] = 0xff; equal(image.array[1], 255, 'pixel'); equal(image.comp + image.width + image.height, 6, 'size');
  flags = [true, 0]; equal(flags, '[ TRUE, FALSE ]', 'bool'); number = 2.7; equal(number, 2, 'int'); time = 12.5; equal(time, 12.5, 'time');
  fails(() => { points[0] = 5; }, 'element type'); fails(() => { points[1e9] = vec; }, 'too long'); fails(() => { points.length = -1; }, 'length');
  fails(() => { image = new SFImage(1e6, 1, 1); }, 'image size');
  print('ok');
})JS", "", "initializeOnly MFVec3f points [ 1 2 3, 4 5 6 ] initializeOnly SFVec3f vec 0 0 0 initializeOnly SFImage image 0 0 0 "
     "initializeOnly MFBool flags [ ] initializeOnly SFInt32 number 0 initializeOnly SFTime time 0");

  runScript("events", R"JS(
let log = '';
function initialize() { log += 'init '; }
function set_speed(value, time) { log += 'speed ' + value + ' ' + (time > 1000) + ' '; check(this === Browser.currentScene.getNamedNode('SCRIPT'), 'this'); }
function on(value, time) { log += 'on ' + value + ' '; out = 3; out = 4; equal(out, 4, 'own output'); out_changed = 5; speed = speed + 1; }
function go() { node('B').set_boolean = true; node('S').set_fraction = 0.5; }
function eventsProcessed() { log += 'done '; }
function count(value) { log += 'count ' + value + ' '; }
let started = false;
function prepareEvents(time) { if (!started) { started = true; go(); } }
function shutdown() { equal(log, 'init on true count 5 speed 2 true done ', 'log'); equal(speed, 3, 'speed'); print('ok'); }
)JS", "DEF B BooleanFilter { } DEF S ScalarInterpolator { key [ 0 1 ] keyValue [ 1 3 ] }",
    "inputOutput SFFloat speed 0 inputOnly SFBool on inputOnly SFInt32 count outputOnly SFInt32 out",
    "ROUTE B.inputTrue TO SCRIPT.on ROUTE S.value_changed TO SCRIPT.set_speed ROUTE SCRIPT.out TO SCRIPT.count");

  runScript("scene", R"JS(
function initialize() {
  const scene = Browser.currentScene, t = scene.getNamedNode('T');
  equal(scene.specificationVersion, '3.3', 'version'); equal(scene.encoding, 'VRML', 'encoding'); equal(scene.profile.name, 'Immersive', 'profile');
  equal(scene.getMetaData('title'), 'test', 'meta'); scene.setMetaData('a', 'b'); equal(scene.getMetaData().length, 2, 'all meta');
  scene.setMetaData('a', null); equal(scene.getMetaData('a'), null, 'removed meta');
  check(t === scene.getNamedNode('T') && t === n && t.equals(n), 'same node'); equal(t.getNodeName(), 'Transform', 'getNodeName');
  check(t.getNodeType().includes(X3DConstants.X3DGroupingNode) && !t.getNodeType().includes(X3DConstants.X3DLightNode), 'getNodeType');
  const def = t.getFieldDefinitions().find((x) => x.name === 'translation');
  check(def.accessType === X3DConstants.inputOutput && def.dataType === X3DConstants.SFVec3f, 'getFieldDefinitions');
  t.translation.x = 5; t.scale = new SFVec3f(2, 2, 2); equal(t.translation, '5 0 0', 'part of a field'); equal(t.foo, undefined, 'missing field');
  fails(() => { t.foo = 1; }, 'missing field'); fails(() => { t.scale = 1; }, 'type of a field'); fails(() => scene.getNamedNode('X'), 'missing node');
  const box = scene.createNode('Box'), shape = scene.createNode('Shape'); box.size = [1, 2, 3]; shape.geometry = box;
  t.children[0] = shape; t.children.push(scene.createNode('Group')); equal(t.children.length, 2, 'children'); check(t.children[0].geometry === box, 'child');
  equal(shape.geometry.size.y, 2, 'size'); shape.geometry = null; equal(shape.geometry, null, 'no node'); fails(() => scene.createNode('Foo'), 'type');
  t.addChildren = new MFNode(scene.createNode('Inline'));
  const r = scene.addRoute(t, 'translation_changed', t, 'set_center'); equal(scene.routes.length, 1, 'routes');
  check(r.sourceNode === t && r.destinationField === 'set_center', 'route'); fails(() => scene.addRoute(t, 'translation', t, 'visible'), 'wrong route');
  scene.deleteRoute(r); equal(scene.routes.length, 0, 'deleteRoute'); fails(() => scene.deleteRoute(r), 'deleted route');
  scene.updateNamedNode('NEW', box); check(node('NEW') === box, 'updateNamedNode'); scene.removeNamedNode('NEW'); fails(() => node('NEW'), 'removed name');
  scene.updateExportedNode('E', box); check(scene.getExportedNode('E') === box, 'exported');
  equal(scene.rootNodes.length, 2, 'rootNodes'); scene.addRootNode(shape); check(scene.rootNodes[2] === shape, 'addRootNode');
  scene.rootNodes.length = 2; equal(scene.rootNodes.length, 2, 'shorter rootNodes'); n = null; equal(n, null, 'NULL');
  const name = Browser.name, parts = Browser.supportedComponents; equal(name, 'Coin', 'name'); check(parts.some((x) => x.name === 'Grouping' && x.level >= 2), 'components');
  equal(Browser.getProfile('Immersive').name, 'Immersive', 'getProfile'); fails(() => Browser.getProfile('X'), 'profile');
  Browser.description = 'text'; equal(Browser.description, 'text', 'description'); equal(typeof Browser.currentSpeed, 'number', 'speed');
}
function prepareEvents() { if (!this.done) { equal(node('T').children.length, 3, 'addChildren'); equal(node('T').center, '0 0 0', 'no route'); this.done = 1; } }
let count = 0; function eventsProcessed() { } function shutdown() { print('ok'); }
)JS", "DEF T Transform { }", "initializeOnly SFNode n USE T inputOnly SFBool x initializeOnly SFInt32 done 0");

  const std::string prototypes = "PROTO P [ inputOutput SFFloat a 3 inputOnly SFBool b ] { Transform { rotation 0 0 1 0 } } "
    "EXTERNPROTO E [ ] [ \"x3dnone.x3dv#E\" ] DEF I P { a 4 } ";
  runScript("prototypes", R"JS(
function initialize() {
  const scene = Browser.currentScene, i = node('I');
  equal(i.getNodeName(), 'P', 'name'); equal(i.a, 4, 'field'); i.a = 5; equal(i.a, 5, 'set'); equal(i.rotation, undefined, 'inside');
  check(i.getNodeType().includes(X3DConstants.X3DProtoInstance), 'type'); equal(i.getFieldDefinitions().length, 2, 'fields');
  equal(scene.protos.length + scene.externprotos.length, 2, 'declarations'); const p = scene.getProtoDeclaration('P');
  equal(p.name + p.fields.length + p.fields[0].name + p.isExternProto, 'P2afalse', 'declaration');
  const made = p.newInstance(), other = scene.createProto('P'); equal(made.a + other.a, 6, 'instances'); check(made !== other, 'different');
  scene.updateProtoDeclaration('Q', p); equal(scene.createProto('Q').getNodeName(), 'Q', 'another name'); scene.removeProtoDeclaration('Q');
  fails(() => scene.createProto('Q'), 'removed'); const e = scene.getExternProtoDeclaration('E');
  equal(e.urls[0], 'x3dnone.x3dv#E', 'urls'); equal(e.loadState, X3DConstants.NOT_STARTED_STATE, 'loadState');
  e.loadNow(); equal(e.loadState, X3DConstants.FAILED_STATE, 'failed');
  print('ok');
})JS", prototypes, "", "", "The prototype E could not be found");

  runScript("writing", R"JS(
function initialize() {
  const first = node('T'), text = first.toVRMLString(), scene = Browser.createX3DFromString(text), t = scene.rootNodes[0];
  equal(t.toVRMLString(), text, 'the same again'); equal(t.translation, '1 2 0.1', 'value'); equal(t.children.length, 3, 'children');
  check(t.children[0].appearance === t.children[1].appearance, 'USE'); equal(t.children[2].geometry.string, '[ "a\\"b", "<c>" ]', 'strings');
  check(!text.includes('scale') && text.includes('DEF T Transform'), 'defaults');
  const xml = first.toXMLString(), start = '<X3D version="3.3" profile="Immersive"><Scene>', other = Browser.createX3DFromString(start + xml + '</Scene></X3D>');
  equal(other.rootNodes[0].toVRMLString(), text, 'XML'); equal(other.encoding, 'XML', 'encoding');
  print('ok');
})JS", "DEF T Transform { translation 1 2 0.1 children [ Shape { appearance DEF A Appearance { material Material { diffuseColor 1 0.2 0 } } "
       "geometry IndexedFaceSet { solid FALSE coordIndex [ 0 1 2 -1 ] coord Coordinate { point [ 0 0 0, 1 0 0, 0 1 0 ] } } } "
       "Shape { appearance USE A geometry Sphere { radius 2 } } Shape { geometry Text { string [ \"a\\\"b\" \"<c>\" ] } } ] }");

  runScript("callbacks", R"JS(
let log = '';
function initialize() {
  const t = node('T'); const call = (value, time) => { log += 'field ' + value + ' ' + (time > 0) + ' '; };
  t.translation.addFieldCallback(call); t.translation = new SFVec3f(1, 0, 0);
  t.scale.addFieldCallback(call); t.scale.removeFieldCallback(call); t.scale = new SFVec3f(2, 2, 2);
  Browser.addBrowserListener('listener'); Browser.createX3DFromURL(new MFString('x3dnone.x3dv'), 'loaded', { loaded(scene) { log += 'loaded ' + scene + ' '; } });
  Promise.resolve(1).then(() => { log += 'promise '; });
}
function listener(event) {
  if (event === X3DConstants.URL_ERROR) log += 'error ';
  if (event === X3DConstants.SHUTDOWN_EVENT) { equal(log, 'promise field 1 0 0 true error loaded null ', 'log'); print('ok'); }
}
)JS", "DEF T Transform { }", "", "", "x3dnone.x3dv");

  runScript("another world", R"JS(
function initialize() {
  const scene = Browser.createScene(Browser.getProfile('Interactive'), Browser.getComponent('Grouping', 2));
  scene.rootNodes = [scene.createNode('Group')]; equal(scene.components[0].name, 'Grouping', 'component'); equal(scene.encoding, 'SCRIPTED', 'encoding');
  const next = Browser.createX3DFromString('Script { url [ "ecmascript: function initialize() { print(\\"ok\\"); }" ] }');
  Browser.replaceWorld(scene); Browser.replaceWorld(next); print('');
}
)JS");

  // What is wrong in a script does not stop others or the application.
  runScript("syntax", "function (", "Script { url \"ecmascript: function initialize() { print('ok'); }\" }", "", "", "SyntaxError");
  runScript("exception", "function initialize() { print('ok'); undefined.foo; }", "", "", "", "TypeError");
  runScript("no loadURL", "function initialize() { fails(() => Browser.loadURL(new MFString('x3dnone.x3dv'), null), 'file'); print('ok'); }",
            "", "", "", "x3dnone.x3dv");
  const SoX3DDB::Limits limits = SoX3DDB::getLimits();
  SoX3DDB::Limits small = limits;
  small.scripttime = 0.2;
  small.scriptmemory = 8 << 20;
  SoX3DDB::setLimits(small);
  runScript("endless loop", "function initialize() { print('ok'); try { for (;;) { } } catch (e) { } finally { print('not'); } } function prepareEvents() { print('no'); }",
            "", "", "", "has been stopped");
  runScript("recursion", "function f() { return f() + 1; } function initialize() { print('ok'); f(); }", "", "", "", "RangeError");
  runScript("memory", "function initialize() { print('ok'); const all = []; for (;;) all.push(new Array(1000).fill(1)); }", "", "", "", "memory");
  SoX3DDB::setLimits(limits);

  // Files.
  writeSound("x3dscript.js", "\xef\xbb\xbf" "function initialize() { print('ok'); }");
  {
    std::string printed;
    SoX3DBrowser browser;
    browser.setPrintCallBack([](const SbString & text, void * closure) {
      *static_cast<std::string *>(closure) += text.getString();
    }, &printed);
    browser.replaceWorld(SoX3DBrowser::createX3DFromString("Script { url [ \"x3dmissing.js\" \"x3dscript.js\" ] }"));
    processSensors();
    check(printed == "ok", "script in a file: " + printed);
  }
  check(scriptfailures.empty(), scriptfailures);
  remove("x3dscript.js");
}
#endif // HAVE_X3D_SCRIPTING

#ifdef HAVE_X3D_JAVA
// Reads a scene with a script in Java, shows it for some frames, and returns what it prints.
class JavaScene {
public:
  JavaScene(const std::string & nodes, const std::string & type, const std::string & fields, const std::string & after = "") {
    static const SbBool found = coin_getenv("COIN_X3D_JAR") || coin_setenv("COIN_X3D_JAR", COIN_X3D_TEST_JAR, TRUE);
    check(found, "COIN_X3D_JAR");
    SoDB::setRealTimeInterval(SbTime::zero());
    setTime(1000);
    this->browser.setPrintCallBack([](const SbString & text, void * closure) {
      *static_cast<std::string *>(closure) += text.getString();
    }, &this->printed);
    SoX3DScene * made = readText("#X3D V3.3 utf8\nPROFILE Immersive\nCOMPONENT Scripting:1\nMETA \"title\" \"test\"\n" + nodes +
                                 " DEF SCRIPT Script { directOutput TRUE " + fields + " url [ " + getURL(type) + " ] } " + after);
    check(made != NULL, type + " is not read: " + this->messages.errors);
    this->browser.replaceWorld(made);
    made->unref();
    processSensors();
  }
  static std::string getURL(const std::string & type) { return "\"" COIN_X3D_TEST_CLASSES "/" + type + ".class\""; }
  void frame(const double time) {
    setTime(time);
    processSensors();
  }
  SoNode * getNode(const char * name) {
    SoNode * node = this->browser.getCurrentScene()->getExecutionContext().getNamedNode(name);
    check(node != NULL, std::string("no node ") + name);
    return node;
  }
  std::string takeText() {
    std::string text;
    text.swap(this->printed);
    return text;
  }
  Messages messages;
  std::string printed;
  SoX3DBrowser browser;
};

const char JAVA_LABEL[] = "PROTO Label [ inputOutput SFFloat size 2 ] { Text { maxExtent IS size } } ";

// The classes print "ok", or what failed.
void runJava(const std::string & type, const std::string & nodes = "", const std::string & fields = "", const std::string & warning = "")
{
  JavaScene scene(nodes, type, fields);
  scene.frame(1001);
  const std::string text = scene.takeText();
  scene.browser.replaceWorld(NULL);
  check(text == "ok", type + ": " + text + "\n" + scene.messages.warnings);
  std::string & warnings = scene.messages.warnings;
  if (!warning.empty()) {
    const size_t pos = warnings.find(warning);
    check(pos != std::string::npos, type + " has no warning " + warning);
    warnings.erase(0, warnings.find('\n', pos) + 1);
  }
  check(warnings.empty(), type + ": " + warnings);
}

void testJava()
{
  // An application must allow it.
  const std::string script = JavaScene::getURL("inpackage/InPackage");
  {
    JavaScene scene("", "inpackage/InPackage", "");
    check(scene.printed.empty() && scene.messages.warnings.find("SoX3DDB::setJavaCallback()") != std::string::npos,
          "Java is not allowed: " + scene.printed + scene.messages.warnings);
  }
  std::string asked;
  SoX3DDB::setJavaCallback([](const SbString & filename, void * closure) -> SbBool {
    *static_cast<std::string *>(closure) += filename.getString();
    return strstr(filename.getString(), "NoScript") == NULL;
  }, &asked);
  check(!SoX3DDB::isJavaAllowed("NoScript.class") && SoX3DDB::isJavaAllowed("a"), "isJavaAllowed");
  asked.clear();
  runJava("inpackage/InPackage");
  check(asked == COIN_X3D_TEST_CLASSES "/inpackage/InPackage.class", "the callback gets " + asked);

  std::string fields;
  const char * const types[] = {
    "Bool", "FALSE", "Int32", "0", "Float", "0", "Double", "0", "Time", "0", "String", "\"\"", "Node", "NULL", "Image", "0 0 0",
    "Color", "0 0 0", "ColorRGBA", "0 0 0 0", "Rotation", "0 0 1 0", "Vec2f", "0 0", "Vec3f", "0 0 0", "Vec4f", "0 0 0 0",
    "Vec2d", "0 0", "Vec3d", "0 0 0", "Vec4d", "0 0 0 0", "Matrix3f", "1 0 0 0 1 0 0 0 1", "Matrix4f", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1",
    "Matrix3d", "1 0 0 0 1 0 0 0 1", "Matrix4d", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"
  };
  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i += 2) {
    const std::string name = types[i];
    fields += "initializeOnly SF" + name + " SF" + name + " " + types[i + 1] + " initializeOnly MF" + name + " MF" + name + " [ ] ";
  }
  runJava("Values", "", fields);
  runJava("Nodes", std::string(JAVA_LABEL) + "DEF SHAPE Shape { appearance Appearance { material DEF MATERIAL Material { diffuseColor 1 0 0 } } "
          "geometry Box { } } DEF SOURCE Transform { } DEF TARGET Transform { } DEF GROUP Group { children Shape { } } "
          "ROUTE SOURCE.translation_changed TO TARGET.set_translation");
  runJava("Scenes", std::string(JAVA_LABEL) + "EXTERNPROTO Missing [ inputOutput SFFloat x ] \"missing.x3dv\" DEF A Transform { } DEF B Transform { }",
          "", "Could not read the file \"missing.x3dv\"");

  std::string names;
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) names += std::string(" \"") + SoX3DTypeInfo::getNode(i)->name + "\"";
  runJava("AllNodes", "", "initializeOnly MFString names [" + names + " ]", "GeoOrigin is not allowed in X3D 3.3");

  SbMatrix matrix;
  matrix.setTransform(SbVec3f(1, -2, 5), SbRotation(SbVec3f(0, 0.6f, 0.8f), 1.2f), SbVec3f(1, 2, 3), SbRotation(SbVec3f(1, 0, 0), 0.2f), SbVec3f(4, 5, 6));
  std::string values;
  for (int i = 0; i < 16; i++) {
    char text[40];
    snprintf(text, sizeof(text), "%.9g ", matrix[i / 4][i % 4]);
    values += text;
  }
  runJava("Matrices", "", "initializeOnly SFVec3f translation 1 -2 5 initializeOnly SFRotation rotation 0 0.6 0.8 1.2 initializeOnly SFVec3f scale 1 2 3 "
          "initializeOnly SFRotation orientation 1 0 0 0.2 initializeOnly SFVec3f center 4 5 6 initializeOnly SFMatrix4f expected " + values +
          "initializeOnly SFVec3f t 0 0 0 initializeOnly SFRotation r 0 0 1 0 initializeOnly SFVec3f s 0 0 0 "
          "initializeOnly SFVec2f translation2 7 8 initializeOnly SFVec3f angle 0 0 0.5 initializeOnly SFVec2f scale2 2 3 "
          "initializeOnly SFVec2f t2 0 0 initializeOnly SFVec3f r2 0 0 0 initializeOnly SFVec2f s2 0 0");
  SoX3DDB::setJavaCallback(NULL, NULL);
}

void allowJava(const SbBool on)
{
  SoX3DDB::setJavaCallback(on ? [](const SbString &, void *) -> SbBool { return TRUE; } : static_cast<SoX3DDB::JavaCB *>(NULL), NULL);
}

// The same as in the examples of ISO/IEC 19777-2.
void testJavaExamples()
{
  allowJava(TRUE);
  {
    JavaScene scene("DEF MAT Material { diffuseColor 0 0 1 } DEF TS TouchSensor { }", "Touched",
                    "inputOnly SFBool isOver outputOnly SFColor diffuseColor_changed", "ROUTE SCRIPT.diffuseColor_changed TO MAT.set_diffuseColor");
    const SoX3DMaterial * material = static_cast<SoX3DMaterial *>(scene.getNode("MAT"));
    SoX3DScript * script = static_cast<SoX3DScript *>(scene.getNode("SCRIPT"));
    for (int i = 0; i < 2; i++) {
      static_cast<SoSFBool *>(script->getField("isOver"))->setValue(i == 0);
      scene.frame(1001 + i);
      check(material->diffuseColor.getValue() == (i == 0 ? SbColor(1, 0, 0) : SbColor(0, 0, 1)), "color of the touched object " + scene.messages.warnings);
    }
  }
  {
    JavaScene scene("DEF HOLDER Transform { }", "Created", "outputOnly MFNode children", "ROUTE SCRIPT.children TO HOLDER.children");
    scene.frame(1001);
    const SoX3DTransform * holder = static_cast<SoX3DTransform *>(scene.getNode("HOLDER"));
    const SoX3DExecutionContext context = scene.browser.getCurrentScene()->getExecutionContext();
    check(holder->children.getNum() == 1 && holder->children[0]->isOfType(SoX3DShape::getClassTypeId()), "createX3DFromString " + scene.messages.warnings);
    const SoNode * last = context.getRootNode(context.getNumRootNodes() - 1);
    check(last->isOfType(SoX3DShape::getClassTypeId()) &&
          static_cast<const SoX3DShape *>(last)->geometry.getValue()->isOfType(SoX3DBox::getClassTypeId()), "createNode");
  }
  {
    JavaScene scene("", "Frames", "");
    (void) scene.takeText();
    for (int i = 0; i < 3; i++) scene.frame(1001 + i);
    check(scene.printed == "frame frame frame ", "prepareEvents: " + scene.printed + scene.messages.warnings);
  }
  {
    JavaScene scene("", "Routed", "inputOnly SFTime touchTime");
    scene.frame(1001);
    const SoX3DGroup * group = static_cast<SoX3DGroup *>(scene.getNode("GROUP"));
    check(group->children.getNum() == 2 && scene.browser.getCurrentScene()->getExecutionContext().getNumRoutes() == 1, "addChild and addRoute");
    static_cast<SoX3DTouchSensor *>(group->children[1])->touchTime.setValue(5.0);
    scene.frame(1002);
    check(scene.printed == "touched", "event of the added route: " + scene.printed + scene.messages.warnings);
  }
  {
    JavaScene scene(JAVA_LABEL, "Instanced", "");
    const SoX3DExecutionContext context = scene.browser.getCurrentScene()->getExecutionContext();
    const SoX3DShape * shape = static_cast<SoX3DShape *>(context.getRootNode(context.getNumRootNodes() - 1));
    check(shape->isOfType(SoX3DShape::getClassTypeId()) && !strcmp(context.getNodeTypeName(shape->geometry.getValue()).getString(), "Label"),
          "instance of the prototype " + scene.messages.warnings);
  }
  allowJava(FALSE);
}

void testJavaEvents()
{
  allowJava(TRUE);
  {
    JavaScene scene("DEF OTHER Transform { }", "Events", "inputOnly SFInt32 input inputOutput SFInt32 both 0 outputOnly SFInt32 output initializeOnly SFInt32 fixed 0");
    SoX3DScript * script = static_cast<SoX3DScript *>(scene.getNode("SCRIPT"));
    SoX3DTransform * other = static_cast<SoX3DTransform *>(scene.getNode("OTHER"));
    SoSFInt32 * input = static_cast<SoSFInt32 *>(script->getField("input")), * both = static_cast<SoSFInt32 *>(script->getField("both"));
    const auto expect = [&](const std::string & expected, const std::string & what) {
      const std::string text = scene.takeText();
      check(text == expected, what + ": \"" + text + "\" instead of \"" + expected + "\"\n" + scene.messages.warnings);
    };
    expect("initialize ", "initialize");
    scene.frame(1001);
    expect("prepareEvents ", "first frame");
    input->setValue(2);
    scene.frame(1002);
    expect("input=2 processed ", "input");
    check(static_cast<SoSFInt32 *>(script->getField("output"))->getValue() == 4, "output");
    both->setValue(7);
    scene.frame(1003);
    expect("both=7 processed ", "both");
    check(both->getValue() == 107, "value set in the event");
    other->translation.setValue(5, 0, 0);
    scene.frame(1004);
    expect("other=5.0extra ", "field of another node");
    input->setValue(3);
    scene.frame(1005);
    expect("input=3 processed ", "input again");
    other->translation.setValue(6, 0, 0);
    scene.frame(1006);
    expect("", "listener which was removed");
    check(scene.messages.warnings.empty(), "warnings of events: " + scene.messages.warnings);
    input->setValue(4);
    scene.frame(1007);
    expect("input=4 processed ", "an exception");
    check(scene.messages.warnings.find("on purpose") != std::string::npos && scene.messages.warnings.find("Events.java") != std::string::npos,
          "warning of an exception: " + scene.messages.warnings);
    scene.browser.replaceWorld(NULL);
    processSensors();
    const std::string text = scene.takeText();
    check(text.find("shutdown\n") != std::string::npos, "shutdown: " + text);
  }
  {
    JavaScene scene("", "Listener", "inputOnly SFBool go");
    static_cast<SoSFBool *>(static_cast<SoX3DScript *>(scene.getNode("SCRIPT"))->getField("go"))->setValue(TRUE);
    scene.frame(1001);
    scene.frame(1002);
    check(scene.printed == "replaced" && scene.messages.warnings.empty(), "replaceWorld: " + scene.printed + scene.messages.warnings);
    (void) scene.getNode("REPLACED");
  }
  for (int i = 0; i < 2; i++) {
    SoNodeSensor sensor;
    int destroyed = 0;
    sensor.setDeleteCallback([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &destroyed);
    {
      JavaScene scene("DEF PARENT Transform { children", "Keeping", "", "}");
      sensor.attach(scene.getNode("PARENT"));
      scene.frame(1001);
      check(scene.printed == "ok" && destroyed == 0, "nodes which Java keeps: " + scene.printed + scene.messages.warnings);
      scene.browser.replaceWorld(NULL);
      processSensors();
    }
    check(destroyed == 1, "the node is not destroyed as Java has it");
  }
  // The next URL is used if a class can not be.
  const std::string next = "\" \"" COIN_X3D_TEST_CLASSES "/inpackage/InPackage";
  const struct { const char * type; const char * warning; } wrong[] = {
    { "Failing", "NullPointerException" }, { "NoScript", "does not implement" }, { "Check", "must be public" }, { "Missing", "" }
  };
  for (size_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); i++) {
    JavaScene scene("", std::string(wrong[i].type) + ".class" + next, "");
    check(scene.printed == "ok" && scene.messages.warnings.find(wrong[i].warning) != std::string::npos,
          std::string(wrong[i].type) + ": " + scene.printed + " " + scene.messages.warnings);
  }
  allowJava(FALSE);
}
#endif // HAVE_X3D_JAVA

// A movie of 5 seconds with one pixel, whose red is 10 times the frame.
int numdecoders;
class TestDecoder : public SoX3DMovieDecoder {
public:
  TestDecoder(void) : frame(-1) { numdecoders++; }
  ~TestDecoder() { numdecoders--; }
  double getDuration(void) override { return 5.0; }
  SbBool getFrame(const double time, SbImage & image) override {
    const int number = std::min(int(time * 4), 19);
    if (number == this->frame) return FALSE;
    this->frame = number;
    const unsigned char color[] = { static_cast<unsigned char>(number * 10), 0, 255 };
    image.setValue(SbVec2s(1, 1), 3, color);
    return TRUE;
  }
  SbBool getAudio(SoX3DAudioData & audio) override {
    const std::vector<int16_t> samples(500);
    audio.setValue(1, 100, 500, &samples[0]);
    return TRUE;
  }
private:
  int frame;
};

SoX3DMovieDecoder * makeDecoder(const SbString & filename, void *)
{
  return strstr(filename.getString(), "x3dtest.mpg") ? new TestDecoder : NULL;
}

void testMovie()
{
  writeSound("x3dtest.mpg", "?");
  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  const auto frame = [](SoX3DMovieTexture * movie) {
    SbVec2s size;
    int nc;
    const unsigned char * data = movie->getImage().getValue(size, nc);
    return data && nc == 3 ? data[0] / 10 : -1;
  };
  {
    Messages messages;
    User user("Shape { appearance Appearance { texture MovieTexture { url \"x3dtest.mpg\" } } }");
    processSensors();
    check(messages.warnings.find("Could not read the file \"x3dtest.mpg\"") != std::string::npos, "no decoder: " + messages.warnings);
  }
  SoX3DMovieTexture::setDecoderCallBack(makeDecoder, NULL);
  {
    User user("Shape { appearance Appearance { texture DEF M MovieTexture { url \"x3dtest.mpg\" } } geometry Box { } }"
              " Sound { source USE M }");
    SoX3DMovieTexture * movie = user.get<SoX3DMovieTexture>("M");
    Events events;
    Recorder<SoSFTime> r1(events, movie->duration_changed, "duration");
    Recorder<SoSFBool> r2(events, movie->isActive, "active");
    processSensors();
    check(events.text == "duration=5" && frame(movie) == 0, "first frame: " + events.text);
    check(movie->getAudio().getNumFrames() == 500, "sound of the movie");
    movie->startTime = SbTime(1001.0);
    setTime(1002.1);
    check(frame(movie) == 4 && movie->isActive.getValue(), "playing");
    movie->speed = 3; // is ignored
    check(movie->speed.getValue() == 1, "speed can not be changed while active");

    SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
    renderer.setComponents(SoOffscreenRenderer::RGB);
    SoSeparator * root = new SoSeparator;
    root->ref();
    SoOrthographicCamera * camera = new SoOrthographicCamera;
    camera->position.setValue(0, 0, 5);
    camera->height = 1;
    root->addChild(camera);
    root->addChild(user.scene);
    const SbBool rendered = renderer.render(root);
    if (rendered) {
      const SbVec3f before = pixel(renderer, 50, 50);
      setTime(1005);
      check(renderer.render(root), "render");
      const SbVec3f after = pixel(renderer, 50, 50);
      check(before[2] > 0.9f && std::fabs(before[0] - 40 / 255.0f) < 0.02f &&
            std::fabs(after[0] - 160 / 255.0f) < 0.02f, "rendered frames: " + eventText(before) + " " + eventText(after));
    }
    root->unref();
    setTime(1007);
    check(!movie->isActive.getValue() && frame(movie) == 19, "the last frame stays");

    // Backwards.
    movie->speed = -2;
    movie->startTime = SbTime(1010.0);
    setTime(1011);
    check(frame(movie) == 12, "backwards: " + std::to_string(frame(movie)));
    setTime(1013);
    check(!movie->isActive.getValue() && frame(movie) == 0, "backwards to the first frame");
    movie->speed = 0;
    movie->startTime = SbTime(1014.0);
    setTime(1015);
    check(!movie->isActive.getValue() && frame(movie) == 0, "speed 0");
    movie->url.setValue("");
    processSensors();
    check(movie->getDuration() == -1 && numdecoders <= 1, "no file");
  }
  {
    User user("Shape { appearance Appearance { texture DEF M MovieTexture { speed -1 url \"x3dtest.mpg\" } } }");
    processSensors();
    check(frame(user.get<SoX3DMovieTexture>("M")) == 19, "starts with the last frame if it is backwards");
  }
  check(numdecoders == 0, "decoders are deleted");
  SoX3DMovieTexture::setDecoderCallBack(NULL, NULL);
  remove("x3dtest.mpg");
}

// *************************************************************************
// Writing, the binary encoding and the conversion

const SoX3DWriteAction::Encoding encodings[] = { SoX3DWriteAction::XML, SoX3DWriteAction::CLASSIC, SoX3DWriteAction::BINARY };

SoX3DScene * readBytes(const std::string & data)
{
  SoInput in;
  in.setBuffer(const_cast<char *>(data.data()), data.size());
  SoX3DScene * scene = SoX3DDB::readAll(&in);
  if (scene) scene->ref();
  return scene;
}

// Writes the scene in all encodings, and reads it again.
void checkWritten(SoX3DScene * scene, const std::string & what)
{
  for (int i = 0; i < 3; i++) {
    const std::string label = what + ", encoding " + std::to_string(i) + ": ";
    Messages messages;
    const std::string data = writeX3D(scene, encodings[i]);
    SoX3DScene * copy = readBytes(data);
    check(copy != NULL, label + messages.errors);
    check(messages.errors.empty() && messages.warnings.empty(), label + messages.errors + messages.warnings);
    try { compareScenes(scene, copy); }
    catch (const std::exception & e) { throw std::runtime_error(label + e.what() + "\n" + (i < 2 ? data : "")); }
    check(writeX3D(copy, encodings[i]) == data, label + "the same is written again");
    copy->unref();
  }
}

// Returns the first node of a type, which can also be in a field.
SoNode * findNode(SoNode * node, SoType type)
{
  if (!node || node->isOfType(type)) return node;
  std::vector<SoNode *> nodes;
  if (node->isOfType(SoX3DScene::getClassTypeId())) {
    for (int i = 0; i < static_cast<SoGroup *>(node)->getNumChildren(); i++) nodes.push_back(static_cast<SoGroup *>(node)->getChild(i));
  }
  SoFieldList fields;
  const int num = node->getFields(fields);
  for (int i = 0; i < num; i++) {
    if (fields[i]->isOfType(SoSFNode::getClassTypeId())) nodes.push_back(static_cast<SoSFNode *>(fields[i])->getValue());
    else if (fields[i]->isOfType(SoMFNode::getClassTypeId())) {
      const SoMFNode * list = static_cast<const SoMFNode *>(fields[i]);
      for (int j = 0; j < list->getNum(); j++) nodes.push_back((*list)[j]);
    }
  }
  SoNode * found = NULL;
  for (size_t i = 0; i < nodes.size() && !found; i++) found = findNode(nodes[i], type);
  return found;
}

template <class Type> Type * find(SoX3DScene * scene)
{
  SoNode * node = findNode(scene, Type::getClassTypeId());
  check(node != NULL, std::string("no node of type ") + Type::getClassTypeId().getName().getString());
  return static_cast<Type *>(node);
}

void testWriteScene()
{
  SoX3DScene * scene = readText(classicScene);
  check(scene != NULL, "scene");
  checkWritten(scene, "scene");
  scene->unref();

  scene = readText(classicHeader + "PROTO Ball [ initializeOnly SFFloat size 2 inputOutput SFColor color 1 0 0\n"
                   "  inputOutput MFNode extra [ ] ]\n"
                   "{ Transform { children [ Shape { appearance Appearance { material DEF M Material { diffuseColor IS color } }\n"
                   "  geometry Sphere { radius IS size } } Group { children IS extra } ] } }\n"
                   "DEF B Ball { size 3 extra [ Shape { geometry Box { } } ] }\nBall { }\n"
                   "DEF I ColorInterpolator { key [ 0 1 ] keyValue [ 0 0 0 1 1 1 ] }\nROUTE I.value_changed TO B.color\n");
  check(scene != NULL, "prototype");
  for (int i = -1; i < 3; i++) {
    SoX3DScene * copy = scene;
    if (i < 0) copy->ref();
    else copy = readBytes(writeX3D(scene, encodings[i]));
    check(copy && copy->getNumChildren() == 3, "prototypes");
    checkBox(copy->getChild(0), SbVec3f(-3, -3, -3), SbVec3f(3, 3, 3), "instance");
    checkBox(copy->getChild(1), SbVec3f(-2, -2, -2), SbVec3f(2, 2, 2), "instance with defaults");
    static_cast<SoX3DColorInterpolator *>(named(copy, "I"))->set_fraction = 0.5f;
    processSensors();
    const SoX3DMaterial * material = find<SoX3DMaterial>(copy);
    check(near(material->diffuseColor.getValue(), SbVec3f(0.5f, 0.5f, 0.5f)), "route to an instance: " + eventText(SbVec3f(material->diffuseColor.getValue())));
    copy->unref();
  }
  scene->unref();

  // Values which are not easy to write.
  scene = new SoX3DScene;
  scene->ref();
  SoX3DWorldInfo * info = new SoX3DWorldInfo;
  const char * strings[] = { "", " ", "\"quotes\" 'and' \\ \\n", "<&>]]>", "a\nb\tc", "#no comment", "\xc3\xa4\xe2\x82\xac\xf0\x9f\x98\x80",
                                   "[ 1, 2 ]", "&amp;" };
  info->info.setValues(0, int(sizeof(strings) / sizeof(strings[0])), strings);
  info->title = "a \"title\" \\";
  scene->addChild(info);
  SoX3DCoordinate * coord = new SoX3DCoordinate;
  const SbVec3f points[] = { SbVec3f(0.1f, -0.0f, 1e-30f), SbVec3f(3.4028235e38f, 1.0f / 3.0f, 16777216.0f), SbVec3f(-1e-45f, 1e10f, 0.3f) };
  coord->point.setValues(0, 3, points);
  SoX3DShape * shape = new SoX3DShape;
  SoX3DPointSet * pointset = new SoX3DPointSet;
  pointset->coord = coord;
  shape->geometry = pointset;
  scene->addChild(shape);
  // Two nodes with one name, and one without which is used twice.
  SoX3DGroup * groups[2];
  for (int i = 0; i < 2; i++) {
    groups[i] = new SoX3DGroup;
    groups[i]->addChild(shape);
    scene->addChild(groups[i]);
  }
  for (int i = 0; i < 3; i++) {
    SoX3DScene * copy = readBytes(writeX3D(scene, encodings[i]));
    check(copy && copy->getNumChildren() == 4, "special values");
    const SoX3DWorldInfo * read = static_cast<SoX3DWorldInfo *>(copy->getChild(0));
    check(read->info == info->info && read->title == info->title, "strings");
    const SoX3DPointSet * readpoints = static_cast<SoX3DPointSet *>(static_cast<SoX3DShape *>(copy->getChild(1))->geometry.getValue());
    check(memcmp(static_cast<SoX3DCoordinate *>(readpoints->coord.getValue())->point.getValues(0), points, sizeof(points)) == 0, "numbers");
    check(static_cast<SoX3DGroup *>(copy->getChild(2))->getChild(0) == copy->getChild(1), "shared node");
    copy->unref();
  }
  groups[0]->setName("same");
  groups[1]->setName("same");
  // A connection which was not made in a file.
  SoX3DPositionInterpolator * interpolator = new SoX3DPositionInterpolator;
  SoX3DTransform * transform = new SoX3DTransform;
  scene->addChild(interpolator);
  scene->addChild(transform);
  transform->translation.connectFrom(&interpolator->value_changed);
  for (int i = 0; i < 3; i++) {
    Messages messages;
    SoX3DScene * copy = readBytes(writeX3D(scene, encodings[i]));
    check(copy && copy->getNumChildren() == 6 && messages.warnings.empty(), "names and routes: " + messages.warnings);
    check(copy->getChild(2)->getName() != copy->getChild(3)->getName(), "different names");
    SoX3DTransform * target = static_cast<SoX3DTransform *>(copy->getChild(5));
    SoField * master = NULL;
    check(target->translation.getConnectedField(master) &&
          master == &static_cast<SoX3DPositionInterpolator *>(copy->getChild(4))->value_changed, "route");
    copy->unref();
  }

  // Names which are not UTF-8.
  {
    SoX3DScene * other = readText(classicHeader + "PROTO P\xd1 [ inputOutput SFFloat s\xe4 1 ] { Group { } }\n"
                                  "DEF A\xfc P\xd1 { } DEF S Script { inputOnly SFTime i\xf6 }\n"
                                  "DEF T TimeSensor { }\nROUTE T.time TO S.i\xf6\n");
    check(other != NULL, "names which are not UTF-8");
    for (int i = 0; i < 3; i++) {
      SoX3DScene * copy = readBytes(writeX3D(other, encodings[i]));
      check(copy && copy->getNumChildren() == 3 && copy->getNamedNode("A\xc3\xbc") != NULL, "names which were not UTF-8");
      const SoField * input = copy->getChild(1)->getField("i\xc3\xb6");
      check(input && input->isConnected(), "route to a field with such a name");
      copy->unref();
    }
    other->unref();
  }

  // The usual functions of Coin must find out that it is X3D, also in memory.
  for (int i = 0; i < 3; i++) {
    const std::string data = writeX3D(scene, encodings[i]);
    SoInput in, in2;
    in.setBuffer(const_cast<char *>(data.data()), data.size());
    SoSeparator * root = SoDB::readAll(&in);
    check(root && root->isOfType(SoX3DScene::getClassTypeId()), "SoDB::readAll()");
    root->ref();
    root->unref();
    in2.setBuffer(const_cast<char *>(data.data()), data.size());
    SoNode * node = NULL;
    check(SoDB::read(&in2, node) && node && node->isOfType(SoX3DScene::getClassTypeId()), "SoDB::read()");
    node->ref();
    node->unref();
  }
  {
    // An Inventor scene in memory does not need a header.
    const std::string data = "Cube { width 3 }";
    SoInput in;
    in.setBuffer(const_cast<char *>(data.data()), data.size());
    SoSeparator * root = SoDB::readAll(&in);
    check(root && root->getNumChildren() == 1 && root->getChild(0)->isOfType(SoCube::getClassTypeId()), "Inventor buffer");
    root->ref();
    root->unref();
  }

  // Only what is on a path.
  SoPath * path = new SoPath(scene);
  path->ref();
  path->append(groups[1]);
  SoOutput out;
  out.setBuffer(malloc(1000), 1000, realloc);
  SoX3DWriteAction action(&out);
  check(action.getOutput() == &out && action.getEncoding() == SoX3DWriteAction::XML, "defaults");
  action.apply(path);
  void * data;
  size_t size;
  out.getBuffer(data, size);
  const std::string text(static_cast<char *>(data), size);
  free(data);
  check(text.find("WorldInfo") == std::string::npos && text.find("PointSet") != std::string::npos &&
        text.find("DEF='same'") != std::string::npos, "path: " + text);
  path->unref();

  // Nodes which are not from X3D must be converted before.
  scene->addChild(new SoCube);
  Messages messages;
  SoX3DScene * copy = readBytes(writeX3D(scene, SoX3DWriteAction::XML));
  check(copy && copy->getNumChildren() == 6 && messages.warnings.find("Cube") != std::string::npos, "Inventor node: " + messages.warnings);
  copy->unref();
  scene->unref();
}

// Makes files byte by byte, as the ITU-T X.891 standard has it.
struct Infoset {
  std::string data;
  Infoset(const std::string & flags = std::string(1, '\0')) : data(std::string("\xe0\0\0\1", 4) + flags) { }
  static std::string byte(int value) { return std::string(1, static_cast<char>(value)); }
  // From the second bit.
  static std::string name(const std::string & text)
  {
    if (text.size() <= 64) return byte(int(text.size()) - 1) + text;
    return byte(0x40) + byte(int(text.size()) - 65) + text;
  }
  // From the fifth bit, after other bits.
  static std::string value(int first, const std::string & text)
  {
    const int size = int(text.size());
    if (size <= 8) return byte(first | (size - 1)) + text;
    if (size <= 264) return byte(first | 8) + byte(size - 9) + text;
    return byte(first | 12) + bytes(static_cast<unsigned int>(size - 265) >> 16 >> 8, 1) + byte((size - 265) >> 16) + byte((size - 265) >> 8) + byte(size - 265) + text;
  }
  void start(const std::string & element, bool attributes) { this->data += byte(attributes ? 0x7c : 0x3c) + name(element); }
  void attribute(const std::string & key, const std::string & text) { this->data += byte(0x78) + name(key) + (text.empty() ? byte(0xff) : value(0, text)); }
  // A value in a format, 2 for an alphabet or 3 for an algorithm.
  void attribute(const std::string & key, int format, int index, const std::string & content)
  {
    this->data += byte(0x78) + name(key) + byte(format << 4 | (index - 1) >> 4) + value(((index - 1) & 15) << 4, content);
  }
  void end() { this->data += '\xf0'; }
  void startScene(bool attribute = false)
  {
    this->start("X3D", true);
    this->attribute("version", "3.3");
    this->attribute("profile", "Immersive");
    this->end();
    this->start("Scene", attribute);
  }
};

std::string bigEndian(unsigned int value) { const std::string b = bytes(value, 4); return std::string(b.rbegin(), b.rend()); }
std::string bigEndian(const std::vector<int> & values)
{
  std::string result;
  for (size_t i = 0; i < values.size(); i++) result += bigEndian(static_cast<unsigned int>(values[i]));
  return result;
}
std::string bigFloats(const std::vector<float> & values)
{
  std::string result;
  for (size_t i = 0; i < values.size(); i++) {
    unsigned int bits;
    memcpy(&bits, &values[i], 4);
    result += bigEndian(bits);
  }
  return result;
}

// The zlib format without compression.
std::string zlib(const std::string & text)
{
  unsigned int a = 1, b = 0;
  for (size_t i = 0; i < text.size(); i++) {
    a = (a + static_cast<unsigned char>(text[i])) % 65521;
    b = (b + a) % 65521;
  }
  const unsigned int size = static_cast<unsigned int>(text.size());
  return "\x78\x01\x01" + bytes(size, 2) + bytes(size ^ 0xffff, 2) + text + bigEndian(b << 16 | a);
}

// Packs the low bits of the values.
std::string packBits(const std::vector<std::pair<unsigned int, int> > & values)
{
  std::string result;
  int used = 0;
  for (size_t i = 0; i < values.size(); i++) {
    for (int bit = values[i].second - 1; bit >= 0; bit--, used++) {
      if (used % 8 == 0) result += '\0';
      if (values[i].first >> bit & 1) result.back() = static_cast<char>(result.back() | 0x80 >> used % 8);
    }
  }
  return result;
}

// A flags byte with an initial vocabulary, which has the tables of the standard and
// more alphabets or algorithms.
std::string vocabulary(const std::string & content, int flags = 0) { return "\x20" + Infoset::byte(0x10 | flags >> 8) + Infoset::byte(flags) + Infoset::name("urn:web3d:x3d:fi-vocabulary-3.3") + content; }

// Reads an element with one value of a format.
std::string readValue(const char * element, const char * field, int format, int index, const std::string & content)
{
  Infoset file(vocabulary(""));
  file.startScene();
  file.start("Shape", false);
  const bool inset = strcmp(element, "Coordinate") == 0;
  if (inset) file.start("PointSet", false);
  file.start(element, true);
  file.attribute(field, format, index, content);
  file.end();
  for (int i = 0; i < (inset ? 5 : 4); i++) file.end();
  file.end();
  SoX3DScene * scene = readBytes(file.data);
  if (!scene) return "error";
  SoNode * node = static_cast<SoX3DShape *>(scene->getChild(0))->geometry.getValue();
  if (inset) node = static_cast<SoX3DPointSet *>(node)->coord.getValue();
  SbString text;
  node->getField(field)->get(text);
  scene->unref();
  return replaceAll(replaceAll(replaceAll(text.getString(), "\n", ""), "  ", " "), "  ", " ");
}

void testBinary()
{
  {
    Infoset file;
    file.startScene();
    file.start("WorldInfo", true);
    file.attribute("title", "\xc3\xa4 text which is longer than eight bytes");
    // UTF-16, with a pair of surrogates.
    file.data += Infoset::byte(0x78) + Infoset::name("info") + Infoset::value(0x10, std::string("\0\"\x20\xac\xd8\x3d\xde\0\0\"", 10));
    file.data += "\xff\xf0\xf0\xf0";
    SoX3DScene * scene = readBytes(file.data);
    check(scene && scene->getNumChildren() == 1 && scene->getProfile() == "Immersive", "file");
    const SoX3DWorldInfo * info = static_cast<SoX3DWorldInfo *>(scene->getChild(0));
    check(info->title.getValue() == "\xc3\xa4 text which is longer than eight bytes", "UTF-8");
    check(info->info.getNum() == 1 && info->info[0] == "\xe2\x82\xac\xf0\x9f\x98\x80", "UTF-16");
    scene->unref();

    // Every file which ends too early, or has another byte, must not be a problem.
    for (size_t i = 5; i < file.data.size() - 1; i++) {
      Messages messages;
      check(!readBytes(file.data.substr(0, i)) && !messages.errors.empty(), "file which ends too early");
      for (int j = 0; j < 256; j += 5) {
        std::string changed = file.data;
        changed[i] = static_cast<char>(j);
        SoX3DScene * other = readBytes(changed);
        if (other) other->unref();
      }
    }
  }

  const std::string ints = "[ 0, 1, -1, 300, -70000 ]", floats = "[ 1.5 -2 0 ]";
  const char * const line = "IndexedLineSet", * const coordinate = "Coordinate";
  const auto expect = [&](const std::string & found, const std::string & expected, const std::string & what) {
    check(found == expected, what + ": \"" + found + "\" instead of \"" + expected + "\"");
  };
  // The algorithms of Fast Infoset.
  expect(readValue(line, "coordIndex", 3, 3, std::string("\0\0\0\1\xff\xff\1\x2c", 8)), "[ 0, 1, -1, 300 ]", "short");
  expect(readValue(line, "coordIndex", 3, 4, bigEndian({ 0, 1, -1, 300, -70000 })), ints, "int");
  expect(readValue(line, "coordIndex", 3, 5, bigEndian({ 0, 7, -1, -2 })), "[ 7, -2 ]", "long");
  expect(readValue(line, "colorPerVertex", 3, 6, "\x30"), "FALSE", "boolean");
  expect(readValue(coordinate, "point", 3, 7, bigFloats({ 1.5f, -2, 0 })), "1.5 -2 0", "float");
  expect(readValue(coordinate, "point", 3, 8, bigEndian({ 0x3ff80000, 0, -0x40000000, 0, 0, 0 })), "1.5 -2 0", "double");
  expect(readValue(coordinate, "point", 3, 10, "1.5 -2 0"), "1.5 -2 0", "CDATA");
  // An alphabet, with four bits for each character and 1111 at the end.
  expect(readValue(coordinate, "point", 2, 1, "\x1c\x5e\xa2\xe0" + std::string("\xff", 1)), "1.5 -2 0", "numeric alphabet");

  // The algorithms of X3D, with the numbers of the standard and of other programs.
  const std::string deltas = std::string("\1", 1) + bigEndian(5) + zlib(bigEndian({ 0, 1, -2, 301, -70300 }));
  const std::string olddeltas = bigEndian(5) + std::string("\1", 1) + zlib(bigEndian({ 1, 2, -1, 302, -70299 }));
  const std::string nodeltas = bigEndian(5) + std::string(1, '\0') + zlib(bigEndian({ 1, 2, 0, 301, -69999 }));
  unsigned int nummethods = 0;
  const SbName * methods = SoOutput::getAvailableCompressionMethods(nummethods);
  if (std::find(methods, methods + nummethods, SbName("GZIP")) == methods + nummethods) {
    // Coin loads this library when it is needed.
    Messages messages;
    expect(readValue(line, "coordIndex", 3, 33, deltas), "error", "without zlib");
    check(messages.errors.find("needs the zlib library") != std::string::npos, "without zlib: " + messages.errors);
    std::cerr << "no zlib, the other values are not tested\n";
    return;
  }
  // 5 bits for the exponent, 3 for the fraction and one for the sign.
  const std::vector<std::pair<unsigned int, int> > numbers = { { 0x84, 9 }, { 0x188, 9 }, { 0, 9 } };
  std::vector<std::pair<unsigned int, int> > quantized = { { 5, 3 }, { 3, 5 }, { 1, 1 } };
  const std::string start = packBits(quantized);
  quantized.insert(quantized.end(), numbers.begin(), numbers.end());
  const std::string range = std::string("\x13", 1) + bigEndian(100000) +
    packBits({ { 100000, 19 }, { 100001, 19 }, { 99999, 19 }, { 100300, 19 }, { 30000, 19 } });
  for (int i = 32; i <= 33; i++) {
    const std::string label = i == 32 ? " of the standard" : " of other programs";
    expect(readValue(coordinate, "point", 3, i, packBits(quantized)), "1.5 -2 0", "quantized" + label);
    expect(readValue(line, "coordIndex", 3, i + 1, deltas), ints, "deltas" + label);
    expect(readValue(line, "coordIndex", 3, i + 1, olddeltas), ints, "other deltas" + label);
    expect(readValue(line, "coordIndex", 3, i + 1, nodeltas), ints, "no deltas" + label);
    expect(readValue(coordinate, "point", 3, i + 2, start + bigEndian(3) + zlib(packBits(numbers))), "1.5 -2 0", "compressed quantized" + label);
    expect(readValue(coordinate, "point", 3, i + 2, std::string("\5\3", 2) + bigEndian(4) + bigEndian(3) + zlib(packBits(numbers))),
           "1.5 -2 0", "other compressed quantized" + label);
    expect(readValue(coordinate, "point", 3, i + 3, zlib(bigFloats({ 1.5f, -2, 0 }))), "1.5 -2 0", "compressed float" + label);
    expect(readValue(coordinate, "point", 3, i + 5, zlib(bigEndian({ 0x3ff80000, 0, -0x40000000, 0, 0, 0 }))), "1.5 -2 0", "compressed double" + label);
    expect(readValue(line, "coordIndex", 3, i + 7, range), ints, "range" + label);
  }
  {
    // Values which are not valid.
    const struct { int index; std::string content, message; } bad[] = {
      { 4, "abc", "The bytes of a value are not valid" }, { 50, "abc", "An encoding algorithm is not known" },
      { 35, zlib("abc"), "The bytes of a value are not valid" }, { 35, "\x78\x01zzzzzzzz", "The bytes of a value are not valid" }
    };
    for (size_t i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
      Messages messages;
      expect(readValue(coordinate, "point", 3, bad[i].index, bad[i].content), "error", "bad value");
      check(messages.errors.find(bad[i].message) != std::string::npos, "bad value: " + messages.errors);
    }
    // What gets large when it is decompressed.
    const SoX3DDB::Limits old = SoX3DDB::getLimits();
    SoX3DDB::Limits limits = old;
    limits.bytes = 10000;
    SoX3DDB::setLimits(limits);
    Messages messages;
    const std::string found = readValue(coordinate, "point", 3, 35, zlib(std::string(12000, '\0')));
    SoX3DDB::setLimits(old);
    expect(found, "error", "limit");
    check(messages.errors.find("limit") != std::string::npos, "limit: " + messages.errors);
  }
  {
    // An alphabet and an algorithm which are in the file.
    Infoset file(vocabulary(Infoset::byte(0) + Infoset::name("eurt") + Infoset::byte(0) + Infoset::name("my:algorithm"), 0xc00));
    file.startScene();
    file.start("Transform", false);
    file.start("Switch", true);
    file.attribute("whichChoice", "0");
    file.end();
    file.start("Collision", true);
    file.attribute("enabled", 2, 16, packBits({ { 3, 3 }, { 2, 3 }, { 1, 3 }, { 0, 3 }, { 7, 3 } }));
    file.data += "\xff\xf0\xf0\xf0\xf0\xf0";
    SoX3DScene * scene = readBytes(file.data);
    check(scene != NULL, "file with an alphabet");
    scene->unref();
    file.data = replaceAll(file.data, "my:algorithm", "my:algoritxx");
    scene = readBytes(file.data);
    check(scene != NULL, "file with an algorithm which is not used");
    scene->unref();
  }
  const struct { std::string flags, message; } unsupported[] = {
    { "\x40", "additional data" }, { "\x10", "notations or entities" },
    { std::string("\x20\x10\0", 3) + Infoset::name("urn:other"), "The vocabulary \"urn:other\" is not known" }
  };
  for (size_t i = 0; i < 3; i++) {
    Messages messages;
    Infoset file(unsupported[i].flags);
    file.startScene();
    file.data += "\xf0\xf0\xf0";
    check(!readBytes(file.data) && messages.errors.find(unsupported[i].message) != std::string::npos, "unsupported: " + messages.errors);
  }
  // Types of fields which do not exist, or are the name of something else.
  const char * const types[] = { "NoType", "SFNothing", "Cube", "X3DGroup", "Field", "" };
  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
    const std::string field = std::string("<field name='a' type='") + types[i] + "' accessType='inputOutput'/>";
    Messages messages;
    SoX3DScene * scenes[] = {
      readText(xmlHeader + "<Scene><Script>" + field + "</Script></Scene></X3D>"),
      readText(xmlHeader + "<Scene><ProtoDeclare name='P'><ProtoInterface>" + field +
               "</ProtoInterface><ProtoBody><Group/></ProtoBody></ProtoDeclare></Scene></X3D>"),
      readText(classicHeader + "PROTO P [ inputOutput " + types[i] + " a 1 ] { Group { } }")
    };
    for (int j = 0; j < 3; j++) {
      if (scenes[j]) scenes[j]->unref();
    }
    check(!messages.errors.empty(), std::string("type of a field: ") + types[i]);
  }
  // Encryption and signatures.
  expectError("<?xml version=\"1.0\"?><X3D version='3.3' profile='Immersive'><Scene>"
              "<xenc:EncryptedData xmlns:xenc='http://www.w3.org/2001/04/xmlenc#'/></Scene></X3D>", "encrypted");
  expectError("<?xml version=\"1.0\"?><X3D version='3.3' profile='Immersive'><Scene>"
              "<Signature xmlns='http://www.w3.org/2000/09/xmldsig#'/></Scene></X3D>", "ignat");
  {
    Messages messages;
    Infoset file;
    file.startScene();
    file.start("EncryptedData", false);
    file.data += "\xf0\xf0\xf0\xf0";
    check(!readBytes(file.data) && messages.errors.find("encrypted") != std::string::npos, "encrypted: " + messages.errors);
  }
}

// Reads an Inventor file and converts it.
SoX3DScene * convert(const std::string & text, std::string * warnings = NULL)
{
  SoInput in;
  in.setBuffer(const_cast<char *>(text.data()), text.size());
  SoSeparator * root = SoDB::readAll(&in);
  check(root != NULL, "Inventor file: " + text);
  root->ref();
  Messages messages;
  SoToX3DAction action;
  action.apply(root);
  SoX3DScene * scene = action.getX3DSceneGraph();
  check(scene != NULL, "conversion");
  scene->ref();
  if (warnings) *warnings = messages.warnings;
  else check(messages.warnings.empty(), "conversion: " + messages.warnings);

  if (!warnings) {
    scene->setProfile("Immersive"); // as it is written
    // Nodes which are used several times get a name.
    SoX3DScene * written = readBytes(writeX3D(scene, SoX3DWriteAction::XML));
    check(written != NULL, "converted scene");
    checkWritten(written, "converted scene");
    written->unref();
  }
  // The same triangles and lines must be there.
  const Triangles before = getTriangles(root), after = getTriangles(scene);
  root->unref();
  if (!warnings) {
    // X3D text leaves out the triangles of a character which are only a line. How
    // many there are depends on the font.
    const size_t missing = before.points.size() - after.points.size();
    check(after.points.size() <= before.points.size() && missing % 3 == 0 && missing / 3 <= size_t(before.thin), "number of points: " + std::to_string(after.points.size()) + " instead of " +
          std::to_string(before.points.size()) + " for " + text);
  }
  return scene;
}

// A shape which fills the view, with a shader. The fragment shader is only the
// expression for the color.
std::string shaderScene(const std::string & fields, const std::string & declarations, const std::string & color,
                        const std::string & vertex = "gl_Position = ftransform();", const std::string & varying = "",
                        const std::string & geometry = "Rectangle2D { size 20 20 }")
{
  return "DEF V Viewpoint { position 0 0 5 }\nShape { appearance DEF A Appearance { shaders DEF S ComposedShader { language \"GLSL\"\n" + fields +
    "\nparts [ DEF VP ShaderPart { url \"" + varying + "\n" + "ATTRIBUTES void main() { " + vertex + " }\" }\n"
    "DEF FP ShaderPart { type \"FRAGMENT\" url \"" + varying + "\n" + declarations + " void main() { gl_FragColor = vec4(" + color + "); }\" } ] } }\n"
    "geometry DEF G " + geometry + " }";
}

struct ShaderView {
  ShaderView(const std::string & text) : user(replaceAll(text, "ATTRIBUTES ", ""), true), renderer(SbViewportRegion(100, 100)) { processSensors(); }
  SbVec3f look(int x = 50, int y = 50) {
    if (!renderer.render(user.root)) throw Skip();
    processSensors();
    return pixel(renderer, x, y);
  }
  template <class Type> Type * get(const char * name) { return user.get<Type>(name); }
  User user;
  SoOffscreenRenderer renderer;
};

bool nearColor(const SbVec3f & a, const SbVec3f & b) { return (a - b).length() < 0.02f; }

void checkColor(const std::string & what, const std::string & scene, const SbVec3f & expected, int x = 50, int y = 50)
{
  Messages messages;
  ShaderView view(scene);
  const SbVec3f color = view.look(x, y);
  check(nearColor(color, expected), what + ": " + eventText(color) + " " + messages.warnings);
  check(view.get<SoX3DShaderNode>("S")->isValid.getValue() && view.get<SoX3DShaderNode>("S")->isSelected.getValue(), what + ": events");
  check(messages.warnings.empty(), what + ": " + messages.warnings);
}

// The tests for shaders need OpenGL which has them.
void needShaders()
{
  ShaderView view(shaderScene("", "", "0.0, 1.0, 0.0, 1.0"));
  Messages messages;
  (void) view.look();
  if (messages.warnings.find("does not support shaders") != std::string::npos) throw Skip();
}

void testShaders()
{
  needShaders();
  const SbVec3f green(0, 1, 0), red(1, 0, 0), white(1, 1, 1), black(0, 0, 0);
  {
    Events events;
    ShaderView view(shaderScene("inputOutput SFColor paint 0 1 0 inputOnly SFFloat scale", "uniform vec4 paint; uniform float scale;", "paint.rgb * (1.0 - scale), paint.a"));
    SoX3DComposedShader * shader = view.get<SoX3DComposedShader>("S");
    Recorder<SoSFBool> r1(events, shader->isSelected, "selected"), r2(events, shader->isValid, "valid");
    check(shader->getNumUserFields() == 2 && !shader->isValid.getValue() && !shader->isSelected.getValue(), "before rendering");
    check(nearColor(view.look(), green), "initial value");
    check(events.text == "selected=TRUE valid=TRUE", "events: " + events.text);

    // The fields can be changed all the time, and an event replaces the initializer.
    static_cast<SoSFColor *>(shader->getField("paint"))->setValue(1, 0, 0);
    check(nearColor(view.look(), red), "changed value");
    static_cast<SoSFFloat *>(shader->getField("scale"))->setValue(0.5f);
    check(nearColor(view.look(), SbVec3f(0.5f, 0, 0)), "event for a field");

    // The source code only after activate.
    SoX3DShaderPart * part = view.get<SoX3DShaderPart>("FP");
    part->url = "void main() { gl_FragColor = vec4(1.0, 1.0, 1.0, 1.0); }";
    check(nearColor(view.look(), SbVec3f(0.5f, 0, 0)), "without activate");
    shader->activate = FALSE;
    check(nearColor(view.look(), SbVec3f(0.5f, 0, 0)), "activate FALSE");
    shader->activate = TRUE;
    check(nearColor(view.look(), white), "activate");
    check(events.text == "selected=TRUE valid=TRUE", "no other events: " + events.text);

    // Errors, for which the default is used.
    events.text = "";
    Messages messages;
    part->url = "void main() { gl_FragColor = nothing; }";
    shader->activate = TRUE;
    check(nearColor(view.look(), white) && events.text == "selected=FALSE valid=FALSE", "error: " + events.text + " " + eventText(view.look()));
    check(messages.warnings.find("nothing") != std::string::npos, "message for an error: " + messages.warnings);
    messages.warnings = "";
    (void) view.look();
    check(messages.warnings.empty(), "only one message: " + messages.warnings);
    part->url = "uniform vec4 paint; vec4 other(); void main() { gl_FragColor = other(); }";
    shader->activate = TRUE;
    (void) view.look();
    check(messages.warnings.find("can not be linked") != std::string::npos && !shader->isValid.getValue(), "error when linking: " + messages.warnings);
    part->url = "uniform vec4 paint; void main() { gl_FragColor = paint; }";
    shader->activate = TRUE;
    check(nearColor(view.look(), red) && shader->isValid.getValue() && shader->isSelected.getValue(), "corrected");

    // The copy has its own values.
    messages.warnings = "";
    SoX3DScene * copy = static_cast<SoX3DScene *>(view.user.scene->copy());
    copy->ref();
    static_cast<SoSFColor *>(shader->getField("paint"))->setValue(0, 1, 0);
    check(nearColor(view.look(), green), "original");
    SoSeparator * root = new SoSeparator;
    root->ref();
    root->addChild(copy->getCamera());
    root->addChild(copy);
    check(view.renderer.render(root) && nearColor(pixel(view.renderer, 50, 50), red), "copy");
    root->unref();
    copy->unref();
  }

  // The first shader which works is used.
  {
    Messages messages;
    const std::string part = " parts ShaderPart { type \"FRAGMENT\" url \"void main() { gl_FragColor = vec4(";
    ShaderView view("Shape { appearance DEF A Appearance { material Material { emissiveColor 1 0 0 diffuseColor 0 0 0 } shaders [\n"
                    "DEF S1 ComposedShader { language \"HLSL\"" + part + "1.0); }\" } }\n"
                    "DEF S2 PackagedShader { language \"GLSL\" url \"a.fx\" inputOutput SFFloat x 1 }\n"
                    "DEF S3 ComposedShader { language \"GLSL\"" + part + "0.0, 1.0, 0.0, 1.0); }\" } }\n"
                    "DEF S4 ComposedShader {" + part + "0.0, 0.0, 1.0, 1.0); }\" } } ] } geometry Rectangle2D { size 20 20 } }");
    SoX3DAppearance * appearance = view.get<SoX3DAppearance>("A");
    const auto selected = [&](void) {
      std::string text;
      for (const char * name : { "S1", "S2", "S3", "S4" }) text += view.get<SoX3DShaderNode>(name)->isSelected.getValue() ? "1" : "0";
      return text;
    };
    check(nearColor(view.look(), green) && selected() == "0010", "first which works: " + selected());
    check(messages.warnings.empty(), "no messages: " + messages.warnings);
    appearance->shaders.removeNode(2);
    check(nearColor(view.look(), SbVec3f(0, 0, 1)), "next one, with an empty language");
    appearance->shaders.removeNode(2);
    check(nearColor(view.look(), red), "none");
    check(messages.warnings.find("\"HLSL\" are not supported") != std::string::npos, "HLSL: " + messages.warnings);
    messages.warnings = "";
    (void) view.look();
    check(messages.warnings.empty(), "HLSL is only reported once");
    check(view.get<SoX3DPackagedShader>("S2")->findUserField("x") != NULL, "field of PackagedShader");
  }

  // Other shapes are not changed, also if they come later.
  {
    ShaderView view(shaderScene("", "", "0.0, 1.0, 0.0, 1.0") + "\nTransform { translation 1 0 0.5 children Shape { geometry Rectangle2D { size 1 1 } } }");
    check(nearColor(view.look(50, 50), green) && nearColor(view.look(63, 50), white), "another shape: " + eventText(view.look(63, 50)));
    // A program of the application is used if that of the shape does not work.
    SoShaderProgram * program = new SoShaderProgram;
    SoFragmentShader * fragment = new SoFragmentShader;
    fragment->sourceType = SoShaderObject::GLSL_PROGRAM;
    fragment->sourceProgram = "void main() { gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0); }";
    program->shaderObject = fragment;
    static_cast<SoGroup *>(view.user.root)->insertChild(program, 0);
    check(nearColor(view.look(50, 50), green) && nearColor(view.look(63, 50), SbVec3f(0, 0, 1)), "shader of the application");
    Messages messages;
    view.get<SoX3DShaderPart>("FP")->url = "error";
    view.get<SoX3DShaderPart>("FP")->url = "error;";
    view.get<SoX3DComposedShader>("S")->activate = TRUE;
    check(nearColor(view.look(50, 50), SbVec3f(0, 0, 1)), "shader of the application instead: " + eventText(view.look()));
  }

  // Normals, texture coordinates and materials without lighting.
  const std::string varying = "varying vec3 v;";
  checkColor("normal", shaderScene("", "", "v, 1.0", "v = gl_Normal * 0.5 + 0.5; gl_Position = ftransform();", varying), SbVec3f(0.5f, 0.5f, 1));
  checkColor("normal of a box", shaderScene("", "", "v, 1.0", "v = gl_Normal * 0.5 + 0.5; gl_Position = ftransform();", varying, "Box { }"), SbVec3f(0.5f, 0.5f, 1));
  checkColor("texture coordinates", shaderScene("", "", "v, 1.0", "v = vec3(gl_MultiTexCoord0.xy, 0.0); gl_Position = ftransform();", varying), SbVec3f(0.5f, 0.5f, 0), 50, 50);
  checkColor("moved vertices", shaderScene("", "", "0.0, 1.0, 0.0, 1.0", "gl_Position = gl_ProjectionMatrix * (gl_ModelViewMatrix * gl_Vertex + vec4(20.0, 0.0, 0.0, 0.0));") +
             "\nShape { geometry Rectangle2D { size 1 1 } }", white);

  // ProgramShader, with fields in each program.
  checkColor("ProgramShader", "Shape { appearance Appearance { shaders DEF S ProgramShader { programs [\n"
             "ShaderProgram { inputOutput SFFloat a 0.5 url \"uniform float a; varying float v; void main() { v = a; gl_Position = ftransform(); }\" }\n"
             "ShaderProgram { inputOutput SFFloat b 0.25 type \"FRAGMENT\" url \"uniform float b; varying float v; void main() { gl_FragColor = vec4(v, b, 0.0, 1.0); }\" } ] } }\n"
             "geometry Rectangle2D { size 20 20 } }", SbVec3f(0.5f, 0.25f, 0));

  // From files, whose names are in data URLs or relative to the scene.
  checkColor("data URL", "Shape { appearance Appearance { shaders DEF S ComposedShader { parts ShaderPart { type \"FRAGMENT\" url [ \"missing.glsl\" "
             "\"data:text/plain,void%20main()%7Bgl_FragColor=vec4(0.0,1.0,0.0,1.0);%7D\" ] } } } geometry Rectangle2D { size 20 20 } }", green);
  check(makeDirectory("x3dprototest"), "directory");
  writeFile("x3dtest_shader.glsl", "void main() { gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }");
  writeFile("x3dtest_shader.x3dv", classicHeader + "Shape { appearance Appearance { shaders DEF S ComposedShader { parts DEF FP ShaderPart { type \"FRAGMENT\" "
            "url \"x3dtest_shader.glsl\" } } } geometry Rectangle2D { size 20 20 } }\nDEF L LoadSensor { watchList [ USE FP ] }");
  SoX3DScene * scene = readFile("x3dtest_shader.x3dv");
  check(scene != NULL, "file");
  processSensors();
  check(static_cast<SoX3DLoadSensor *>(named(scene, "L"))->isLoaded.getValue(), "LoadSensor");
  check(static_cast<SoX3DShaderPart *>(named(scene, "FP"))->getSource().find("gl_FragColor") >= 0, "source from a file");
  Messages messages;
  SoX3DShaderPart * part = static_cast<SoX3DShaderPart *>(named(scene, "FP"));
  part->url = "x3dtest_missing.glsl";
  processSensors();
  check(!static_cast<SoX3DLoadSensor *>(named(scene, "L"))->isLoaded.getValue(), "LoadSensor for a missing file");
  check(part->getSource().getLength() == 0 && messages.warnings.find("Could not read the shader") != std::string::npos, "missing file: " + messages.warnings);
  scene->unref();
  remove("x3dprototest/x3dtest_shader.glsl");
  remove("x3dprototest/x3dtest_shader.x3dv");
  part = new SoX3DShaderPart;
  part->ref();
  messages.warnings = "";
  check(part->getSource().getLength() == 0 && messages.warnings.empty(), "no source");
  part->unref();
}

void testShaderFields()
{
  needShaders();
  const SbVec3f green(0, 1, 0);
  // The expression must be true for the value.
  static const struct { const char * type, * value, * variable, * test; } tests[] = {
    { "SFBool", "TRUE", "bool x", "x" }, { "MFBool", "[ FALSE TRUE ]", "bool x[2]", "!x[0] && x[1]" },
    { "SFInt32", "-7", "int x", "x == -7" }, { "SFInt32", "16777217", "int x", "x == 16777217" },
    { "MFInt32", "[ 1 2 3 ]", "int x[3]", "x[0] == 1 && x[1] == 2 && x[2] == 3" },
    { "SFFloat", "0.5", "float x", "x == 0.5" }, { "MFFloat", "[ 0.5 0.25 ]", "float x[4]", "x[0] == 0.5 && x[1] == 0.25 && x[2] == 0.0" },
    { "MFFloat", "[ 0.5 0.25 7 8 ]", "float x[2]", "x[0] == 0.5 && x[1] == 0.25" },
    { "SFDouble", "0.5", "float x", "x == 0.5" }, { "MFDouble", "[ 0.5 2 ]", "float x[2]", "x[1] == 2.0" },
    { "SFTime", "12.5", "float x", "x == 12.5" }, { "MFTime", "[ 1 12.5 ]", "float x[2]", "x[1] == 12.5" },
    { "SFVec2f", "1 2", "vec2 x", "x == vec2(1.0, 2.0)" }, { "MFVec2f", "[ 1 2 3 4 ]", "vec2 x[2]", "x[1] == vec2(3.0, 4.0)" },
    { "SFVec3f", "1 2 3", "vec3 x", "x == vec3(1.0, 2.0, 3.0)" }, { "MFVec3f", "[ 1 2 3 4 5 6 ]", "vec3 x[2]", "x[1] == vec3(4.0, 5.0, 6.0)" },
    { "SFVec4f", "1 2 3 4", "vec4 x", "x == vec4(1.0, 2.0, 3.0, 4.0)" }, { "MFVec4f", "[ 0 0 0 0 1 2 3 4 ]", "vec4 x[2]", "x[1] == vec4(1.0, 2.0, 3.0, 4.0)" },
    { "SFVec3d", "1 2 3", "vec3 x", "x == vec3(1.0, 2.0, 3.0)" }, { "SFVec4d", "1 2 3 4", "vec4 x", "x == vec4(1.0, 2.0, 3.0, 4.0)" },
    { "SFColor", "0.5 0.25 1", "vec4 x", "x == vec4(0.5, 0.25, 1.0, 1.0)" }, { "SFColor", "0.5 0.25 1", "vec3 x", "x == vec3(0.5, 0.25, 1.0)" },
    { "MFColor", "[ 0 0 0 0.5 0.25 1 ]", "vec4 x[2]", "x[1] == vec4(0.5, 0.25, 1.0, 1.0)" }, { "SFColorRGBA", "0.5 0.25 1 0", "vec4 x", "x == vec4(0.5, 0.25, 1.0, 0.0)" },
    { "SFRotation", "0 1 0 1.5", "vec4 x", "distance(x, vec4(0.0, 1.0, 0.0, 1.5)) < 0.0001" },
    { "SFImage", "2 1 1 0x10 0xff", "int x[5]", "x[0] == 2 && x[1] == 1 && x[2] == 1 && x[3] == 16 && x[4] == 255" },
    { "SFMatrix3f", "1 2 3 4 5 6 7 8 9", "mat3 x", "x[0] == vec3(1.0, 2.0, 3.0) && x[2] == vec3(7.0, 8.0, 9.0)" },
    { "SFMatrix4f", "1 0 0 0 0 1 0 0 0 0 1 0 5 6 7 1", "mat4 x", "x * vec4(1.0, 1.0, 1.0, 1.0) == vec4(6.0, 7.0, 8.0, 1.0)" },
    { "MFMatrix3f", "[ 1 0 0 0 1 0 0 0 1 1 2 3 4 5 6 7 8 9 ]", "mat3 x[2]", "x[1][1] == vec3(4.0, 5.0, 6.0)" }
  };
  for (const auto & test : tests) {
    const std::string type = test.type;
    checkColor(type + " " + test.value + " for " + test.variable,
               shaderScene("inputOutput " + type + " x " + test.value + " initializeOnly SFFloat unused 1", std::string("uniform ") + test.variable + ";",
                           std::string(test.test) + " ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0), 1.0"), green);
  }

  // Other types are left out, with one message.
  static const struct { const char * type, * value, * variable, * test; } wrong[] = {
    { "SFString", "\"a\"", "float x", "x" }, { "SFVec2f", "1 2", "vec3 x", "x.x" }, { "SFFloat", "1", "mat3 x", "x[0].x" }, { "SFVec3f", "1 1 1", "vec4 x", "x.x" },
    { "SFNode", "Group { }", "float x", "x" }, { "SFFloat", "1", "sampler2D x", "texture2D(x, vec2(0.0)).x" }, { "SFFloat", "1", "samplerCube x", "textureCube(x, vec3(1.0)).x" }
  };
  for (const auto & test : wrong) {
    Messages messages;
    ShaderView view(replaceAll(shaderScene(std::string("inputOutput ") + test.type + " x VALUE", std::string("uniform ") + test.variable + ";",
                                           std::string("0.0, 1.0 + ") + test.test + ", 0.0, 1.0"), "VALUE", replaceAll(test.value, "\"", "\"")));
    check(nearColor(view.look(), green), std::string("wrong type ") + test.type);
    check(messages.warnings.find("The variable x of the shader has another type") != std::string::npos, "message for the type: " + messages.warnings);
    messages.warnings = "";
    (void) view.look();
    check(messages.warnings.empty(), "one message for the type");
  }

  // Textures, together with the one of the appearance.
  const std::string pixels = " PixelTexture { image 1 1 3 0x";
  checkColor("texture", shaderScene("inputOutput SFNode x" + pixels + "00ff00 }", "uniform sampler2D x;", "texture2D(x, vec2(0.5))"), green);
  checkColor("textures", replaceAll(shaderScene("inputOutput MFNode x [" + pixels + "ff0000 }" + pixels + "00ff00 } ] inputOutput SFNode y" + pixels + "0000ff }",
             "uniform sampler2D own, x[2], y;", "texture2D(own, vec2(0.5)).r, texture2D(x[1], vec2(0.5)).g * (1.0 - texture2D(x[0], vec2(0.5)).g), texture2D(y, vec2(0.5)).b, 1.0"),
             "Appearance {", "Appearance { texture" + pixels + "800000 }"), SbVec3f(0.5f, 1, 1));

  checkColor("units of a MultiTexture", replaceAll(shaderScene("inputOutput MFInt32 x [ 1 0 ]", "uniform sampler2D x[2];",
             "texture2D(x[0], vec2(0.5)).r, texture2D(x[1], vec2(0.5)).g, 0.0, 1.0"),
             "Appearance {", "Appearance { texture MultiTexture { texture [" + pixels + "008000 }" + pixels + "ff0000 } ] }"), SbVec3f(1, 0.5f, 0));

  // Routes, also in a prototype.
  {
    SoDB::setRealTimeInterval(SbTime::zero()); // the test sets the time
    setTime(1000);
    ShaderView view(shaderScene("inputOnly SFFloat x inputOutput SFVec3f y 0 0 0", "uniform float x; uniform vec3 y;", "x, y.y, 0.0, 1.0") +
                    "\nDEF T TimeSensor { cycleInterval 10 loop TRUE startTime 1 }\nDEF I PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0 0 1 0 ] }\n"
                    "ROUTE T.fraction_changed TO S.x\nROUTE T.fraction_changed TO I.set_fraction\nROUTE I.value_changed TO S.set_y");
    for (double time : { 2.5, 5.0, 8.0 }) {
      setTime(1000 + time);
      const float fraction = float((time - 1) / 10);
      processSensors();
      const SbVec3f color = view.look();
      check(nearColor(color, SbVec3f(fraction, fraction, 0)), "animated by a route: " + eventText(color));
    }
  }
  checkColor("prototype", "PROTO P [ inputOutput SFColor paint 1 0 0 ] { Shape { appearance Appearance { shaders ComposedShader { inputOutput SFColor c IS paint\n"
             "parts ShaderPart { type \"FRAGMENT\" url \"uniform vec4 c; void main() { gl_FragColor = c; }\" } } } geometry Rectangle2D { size 2 2 } } }\n"
             "DEF X P { paint 0 1 0 } DEF H Transform { translation 100 0 0 children Shape { appearance Appearance { shaders DEF S ComposedShader { "
             "parts ShaderPart { type \"FRAGMENT\" url \"void main() { }\" } } } geometry Box { } } }", green);

  // In all encodings.
  SoX3DScene * scene = readClassic(shaderScene("inputOutput SFColor paint 0 1 0 inputOnly SFFloat scale initializeOnly MFNode t [" + pixels + "ff0000 } ]\noutputOnly SFBool o",
                                               "uniform vec4 paint; // <a & b>", "paint"));
  check(scene != NULL, "read");
  checkWritten(scene, "shader");
  const std::string xml = writeX3D(scene, SoX3DWriteAction::XML);
  check(xml.find("<ShaderPart DEF='FP' type='FRAGMENT'") != std::string::npos && xml.find("CDATA") != std::string::npos &&
        xml.find("<field name='paint' type='SFColor' accessType='inputOutput' value='0 1 0'/>") != std::string::npos, "XML: " + xml);
  scene->unref();
  scene = readClassic("Shape { appearance Appearance { shaders ProgramShader { programs [ ShaderProgram { inputOutput SFFloat a 1 url \"void main() { }\" }\n"
                      "ShaderProgram { type \"FRAGMENT\" inputOutput SFFloat a 1 url [ \"a.fs\" \"\n  void main() { }\n\" ] } ] } } geometry Box { } }");
  check(scene != NULL, "programs");
  checkWritten(scene, "programs with fields");
  scene->unref();
  scene = readXml("<Shape><Appearance><ComposedShader DEF='S' language='GLSL'><field name='c' type='SFColor' accessType='inputOutput' value='0 1 0'/>"
                  "<ShaderPart type='FRAGMENT'><![CDATA[\nuniform vec4 c;\nvoid main() { if (1 < 2 && true) gl_FragColor = c; }\n]]></ShaderPart></ComposedShader></Appearance>"
                  "<Rectangle2D size='20 20'/></Shape>");
  check(scene != NULL, "XML");
  SoSeparator * root = new SoSeparator;
  root->ref();
  root->addChild(scene->getCamera());
  root->addChild(scene);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  check(renderer.render(root) && nearColor(pixel(renderer, 50, 50), green), "code in an element");
  root->unref();
  scene->unref();
}

void testVertexAttributes()
{
  needShaders();
  const std::string coord = " coord Coordinate { point [ -4 -4 0 4 -4 0 4 4 0 -4 4 0 ] }";
  const std::string flat = " attrib FloatVertexAttribute { name \"a\" numComponents 1 value [ 0 1 1 0 ] }";
  // The shader has the attribute in the vertex part.
  const auto test = [&](const std::string & what, const std::string & declaration, const std::string & expression, const std::string & geometry,
                        const SbVec3f & left, const SbVec3f & right, const std::string & position = "ftransform()") {
    const std::string scene = replaceAll(shaderScene("", "", "v, 1.0", "v = " + expression + "; gl_Position = " + position + ";", "varying vec3 v;", geometry),
                                         "ATTRIBUTES", declaration);
    Messages messages;
    ShaderView view(scene);
    const SbVec3f a = view.look(4, 50), b = view.look(95, 50);
    check((a - left).length() < 0.35f && (b - right).length() < 0.35f, what + ": " + eventText(a) + ", " + eventText(b) + " " + messages.warnings);
    check(messages.warnings.empty(), what + ": " + messages.warnings);
  };
  const SbVec3f black(0, 0, 0), red(1, 0, 0), green(0, 1, 0);
  const std::string indexed = "IndexedFaceSet { coordIndex [ 0 1 2 3 -1 ]", quad = "QuadSet {";
  test("one number", "attribute float a;", "vec3(a, 0.0, 0.0)", quad + coord + flat + " }", black, red);
  test("one number, with indices", "attribute float a;", "vec3(a, 0.0, 0.0)", indexed + coord + flat + " }", black, red);
  test("three numbers", "attribute vec3 a;", "a", quad + coord + " attrib [ FloatVertexAttribute { name \"other\" value [ 1 ] } FloatVertexAttribute { name \"a\" numComponents 3 "
       "value [ 1 0 0 0 1 0 0 1 0 1 0 0 ] } ] }", red, green);
  test("missing values", "attribute vec3 a;", "a", quad + coord + " attrib FloatVertexAttribute { name \"a\" numComponents 3 value [ 1 0 0 ] } }", SbVec3f(0.5f, 0, 0), black);
  test("wrong number of components", "attribute vec3 a;", "vec3(1.0, 0.0, 0.0)", quad + coord + " attrib FloatVertexAttribute { name \"a\" numComponents 9 value [ 1 0 0 ] } }", red, red);
  std::string three, four;
  for (int i = 0; i < 4; i++) {
    const bool right = i == 1 || i == 2;
    three += std::string(" 0 0 0 ") + (right ? "0 1 0" : "1 0 0") + " 0 0 0";
    four += std::string(" 0 0 0 0 0 0 0 0 0 0 0 0 ") + (right ? "0 1 0 1" : "1 0 0 1");
  }
  test("3x3 matrices", "attribute mat3 a;", "a[1]", quad + coord + " attrib Matrix3VertexAttribute { name \"a\" value [" + three + " ] } }", red, green);
  test("4x4 matrices", "attribute mat4 a;", "a[3].xyz", quad + coord + " attrib Matrix4VertexAttribute { name \"a\" value [" + four + " ] } }", red, green);
  test("several", "attribute mat4 a; attribute float b; attribute mat3 c;", "a[3].xyz * b + c[1] * 0.0", quad + coord + " attrib [ Matrix4VertexAttribute { name \"a\" value [" + four +
       " ] } FloatVertexAttribute { name \"b\" numComponents 1 value [ 1 1 1 1 ] } Matrix3VertexAttribute { name \"c\" value [" + three + " ] } ] }", red, green);
  // Without gl_Vertex, one of the attributes can have the number of the vertex.
  test("position", "attribute vec3 a; attribute float b;", "vec3(b, 0.0, 0.0)", quad + coord + " attrib [ FloatVertexAttribute { name \"a\" numComponents 3 "
       "value [ -4 -4 0 4 -4 0 4 4 0 -4 4 0 ] } FloatVertexAttribute { name \"b\" numComponents 1 value [ 0 1 1 0 ] } ] }", black, red, "gl_ModelViewProjectionMatrix * vec4(a, 1.0)");
  test("lines", "attribute float a;", "vec3(a, 0.0, 0.0)", "LineSet { vertexCount 2 coord Coordinate { point [ -4 0.02 0 4 0.02 0 ] } attrib FloatVertexAttribute { name \"a\" numComponents 1 value [ 0 1 ] } }", black, red);
  test("ElevationGrid", "attribute float a;", "vec3(a, 0.0, 0.0)", "ElevationGrid { xDimension 2 zDimension 2 xSpacing 8 zSpacing 8 height [ 0 0 0 0 ] "
       "attrib FloatVertexAttribute { name \"a\" numComponents 1 value [ 0 1 0 1 ] } }", black, red,
       "gl_ModelViewProjectionMatrix * vec4(gl_Vertex.x - 4.0, 4.0 - gl_Vertex.z, 0.0, 1.0)");

  SoX3DScene * scene = readClassic("Shape { geometry " + quad + coord + " attrib [ FloatVertexAttribute { name \"a\" numComponents 1 value [ 0 1 1 0 ] } Matrix3VertexAttribute { name \"b\" value [" +
                                   three + " ] } Matrix4VertexAttribute { name \"c\" value [" + four + " ] } ] } }");
  check(scene != NULL, "read");
  checkWritten(scene, "attributes");
  scene->unref();
}

// Shows a scene through its own camera.
struct CameraView : public ShaderView {
  CameraView(const std::string & text) : ShaderView(text) {
    SoCamera * camera = this->user.scene->getCamera();
    camera->nearDistance = 1.0f;
    camera->farDistance = 100.0f;
    this->user.root->replaceChild(0, camera);
  }
  SbVec3f look(int x = 50, int y = 50) {
    (void) this->user.scene->getCamera(); // has the current values
    return ShaderView::look(x, y);
  }
};

// The color of a pixel of a scene.
SbVec3f getColor(const std::string & scene, int x = 50, int y = 50)
{
  static bool first = true; // the first context can have a warning
  if (first) (void) CameraView("Group { }").look();
  first = false;
  Messages messages;
  CameraView view(scene);
  const SbVec3f color = view.look(x, y);
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
  return color;
}

void expectColor(const std::string & what, const std::string & scene, const SbVec3f & expected, int x = 50, int y = 50)
{
  const SbVec3f color = getColor(scene, x, y);
  check(nearColor(color, expected), what + ": " + eventText(color));
}

const std::string orthoView = "OrthoViewpoint { }\n"; // -1 to 1
// All corners have another color: x is red, y is green, back is blue.
const std::string cornerImage = "[ 3 2 2 2 0x000000 0xff0000 0x00ff00 0xffff00 0x0000ff 0xff00ff 0x00ffff 0xffffff ]";

std::string textured3(const std::string & geometry, const std::string & appearance = "", const std::string & mode = "CLAMP_TO_EDGE")
{
  return orthoView + "Shape { appearance Appearance { texture PixelTexture3D { image " + cornerImage +
    " textureProperties TextureProperties { boundaryModeS \"" + mode + "\" boundaryModeT \"" + mode + "\" boundaryModeR \"" + mode + "\" minificationFilter \"NEAREST_PIXEL\" magnificationFilter \"NEAREST_PIXEL\" } } " + appearance + " } geometry " + geometry + " }";
}

// The scenes in examples/x3d can be read, drawn and written, and the ones to click on work.
void testExampleScenes()
{
  setTime(1000);
  const auto read = [](const std::string & name) {
    SoInput in;
    check(in.openFile((std::string(COIN_X3D_EXAMPLES) + "/" + name).c_str()), name + " is there");
    SoX3DScene * scene = SoX3DDB::readAll(&in);
    check(scene != NULL, name + " is read");
    scene->ref();
    return scene;
  };
  double now = 1000;
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  for (const std::string name : { "hello.x3dv", "animation.x3d", "interaction.x3dv", "prototype.x3dv", "script.x3dv", "inline.x3dv", "part.x3dv",
                                  "physics.x3dv", "particles.x3dv", "layers.x3dv" }) {
    // Only what was not compiled in can have a warning.
    bool warns = false;
#ifndef HAVE_X3D_SCRIPTING
    warns = warns || name == "script.x3dv";
#endif // !HAVE_X3D_SCRIPTING
#ifndef HAVE_X3D_PHYSICS
    warns = warns || name == "physics.x3dv";
#endif // !HAVE_X3D_PHYSICS
    static bool first = true; // the first context can have a warning
    if (first) (void) CameraView("Group { }").look();
    first = false;
    Messages messages;
    SoX3DScene * scene = read(name);
    SoSeparator * root = new SoSeparator;
    root->ref();
    SoPerspectiveCamera * camera = scene->getCamera();
    camera->nearDistance = 0.1f;
    camera->farDistance = 100;
    root->addChild(camera);
    root->addChild(new SoDirectionalLight);
    root->addChild(scene);
    for (int i = 0; i < 40; i++) {
      setTime(now += 0.05);
      processSensors();
      if (i % 10 == 9) {
        (void) scene->getCamera();
        if (!renderer.render(root)) throw Skip();
      }
    }
    std::set<std::vector<int> > colors;
    for (int x = 1; x < 100; x += 2) for (int y = 1; y < 100; y += 2) {
      const SbVec3f color = pixel(renderer, x, y);
      std::vector<int> value;
      for (int i = 0; i < 3; i++) value.push_back(int(color[i] * 255));
      colors.insert(value);
    }
    check(colors.size() >= 3, name + " can be seen: " + std::to_string(colors.size()));
    for (const SoX3DWriteAction::Encoding encoding : { SoX3DWriteAction::CLASSIC, SoX3DWriteAction::XML }) {
      check(!writeX3D(scene, encoding).empty(), name + " is written");
    }
    check(messages.errors.empty() && (warns || messages.warnings.empty()), name + ": " + messages.errors + messages.warnings);
    root->unref();
    scene->unref();
  }

  // The lamp is on while the button is down.
  SoX3DScene * scene = read("interaction.x3dv");
  SoX3DBooleanFilter * filter = static_cast<SoX3DBooleanFilter *>(scene->getNamedNode("ON"));
  const SoX3DSwitch * lamp = static_cast<const SoX3DSwitch *>(scene->getNamedNode("LIGHT"));
  for (int i = 0; i < 4; i++) {
    filter->set_boolean.setValue(i % 2 == 0);
    processSensors();
    check(lamp->whichChoice.getValue() == (i % 2 ? 0 : 1), "lamp");
  }
  scene->unref();
}

// Counts how often it is drawn without a render cache of the nodes above it.
class CountingGroup : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_HEADER(CountingGroup);
public:
  static void initClass(void) { SO_NODE_INIT_CLASS(CountingGroup, SoSeparator, "Separator"); }
  CountingGroup(void) { SO_NODE_CONSTRUCTOR(CountingGroup); }
  void GLRenderBelowPath(SoGLRenderAction * action) override { count++; inherited::GLRenderBelowPath(action); }
  static int count;
protected:
  virtual ~CountingGroup() { }
};
int CountingGroup::count = 0;
SO_NODE_SOURCE(CountingGroup);

// What was made faster for large scenes must not change the results.
void testLargeScenes()
{
  setTime(1000);
  CountingGroup::initClass();

  // Nodes which are used several times do not prevent render caches of what is around them.
  const std::string box = "Shape { appearance Appearance { material DEF M Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } } geometry Rectangle2D { size 0.3 0.3 } }";
  for (const std::string shared : { "DEF S " + box, "DEF S Group { children " + box + " }", "DEF S Transform { children [ " + box + " Group { } ] }" }) {
    std::string text = orthoView + "DEF G Group { children [ ";
    for (int i = 0; i < 4; i++) {
      text += "DEF T" + std::to_string(i) + " Transform { translation " + (i % 2 ? "0.5 " : "-0.5 ") + (i / 2 ? "0.5" : "-0.5") + " 0 children " + (i ? "USE S" : shared) + " }\n";
    }
    text += "] }";
    CameraView view(text);
    const auto see = [&](const std::string & what, const SbVec3f & color, const SbVec3f & moved) {
      for (int i = 0; i < 12; i++) {
        const std::string when = what + ", frame " + std::to_string(i);
        check(nearColor(view.look(25, 25), moved), when + ", first");
        for (int j = 1; j < 4; j++) check(nearColor(pixel(view.renderer, j % 2 ? 75 : 25, j / 2 ? 75 : 25), color), when);
        check(nearColor(pixel(view.renderer, 50, 50), SbVec3f(0, 0, 0)), when + ", middle");
      }
    };
    const SbVec3f red(1, 0, 0), green(0, 1, 0), black(0, 0, 0);
    see("shared", red, red);
    view.get<SoX3DMaterial>("M")->emissiveColor.setValue(0, 1, 0);
    see("another color", green, green);
    view.get<SoX3DTransform>("T0")->translation.setValue(-0.5f, -5, 0);
    see("moved", green, black);
    for (int i = 0; i < 90; i++) {
      view.get<SoX3DTransform>("T0")->translation.setValue(-0.5f, i % 2 ? -5.0f : -0.5f, 0);
      check(nearColor(view.look(25, 25), i % 2 ? black : green), "animated");
      check(nearColor(pixel(view.renderer, 75, 75), green), "beside what is animated");
    }

    // The scene around it has a cache after some frames, and again after a change. This takes
    // longer if something was animated before.
    for (const bool animated : { false, true }) {
      CameraView still(text);
      CountingGroup * counting = new CountingGroup;
      counting->addChild(still.get<SoNode>("S"));
      still.get<SoX3DTransform>("T1")->replaceChild(0, counting);
      const auto isCached = [&](const int frames) {
        for (int i = 0; i < frames; i++) (void) still.look();
        const int before = CountingGroup::count;
        check(before > 0 && nearColor(still.look(75, 25), red), "drawn");
        return CountingGroup::count == before;
      };
      for (int i = 0; i < 20 && animated; i++) {
        still.get<SoX3DTransform>("T0")->translation.setValue(-0.5f, -0.5f, i * 0.01f);
        check(nearColor(still.look(25, 25), red), "animated before");
      }
      check(isCached(animated ? 80 : 12), animated ? "cache after an animation" : "cache");
      still.get<SoX3DTransform>("T0")->translation.setValue(-0.5f, -0.4f, 0);
      check(isCached(12), "cache after a change");
    }
  }

  // The matrix of a node does not depend on X3D nodes before it, but on others.
  SoX3DScene * scene = readClassic("DEF A Transform { translation 1 0 0 children [ Transform { translation 5 5 5 } DEF B Transform { translation 0 2 0 children [ "
                                   "TimeSensor { enabled FALSE } DEF C Transform { translation 0 0 3 } ] } ] }");
  const auto position = [&](SoNode * node) {
    SoSearchAction search;
    search.setNode(node);
    search.apply(scene);
    check(search.getPath() != NULL, "path");
    SoGetMatrixAction action(SbViewportRegion(100, 100));
    action.apply(search.getPath());
    SbVec3f result, back;
    action.getMatrix().multVecMatrix(SbVec3f(0, 0, 0), result);
    action.getInverse().multVecMatrix(result, back);
    check(near(back, SbVec3f(0, 0, 0)), "inverse");
    return result;
  };
  SoX3DTransform * a = static_cast<SoX3DTransform *>(scene->getNamedNode("A"));
  SoX3DTransform * b = static_cast<SoX3DTransform *>(scene->getNamedNode("B"));
  SoNode * c = scene->getNamedNode("C");
  check(near(position(c), SbVec3f(1, 2, 3)), "matrix");
  SoTranslation * translation = new SoTranslation;
  translation->translation.setValue(10, 0, 0);
  b->insertChild(translation, 0);
  check(near(position(c), SbVec3f(11, 2, 3)), "with another node");
  SoTranslation * second = new SoTranslation;
  second->translation.setValue(0, 10, 0);
  scene->insertChild(second, 0);
  check(near(position(c), SbVec3f(11, 12, 3)), "with another node in the scene");
  b->removeChild(translation);
  scene->removeChild(second);
  processSensors();
  check(near(position(c), SbVec3f(1, 2, 3)), "without them");
  a->insertChild(NULL, 0);
  check(near(position(c), SbVec3f(1, 2, 3)), "with NULL");
  scene->unref();

  // Sensors have the place of their own group.
  std::string sensors = "Viewpoint { position 40 0 0 }\n";
  for (int i = 0; i < 100; i++) sensors += "Transform { translation " + std::to_string(i) + " 0 0 children DEF P" + std::to_string(i) + " ProximitySensor { size 0.5 1 1 } }\n";
  {
    CameraView view(sensors);
    for (int i = 0; i < 3; i++) { (void) view.look(); setTime(1001 + i); processSensors(); }
    for (int i = 0; i < 100; i++) {
      check((view.get<SoX3DProximitySensor>(("P" + std::to_string(i)).c_str())->isActive.getValue() != 0) == (i == 40), "sensor " + std::to_string(i));
    }
  }

  // Characters are shared, also if other nodes with them are changed or removed.
  const auto triangles = [](SoNode * node) { return getTriangles(node).points; };
  scene = readClassic("Shape { geometry DEF X Text { string \"abcabc\" } }\nShape { geometry DEF Y Text { string \"cab\" } }");
  SoX3DText * x = static_cast<SoX3DText *>(scene->getNamedNode("X")), * y = static_cast<SoX3DText *>(scene->getNamedNode("Y"));
  const std::vector<SbVec3f> first = triangles(x), other = triangles(y);
  check(!first.empty() && !other.empty(), "text");
  x->string = "xyz";
  check(triangles(x) != first && triangles(y) == other, "another string");
  x->string = "";
  check(triangles(x).empty() && triangles(y) == other, "no string");
  x->string = "abcabc";
  check(triangles(x) == first, "the first string again");
  scene->removeChild(1);
  check(triangles(x) == first, "without the other node");
  scene->unref();

  // Long values are in several of the blocks which are given to Expat.
  const int num = 600000;
  std::string numbers;
  for (int i = 0; i < num; i++) numbers += std::to_string(i) + (i % 3 == 2 ? ", " : " ");
  scene = readXml("<Shape><IndexedLineSet DEF='L' coordIndex='" + numbers + "'/></Shape><Group DEF='END'/>");
  check(scene != NULL && scene->getNamedNode("END"), "long value");
  const SoMFInt32 & index = static_cast<SoX3DIndexedLineSet *>(scene->getNamedNode("L"))->coordIndex;
  check(index.getNum() == num, "number of values");
  for (int i = 0; i < num; i++) if (index[i] != i) check(false, "value " + std::to_string(i));
  scene->unref();
}

// Only the lights have ambient light, as in the lighting equation of the standard.
void testAmbient()
{
  const std::string shape = "Shape { appearance Appearance { material Material { ambientIntensity 1 diffuseColor 1 1 1 } } geometry Rectangle2D { size 4 4 } }";
  const std::string away = "DirectionalLight { direction 0 0 1 global TRUE ambientIntensity ";
  const SbVec3f black(0, 0, 0), half(0.5f, 0.5f, 0.5f);
  expectColor("no ambient light", orthoView + away + "0 }" + shape, black);
  expectColor("ambient light", orthoView + away + "0.5 }" + shape, half);
  expectColor("with fog", orthoView + away + "0 } Fog { color 1 1 1 visibilityRange 100000 }" + shape, black);
  expectColor("in layers", "LayerSet { activeLayer 1 order [ 1 ] layers Layer { children [ " + orthoView + away + "0 }" + shape + " ] } }", black);

  // What an application has set is kept.
  CameraView view(orthoView + away + "0 }" + shape);
  SoEnvironment * environment = new SoEnvironment;
  environment->ambientIntensity = 0.5f;
  view.user.root->insertChild(environment, 0);
  check(nearColor(view.look(), half), "ambient light of the application");
  view.user.root->removeChild(environment);
  check(nearColor(view.look(), black), "without the application's light");

  // Nodes after the scene have the default again.
  SoSeparator * after = new SoSeparator;
  SoMaterial * material = new SoMaterial;
  material->ambientColor.setValue(1, 1, 1);
  material->diffuseColor.setValue(0, 0, 0);
  after->addChild(material);
  SoTranslation * front = new SoTranslation;
  front->translation.setValue(0, 0, 2);
  after->addChild(front);
  after->addChild(new SoCube);
  view.user.root->addChild(after);
  check(nearColor(view.look(), SbVec3f(0.2f, 0.2f, 0.2f)), "a shape after the scene");
}

void testTexture3D()
{
  const SbVec3f red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), black(0, 0, 0), yellow(1, 1, 0), white(1, 1, 1), magenta(1, 0, 1), cyan(0, 1, 1);
  const char * const shapes[] = {
    "Box { size 2 2 2 }", "Cylinder { height 2 }", "Cone { height 2 }", "Sphere { radius 1 }",
    "IndexedFaceSet { coord Coordinate { point [ -1 -1 1 1 -1 1 1 1 1 -1 1 1 0 0 -1 ] } coordIndex [ 0 1 2 3 -1 0 1 4 -1 ] }",
    "IndexedFaceSet { coord CoordinateDouble { point [ -1 -1 1 1 -1 1 1 1 1 -1 1 1 0 0 -1 ] } coordIndex [ 0 1 2 3 -1 0 1 4 -1 ] }"
  };
  for (const char * shape : shapes) {
    // The coordinates are from the bounding box, and the front is the first image.
    expectColor(std::string("left bottom of ") + shape, textured3(shape), black, 40, 30);
    expectColor(std::string("right bottom of ") + shape, textured3(shape), red, 60, 30);
    expectColor(std::string("left top of ") + shape, textured3(shape), green, 46, 60);
    expectColor(std::string("right top of ") + shape, textured3(shape), yellow, 54, 60);
  }
  {
    // From behind.
    const std::string back = replaceAll(textured3("Box { size 2 2 2 }"), "OrthoViewpoint { }", "OrthoViewpoint { position 0 0 -10 orientation 0 1 0 3.14159265 }");
    expectColor("back, left bottom", back, magenta, 30, 30);
    expectColor("back, right top", back, cyan, 70, 70);
  }

  const std::string quad = "IndexedFaceSet { coord Coordinate { point [ -1 -1 0 1 -1 0 1 1 0 -1 1 0 ] } coordIndex [ 0 1 2 3 -1 ] ";
  expectColor("coordinates", textured3(quad + "texCoord TextureCoordinate3D { point [ 0 0 0.75 1 0 0.75 1 1 0.75 0 1 0.75 ] } }"), white, 75, 75);
  expectColor("coordinates 4D", textured3(quad + "texCoord TextureCoordinate4D { point [ 0 0 1.5 2 2 0 1.5 2 2 2 1.5 2 0 2 1.5 2 ] } }"), magenta, 75, 25);
  expectColor("transform", textured3(quad + "texCoord TextureCoordinate3D { point [ 0 0 0 1 0 0 1 1 0 0 1 0 ] } }",
                                     "textureTransform TextureTransform3D { translation 0 0 0.75 }"), blue, 25, 25);
  // The matrix has the translation in the last row.
  expectColor("matrix", textured3(quad + "texCoord TextureCoordinate3D { point [ 0 0 0 1 0 0 1 1 0 0 1 0 ] } }",
                                  "textureTransform TextureTransformMatrix3D { matrix 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0.75 1 }"), blue, 25, 25);
  const std::string far = quad + "texCoord TextureCoordinate3D { point [ 1 0 1.25 2 0 1.25 2 1 1.25 1 1 1.25 ] } }";
  expectColor("clamped", textured3(far), magenta, 25, 25);
  expectColor("repeated", textured3(far, "", "REPEAT"), black, 25, 25);
  // The fields of the texture are only used without properties.
  const std::string same = "OrthoViewpoint { } Shape { appearance Appearance { texture PixelTexture3D { image " + cornerImage + " FIELDS } } geometry " + quad +
    "texCoord TextureCoordinate3D { point [ 1.25 0.25 1.25 1.25 0.25 1.25 1.25 0.25 1.25 1.25 0.25 1.25 ] } } }";
  expectColor("clamped, without properties", replaceAll(same, "FIELDS", ""), magenta);
  expectColor("repeated S", replaceAll(same, "FIELDS", "repeatS TRUE"), blue);
  expectColor("repeated R", replaceAll(same, "FIELDS", "repeatR TRUE"), red);

  // The images of a composed texture are the layers.
  const std::string composed = replaceAll(textured3(quad + "texCoord TextureCoordinate3D { point [ 0 0 DEPTH 1 0 DEPTH 1 1 DEPTH 0 1 DEPTH ] } }"),
    "PixelTexture3D { image " + cornerImage, "ComposedTexture3D { texture [ PixelTexture { image 1 1 3 0xff0000 } PixelTexture { image 1 1 3 0x0000ff } ]");
  expectColor("first layer", replaceAll(composed, "DEPTH", "0.25"), red);
  expectColor("second layer", replaceAll(composed, "DEPTH", "0.75"), blue);
  {
    CameraView view(replaceAll(replaceAll(composed, "DEPTH", "0.25"), "PixelTexture { image 1 1 3 0xff0000 }", "DEF P PixelTexture { image 1 1 3 0xff0000 }"));
    check(nearColor(view.look(), red), "before the change");
    check(view.get<SoX3DPixelTexture>("P")->image.set("1 1 3 0x00ff00"), "image");
    check(nearColor(view.look(), green), "changed layer");
  }
  expectWarning(std::string(classicHeader) + "COMPONENT Texturing3D:2\n" + "Group { }", "");

  // Shaders can use them.
  needShaders();
  checkColor("sampler3D", shaderScene("initializeOnly SFNode volume PixelTexture3D { image " + cornerImage +
    " textureProperties TextureProperties { minificationFilter \"NEAREST_PIXEL\" magnificationFilter \"NEAREST_PIXEL\" } }",
    "uniform sampler3D volume;", "texture3D(volume, vec3(0.25, 0.75, 0.75)).rgb, 1.0"), cyan);
}

// ---- files with volumes

void addBytes(std::string & file, unsigned int value, int num) { file += bytes(value, num); }

std::string dicomElement(unsigned int group, unsigned int element, const std::string & vr, const std::string & value)
{
  std::string result = bytes(group, 2) + bytes(element, 2) + vr;
  if (vr == "OB" || vr == "OW") result += bytes(0, 2) + bytes((unsigned int) value.size(), 4);
  else result += bytes((unsigned int) value.size(), 2);
  return result + value;
}

void checkVolume(const std::string & name, const std::string & file, const SbVec3s & size, int components, const std::vector<int> & expected)
{
  writeFile(name, file);
  Messages messages;
  SoX3DScene * scene = readClassic("Shape { appearance Appearance { texture DEF T ImageTexture3D { url \"x3dprototest/" + name + "\" } } }");
  check(scene != NULL, name);
  SbVec3s actual;
  int num;
  const unsigned char * data = static_cast<SoX3DTexture3DNode *>(scene->getNamedNode("T"))->getImage().getValue(actual, num);
  if (expected.empty()) check(data == NULL && messages.warnings.find(name) != std::string::npos, name + " is not refused: " + messages.warnings);
  else {
    check(messages.warnings.empty(), messages.warnings);
    check(data && actual == size && num == components, name + ": size " + std::to_string(actual[0]) + " " + std::to_string(actual[1]) + " " +
          std::to_string(actual[2]) + ", " + std::to_string(num));
    for (size_t i = 0; i < expected.size(); i++) {
      check(std::abs(int(data[i]) - expected[i]) <= 1, name + ": byte " + std::to_string(i) + " is " + std::to_string(int(data[i])));
    }
  }
  scene->unref();
  remove(("x3dprototest/" + name).c_str());
}

void testVolumeFiles()
{
  check(makeDirectory("x3dprototest"), "directory");
  const std::string values("\x00\x20\x40\x60\x80\xa0\xc0\xff", 8);
  const std::vector<int> same = { 0, 0x20, 0x40, 0x60, 0x80, 0xa0, 0xc0, 0xff };
  const std::vector<int> flipped = { 0x40, 0x60, 0, 0x20, 0xc0, 0xff, 0x80, 0xa0 }; // the first row of these files is the top one
  const SbVec3s cube(2, 2, 2);
  const std::string nrrd = "NRRD0004\n# comment\ntype: uchar\ndimension: 3\nsizes: 2 2 2\nencoding: ";
  checkVolume("a.nrrd", nrrd + "raw\n\n" + values, cube, 1, same);
  checkVolume("b.nrrd", nrrd + "ascii\n\n0 32 64 96 128 160 192 255\n", cube, 1, same);
  checkVolume("c.nrrd", nrrd + "raw\n\nabc", cube, 1, std::vector<int>());
  checkVolume("d.nrrd", nrrd + "unknown\n\n" + values, cube, 1, std::vector<int>());

  std::string dds = "DDS " + bytes(124, 4) + bytes(0x801007, 4) + bytes(2, 4) + bytes(2, 4) + bytes(2, 4) + bytes(2, 4) + bytes(0, 4) + std::string(44, '\0') +
    bytes(32, 4) + bytes(0x20000, 4) + bytes(0, 4) + bytes(8, 4) + bytes(0xff, 4) + std::string(12, '\0') +
    bytes(0x401008, 4) + bytes(0x200000, 4) + std::string(12, '\0');
  check(dds.size() == 128, "size of the header");
  checkVolume("a.dds", dds + values, cube, 1, flipped);
  checkVolume("b.dds", dds + "abc", cube, 1, std::vector<int>());

  const std::string meta = std::string(128, '\0') + "DICM" + dicomElement(2, 0x10, "UI", std::string("1.2.840.10008.1.2.1\0", 20));
  const std::string common = dicomElement(0x28, 2, "US", bytes(1, 2)) + dicomElement(0x28, 4, "CS", "MONOCHROME2 ") + dicomElement(0x28, 8, "IS", "2 ") +
    dicomElement(0x28, 0x10, "US", bytes(2, 2)) + dicomElement(0x28, 0x11, "US", bytes(2, 2)) + dicomElement(0x28, 0x100, "US", bytes(8, 2)) +
    dicomElement(0x28, 0x101, "US", bytes(8, 2)) + dicomElement(0x28, 0x102, "US", bytes(7, 2)) + dicomElement(0x28, 0x103, "US", bytes(0, 2));
  checkVolume("a.dcm", meta + common + dicomElement(0x7fe0, 0x10, "OW", values), cube, 1, flipped);
  checkVolume("b.dcm", meta + common, cube, 1, std::vector<int>());
  checkVolume("a.xyz", "nothing", cube, 1, std::vector<int>());
}

void testClipPlanes()
{
  const SbVec3f white(1, 1, 1), black(0, 0, 0), blue(0, 0, 1);
  const std::string box = "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry Box { size 2 2 2 solid FALSE } } ";
  const std::string plane = "ClipPlane { plane 1 0 0 0 } "; // keeps x > 0
  struct { const char * what; std::string scene; bool left, right; } const cases[] = {
    { "none", box, true, true },
    { "root", box + plane, false, true },
    { "disabled", box + "ClipPlane { enabled FALSE plane 1 0 0 0 }", true, true },
    { "distance", box + "ClipPlane { plane 1 0 0 0.75 }", true, true },
    { "distance beyond", box + "ClipPlane { plane 1 0 0 -0.75 }", false, false },
    { "own group", "Group { children [ " + box + plane + "] }", false, true },
    { "other group", "Group { children [ " + plane + "] } " + box, true, true },
    { "static group", "StaticGroup { children [ " + box + plane + "] }", false, true },
    { "transformed", "Transform { rotation 0 0 1 3.14159265 children [ " + plane + box + "] }", true, false },
    { "below", "Group { children [ " + plane + "Transform { rotation 0 0 1 3.14159265 children [ " + box + "] } ] }", false, true },
    { "two", box + plane + "ClipPlane { plane -1 0 0 0 }", false, false },
    { "background", "Background { skyColor 1 1 1 } " + plane, false, true },
    { "background of a group", "Group { children [ Background { skyColor 1 1 1 } " + plane + "] }", false, true },
    { "background elsewhere", "Group { children [ " + plane + "] } Background { skyColor 1 1 1 } ", true, true }
  };
  for (const auto & c : cases) {
    // The background is seen from the viewer.
    const std::string scene = orthoView + c.scene;
    const bool background = std::string(c.what).find("background") == 0;
    const std::string used = background ? "Viewpoint { } " + c.scene : scene;
    expectColor(std::string(c.what) + ", left", used, c.left ? white : black, 30, 50);
    expectColor(std::string(c.what) + ", right", used, c.right ? white : black, 70, 50);
    if (background) continue;
    // What is not visible can not be picked.
    Messages messages;
    CameraView view(scene);
    (void) view.look();
    for (int side = 0; side < 2; side++) {
      SoRayPickAction pick(SbViewportRegion(100, 100));
      pick.setPoint(SbVec2s(side ? 70 : 30, 50));
      pick.apply(view.user.root);
      check((pick.getPickedPoint() != NULL) == (side ? c.right : c.left), std::string(c.what) + ": picking");
    }
  }
  // The planes do not stay for what follows, and the event is used.
  CameraView view(orthoView + box + "DEF C " + plane);
  check(nearColor(view.look(30, 50), black), "before the event");
  view.get<SoX3DClipPlane>("C")->plane = SbVec4f(-1, 0, 0, 0);
  check(nearColor(view.look(30, 50), white) && nearColor(view.look(70, 50), black), "after the event");
}

void testFillProperties()
{
  const SbVec3f white(1, 1, 1), black(0, 0, 0), green(0, 1, 0), red(1, 0, 0);
  const auto count = [&](const std::string & fields, const std::string & geometry, int numbers[3]) {
    CameraView view(orthoView + "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } fillProperties FillProperties { " +
                    fields + " } } geometry " + geometry + " }");
    (void) view.look();
    numbers[0] = numbers[1] = numbers[2] = 0;
    for (int y = 0; y < 100; y++) {
      for (int x = 0; x < 100; x++) {
        const SbVec3f color = pixel(view.renderer, x, y);
        if (nearColor(color, red)) numbers[0]++;
        else if (nearColor(color, green)) numbers[1]++;
        else if (nearColor(color, black)) numbers[2]++;
      }
    }
    check(numbers[0] + numbers[1] + numbers[2] == 10000, "other colors: " + fields);
  };
  const std::string box = "Box { size 4 4 4 }";
  int n[3];
  count("hatched FALSE", box, n);
  check(n[0] == 10000, "filled: " + std::to_string(n[0]) + " " + std::to_string(n[2]));
  count("hatched FALSE filled FALSE", box, n);
  check(n[2] == 10000, "nothing");
  std::set<int> different;
  for (int style = 1; style <= 6; style++) {
    count("hatchColor 0 1 0 hatchStyle " + std::to_string(style), box, n);
    check(n[1] > 200 && n[1] < 6000 && n[2] == 0, "filled and hatched: " + std::to_string(n[1]));
    const int lines = n[1];
    count("hatchColor 0 1 0 filled FALSE hatchStyle " + std::to_string(style), box, n);
    check(n[1] == lines && n[0] == 0, "only hatched: style " + std::to_string(style) + ", " + std::to_string(lines) + " " + std::to_string(n[1]) + " " + std::to_string(n[0]));
    different.insert(lines);
  }
  check(different.size() >= 2, "styles");
  // Colors of the vertices are not for the lines.
  count("hatchColor 0 1 0 filled FALSE", "IndexedFaceSet { color Color { color [ 1 0 0 ] } colorPerVertex FALSE coord Coordinate { point [ -2 -2 0 2 -2 0 0 4 0 ] } coordIndex [ 0 1 2 -1 ] }", n);
  check(n[1] > 200 && n[0] == 0, "with colors");
  // There is nothing to fill for lines.
  count("hatchColor 0 1 0", "IndexedLineSet { coord Coordinate { point [ -2 0 0 2 0 0 ] } coordIndex [ 0 1 -1 ] }", n);
  check(n[0] >= 98 && n[1] == 0, "lines");
}

void testOrthoViewpoint()
{
  const SbVec3f white(1, 1, 1), black(0, 0, 0);
  const std::string box = "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry Box { } } ";
  // The size does not depend on the distance.
  for (const char * z : { "5", "10", "50" }) {
    const std::string scene = std::string("OrthoViewpoint { position 0 0 ") + z + " fieldOfView [ -2 -2 2 2 ] } " + box;
    expectColor("inside", scene, white, 27, 50);
    expectColor("outside", scene, black, 22, 50);
  }
  // The extent does not need to be around the position.
  expectColor("shifted, inside", "OrthoViewpoint { fieldOfView [ -1 -1 3 3 ] } " + box, white, 3, 3);
  expectColor("shifted, outside", "OrthoViewpoint { fieldOfView [ -1 -1 3 3 ] } " + box, black, 53, 53);
  expectColor("scaled", "Transform { scale 2 2 2 children OrthoViewpoint { } } " + box, black, 20, 50);
  {
    CameraView view("DEF A OrthoViewpoint { fieldOfView [ -2 -2 2 2 ] } DEF B Viewpoint { position 0 0 10 } " + box);
    (void) view.look();
    SoX3DCamera * camera = static_cast<SoX3DCamera *>(view.user.scene->getCamera());
    check(camera->isOfType(SoX3DCamera::getClassTypeId()) && camera->orthographic.getValue(), "orthographic");
    // All of the extent is visible with other windows.
    for (float aspect : { 0.5f, 1.0f, 2.0f }) {
      const SbViewVolume volume = camera->getViewVolume(aspect);
      const float factor = aspect < 1.0f ? 1.0f / aspect : 1.0f; // as SoCamera does
      check(std::fabs(volume.getHeight() * factor - (aspect < 1.0f ? 8.0f : 4.0f)) < 1e-4f, "height for the aspect ratio");
      check(volume.getProjectionType() == SbViewVolume::ORTHOGRAPHIC, "type");
    }
    camera->scaleHeight(2.0f);
    check(camera->extent.getValue() == SbVec4f(-4, -4, 4, 4), "scaleHeight");
    camera->scaleHeight(0.5f);
    const float extent[] = { -1, -1, 1, 1 };
    view.get<SoX3DOrthoViewpoint>("A")->fieldOfView.setValues(0, 4, extent);
    check(nearColor(view.look(5, 50), white), "changed field of view");
    view.get<SoX3DViewpoint>("B")->set_bind.setValue(TRUE);
    check(nearColor(view.look(5, 50), black) && !camera->orthographic.getValue(), "perspective");
    check(view.user.scene->getCamera() == camera, "same camera");
    view.get<SoX3DViewpoint>("B")->set_bind.setValue(FALSE);
    check(nearColor(view.look(5, 50), white) && camera->orthographic.getValue(), "back");
  }
}

void testViewpointGroups()
{
  const std::string scene = "DEF A Viewpoint { description \"a\" } DEF G ViewpointGroup { description \"group\" size 4 4 4 children [ DEF B Viewpoint { description \"b\" } "
    "Transform { translation 1 0 0 children DEF C Viewpoint { description \"c\" } } ] } DEF D OrthoViewpoint { description \"d\" }";
  User user(scene, true);
  SoX3DViewpointGroup * group = user.get<SoX3DViewpointGroup>("G");
  check(group->isUsable(SbVec3f(1.5f, 0, 0)) && !group->isUsable(SbVec3f(2.5f, 0, 0)), "inside");
  group->size = SbVec3f(0, 0, 0);
  check(group->isUsable(SbVec3f(200, 0, 0)), "no size");
  // Viewpoints in the group can be bound in any case.
  group->displayed = FALSE;
  user.get<SoX3DViewpoint>("B")->set_bind.setValue(TRUE);
  processSensors();
  check(user.get<SoX3DViewpoint>("B")->isBound.getValue(), "bound");

  // Those of a group are left out if it is not displayed, or if the viewer is not in its box.
  const auto next = [](const std::string & fields) {
    SoX3DBrowser browser;
    SoX3DScene * scene = SoX3DBrowser::createX3DFromString(("DEF A Viewpoint { position 0 0 0 } Transform { translation 5 0 0 children ViewpointGroup { " + fields +
      " children DEF B Viewpoint { } } } DEF C OrthoViewpoint { }").c_str());
    check(scene != NULL, "scene with a group");
    browser.replaceWorld(scene);
    processSensors();
    browser.nextViewpoint();
    processSensors();
    return std::string(scene->getExecutionContext().getNodeName(scene->getBoundViewpoint()).getString());
  };
  check(next("") == "B" && next("displayed FALSE") == "C", "displayed");
  check(next("size 2 2 2") == "C" && next("size 2 2 2 center -5 0 0") == "B" && next("size 12 2 2") == "B", "size and center");
}

void testCurves2D()
{
  const auto shape = [](const std::string & text) { return readClassic("Shape { geometry DEF G " + text + " }"); };
  struct { const char * text; SbVec3f min, max; int triangles, lines; } const cases[] = {
    { "Arc2D { startAngle 0 endAngle 1.57079633 radius 2 }", SbVec3f(0, 0, 0), SbVec3f(2, 2, 0), 0, 1 },
    { "Arc2D { startAngle 0 endAngle 0 radius 2 }", SbVec3f(-2, -2, 0), SbVec3f(2, 2, 0), 0, 1 },
    { "Circle2D { radius 3 }", SbVec3f(-3, -3, 0), SbVec3f(3, 3, 0), 0, 1 },
    { "ArcClose2D { startAngle 0 endAngle 1.57079633 radius 2 closureType \"PIE\" }", SbVec3f(0, 0, 0), SbVec3f(2, 2, 0), 1, 0 },
    { "ArcClose2D { startAngle 0 endAngle 1.57079633 radius 2 closureType \"CHORD\" }", SbVec3f(0, 0, 0), SbVec3f(2, 2, 0), 1, 0 },
    { "Disk2D { outerRadius 2 }", SbVec3f(-2, -2, 0), SbVec3f(2, 2, 0), 1, 0 },
    { "Disk2D { innerRadius 1 outerRadius 2 }", SbVec3f(-2, -2, 0), SbVec3f(2, 2, 0), 1, 0 },
    { "Disk2D { innerRadius 2 outerRadius 2 }", SbVec3f(-2, -2, 0), SbVec3f(2, 2, 0), 0, 1 }
  };
  for (const auto & c : cases) {
    SoX3DScene * scene = shape(c.text);
    check(scene != NULL, c.text);
    const SbBox3f box = getBox(scene);
    check(!box.isEmpty() && (box.getMin() - c.min).length() < 0.02f && (box.getMax() - c.max).length() < 0.02f,
          std::string(c.text) + ": " + eventText(box.getMin()) + " to " + eventText(box.getMax()));
    SoGetPrimitiveCountAction action;
    action.apply(scene);
    check((action.getTriangleCount() > 0) == (c.triangles > 0) && (action.getLineCount() > 0) == (c.lines > 0), std::string(c.text) + ": primitives");
    scene->unref();
  }
  const SbVec3f white(1, 1, 1), black(0, 0, 0);
  const std::string view = "OrthoViewpoint { fieldOfView [ -2 -2 2 2 ] } Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry ";
  expectColor("hole", view + "Disk2D { innerRadius 1 outerRadius 2 } }", black);
  expectColor("ring", view + "Disk2D { innerRadius 1 outerRadius 2 } }", white, 88, 50);
  expectColor("pie", view + "ArcClose2D { radius 2 closureType \"PIE\" } }", white, 55, 55);
  expectColor("chord", view + "ArcClose2D { radius 2 closureType \"CHORD\" } }", black, 55, 55);
  expectColor("chord, outside", view + "ArcClose2D { radius 2 closureType \"CHORD\" } }", white, 83, 83);
}

// ---- volumes, which are 2 x 2 x 2 and fill the view

std::string pixels3(const std::string & field, const std::string & image, bool nearest = true)
{
  return field + " PixelTexture3D { image [ " + image + " ] " +
    (nearest ? "textureProperties TextureProperties { minificationFilter \"NEAREST_PIXEL\" magnificationFilter \"NEAREST_PIXEL\" } " : "") + "} ";
}

std::string volume(const std::string & image, const std::string & style = "", const std::string & fields = "")
{
  return orthoView + "VolumeData { dimensions 2 2 2 " + pixels3("voxels", image) + fields + (style.empty() ? "" : " renderStyle " + style) + " }";
}

void testVolumes()
{
  needShaders();
  const SbVec3f black(0, 0, 0), white(1, 1, 1), red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), yellow(1, 1, 0), cyan(0, 1, 1), magenta(1, 0, 1);
  const auto gray = [](float value) { return SbVec3f(value, value, value); };

  // The first color and opacity for each number of components.
  expectColor("1 component", volume("1 1 1 1 0x80"), gray(0.252f));
  expectColor("2 components", volume("2 1 1 1 0xff80"), gray(0.502f));
  expectColor("3 components", volume("3 1 1 1 0xff0000"), SbVec3f(0.299f, 0, 0));
  expectColor("4 components", volume("4 1 1 1 0x00ff0080"), SbVec3f(0, 0.502f, 0));
  expectColor("background", "Background { skyColor 0 0 1 } " + volume("4 1 1 1 0xff000080"), SbVec3f(0.502f, 0, 0.498f));
  expectColor("several voxels", volume("2 1 1 3 0xff80 0xff80 0xff80"), gray(0.876f));
  expectColor("nothing", volume("1 1 1 1 0"), black);

  // The first image is at the lowest z coordinate.
  const std::string corners = "4 2 2 2 0x000000ff 0xff0000ff 0x00ff00ff 0xffff00ff 0x0000ffff 0xff00ffff 0x00ffffff 0xffffffff";
  expectColor("front, left bottom", volume(corners), blue, 25, 25);
  expectColor("front, right bottom", volume(corners), magenta, 75, 25);
  expectColor("front, left top", volume(corners), cyan, 25, 75);
  const std::string behind = replaceAll(volume(corners), "OrthoViewpoint { }", "OrthoViewpoint { position 0 0 -10 orientation 0 1 0 3.14159265 }");
  expectColor("back, left bottom", behind, red, 25, 25);
  expectColor("back, left top", behind, yellow, 25, 75);

  // Another size, transformations and perspective.
  expectColor("dimensions, inside", replaceAll(volume("2 1 1 1 0xffff"), "2 2 2 voxels", "1 2 2 voxels"), white, 27, 50);
  expectColor("dimensions, outside", replaceAll(volume("2 1 1 1 0xffff"), "2 2 2 voxels", "1 2 2 voxels"), black, 23, 50);
  expectColor("mirrored", orthoView + "Transform { scale -1 1 1 children " + volume(corners).substr(orthoView.size()) + " }", magenta, 25, 25);
  expectColor("perspective", "Viewpoint { position 0 0 4 } " + volume(corners).substr(orthoView.size()), magenta, 60, 40);
  // The camera shows what is more than 1 away, which is 0.9 of the last voxel.
  expectColor("viewer inside", "Viewpoint { position 0 0 0.9 } " + volume("2 1 1 2 0xff80 0xff80").substr(orthoView.size()), gray(0.467f));

  // A plane, a line and a point.
  expectColor("plane", replaceAll(volume("2 1 1 1 0xff80"), "2 2 2 voxels", "1 1 0 voxels"), gray(0.502f), 30, 50);
  expectColor("plane, outside", replaceAll(volume("2 1 1 1 0xff80"), "2 2 2 voxels", "1 1 0 voxels"), black, 20, 50);
  expectColor("nothing without data", orthoView + "VolumeData { dimensions 2 2 2 }", black);
  for (const char * size : { "2 0 0 voxels", "0 0 0 voxels" }) (void) getColor(replaceAll(volume("2 1 1 1 0xffff"), "2 2 2 voxels", size));

  // Other shapes.
  const std::string box = "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } } geometry Box { size 1 1 0.5 } } ";
  const std::string thick = volume("4 1 1 4 0x0000ff80 0x0000ff80 0x0000ff80 0x0000ff80");
  for (int i = 0; i < 2; i++) {
    const auto with = [&](const char * z) {
      const std::string shape = std::string("Transform { translation 0 0 ") + z + " children " + box + " } ";
      return i ? thick + shape : shape + thick;
    };
    expectColor("in front", with("1.5"), red);
    // One and a half voxels are in front of it.
    expectColor("inside", with("0"), SbVec3f(0.354f, 0, 0.646f));
    expectColor("behind", with("-1.5"), SbVec3f(0.062f, 0, 0.938f));
  }
  {
    // It does not matter how transparent objects are drawn.
    const SoGLRenderAction::TransparencyType types[] = { SoGLRenderAction::NONE, SoGLRenderAction::SCREEN_DOOR, SoGLRenderAction::ADD, SoGLRenderAction::DELAYED_BLEND,
                                                         SoGLRenderAction::SORTED_OBJECT_BLEND, SoGLRenderAction::SORTED_OBJECT_SORTED_TRIANGLE_BLEND, SoGLRenderAction::WEIGHTED_BLEND };
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
      CameraView view(thick + " " + box);
      view.renderer.getGLRenderAction()->setTransparencyType(types[i]);
      const SbVec3f color = view.look();
      check(nearColor(color, SbVec3f(0.354f, 0, 0.646f)), "transparency type " + std::to_string(i) + ": " + eventText(color));
    }
    // The distance to the front is 9.
    const std::string fog = " Fog { color 0 1 0 visibilityRange 20 }";
    const SbVec3f foggy = getColor(volume("4 1 1 1 0xff0000ff") + fog), shape = getColor(orthoView + replaceAll(box, "size 1 1 0.5", "size 2 2 0.01") + fog);
    check(foggy[1] > 0.1f && nearColor(foggy, shape), "fog: " + eventText(foggy) + " " + eventText(shape));
  }
  expectColor("clip plane", volume("2 1 1 1 0xffff") + " ClipPlane { plane 1 0 0 0 }", black, 30, 50);
  expectColor("clip plane, other side", volume("2 1 1 1 0xffff") + " ClipPlane { plane 1 0 0 0 }", white, 70, 50);
  expectColor("clip plane, half", volume("2 1 1 2 0xff80 0xff80") + " ClipPlane { plane 0 0 -1 0 }", gray(0.502f));
  {
    Messages messages;
    CameraView view(orthoView + "DEF VD VolumeData { dimensions 2 2 2 voxels DEF P PixelTexture3D { image [ 2 1 1 1 0xffff ] } renderStyle DEF S OpacityMapVolumeStyle { } }");
    check(nearColor(view.look(), white), "before the event");
    view.get<SoX3DPixelTexture3D>("P")->image.set("[ 4 1 1 1 0x00ff00ff ]");
    check(nearColor(view.look(), green), "other data");
    view.get<SoX3DOpacityMapVolumeStyle>("S")->enabled = FALSE;
    check(nearColor(view.look(), black), "not enabled");
    view.get<SoX3DOpacityMapVolumeStyle>("S")->enabled = TRUE;
    check(nearColor(view.look(), green), "enabled");
    for (int i = 0; i < 2; i++) {
      // Another context, which is destroyed before the scene.
      SoOffscreenRenderer other(SbViewportRegion(100, 100));
      check(other.render(view.user.root) && other.getBuffer()[(50 * 100 + 50) * 3 + 1] > 250, "another context");
      check(nearColor(view.look(), green), "first context");
    }
    check(nearColor(view.look(), green), "after the other context");
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setPoint(SbVec2s(50, 50));
    pick.apply(view.user.root);
    check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(pick.getPickedPoint()->getPoint()[0], pick.getPickedPoint()->getPoint()[1], 1)), "picking");
    checkBox(view.get<SoX3DVolumeData>("VD"), SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "bounding box");
    check(messages.warnings.empty(), messages.warnings);
  }
}

void testVolumeStyles()
{
  needShaders();
  const SbVec3f black(0, 0, 0), white(1, 1, 1), red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), yellow(1, 1, 0);
  const auto gray = [](float value) { return SbVec3f(value, value, value); };
  const auto normals = [](const char * color) { return pixels3("surfaceNormals", std::string("3 1 1 1 ") + color); };
  const std::string front = normals("0x8080ff"), back = normals("0x808000"), side = normals("0xff8080");
  const std::string solid = "2 1 1 1 0xffff", half = "2 1 1 1 0xff80", light = " DirectionalLight { direction 0 0 -1 ambientIntensity 1 }";

  // The first component is for the first dimension.
  const std::string map = "OpacityMapVolumeStyle { transferFunction PixelTexture { image 2 1 4 0xff0000ff 0x00ff0080 } }";
  expectColor("transfer function, 0", volume("1 1 1 1 0", map), red);
  expectColor("transfer function, 1", volume("1 1 1 1 0xff", map), SbVec3f(0, 0.502f, 0));
  expectColor("transfer function, two components", volume("2 1 1 1 0x00ff", "OpacityMapVolumeStyle { transferFunction PixelTexture { image 1 2 3 0xff0000 0x0000ff } }"), blue);
  expectColor("transfer function, three dimensions", volume("3 1 1 1 0x0000ff", "OpacityMapVolumeStyle { " +
              pixels3("transferFunction", "3 1 1 2 0xff0000 0x00ff00") + " }"), green);

  // There is no difference between voxels here.
  expectColor("boundary", volume(solid, "BoundaryEnhancementVolumeStyle { retainedOpacity 0.4 }"), gray(0.4f));
  expectColor("boundary, difference", volume("2 2 1 1 0x00ff 0xffff", "BoundaryEnhancementVolumeStyle { retainedOpacity 0.1 boundaryOpacity 0.4 opacityFactor 1 }"), gray(0.51f), 75, 50); // 0.3 twice

  expectColor("cartoon, front", volume(half, "CartoonVolumeStyle { orthogonalColor 1 0 0 1 " + front + "}"), SbVec3f(0.502f, 0, 0));
  expectColor("cartoon, second color", volume(solid, "CartoonVolumeStyle { " + normals("0xc680e9") + "}"), gray(0.625f));
  expectColor("cartoon, one color", volume(solid, "CartoonVolumeStyle { colorSteps 1 " + normals("0xc680e9") + "}"), white);
  expectColor("cartoon, hue", volume(solid, "CartoonVolumeStyle { colorSteps 3 orthogonalColor 1 0 0 1 parallelColor 0 1 0 1 " + normals("0xda80da") + "}"), yellow);
  expectColor("cartoon, back", volume(solid, "CartoonVolumeStyle { " + back + "}"), black);

  expectColor("edge, front", volume(solid, "EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 " + front + "}"), white);
  expectColor("edge, side", volume(solid, "EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 " + side + "}"), red);
  expectColor("edge, between", volume(solid, "EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 " + normals("0xda80da") + "}"), SbVec3f(1, 0.707f, 0.707f));
  expectColor("edge, no normal", volume(solid, "EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 }"), white);

  const std::string silhouette = "SilhouetteEnhancementVolumeStyle { silhouetteRetainedOpacity 0.2 silhouetteBoundaryOpacity 0.5 silhouetteSharpness 2 ";
  expectColor("silhouette, front", volume(solid, silhouette + front + "}"), gray(0.2f));
  expectColor("silhouette, side", volume(solid, silhouette + side + "}"), gray(0.7f));

  const std::string tone = "ToneMappedVolumeStyle { warmColor 1 0 0 0 coolColor 0 0 1 0 ";
  expectColor("tone, front", volume(half, tone + front + "}") + light, SbVec3f(0.502f, 0, 0));
  expectColor("tone, back", volume(solid, tone + back + "}") + light, blue);
  expectColor("tone, side", volume(solid, tone + side + "}") + light, SbVec3f(0.5f, 0, 0.5f));

  const auto shaded = [&](const std::string & fields) { return volume(solid, "ShadedVolumeStyle { " + fields + "}"); };
  const std::string material = "material Material { diffuseColor 0 0.5 0 ambientIntensity 0 transparency 0.5 } ";
  expectColor("shaded, no lighting", shaded(material), SbVec3f(0, 0.25f, 0));
  expectColor("shaded, front", shaded("lighting TRUE " + material + front) + light, SbVec3f(0, 0.25f, 0));
  expectColor("shaded, back", shaded("lighting TRUE " + material + back) + light, black);
  expectColor("shaded, voxel color", shaded("lighting TRUE " + front) + " DirectionalLight { direction 0 0 -1 color 1 0 0 intensity 0.5 }", SbVec3f(0.5f, 0, 0));
  expectColor("shaded, ambient", shaded("lighting TRUE material Material { diffuseColor 0 1 0 ambientIntensity 0.5 } " + back) + light, SbVec3f(0, 0.5f, 0));
  expectColor("shaded, specular", shaded("lighting TRUE material Material { diffuseColor 0 0 0 specularColor 0 0 1 ambientIntensity 0 } " + front) + light, blue);
  expectColor("shaded, emissive", shaded("lighting TRUE material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } "), red);
  {
    // The light is from above.
    const std::string column = "2 1 8 1 0xffc0 0xffc0 0xffc0 0xffc0 0xffc0 0xffc0 0xffc0 0xffc0";
    const std::string down = " DirectionalLight { direction 0 -1 0 }", up = normals("0x80ff80");
    const auto scene = [&](const char * shadows) { return volume(column, std::string("ShadedVolumeStyle { lighting TRUE shadows ") + shadows + " " + up + "}") + down; };
    const float without = getColor(scene("FALSE"), 50, 10)[0], with = getColor(scene("TRUE"), 50, 10)[0], top = getColor(scene("TRUE"), 50, 95)[0];
    check(without > 0.9f && with < 0.1f && top > 0.9f, "shadows: " + std::to_string(without) + " " + std::to_string(with) + " " + std::to_string(top));
  }

  // From the viewer: 50, 120, 10, 250.
  const std::string line = "1 1 1 4 250 10 120 50";
  expectColor("maximum", volume(line, "ProjectionVolumeStyle { }"), gray(250 / 255.0f));
  expectColor("local maximum", volume(line, "ProjectionVolumeStyle { intensityThreshold 0.3 }"), gray(120 / 255.0f));
  expectColor("minimum", volume(line, "ProjectionVolumeStyle { type \"MIN\" }"), gray(10 / 255.0f));
  expectColor("average", volume(line, "ProjectionVolumeStyle { type \"AVERAGE\" }"), gray(107.5f / 255.0f));
  expectColor("projection with alpha", volume("4 1 1 2 0xff000080 0x00000080", "ProjectionVolumeStyle { }"), gray(0.167f));

  // One after the other.
  expectColor("composed", volume(solid, "ComposedVolumeStyle { renderStyle [ " + silhouette + front + "} EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 " + side + "} ] }"), SbVec3f(0.2f, 0, 0));
  expectColor("composed, not enabled", volume(solid, "ComposedVolumeStyle { renderStyle [ " + silhouette + "enabled FALSE " + front + "} EdgeEnhancementVolumeStyle { edgeColor 1 0 0 1 " + side + "} ] }"), red);

  const auto blended = [&](const std::string & fields) { return volume("4 1 1 1 0xff0000ff", "BlendedVolumeStyle { " + pixels3("voxels", "4 1 1 1 0x0000ff80") + fields + " }"); };
  expectColor("blended", blended("weightConstant1 0.25 weightConstant2 0.5"), SbVec3f(0.25f * 0.501f, 0, 0.5f * 0.501f));
  expectColor("blended, functions", blended("weightFunction1 \"ONE_MINUS_ALPHA2\" weightFunction2 \"ALPHA1\""), SbVec3f(0.498f, 0, 1));
  expectColor("blended, table", blended("weightFunction1 \"TABLE\" weightTransferFunction1 PixelTexture { image 2 1 1 0 255 } weightConstant2 0"), red);
  expectColor("blended, style", blended("weightConstant1 0 weightConstant2 1 renderStyle ToneMappedVolumeStyle { warmColor 0 1 0 0 " + front + "}") + light, SbVec3f(0, 0.502f, 0));
  expectColor("blended, only one", volume("4 1 1 1 0xff0000ff", "BlendedVolumeStyle { weightConstant1 1 }"), red);
}

void testVolumeSegments()
{
  needShaders();
  const SbVec3f black(0, 0, 0), white(1, 1, 1), red(1, 0, 0), green(0, 1, 0);
  const auto gray = [](float value) { return SbVec3f(value, value, value); };
  const auto map = [](const char * color) { return std::string("OpacityMapVolumeStyle { transferFunction PixelTexture { image 1 1 3 ") + color + " } } "; };
  const auto segments = [&](const std::string & fields, const std::string & ids = "1 3 1 1 0 1 2") {
    return orthoView + "SegmentedVolumeData { dimensions 2 2 2 " + pixels3("voxels", "2 3 1 1 0xffff 0xffff 0xffff") + pixels3("segmentIdentifiers", ids, false) + fields + " }";
  };
  const std::string styles = "renderStyle [ " + map("0xff0000") + map("0x00ff00") + "] ";
  expectColor("segment 0", segments(styles), red, 10, 50);
  expectColor("segment 1", segments(styles), green, 50, 50);
  expectColor("segment 2", segments(styles), white, 90, 50);
  expectColor("segment 0, enabled", segments(styles + "segmentEnabled [ TRUE FALSE ]"), red, 10, 50);
  expectColor("segment 1, not enabled", segments(styles + "segmentEnabled [ TRUE FALSE ]"), black, 50, 50);
  expectColor("segment 2, not in the list", segments(styles + "segmentEnabled [ TRUE FALSE ]"), white, 90, 50);
  expectColor("only enabled", segments("segmentEnabled [ TRUE TRUE FALSE ]"), black, 90, 50);
  expectColor("another size", segments(styles, "1 2 1 1 1 1"), red, 50, 50);
  expectColor("with a projection", segments("renderStyle [ ProjectionVolumeStyle { } " + map("0x00ff00") + "]"), white, 10, 50);

  // Dark in front of bright, with the surface for 0.5 in the middle.
  const auto surface = [&](const std::string & fields, const std::string & image = "1 1 1 2 255 0") {
    return orthoView + "IsoSurfaceVolumeData { dimensions 2 2 2 " + pixels3("voxels", image, false) + fields + " }";
  };
  expectColor("surface", surface("surfaceValues 0.5"), gray(0.5f));
  expectColor("surface, higher", surface("surfaceValues 0.8"), gray(0.8f));
  expectColor("surface, out of range", surface("surfaceValues 1.5"), black);
  expectColor("no surface", surface(""), black);
  expectColor("tolerance", surface("surfaceValues 0.5 surfaceTolerance 0.9"), black);
  expectColor("surface to the viewer", surface("surfaceValues 0.5 renderStyle CartoonVolumeStyle { orthogonalColor 1 0 0 1 }"), red);
  expectColor("surface away from the viewer", surface("surfaceValues 0.5 renderStyle CartoonVolumeStyle { orthogonalColor 1 0 0 1 }", "1 1 1 2 0 255"), black);
  expectColor("gradients", surface("surfaceValues 0.5 renderStyle CartoonVolumeStyle { orthogonalColor 1 0 0 1 } " + pixels3("gradients", "3 1 1 1 0x8080ff"), "1 1 1 2 0 255"), red);
  // The one with the lowest value is in front.
  const std::string two = "renderStyle [ " + map("0xff0000") + map("0x00ff00") + "] ";
  expectColor("first of two", surface("surfaceValues [ 0.3 0.7 ] " + two), red);
  expectColor("order of the values", surface("surfaceValues [ 0.7 0.3 ] " + two), green);
  expectColor("from the other side", surface("surfaceValues [ 0.3 0.7 ] " + two, "1 1 1 2 0 255"), green);
  expectColor("step", surface("surfaceValues 0.7 contourStepSize 0.4 " + two), green);
  expectColor("step, negative", surface("surfaceValues 0.7 contourStepSize -0.4 " + two), green);
  expectColor("no step", surface("surfaceValues 0.7 " + two), red);
  {
    // Half of the light goes through each of them: 0.2, 0.4, 0.6 and 0.8.
    const std::string open = "renderStyle ShadedVolumeStyle { material Material { diffuseColor 1 1 1 transparency 0.5 } }";
    expectColor("one transparent surface", surface("surfaceValues 0.4 " + open), gray(0.5f));
    expectColor("four transparent surfaces", surface("surfaceValues 0.4 contourStepSize 0.2 " + open), gray(0.9375f));
  }
  check(SoX3DBrowser::isProfileSupported("MedicalInterchange"), "profile");
}

// ---- the nodes of package 7a

void testSplines()
{
  // Sets the fraction and returns the value of a node which is described in the Classic encoding.
  const auto scalar = [](const std::string & text, float fraction) {
    User user("DEF N " + text);
    SoNode * node = user.get<SoNode>("N");
    static_cast<SoSFFloat *>(node->getField("set_fraction"))->setValue(fraction);
    SoField * out = node->getField("value_changed") ? node->getField("value_changed") : node->getField("modifiedFraction_changed");
    return static_cast<SoSFFloat *>(out)->getValue();
  };
  const auto expect = [&](const std::string & what, const std::string & text, float fraction, float value) {
    const float found = scalar(text, fraction);
    check(std::fabs(found - value) < 1e-5f, what + ": " + std::to_string(found) + " instead of " + std::to_string(value));
  };
  const std::string spline = "SplineScalarInterpolator { ", three = spline + "key [ 0 1 2 ] keyValue [ 0 1 4 ] ";
  expect("at a key", three + "}", 1, 1);
  expect("before", three + "}", -1, 0);
  expect("after", three + "}", 3, 4);
  expect("first part", three + "}", 0.5f, 0.25f);
  expect("second part", three + "}", 1.5f, 2.75f);
  expect("other distance, first part", spline + "key [ 0 1 4 ] keyValue [ 0 1 4 ] }", 0.5f, 0.125f);
  expect("other distance, second part", spline + "key [ 0 1 4 ] keyValue [ 0 1 4 ] }", 2.5f, 2.625f);
  const std::string two = spline + "key [ 0 1 ] keyValue [ 0 1 ] keyVelocity [ 2 0 ] ";
  expect("velocity", two + "}", 0.5f, 0.75f);
  expect("normalized velocity", two + "normalizeVelocity TRUE }", 0.5f, 0.625f);
  expect("velocity of the ends", three + "keyVelocity [ 2 0 ] }", 0.5f, 0.5f);
  expect("velocity of all", three + "keyVelocity [ 0 4 0 ] }", 0.5f, 0);
  expect("wrong number of velocities", three + "keyVelocity [ 1 2 3 4 ] }", 0.5f, 0.25f);
  const std::string loop = spline + "key [ 0 1 2 3 ] keyValue [ 0 1 3 0 ] ";
  expect("not closed", loop + "}", 0.5f, 0.3125f);
  expect("closed", loop + "closed TRUE }", 0.5f, 0.1875f);
  expect("closed, with velocities", loop + "closed TRUE keyVelocity [ 0 0 ] }", 0.5f, 0.3125f);
  expect("closed, other values", three + "closed TRUE }", 0.5f, 0.25f);
  expect("one key", spline + "key 0 keyValue 5 }", 0.5f, 5);
  expect("no keys", spline + "}", 0.5f, 0);
  expect("same keys", spline + "key [ 0 1 1 1 2 ] keyValue [ 0 1 1 5 6 ] }", 1, 5);

  {
    User user("DEF A SplinePositionInterpolator { key [ 0 1 2 ] keyValue [ 0 0 0 1 1 1 4 1 0 ] }"
              "DEF B SplinePositionInterpolator2D { key [ 0 1 2 ] keyValue [ 0 0 1 1 4 1 ] }"
              "DEF C PositionInterpolator2D { key [ 0 1 ] keyValue [ 0 0 1 3 ] }"
              "DEF D CoordinateInterpolator2D { key [ 0 1 ] keyValue [ 0 0 1 1 2 2 5 7 ] }"
              "DEF E SplinePositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0 3 4 0 ] keyVelocity [ 0 0 8 0 0 0 ] normalizeVelocity TRUE }");
    for (const char * name : { "A", "B", "C", "D", "E" }) user.get<SoX3DInterpolatorNode>(name)->set_fraction = 0.5f;
    check(near(user.get<SoX3DSplinePositionInterpolator>("A")->value_changed.getValue(), SbVec3f(0.25f, 0.4375f, 0.5f)), "SplinePositionInterpolator");
    check((user.get<SoX3DSplinePositionInterpolator2D>("B")->value_changed.getValue() - SbVec2f(0.25f, 0.4375f)).length() < 1e-5f, "SplinePositionInterpolator2D");
    check((user.get<SoX3DPositionInterpolator2D>("C")->value_changed.getValue() - SbVec2f(0.5f, 1.5f)).length() < 1e-5f, "PositionInterpolator2D");
    const SoMFVec2f & points = user.get<SoX3DCoordinateInterpolator2D>("D")->value_changed;
    check(points.getNum() == 2 && points[0] == SbVec2f(1, 1) && points[1] == SbVec2f(3, 4), "CoordinateInterpolator2D");
    check(near(user.get<SoX3DSplinePositionInterpolator>("E")->value_changed.getValue(), SbVec3f(1.5f, 2, 0.625f)), "normalized vector");
  }

  const auto rotation = [&](const std::string & angles, float fraction, float angle, const std::string & what) {
    User user("DEF N SquadOrientationInterpolator { key [ 0 1 2 ] keyValue [ " + angles + " ] }");
    user.get<SoX3DInterpolatorNode>("N")->set_fraction = fraction;
    const SbRotation found = user.get<SoX3DSquadOrientationInterpolator>("N")->value_changed.getValue();
    const SbRotation expected(SbVec3f(0, 0, 1), angle);
    // The same rotation can have the other sign.
    float dot = 0;
    for (int i = 0; i < 4; i++) dot += found.getValue()[i] * expected.getValue()[i];
    check(std::fabs(dot) > 0.99999f, "SquadOrientationInterpolator, " + what);
  };
  rotation("0 0 1 0 0 0 1 1 0 0 1 2", 0.5f, 0.5f, "same speed");
  rotation("0 0 1 0 0 0 1 1 0 0 1 1", 0.5f, 0.5625f, "first part");
  rotation("0 0 1 0 0 0 1 1 0 0 1 1", 1.5f, 1.0625f, "second part");
  rotation("0 0 1 0 0 0 -1 5.2831853 0 0 1 1", 0.5f, 0.5625f, "other sign");
  rotation("0 0 1 0 0 0 1 1 0 0 1 1", 2, 1, "at the end");

  const std::string ease = "EaseInEaseOut { key [ 0 1 ] easeInEaseOut ";
  expect("ease out", ease + "[ 0 0.5 0.5 0 ] }", 0.25f, 0.125f);
  expect("ease in", ease + "[ 0 0.5 0.5 0 ] }", 0.75f, 0.875f);
  expect("constant part", ease + "[ 0 0.5 0 0 ] }", 0.75f, 2.0f / 3);
  expect("more than the way", ease + "[ 0 1 1 0 ] }", 0.25f, 0.125f);
  expect("not changed", ease + "[ 0 0 0 0 ] }", 0.3f, 0.3f);
  expect("no values", "EaseInEaseOut { key [ 0 1 ] }", 0.3f, 0.3f);
  const std::string several = "EaseInEaseOut { key [ 0 0.5 1 ] easeInEaseOut [ 0 0 0 0.5 0.5 0 ] }";
  expect("first of several", several, 0.25f, 0.25f);
  expect("second of several", several, 0.625f, 0.5625f);
  expect("last of several", several, 1, 1);
  {
    User user("DEF E EaseInEaseOut { key [ 0 1 ] easeInEaseOut [ 0 0.5 0.5 0 ] } DEF I ScalarInterpolator { key [ 0 1 ] keyValue [ 0 8 ] }"
              "ROUTE E.modifiedFraction_changed TO I.set_fraction");
    user.get<SoX3DEaseInEaseOut>("E")->set_fraction = 0.25f;
    check(user.get<SoX3DScalarInterpolator>("I")->value_changed.getValue() == 1, "route");
  }
}

void testLocalFog()
{
  const SbVec3f white(1, 1, 1), red(1, 0.5f, 0.5f), blue(0.5f, 0.5f, 1);
  // The front of the box is at a distance of 10.
  const std::string view = "Viewpoint { position 0 0 11 } ";
  const std::string box = "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry Box { } } ";
  const std::string local = "LocalFog { color 1 0 0 visibilityRange 20 } ", global = "Fog { color 0 0 1 visibilityRange 20 } ";
  const auto group = [](const std::string & children) { return "Group { children [ " + children + "] } "; };
  expectColor("in the group", view + group(local + box), red);
  expectColor("after the shape", view + group(box + local), red);
  expectColor("below", view + group(local + group(box)), red);
  expectColor("outside", view + group(local) + box, white);
  expectColor("instead of the bound fog", view + global + group(local + box), red);
  expectColor("only in the group", view + global + group(local) + box, blue);
  expectColor("in all of the scene", view + global + box + local, red);
  expectColor("the closest one", view + group(local + group("LocalFog { color 0 0 1 visibilityRange 20 } " + box)), blue);
  expectColor("without a range", view + global + group("LocalFog { color 1 0 0 } " + box), blue);
  expectColor("not enabled", view + global + group(replaceAll(local, "color", "enabled FALSE color") + box), blue);
  const std::string scaled = replaceAll(replaceAll(local, "20", "10") + box, "Box { }", "Box { size 1 1 1 }");
  expectColor("scaled", view + "Transform { scale 2 2 2 children [ " + scaled + " ] }", red);
  const float visible = std::exp(-5.545f / 2);
  expectColor("exponential", view + group(replaceAll(local, "color", "fogType \"EXPONENTIAL\" color") + box), SbVec3f(1, visible, visible));
  expectColor("not for the background", view + "Background { skyColor 0 1 0 } " + local + box, SbVec3f(0, 1, 0), 2, 2);
  {
    CameraView changed(view + "Group { children [ DEF L " + local + box + "] }");
    check(nearColor(changed.look(), red), "before");
    changed.get<SoX3DLocalFog>("L")->enabled = FALSE;
    check(nearColor(changed.look(), white), "enabled event");
    changed.get<SoX3DLocalFog>("L")->enabled = TRUE;
    changed.get<SoX3DLocalFog>("L")->visibilityRange = 5;
    check(nearColor(changed.look(), SbVec3f(1, 0, 0)), "visibilityRange event");
  }

  // Explicit values instead of the distance.
  const auto face = [&](const std::string & depth) {
    return "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 1 1 } } geometry IndexedFaceSet { coordIndex [ 0 1 2 3 ] "
      "coord Coordinate { point [ -2 -2 1 2 -2 1 2 2 1 -2 2 1 ] } fogCoord FogCoordinate { depth [ " + depth + " ] } } } ";
  };
  const std::string fog = "Fog { color 1 0 0 visibilityRange 100 } ";
  expectColor("one depth", view + fog + face("0.25"), SbVec3f(1, 0.75f, 0.75f));
  expectColor("last one is repeated", view + fog + face("0 0.5"), SbVec3f(1, 0.75f, 0.75f), 50, 50);
  expectColor("too large", view + fog + face("7"), SbVec3f(1, 0, 0));
  expectColor("no depth", view + "Fog { color 1 0 0 visibilityRange 20 } " + face(""), red);
  expectColor("no fog", view + face("0.25"), white);
  expectColor("local fog", view + group(local + face("0.25")), SbVec3f(1, 0.75f, 0.75f));
  expectColor("exponential depth", view + replaceAll(fog, "color", "fogType \"EXPONENTIAL\" color") + face("0.5"), SbVec3f(1, visible, visible));
  expectColor("the next shape", view + "Fog { color 1 0 0 visibilityRange 20 } Transform { translation -9 0 0 children " + face("1") + " } " + box, red);
  expectColor("lines", view + fog + "Shape { appearance Appearance { material Material { emissiveColor 1 1 1 } lineProperties LineProperties { linewidthScaleFactor 5 } } "
              "geometry LineSet { vertexCount 2 coord Coordinate { point [ -2 0 0 2 0 0 ] } fogCoord FogCoordinate { depth [ 0.5 ] } } }", red);
}

void testTwoSidedMaterial()
{
  const SbVec3f black(0, 0, 0), green(0, 1, 0), red(1, 0, 0), blue(0, 0, 1);
  const std::string glow = "diffuseColor 0 0 0 emissiveColor 0 1 0 backDiffuseColor 0 0 0 backEmissiveColor 1 0 0 ";
  const std::string separate = "separateBackColor TRUE ";
  const auto scene = [](const std::string & material, bool back, const std::string & geometry = "") {
    return orthoView + "Transform { rotation 0 1 0 " + (back ? "3.14159265" : "0") + " children Shape { appearance Appearance { material TwoSidedMaterial { " + material + "} } geometry " +
      (geometry.empty() ? std::string("Rectangle2D { size 2 2 solid FALSE }") : geometry) + " } } ";
  };
  expectColor("front", scene(glow + separate, false), green);
  expectColor("back", scene(glow + separate, true), red);
  expectColor("not separate", scene(glow, true), green);
  expectColor("solid, front", scene(glow + separate, false, "Rectangle2D { size 2 2 solid TRUE }"), green);
  expectColor("solid, back", scene(glow + separate, true, "Rectangle2D { size 2 2 solid TRUE }"), black);
  const std::string faces = "IndexedFaceSet { solid FALSE ccw FALSE coordIndex [ 0 1 2 3 ] coord Coordinate { point [ -1 -1 0 1 -1 0 1 1 0 -1 1 0 ] } }";
  expectColor("clockwise", scene(glow + separate, false, faces), red);
  const std::string light = "DirectionalLight { direction 0 0 -1 } ", lit = "ambientIntensity 0 backAmbientIntensity 0 diffuseColor 0 1 0 backDiffuseColor 0 0 1 ";
  expectColor("lit front", light + scene(lit + separate, false), green);
  expectColor("lit back", light + scene(lit + separate, true), blue);
  for (const char * shape : { "Box { size 2 2 2 solid FALSE }", "Sphere { radius 1 solid FALSE }", "Cylinder { solid FALSE }" }) {
    expectColor(shape, scene(glow + separate, false, shape), green);
  }
  // Cut open, so the inside can be seen.
  expectColor("inside", scene(glow + separate, false, "Box { size 2 2 2 solid FALSE }") + "ClipPlane { plane 0 0 -1 0 }", red);
  expectColor("the next shape", scene(glow + separate, false, "Rectangle2D { size 0.2 0.2 solid FALSE }") + scene(glow, true), green, 20, 20);
  expectColor("lines", scene(glow + separate, true, "Polyline2D { lineSegments [ -1 0 1 0 ] }") + scene(glow, false), green);

  const SoGLRenderAction::TransparencyType types[] = { SoGLRenderAction::BLEND, SoGLRenderAction::DELAYED_BLEND, SoGLRenderAction::SORTED_OBJECT_BLEND };
  for (const SoGLRenderAction::TransparencyType type : types) {
    const auto expect = [&](const std::string & what, const std::string & text, const SbVec3f & color) {
      CameraView view(text);
      view.renderer.getGLRenderAction()->setTransparencyType(type);
      const SbVec3f found = view.look();
      check(nearColor(found, color), what + ", type " + std::to_string(int(type)) + ": " + eventText(found));
    };
    const std::string box = "Box { size 2 2 2 solid FALSE }";
    expect("transparent", scene(glow + separate + "transparency 0.5 backTransparency 0.5 ", false, box), SbVec3f(0.25f, 0.5f, 0));
    expect("only the front", scene(glow + separate + "transparency 0.5 ", false, box), SbVec3f(0.5f, 0.5f, 0));
    expect("only the back", scene(glow + separate + "backTransparency 0.5 ", true), SbVec3f(0.5f, 0, 0));
  }
  CameraView view(replaceAll(scene(glow, true), "TwoSidedMaterial", "DEF M TwoSidedMaterial"));
  check(nearColor(view.look(), green), "before the event");
  view.get<SoX3DTwoSidedMaterial>("M")->separateBackColor = TRUE;
  check(nearColor(view.look(), red), "separateBackColor event");
  view.get<SoX3DTwoSidedMaterial>("M")->backEmissiveColor.setValue(0, 0, 1);
  check(nearColor(view.look(), blue), "color event");
}

void testTextureBackground()
{
  const SbVec3f red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1);
  const auto pixel = [](const char * color, const char * num = "3") { return std::string("PixelTexture { image 1 1 ") + num + " " + color + " } "; };
  const std::string colors[] = { "0xff0000", "0x00ff00", "0x0000ff", "0xffff00", "0xff00ff", "0x00ffff" };
  const SbVec3f found[] = { red, green, blue, SbVec3f(1, 1, 0), SbVec3f(1, 0, 1), SbVec3f(0, 1, 1) };
  const char * names[] = { "front", "back", "left", "right", "top", "bottom" };
  const char * turns[] = { "0 1 0 0", "0 1 0 3.14159265", "0 1 0 1.5707963", "0 1 0 -1.5707963", "1 0 0 1.5707963", "1 0 0 -1.5707963" };
  std::string background = "TextureBackground { skyColor 0.5 0.5 0.5 ";
  for (int i = 0; i < 6; i++) background += std::string(names[i]) + "Texture " + pixel(colors[i].c_str());
  background += "} ";
  for (int i = 0; i < 6; i++) expectColor(names[i], std::string("Viewpoint { orientation ") + turns[i] + " } " + background, found[i]);
  expectColor("rotated", "Viewpoint { } Transform { rotation 0 1 0 -1.5707963 children " + background + "} ", blue);
  expectColor("sky", "Viewpoint { } TextureBackground { skyColor 0 1 0 backTexture " + pixel("0xff0000") + "}", green);
  expectColor("half transparent", "Viewpoint { } TextureBackground { skyColor 0 0 1 frontTexture " + pixel("0xff000080", "4") + "}", SbVec3f(0.502f, 0, 0.498f));
  expectColor("transparency is for the sky", "Viewpoint { } TextureBackground { transparency 1 frontTexture " + pixel("0xff0000") + "}", red);
  expectColor("several textures", "Viewpoint { } TextureBackground { frontTexture MultiTexture { mode [ \"MODULATE\" \"MODULATE\" ] texture [ " + pixel("0xffff00") + pixel("0xff00ff") + "] } }", red);
  // The image is not mirrored, and the edge does not have the color of the other side.
  const std::string half = "Viewpoint { fieldOfView 1.55 } TextureBackground { frontTexture PixelTexture { image 2 1 3 0xff0000 0x00ff00 } }";
  expectColor("left half", half, red, 1, 50);
  expectColor("right half", half, green, 98, 50);
  {
    CameraView view("Viewpoint { } TextureBackground { frontTexture DEF T " + pixel("0xff0000") + "}");
    check(nearColor(view.look(), red), "before the event");
    view.get<SoX3DPixelTexture>("T")->image.setValue(SbVec2s(1, 1), 3, reinterpret_cast<const unsigned char *>("\0\377\0"));
    check(nearColor(view.look(), green), "another image");
  }
}

void testTransformSensor()
{
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  // The box of the sensor is from 8 to 12.
  User user("Viewpoint { } Transform { translation 10 0 0 children DEF P Transform { rotation 0 1 0 1.5707963 children DEF S TransformSensor { size 4 4 4 targetObject "
            "DEF T Transform { children DEF B Shape { geometry Box { } } } } } }"
            "DEF G Group { children [ USE T ] }", true);
  SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
  if (!renderer.render(user.root)) throw Skip();
  SoX3DTransformSensor * sensor = user.get<SoX3DTransformSensor>("S");
  SoX3DTransform * target = user.get<SoX3DTransform>("T");
  const auto update = [&]() { SoDB::getSensorManager()->processDelayQueue(TRUE); };
  update();
  Recorder<SoSFBool> r1(events, sensor->isActive, "active");
  Recorder<SoSFVec3f> r2(events, sensor->position_changed, "position");
  int numenter = 0, numexit = 0;
  SoFieldSensor s1([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &numenter), s2([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &numexit);
  s1.setPriority(0);
  s2.setPriority(0);
  s1.attach(&sensor->enterTime);
  s2.attach(&sensor->exitTime);
  target->translation.setValue(5, 0, 0);
  update();
  expect("", "outside");
  target->translation.setValue(7.5f, 0, 0);
  update();
  check(sensor->isActive.getValue() && numenter == 1, "the box touches it");
  check(near(sensor->position_changed.getValue(), SbVec3f(0, 0, -2.5f)), "position: " + eventText(sensor->position_changed.getValue()));
  check(sensor->orientation_changed.getValue().equals(SbRotation(SbVec3f(0, 1, 0), -float(M_PI) / 2), 1e-4f), "orientation");
  events.text.clear();
  update();
  expect("", "nothing has changed");
  target->rotation.setValue(SbVec3f(0, 1, 0), float(M_PI) / 2);
  update();
  expect("", "turned");
  check(sensor->orientation_changed.getValue().equals(SbRotation::identity(), 1e-4f), "turned orientation");
  user.get<SoX3DTransform>("P")->translation.setValue(0, 1, 0);
  update();
  check(near(sensor->position_changed.getValue(), SbVec3f(0, -1, -2.5f)), "the sensor is moved");
  events.text.clear();
  target->translation.setValue(20, 0, 0);
  update();
  check(!sensor->isActive.getValue() && numexit == 1 && near(sensor->position_changed.getValue(), SbVec3f(0, -1, 10)), "exit");
  target->translation.setValue(10, 0, 0);
  update();
  check(sensor->isActive.getValue() && numenter == 2, "entered again");
  sensor->enabled = FALSE;
  update();
  check(!sensor->isActive.getValue() && numexit == 2, "disabled");
  sensor->enabled = TRUE;
  update();
  sensor->size.setValue(0, 4, 4);
  update();
  check(!sensor->isActive.getValue(), "a box without a volume");
  sensor->size.setValue(4, 4, 4);
  update();
  check(sensor->isActive.getValue(), "a box again");
  user.get<SoX3DGroup>("G")->removeChild(target);
  update();
  check(!sensor->isActive.getValue(), "the object is removed");
  user.get<SoX3DGroup>("G")->addChild(target);
  update();
  check(sensor->isActive.getValue(), "the object is added");
  sensor->targetObject = NULL;
  update();
  check(!sensor->isActive.getValue(), "no object");
  sensor->targetObject = user.get<SoX3DShape>("B");
  update();
  check(sensor->isActive.getValue(), "a shape");
}

// The six images of a cube map have 2 x 2 pixels here, and all of these have another color.
const char * const cubesides[] = { "front", "back", "left", "right", "top", "bottom" };

SbVec3f cubeColor(int side, int pixel)
{
  return SbVec3f(float((side + 1) & 1), float(((side + 1) >> 1) & 1), float((side + 1) >> 2)) * (1.0f - 0.2f * float(pixel));
}

// The direction to a pixel. The first one is at the lower left, as seen from the center.
SbVec3f cubeDirection(int side, int pixel)
{
  static const SbVec3f directions[][3] = { // the center, what is to the right, and what is above
    { SbVec3f(0, 0, -1), SbVec3f(1, 0, 0), SbVec3f(0, 1, 0) }, { SbVec3f(0, 0, 1), SbVec3f(-1, 0, 0), SbVec3f(0, 1, 0) },
    { SbVec3f(-1, 0, 0), SbVec3f(0, 0, -1), SbVec3f(0, 1, 0) }, { SbVec3f(1, 0, 0), SbVec3f(0, 0, 1), SbVec3f(0, 1, 0) },
    { SbVec3f(0, 1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, 1) }, { SbVec3f(0, -1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, -1) } };
  return directions[side][0] + directions[side][1] * (pixel % 2 ? 0.5f : -0.5f) + directions[side][2] * (pixel / 2 ? 0.5f : -0.5f);
}

// A square which has the color of one direction.
std::string cubeScene(const std::string & texture)
{
  return orthoView + "Shape { appearance Appearance { texture " + texture + " } geometry IndexedFaceSet { coordIndex [ 0 1 2 3 ] "
    "coord Coordinate { point [ -1 -1 0 1 -1 0 1 1 0 -1 1 0 ] } texCoord DEF TC TextureCoordinate3D { point [ 0 0 -1 0 0 -1 0 0 -1 0 0 -1 ] } } }";
}

SbVec3f lookAlong(CameraView & view, const SbVec3f & direction)
{
  const SbVec3f points[] = { direction, direction, direction, direction };
  view.get<SoX3DTextureCoordinate3D>("TC")->point.setValues(0, 4, points);
  return view.look();
}

void checkCube(const std::string & what, const std::string & texture)
{
  Messages messages;
  CameraView view(cubeScene(texture));
  for (int side = 0; side < 6; side++) {
    for (int pixel = 0; pixel < 4; pixel++) {
      const SbVec3f found = lookAlong(view, cubeDirection(side, pixel));
      check(nearColor(found, cubeColor(side, pixel)), what + ", " + cubesides[side] + " " + std::to_string(pixel) + ": " + eventText(found) + " " + messages.warnings);
    }
  }
  check(messages.warnings.empty(), what + ": " + messages.warnings);
}

std::string composedCube(const std::string & replaced = "", const std::string & by = "")
{
  std::string text = "DEF CUBE ComposedCubeMapTexture { ";
  for (int side = 0; side < 6; side++) {
    text += std::string(cubesides[side]) + " ";
    if (replaced == cubesides[side]) {
      text += by + " ";
      continue;
    }
    text += "PixelTexture { image 2 2 3";
    for (int pixel = 0; pixel < 4; pixel++) {
      char color[16];
      const SbVec3f c = cubeColor(side, pixel);
      snprintf(color, sizeof(color), " 0x%02x%02x%02x", int(c[0] * 255 + 0.5f), int(c[1] * 255 + 0.5f), int(c[2] * 255 + 0.5f));
      text += color;
    }
    text += " } ";
  }
  return text + "}";
}

// A DDS file, whose images have their first row at the top.
std::string ddsCube(bool mipmaps, unsigned int caps = 0xfe00)
{
  const auto number = [](unsigned int value) {
    std::string bytes;
    for (int i = 0; i < 4; i++) bytes += char((value >> (8 * i)) & 255);
    return bytes;
  };
  std::string text = "DDS " + number(124) + number(0x1007 | (mipmaps ? 0x20000 : 0)) + number(2) + number(2) + number(6) + number(0) + number(mipmaps ? 2 : 0);
  text += std::string(44, '\0') + number(32) + number(0x40) + number(0) + number(24) + number(0xff) + number(0xff00) + number(0xff0000) + number(0);
  text += number(0x1008) + number(caps) + number(0) + number(0) + number(0);
  static const int order[] = { 3, 2, 4, 5, 0, 1 };
  static const int pixels[] = { 2, 3, 0, 1 };
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 4; j++) for (int c = 0; c < 3; c++) text += char(int(cubeColor(order[i], pixels[j])[c] * 255 + 0.5f));
    if (mipmaps) text += "\x11\x22\x33";
  }
  return text;
}

void testCubeMap()
{
  (void) getColor(orthoView); // the first context can cause a warning
  checkCube("composed", composedCube());
  checkCube("with alpha", composedCube("front", "PixelTexture { image 2 2 4 0xff0000ff 0xcc0000ff 0x990000ff 0x660000ff }"));
  const SbVec3f white(1, 1, 1);
  const auto unused = [&](const std::string & what, const std::string & texture, const std::string & warning) {
    Messages messages;
    CameraView view(replaceAll(cubeScene(texture), "Appearance {", "Appearance { material Material { emissiveColor 1 1 1 }"));
    const SbVec3f found = view.look();
    check(nearColor(found, white), what + ": " + eventText(found));
    check(warning.empty() ? messages.warnings.empty() : messages.warnings.find(warning) != std::string::npos, what + ": \"" + messages.warnings + "\"");
  };
  unused("no images", "ComposedCubeMapTexture { }", "");
  unused("a side is missing", composedCube("left", "NULL"), "needs six images");
  unused("other size", composedCube("left", "PixelTexture { image 1 1 3 0 }"), "same size");
  unused("not square", composedCube("left", "PixelTexture { image 1 2 3 0 0 }"), "square");
  {
    CameraView view(cubeScene(composedCube("front", "DEF P PixelTexture { image 2 2 3 0xff0000 0xff0000 0xff0000 0xff0000 }")));
    check(nearColor(lookAlong(view, SbVec3f(0, 0, -1)), SbVec3f(1, 0, 0)), "before the event");
    static const unsigned char green[] = { 0, 255, 0, 0, 255, 0, 0, 255, 0, 0, 255, 0 };
    view.get<SoX3DPixelTexture>("P")->image.setValue(SbVec2s(2, 2), 3, green);
    check(nearColor(view.look(), SbVec3f(0, 1, 0)), "the image is changed");
    view.get<SoX3DComposedCubeMapTexture>("CUBE")->front = NULL;
    check(!view.get<SoX3DComposedCubeMapTexture>("CUBE")->hasImages(), "the image is removed");
  }

  // Images with one color for each side.
  std::string plain = "ComposedCubeMapTexture { ";
  static const char * const colors[] = { "0xff0000", "0x00ff00", "0x0000ff", "0xffff00", "0xff00ff", "0x00ffff" };
  for (int i = 0; i < 6; i++) plain += std::string(cubesides[i]) + " PixelTexture { image 1 1 3 " + colors[i] + " } ";
  plain += "}";
  const SbVec3f red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), yellow(1, 1, 0), magenta(1, 0, 1), cyan(0, 1, 1), black(0, 0, 0);
  const auto shape = [&](const std::string & geometry, const std::string & texture) {
    return "Shape { appearance Appearance { texture " + texture + " } geometry " + geometry + " } ";
  };
  for (const char * geometry : { "Box { size 2 2 2 }", "Sphere { radius 1 }",
         "IndexedFaceSet { coordIndex [ 0 1 2 3 ] coord Coordinate { point [ -1 -1 1 1 -1 1 1 1 1 -1 1 1 ] } }" }) {
    expectColor(std::string("the points are used, ") + geometry, orthoView + shape(geometry, plain), green);
  }
  expectColor("turned with the shape", orthoView + "Transform { rotation 0 1 0 1.5707963 children " + shape("Box { size 2 2 2 }", plain) + "}", blue);
  const auto generated = [&](const std::string & mode, const std::string & normal) {
    return orthoView + shape("IndexedFaceSet { solid FALSE coordIndex [ 0 1 2 3 ] coord Coordinate { point [ -1 -1 0 1 -1 0 1 1 0 -1 1 0 ] } normal Normal { vector [ " +
                             normal + " " + normal + " " + normal + " " + normal + " ] } texCoord TextureCoordinateGenerator { mode \"" + mode + "\" } }", plain);
  };
  expectColor("normal", generated("CAMERASPACENORMAL", "0 0 1"), green);
  expectColor("normal to the right", generated("CAMERASPACENORMAL", "0.8 0 0.6"), yellow);
  expectColor("normal to the top", generated("CAMERASPACENORMAL", "0 0.8 0.6"), magenta);
  expectColor("reflection", generated("CAMERASPACEREFLECTIONVECTOR", "0 0 1"), green);
  expectColor("reflection of the bottom", generated("CAMERASPACEREFLECTIONVECTOR", "0 -0.70710678 0.70710678"), cyan);
  expectColor("in a MultiTexture", orthoView + shape("Box { size 2 2 2 }", "MultiTexture { mode [ \"MODULATE\" \"MODULATE\" ] texture [ PixelTexture { image 1 1 3 0xffff00 } " + plain + " ] }"), green);
  expectColor("the next shape", orthoView + "Transform { translation -9 0 0 children " + shape("Box { }", plain) + "} " + shape("Box { size 2 2 2 }", "PixelTexture { image 1 1 3 0xff00ff }"), magenta);

  // Files.
  check(makeDirectory("x3dprototest"), "directory");
  for (int i = 0; i < 2; i++) {
    writeFile("x3dtest_cube.dds", ddsCube(i != 0));
    checkCube(i ? "file with mipmaps" : "file", "ImageCubeMapTexture { url [ \"x3dprototest/x3dtest_none.dds\" \"x3dprototest/x3dtest_cube.dds\" ] }");
  }
  checkCube("nearest", "ImageCubeMapTexture { url \"x3dprototest/x3dtest_cube.dds\" textureProperties TextureProperties { magnificationFilter \"NEAREST_PIXEL\" minificationFilter \"NEAREST_PIXEL\" } }");
  {
    User user("DEF I ImageCubeMapTexture { url \"x3dprototest/x3dtest_cube.dds\" } DEF L LoadSensor { watchList USE I }");
    SoDB::getSensorManager()->processDelayQueue(TRUE);
    check(user.get<SoX3DLoadSensor>("L")->isLoaded.getValue(), "LoadSensor");
  }
  writeFile("x3dtest_cube.dds", ddsCube(true).substr(0, 200));
  unused("short file", "ImageCubeMapTexture { url \"x3dprototest/x3dtest_cube.dds\" }", "less data");
  writeFile("x3dtest_cube.dds", ddsCube(false, 0x200));
  unused("no sides", "ImageCubeMapTexture { url \"x3dprototest/x3dtest_cube.dds\" }", "six sides");
  remove("x3dprototest/x3dtest_cube.dds");
  unused("no file", "ImageCubeMapTexture { url \"x3dprototest/x3dtest_cube.dds\" }", "Could not read");
  unused("no url", "ImageCubeMapTexture { }", "");

  needShaders();
  const std::string shader = "ComposedShader { inputOutput SFNode cube " + plain + " parts [ ShaderPart { type \"FRAGMENT\" url \"data:text/plain,"
    "uniform samplerCube cube; void main() { gl_FragColor = textureCube(cube, vec3(0.0, 1.0, 0.0)); }\" } ] }";
  Messages messages;
  const SbVec3f found = getColor(orthoView + "Shape { appearance Appearance { shaders " + shader + " } geometry Box { size 2 2 2 } }");
  check(nearColor(found, magenta), "in a shader: " + eventText(found) + " " + messages.warnings);
}

void testGeneratedCubeMap()
{
  const SbVec3f red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1), white(1, 1, 1), black(0, 0, 0);
  const auto box = [](const std::string & position, const std::string & color, const std::string & size, const std::string & name) {
    return "DEF " + name + " Transform { translation " + position + " children Shape { appearance Appearance { material DEF M" + name + " Material { diffuseColor 0 0 0 emissiveColor " + color +
      " } } geometry Box { size " + size + " } } } ";
  };
  // The shape is at 100 0 0. It is not seen in its own texture, and neither is what is behind the viewer.
  const std::string surroundings = box("100 0 -20", "1 0 0", "9 9 9", "FRONT") + box("120 0 0", "0 1 0", "9 9 9", "RIGHT") + box("100 20 0", "0 0 1", "9 9 9", "TOP") +
    box("112 12 -20", "1 1 1", "9 9 9", "CORNER");
  const auto scene = [&](const std::string & mode, const std::string & transform) {
    const std::string cube = cubeScene("DEF CUBE GeneratedCubeMapTexture { size 64 update \"" + mode + "\" }");
    const size_t start = cube.find("Shape {");
    return "OrthoViewpoint { position 100 0 5 } " + surroundings + "Transform { translation 100 0 0 children DEF T Transform { " + transform + " children " + cube.substr(start) + " } } ";
  };
  {
    CameraView view(scene("ALWAYS", ""));
    (void) view.look();
    processSensors();
    if (!view.get<SoX3DGeneratedCubeMapTexture>("CUBE")->hasImages()) throw Skip();
    const auto expect = [&](const SbVec3f & direction, const SbVec3f & color, const std::string & what) {
      (void) lookAlong(view, direction);
      const SbVec3f found = view.look();
      check(nearColor(found, color), what + ": " + eventText(found));
    };
    expect(SbVec3f(0, 0, -1), red, "front");
    expect(SbVec3f(1, 0, 0), green, "right");
    expect(SbVec3f(0, 1, 0), blue, "top");
    expect(SbVec3f(-1, 0, 0), black, "left");
    expect(SbVec3f(0, -1, 0), black, "bottom");
    expect(SbVec3f(0, 0, 1), black, "back");
    expect(SbVec3f(12, 12, -20), white, "upper right");
    expect(SbVec3f(-12, 12, -20), black, "upper left");
    expect(SbVec3f(12, -12, -20), black, "lower right");
    // Coin starts to use caches when nothing changes, and these must not be mixed up.
    (void) lookAlong(view, SbVec3f(0, 0, -1));
    for (int i = 0; i < 12; i++) {
      const SbVec3f found = view.look();
      check(nearColor(found, red), "frame " + std::to_string(i) + ": " + eventText(found));
    }
    view.get<SoX3DMaterial>("MFRONT")->emissiveColor.setValue(1, 1, 0);
    expect(SbVec3f(0, 0, -1), SbVec3f(1, 1, 0), "the color is changed");
    view.get<SoX3DTransform>("T")->rotation.setValue(SbVec3f(0, 0, 1), float(M_PI));
    expect(SbVec3f(1, 0, 0), black, "the shape is turned");
    expect(SbVec3f(-1, 0, 0), green, "the shape is turned, other side");
    view.get<SoX3DGeneratedCubeMapTexture>("CUBE")->update = "NONE";
    view.get<SoX3DMaterial>("MFRONT")->emissiveColor.setValue(1, 1, 1);
    expect(SbVec3f(0, 0, -1), SbVec3f(1, 1, 0), "no more updates");
    check(view.get<SoX3DGeneratedCubeMapTexture>("CUBE")->update.getValue() == "NONE", "NONE is kept");
  }
  {
    CameraView view(scene("NEXT_FRAME_ONLY", ""));
    SoX3DGeneratedCubeMapTexture * texture = view.get<SoX3DGeneratedCubeMapTexture>("CUBE");
    Events events;
    Recorder<SoSFString> recorder(events, texture->update, "update");
    (void) lookAlong(view, SbVec3f(0, 0, -1));
    processSensors();
    check(texture->update.getValue() == "NONE", "update is changed");
    check(!events.text.empty(), "event for update");
    check(nearColor(view.look(), red), "one frame");
    view.get<SoX3DMaterial>("MFRONT")->emissiveColor.setValue(1, 1, 0);
    (void) view.look();
    check(nearColor(view.look(), red), "only one frame");
    texture->update = "NEXT_FRAME_ONLY";
    (void) view.look();
    check(nearColor(view.look(), SbVec3f(1, 1, 0)), "one more frame");
  }
  {
    // It must not change how the rest is drawn, or what sensors see.
    const std::string sensor = "DEF P ProximitySensor { center 100 0 0 size 12 12 12 } DEF V VisibilitySensor { center 100 0 40 size 1 1 1 } Background { skyColor 0 1 1 } ";
    CameraView view(sensor + scene("ALWAYS", ""));
    Events events;
    Recorder<SoSFVec3f> recorder(events, view.get<SoX3DProximitySensor>("P")->position_changed, "position");
    for (int i = 0; i < 3; i++) (void) lookAlong(view, SbVec3f(0, 0, 1));
    const SbVec3f found = view.look();
    check(nearColor(found, SbVec3f(0, 1, 1)), "the background: " + eventText(found));
    check(near(view.get<SoX3DProximitySensor>("P")->position_changed.getValue(), SbVec3f(100, 0, 5)), "position: " + events.text);
    check(events.text.find("position", 1) == std::string::npos, "one event: " + events.text);
    check(!view.get<SoX3DVisibilitySensor>("V")->isActive.getValue(), "behind the viewer");
    check(glGetError() == GL_NO_ERROR, "no errors");
  }
  {
    // The light of the viewer is used, and a scene can be drawn with transparent shapes.
    CameraView view("NavigationInfo { } " + replaceAll(replaceAll(scene("ALWAYS", ""), "diffuseColor 0 0 0 emissiveColor 1 0 0", "ambientIntensity 0 diffuseColor 1 0 0"),
                                                     "diffuseColor 0 0 0 emissiveColor 0 1 0", "transparency 0.5 diffuseColor 0 0 0 emissiveColor 0 1 0"));
    SoDirectionalLight * light = new SoDirectionalLight;
    light->direction.setValue(0, 0, -1);
    view.user.root->insertChild(light, 1);
    (void) lookAlong(view, SbVec3f(0, 0, -1));
    check(nearColor(view.look(), red), "lit: " + eventText(view.look()));
    (void) lookAlong(view, SbVec3f(1, 0, 0));
    check(nearColor(view.look(), SbVec3f(0, 0.5f, 0)), "transparent: " + eventText(view.look()));
  }
  {
    // Two of them see each other, and are not drawn for ever.
    const std::string one = "Transform { translation -3 0 0 children Shape { appearance Appearance { texture DEF A GeneratedCubeMapTexture { size 16 update \"ALWAYS\" } } geometry Sphere { } } } ";
    CameraView view("Viewpoint { } Background { skyColor 0.2 0.4 0.6 } " + one + replaceAll(replaceAll(one, "-3", "3"), "DEF A", "DEF B"));
    int changes = 0;
    SoNodeSensor nodesensor([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &changes);
    nodesensor.setPriority(0);
    nodesensor.attach(view.user.root);
    for (int i = 0; i < 12; i++) {
      (void) view.look();
      processSensors();
    }
    changes = 0;
    (void) view.look();
    processSensors();
    check(changes == 0, "it ends");
  }
}

void testConvert()
{
  const std::string header = "#Inventor V2.1 ascii\n";
  SoX3DScene * scene = convert(header + "DEF VIEW PerspectiveCamera { position 1 2 10 focalDistance 10 heightAngle 1 }\n"
                               "DEF LAMP PointLight { location 1 2 3 intensity 0.5 }\n"
                               "Separator { Translation { translation 5 0 0 } Rotation { rotation 0 0 1 1.5707963 }\n"
                               "  Material { diffuseColor 1 0 0 transparency 0.25 } DEF BOX Cube { width 4 } }\n"
                               "Sphere { }");
  check(scene->getNumChildren() == 4, "root nodes");
  const SoX3DViewpoint * view = static_cast<SoX3DViewpoint *>(scene->getChild(0));
  check(view->getName() == "VIEW" && near(view->position.getValue(), SbVec3f(1, 2, 10)) && view->fieldOfView.getValue() == 1.0f &&
        near(view->centerOfRotation.getValue(), SbVec3f(1, 2, 0)), "camera");
  check(!static_cast<SoX3DPointLight *>(scene->getChild(1))->global.getValue(), "light");
  checkBox(scene->getChild(2), SbVec3f(4, -2, -1), SbVec3f(6, 2, 1), "transformed cube");
  checkBox(scene->getChild(3), SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "sphere after the separator");
  const SoX3DMaterial * material = find<SoX3DMaterial>(scene);
  check(near(material->diffuseColor.getValue(), SbVec3f(1, 0, 0)) && material->transparency.getValue() == 0.25f, "material");
  scene->unref();

  // The same nodes with the same state are the same shape.
  scene = convert(header + "DEF PART Separator { Material { diffuseColor 0 1 0 } Cone { } }\nTranslation { translation 3 0 0 }\nUSE PART");
  check(scene->getNumChildren() == 2, "used twice");
  check(static_cast<SoX3DTransform *>(scene->getChild(1))->getChild(0) == scene->getChild(0), "shared node");
  scene->unref();

  // All children of a switch are there.
  scene = convert(header + "Switch { whichChild 1 Cube { } Separator { Cone { } Sphere { } } Translation { } }");
  const SoX3DSwitch * sw = find<SoX3DSwitch>(scene);
  check(sw->whichChoice.getValue() == 1 && sw->getNumChildren() == 3 &&
        sw->getChild(1)->isOfType(SoX3DGroup::getClassTypeId()), "switch");
  scene->unref();
  // What is after it has the state of the child.
  scene = convert(header + "Switch { whichChild 0 Translation { translation 4 0 0 } } Cube { }");
  checkBox(scene, SbVec3f(3, -1, -1), SbVec3f(5, 1, 1), "after a switch");
  scene->unref();

  scene = convert(header + "Separator { Coordinate3 { point [ 0 0 0, 1 0 0, 1 1 0, 0 1 0 ] }\n"
                  "Material { diffuseColor [ 1 0 0, 0 1 0 ] } MaterialBinding { value PER_FACE_INDEXED }\n"
                  "IndexedFaceSet { coordIndex [ 0, 1, 2, -1, 0, 2, 3, -1 ] materialIndex [ 1, 0 ] } }");
  const SoX3DIndexedFaceSet * faces = find<SoX3DIndexedFaceSet>(scene);
  check(!faces->colorPerVertex.getValue() && faces->colorIndex.getNum() == 2 && faces->colorIndex[0] == 1 &&
        faces->coordIndex.getNum() == 8 && !faces->solid.getValue(), "faces");
  scene->unref();
  scene = convert(header + "Coordinate3 { point [ 0 0 0, 1 0 0, 1 1 0, 0 1 0 ] } DrawStyle { lineWidth 3 }\n"
                  "BaseColor { rgb 0 0 1 } LineSet { numVertices [ 4 ] }");
  const SoX3DIndexedLineSet * lines = find<SoX3DIndexedLineSet>(scene);
  check(lines->coordIndex.getNum() == 5 && lines->coordIndex[4] == -1, "one line");
  check(find<SoX3DLineProperties>(scene)->linewidthScaleFactor.getValue() == 3.0f, "line width");
  check(near(find<SoX3DMaterial>(scene)->emissiveColor.getValue(), SbVec3f(0, 0, 1)), "line color");
  scene->unref();
  scene = convert(header + "Coordinate3 { point [ 0 0 0, 1 0 0, 1 1 0 ] } PointSet { }");
  check(static_cast<SoX3DCoordinate *>(find<SoX3DPointSet>(scene)->coord.getValue())->point.getNum() == 3, "points");
  scene->unref();

  const char * const copies[] = {
    "Array { numElements1 3 separation1 2 0 0 origin CENTER Cube { width 1 } }",
    "MultipleCopy { matrix [ 1 0 0 0  0 1 0 0  0 0 1 0  -2 0 0 1, 1 0 0 0  0 1 0 0  0 0 1 0  2 0 0 1 ] Cube { width 1 } }",
  };
  for (int i = 0; i < 2; i++) {
    scene = convert(header + copies[i]);
    checkBox(scene, SbVec3f(-2.5f, -1, -1), SbVec3f(2.5f, 1, 1), "copies");
    scene->unref();
  }

  // The texture must be at the same place.
  scene = convert(header + "Texture2 { image 2 1 1 0x00 0xff wrapS CLAMP }\n"
                  "Texture2Transform { translation 0.5 0.25 rotation 0.5 scaleFactor 2 2 center 0.5 0.5 } Cube { }");
  {
    const SoX3DTextureTransform * node = find<SoX3DTextureTransform>(scene);
    const float angle = node->rotation.getValue();
    SbMatrix matrix = SbMatrix::identity(), part;
    const SbVec2f move = node->translation.getValue(), scale = node->scale.getValue();
    part.setTranslate(SbVec3f(move[0], move[1], 0));
    matrix.multRight(part);
    part.setRotate(SbRotation(SbVec3f(0, 0, 1), angle));
    matrix.multRight(part);
    part.setScale(SbVec3f(scale[0], scale[1], 1));
    matrix.multRight(part);
    SbMatrix expected = SbMatrix::identity();
    part.setTranslate(SbVec3f(-0.5f, -0.5f, 0));
    expected.multRight(part);
    part.setScale(SbVec3f(2, 2, 1));
    expected.multRight(part);
    part.setRotate(SbRotation(SbVec3f(0, 0, 1), 0.5f));
    expected.multRight(part);
    part.setTranslate(SbVec3f(1.0f, 0.75f, 0));
    expected.multRight(part);
    const SbVec3f points[] = { SbVec3f(0, 0, 0), SbVec3f(1, 0, 0), SbVec3f(0, 1, 0) };
    for (int i = 0; i < 3; i++) {
      SbVec3f a, b;
      matrix.multVecMatrix(points[i], a);
      expected.multVecMatrix(points[i], b);
      check(near(a, b), "texture transform");
    }
    check(!find<SoX3DPixelTexture>(scene)->repeatS.getValue() && find<SoX3DPixelTexture>(scene)->repeatT.getValue(), "texture");
  }
  scene->unref();

  scene = convert(header + "Font { name \"Times:Bold Italic\" size 2 } AsciiText { string [ \"a\", \"b\" ] justification CENTER }");
  const SoX3DText * text = find<SoX3DText>(scene);
  const SoX3DFontStyle * style = static_cast<SoX3DFontStyle *>(text->fontStyle.getValue());
  check(text->string.getNum() == 2 && style->size.getValue() == 2.0f && style->style.getValue() == "BOLDITALIC" &&
        style->justify[0] == "MIDDLE" && style->family[1] == "SERIF", "text");
  scene->unref();

  std::string warnings;
  scene = convert(header + "Text2 { string \"a\" }", &warnings);
  check(warnings.find("Text2") != std::string::npos, "warnings: " + warnings);
  scene->unref();

  // The clip plane is for what follows it in the separator.
  scene = convert(header + "OrthographicCamera { position 0 0 7 height 6 focalDistance 7 } Separator { Cube { } ClipPlane { plane 1 0 0 0.5 } Sphere { } } Cone { }");
  {
    const SoX3DOrthoViewpoint * viewpoint = find<SoX3DOrthoViewpoint>(scene);
    check(viewpoint->fieldOfView.getNum() == 4 && viewpoint->fieldOfView[0] == -3.0f && viewpoint->fieldOfView[3] == 3.0f &&
          viewpoint->position.getValue() == SbVec3f(0, 0, 7) && near(viewpoint->centerOfRotation.getValue(), SbVec3f(0, 0, 0)), "orthographic camera");
    check(find<SoX3DClipPlane>(scene)->plane.getValue() == SbVec4f(1, 0, 0, -0.5f), "clip plane");
    SoSearchAction search;
    search.setType(SoX3DClipPlane::getClassTypeId());
    search.apply(scene);
    SoNode * group = search.getPath()->getNodeFromTail(1);
    search.reset();
    search.setType(SoX3DShape::getClassTypeId());
    search.setInterest(SoSearchAction::ALL);
    search.apply(group);
    check(search.getPaths().getLength() == 1, "shapes which are cut: " + std::to_string(search.getPaths().getLength()));
  }
  scene->unref();
  scene = convert(header + "Texture3 { images 1 1 2 3 0xff0000 0x0000ff wrapR CLAMP } Cube { }");
  {
    const SoX3DPixelTexture3D * texture = find<SoX3DPixelTexture3D>(scene);
    const int32_t expected[] = { 3, 1, 1, 2, 0xff0000, 0x0000ff };
    check(texture->image.getNum() == 6 && std::equal(expected, expected + 6, texture->image.getValues(0)) && texture->repeatS.getValue() &&
          !texture->repeatR.getValue(), "texture with three dimensions");
    check(find<SoX3DTextureCoordinate3D>(scene)->point.getNum() > 0, "texture coordinates");
  }
  scene->unref();

  {
    SoSeparator * group = new SoSeparator;
    group->ref();
    SoCube * first = new SoCube, * second = new SoCube;
    group->addChild(first);
    group->addChild(second);
    second->width.connectFrom(&first->width);
    first->width = 5.0f;
    Messages messages;
    SoToX3DAction action;
    action.apply(group);
    check(messages.warnings.find("connections") != std::string::npos, "warning for a connection: " + messages.warnings);
    checkBox(action.getX3DSceneGraph()->getChild(1), SbVec3f(-2.5f, -1, -1), SbVec3f(2.5f, 1, 1), "current value");
    group->unref();
  }

  // Only the part on a path, and X3D nodes are used as they are.
  SoSeparator * root = new SoSeparator;
  root->ref();
  root->addChild(new SoCone);
  SoTranslation * translation = new SoTranslation;
  translation->translation = SbVec3f(2, 0, 0);
  root->addChild(translation);
  SoCube * cube = new SoCube;
  root->addChild(cube);
  SoX3DShape * shape = new SoX3DShape;
  shape->geometry = new SoX3DSphere;
  root->addChild(shape);
  SoPath * path = new SoPath(root);
  path->ref();
  path->append(cube);
  SoToX3DAction action;
  check(action.getX3DSceneGraph() == NULL, "no scene before");
  action.apply(path);
  check(action.getX3DSceneGraph() != NULL, "scene of a path");
  checkBox(action.getX3DSceneGraph(), SbVec3f(1, -1, -1), SbVec3f(3, 1, 1), "path");
  action.apply(root);
  const SoX3DTransform * moved = static_cast<SoX3DTransform *>(action.getX3DSceneGraph()->getChild(1));
  check(moved->getNumChildren() == 2 && moved->getChild(1) == shape, "X3D node");
  path->unref();
  root->unref();
}

void testConvertVRML()
{
  if (SoType::fromName("VRMLTransform") == SoType::badType()) throw Skip();
  const std::string header = "#VRML V2.0 utf8\n";
  std::string warnings;
  SoX3DScene * scene = convert(header + "PROTO Ball [ field SFFloat size 1 ] { Shape { geometry Sphere { radius IS size } } }\n"
                               "NavigationInfo { } Viewpoint { }\n"
                               "DEF T Transform { translation 1 0 0 children [\n"
                               "  Shape { appearance DEF A Appearance { material Material { diffuseColor 1 0 0 } } geometry Box { } }\n"
                               "  Shape { appearance USE A geometry Text { string \"a\" fontStyle FontStyle { style \"BOLD\" } } } ] }\n"
                               "Switch { whichChoice 1 choice [ Group { } DEF BALL Ball { size 2 } ] }\n"
                               "LOD { range 5 level [ Group { } Group { } ] }\nCollision { collide FALSE }\n"
                               "DEF C1 TimeSensor { cycleInterval 2 } DEF I1 PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0, 1 1 1 ] }\n"
                               "DEF I2 PositionInterpolator { }\n"
                               "DEF S Script { eventIn SFFloat in eventOut SFVec3f out field SFNode node USE T field MFInt32 list [ 1 2 ]\n"
                               "  url \"javascript: function in(v) { }\" }\n"
                               "ROUTE C1.fraction_changed TO I1.set_fraction\nROUTE C1.fraction_changed TO S.in\n"
                               "ROUTE I1.value_changed TO T.set_translation\nROUTE I2.value_changed TO T.translation\n", &warnings);
  check(warnings.empty(), "conversion: " + warnings);
  const SoX3DNavigationInfo * navigation = find<SoX3DNavigationInfo>(scene);
  check(navigation->type.getNum() == 2 && navigation->type[0] == "WALK", "NavigationInfo has another default");
  check(near(find<SoX3DViewpoint>(scene)->position.getValue(), SbVec3f(0, 0, 10)), "default of the standard");
  check(find<SoX3DSwitch>(scene)->getNumChildren() == 2 && find<SoX3DSwitch>(scene)->whichChoice.getValue() == 1, "choice");
  check(find<SoX3DSwitch>(scene)->getChild(1)->getName() == "BALL", "name of an instance");
  check(find<SoX3DLOD>(scene)->getNumChildren() == 2 && find<SoX3DLOD>(scene)->range[0] == 5.0f, "level");
  check(!find<SoX3DCollision>(scene)->enabled.getValue(), "collide");
  check(static_cast<SoX3DFontStyle *>(find<SoX3DText>(scene)->fontStyle.getValue())->style.getValue() == "BOLD", "font style");
  SoX3DTransform * transform = static_cast<SoX3DTransform *>(named(scene, "T"));
  check(static_cast<SoX3DShape *>(transform->getChild(0))->appearance.getValue() ==
        static_cast<SoX3DShape *>(transform->getChild(1))->appearance.getValue(), "shared node");
  SoX3DScript * script = static_cast<SoX3DScript *>(named(scene, "S"));
  check(script->getNumUserFields() == 4 && static_cast<SoSFNode *>(script->getField("node"))->getValue() == transform &&
        static_cast<SoMFInt32 *>(script->getField("list"))->getNum() == 2 &&
        strncmp(script->url[0].getString(), "ecmascript:", 11) == 0, "script");
  SoFieldList sources;
  check(transform->translation.getConnections(sources) == 2, "two routes to one field");
  sources.truncate(0);
  check(script->getField("in")->getConnections(sources) == 1, "route to a script");
  scene->unref();
}

// ---- the nodes of package 7b

// The events of a follower whose values are numbers, with a time the test sets.
class FollowerUser {
public:
  FollowerUser(const std::string & text) : user("DEF N " + text)
  {
    this->node = this->user.get<SoX3DFollowerNode>("N");
    this->active.reset(new Recorder<SoSFBool>(this->events, this->node->isActive, "active"));
    this->value.reset(new Recorder<SoSFFloat>(this->events, this->field("value_changed"), "value"));
  }
  SoSFFloat & field(const char * name) { return *static_cast<SoSFFloat *>(this->node->getField(name)); }
  void expect(const std::string & text, const std::string & what)
  {
    check(this->events.text == text, what + ": \"" + this->events.text + "\" instead of \"" + text + "\"");
    this->events.text.clear();
  }
  // At this time, there is only a value.
  void at(double time, double wanted, const std::string & what)
  {
    setTime(time);
    const float found = this->field("value_changed").getValue();
    check(std::fabs(found - wanted) < 1e-4, what + ": " + std::to_string(found) + " instead of " + std::to_string(wanted));
    check(this->node->isActive.getValue() != 0, what + ": active");
    this->events.text.clear();
  }
  User user;
  SoX3DFollowerNode * node;
  Events events;
  std::unique_ptr<Recorder<SoSFBool> > active;
  std::unique_ptr<Recorder<SoSFFloat> > value;
};

void testChasers()
{
  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  // How far a transition is after a part of its time.
  const auto part = [](double x) { return (1 - std::cos(M_PI * x)) / 2; };
  {
    FollowerUser u("ScalarChaser { }");
    setTime(1001);
    u.expect("value=0", "the initial value is sent once");
    setTime(1002);
    u.expect("", "nothing to do");
    u.field("set_destination") = 10;
    u.expect("", "the transition has not started yet");
    setTime(1002.5);
    u.expect("active=TRUE value=5", "half of the way");
    u.at(1002.75, 10 * part(0.75), "three quarters");
    setTime(1003);
    u.expect("value=10 active=FALSE", "the end");
    setTime(1004);
    u.expect("", "after the end");
    u.field("set_destination") = 10;
    setTime(1005);
    u.expect("", "the same destination");

    // The next destination comes before the end.
    u.field("set_destination") = 20;
    u.at(1005.5, 15, "first transition");
    u.field("set_destination") = 0;
    u.at(1005.75, 10 + 10 * part(0.75) - 20 * part(0.25), "two transitions");
    u.at(1006.25, 20 - 20 * part(0.75), "only the second one is left");
    setTime(1006.5);
    u.expect("value=0 active=FALSE", "the end of both");

    // A value stops the transition, and another one starts there.
    u.field("set_destination") = 10;
    u.at(1007, 5, "before the value");
    u.field("set_value") = 2;
    u.expect("value=2 active=FALSE", "set_value");
    setTime(1007.5);
    u.expect("active=TRUE value=6", "from the new value");
    u.field("set_value") = 10;
    u.expect("value=10 active=FALSE", "the value is the destination");
    setTime(1008);
    u.expect("", "no transition");
    // Both at the same time, in either order.
    u.field("set_destination") = 4;
    u.field("set_value") = 0;
    u.expect("value=0", "destination and value");
    setTime(1008.5);
    u.expect("active=TRUE value=2", "between them");
    setTime(1009);
    u.events.text.clear();
    u.field("set_value") = 7;
    u.field("set_destination") = 7;
    u.expect("value=7", "both are the same");
    setTime(1010);
    u.expect("", "both are the same, later");

    // Shorter than the time between updates.
    u.field("set_destination") = 1;
    setTime(1020);
    u.expect("active=TRUE value=1", "a long time later");
    setTime(1021);
    u.expect("active=FALSE", "the end is sent at the next update");
    // The clock is set back.
    u.field("set_destination") = 3;
    u.at(1021.5, 2, "before the clock is changed");
    setTime(500);
    u.at(500.25, 1 + 2 * part(0.75), "the transition continues");
    setTime(1030);
    u.events.text.clear();

    // Very many destinations. The last one always is reached.
    for (int i = 0; i <= 2000; i++) {
      u.field("set_destination") = float(i % 7);
      setTime(1030 + i / 1000.0);
      const float now = u.field("value_changed").getValue();
      check(now >= -1e-4f && now <= 6.0001f, "between the destinations: " + std::to_string(now));
    }
    setTime(1034);
    check(u.field("value_changed").getValue() == float(2000 % 7) && !u.node->isActive.getValue(), "the last of many");
  }
  {
    setTime(1040);
    FollowerUser u("ScalarChaser { duration 4 initialValue 2 initialDestination 6 }");
    setTime(1041);
    u.at(1043, 4, "initial transition");
    SoX3DFollowerNode * copy = static_cast<SoX3DFollowerNode *>(u.node->copy());
    copy->ref();
    check(!copy->isActive.getValue(), "a copy is not active");
    setTime(1043.5);
    setTime(1045.5);
    check(std::fabs(static_cast<SoSFFloat *>(copy->getField("value_changed"))->getValue() - 4) < 1e-4f, "a copy starts again");
    copy->unref();
  }
  {
    FollowerUser u("ScalarChaser { duration 0 initialValue 1 initialDestination 1 }");
    setTime(1050);
    u.events.text.clear();
    u.field("set_destination") = 5;
    u.expect("value=5", "no duration");
    setTime(1051);
    u.expect("", "no duration, later");
  }
  {
    // A loop of routes must end.
    FollowerUser u("ScalarChaser { duration 0 } ROUTE N.value_changed TO N.set_destination");
    setTime(1052);
    u.events.text.clear();
    u.field("set_destination") = 5;
    u.expect("value=5", "a loop");
    // One follows the other.
    FollowerUser v("ScalarChaser { } DEF M ScalarChaser { } ROUTE N.value_changed TO M.set_destination");
    setTime(1053);
    setTime(1054);
    v.field("set_destination") = 1;
    for (int i = 0; i <= 30; i++) setTime(1054 + i / 10.0);
    check(v.user.get<SoX3DScalarChaser>("M")->value_changed.getValue() == 1, "two chasers");
  }
  // The other types.
  User user("DEF C ColorChaser { } DEF P PositionChaser { } DEF Q PositionChaser2D { } DEF R OrientationChaser { } "
            "DEF V CoordinateChaser { initialValue [ 0 0 0, 1 1 1 ] initialDestination [ 0 0 0, 1 1 1 ] } DEF T TexCoordChaser2D { }");
  setTime(1060);
  SoX3DColorChaser * color = user.get<SoX3DColorChaser>("C");
  SoX3DOrientationChaser * rotation = user.get<SoX3DOrientationChaser>("R");
  SoX3DCoordinateChaser * points = user.get<SoX3DCoordinateChaser>("V");
  SoX3DTexCoordChaser2D * texcoords = user.get<SoX3DTexCoordChaser2D>("T");
  check(color->value_changed.getValue() == SbColor(0.8f, 0.8f, 0.8f) && points->value_changed.getNum() == 2, "initial values");
  color->set_destination = SbColor(0, 0.4f, 1);
  user.get<SoX3DPositionChaser>("P")->set_destination.setValue(2, 4, 6);
  user.get<SoX3DPositionChaser2D>("Q")->set_destination.setValue(2, 4);
  rotation->set_destination.setValue(SbVec3f(0, 0, 1), 2);
  const SbVec3f v[] = { SbVec3f(2, 0, 0), SbVec3f(1, 3, 1) };
  points->set_destination.setValues(0, 2, v);
  const SbVec2f w[] = { SbVec2f(1, 2), SbVec2f(3, 4), SbVec2f(5, 6) };
  texcoords->set_destination.setValues(0, 3, w);
  check(texcoords->value_changed.getNum() == 3 && texcoords->value_changed[2] == w[2], "the first array is used immediately");
  setTime(1060.5);
  check(near(color->value_changed.getValue(), SbVec3f(0.4f, 0.6f, 0.9f)), "color");
  check(near(user.get<SoX3DPositionChaser>("P")->value_changed.getValue(), SbVec3f(1, 2, 3)), "position");
  check((user.get<SoX3DPositionChaser2D>("Q")->value_changed.getValue() - SbVec2f(1, 2)).length() < 1e-4f, "2D position");
  check(rotation->value_changed.getValue().equals(SbRotation(SbVec3f(0, 0, 1), 1), 1e-4f), "rotation");
  check(points->value_changed.getNum() == 2 && near(points->value_changed[0], SbVec3f(1, 0, 0)) && near(points->value_changed[1], SbVec3f(1, 2, 1)), "points");
  // To the start again, so this adds the parts of both.
  rotation->set_destination = SbRotation::identity();
  setTime(1060.75);
  check(rotation->value_changed.getValue().equals(SbRotation(SbVec3f(0, 0, 1), float(2 * part(0.75) - 2 * part(0.25))), 1e-4f), "two rotations");
  points->set_destination.setValue(5, 5, 5);
  check(points->value_changed.getNum() == 1 && points->value_changed[0] == SbVec3f(5, 5, 5) && !points->isActive.getValue(), "another number of points");
  setTime(1062);
  check(rotation->value_changed.getValue().equals(SbRotation::identity(), 1e-5f) && !rotation->isActive.getValue(), "the last rotation");
}

void testDampers()
{
  SoDB::setRealTimeInterval(SbTime::zero());
  setTime(1000);
  const double e = std::exp(-1.0);
  {
    FollowerUser u("ScalarDamper { order 1 tau 1 }");
    setTime(1001);
    u.expect("value=0", "the initial value is sent once");
    setTime(1005);
    u.field("set_destination") = 10;
    u.expect("", "the transition has not started yet");
    u.at(1006, 10 * (1 - e), "after tau");
    u.at(1008, 10 * (1 - e * e * e), "after three times tau");
    int num = 0;
    while (u.node->isActive.getValue() && num++ < 100) setTime(1008 + num / 10.0);
    // It ends when a thousandth is left, and one update later as that is tested first.
    check(num >= 39 && num <= 42, "length of the transition: " + std::to_string(num));
    check(u.field("value_changed").getValue() == 10, "the end is exact");
    u.events.text.clear();
    u.field("set_value") = 0;
    u.expect("value=0", "set_value");
    u.at(1021, 10 * (1 - e * std::exp(-(1020 - 1008 - num / 10.0))), "from the new value");
  }
  {
    setTime(1100);
    FollowerUser u("ScalarDamper { order 2 tau 1 tolerance 1 }");
    setTime(1101);
    u.field("set_destination") = 10;
    double first = 10 * (1 - e), second = first * (1 - e);
    u.at(1102, second, "two filters");
    first += (10 - first) * (1 - e);
    second += (first - second) * (1 - e);
    u.at(1103, second, "two filters, second time");
    // Now 1.35 and 1.76 are left, and then 0.50 and 0.99.
    setTime(1104);
    check(u.node->isActive.getValue() && u.field("value_changed").getValue() < 10, "outside of the tolerance");
    setTime(1104.0001);
    check(!u.node->isActive.getValue() && u.field("value_changed").getValue() == 10, "within the tolerance");
  }
  for (int order = 0; order <= 7; order++) {
    setTime(1200);
    FollowerUser u("ScalarDamper { tau 1 order " + std::to_string(order) + " }");
    setTime(1201);
    u.events.text.clear();
    u.field("set_destination") = 1;
    if (order == 0) u.expect("value=1", "no filters");
    else u.at(1202, std::pow(1 - e, SbMin(order, 5)), "number of filters");
  }
  {
    setTime(1300);
    FollowerUser u("ScalarDamper { tau 0 }");
    setTime(1301);
    u.events.text.clear();
    u.field("set_destination") = 3;
    u.expect("value=3", "without a delay");
    // The time can be changed at any time.
    static_cast<SoX3DDamperNode *>(u.node)->tau = SbTime(1.0);
    static_cast<SoX3DDamperNode *>(u.node)->tolerance = 0;
    u.field("set_destination") = 1e6f;
    setTime(1302);
    check(u.node->isActive.getValue() != 0, "tau is changed");
    int num = 0;
    while (u.node->isActive.getValue() && num++ < 20000) setTime(1302 + num / 100.0);
    check(num > 1000 && num < 10000, "it ends without a tolerance: " + std::to_string(num));
    check(u.field("value_changed").getValue() == 1e6f, "exact without a tolerance");
  }
  {
    // Not a number must not go on forever.
    setTime(1500);
    FollowerUser u("ScalarDamper { }");
    setTime(1501);
    u.field("set_destination") = float(NAN);
    setTime(1502);
    setTime(1503);
    check(!u.node->isActive.getValue(), "not a number");
  }
  User user("DEF C ColorDamper { order 1 tau 1 } DEF P PositionDamper { order 1 tau 1 } DEF Q PositionDamper2D { order 1 tau 1 } DEF R OrientationDamper { order 1 tau 1 } "
            "DEF V CoordinateDamper { order 1 tau 1 initialValue [ 0 0 0, 0 0 0 ] initialDestination [ 1 0 0, 0 2 0 ] } DEF T TexCoordDamper2D { order 1 tau 1 }");
  setTime(1600);
  user.get<SoX3DColorDamper>("C")->set_destination = SbColor(0, 0, 0);
  user.get<SoX3DPositionDamper>("P")->set_destination.setValue(1, 2, 3);
  user.get<SoX3DPositionDamper2D>("Q")->set_destination.setValue(1, 2);
  // The other way around is shorter.
  user.get<SoX3DOrientationDamper>("R")->set_destination.setValue(SbVec3f(0, 1, 0), float(2 * M_PI - 1));
  SoX3DTexCoordDamper2D * texcoords = user.get<SoX3DTexCoordDamper2D>("T");
  texcoords->set_destination.setValue(1, 1);
  texcoords->set_destination.setValue(3, 1);
  setTime(1601);
  const float done = float(1 - e);
  check(near(user.get<SoX3DColorDamper>("C")->value_changed.getValue(), SbVec3f(1, 1, 1) * float(0.8 * e)), "color");
  check(near(user.get<SoX3DPositionDamper>("P")->value_changed.getValue(), SbVec3f(1, 2, 3) * done), "position");
  check((user.get<SoX3DPositionDamper2D>("Q")->value_changed.getValue() - SbVec2f(1, 2) * done).length() < 1e-4f, "2D position");
  SbVec3f turned, wanted;
  user.get<SoX3DOrientationDamper>("R")->value_changed.getValue().multVec(SbVec3f(1, 0, 0), turned);
  SbRotation(SbVec3f(0, 1, 0), -done).multVec(SbVec3f(1, 0, 0), wanted);
  check(near(turned, wanted), "rotation: " + eventText(turned) + " instead of " + eventText(wanted));
  SoX3DCoordinateDamper * points = user.get<SoX3DCoordinateDamper>("V");
  check(points->value_changed.getNum() == 2 && near(points->value_changed[1], SbVec3f(0, 2 * done, 0)), "points");
  check((texcoords->value_changed[0] - SbVec2f(1 + 2 * done, 1)).length() < 1e-4f, "texture coordinates");
}

// A scene with a pick sensor S, whose results are written as text.
class PickUser {
public:
  PickUser(const std::string & nodes) : user(nodes), sensor(user.get<SoX3DPickSensorNode>("S")) { this->update(); }
  void update(void) { SoDB::getSensorManager()->processDelayQueue(TRUE); }
  void points(const std::string & wanted, const std::string & what, const char * name = "pickedPoint")
  {
    this->update();
    std::string text;
    const SoMFVec3f * field = static_cast<const SoMFVec3f *>(this->sensor->getField(name));
    for (int i = 0; i < field->getNum(); i++) text += (i ? " " : "") + eventText((*field)[i]);
    check(text == wanted, what + ": \"" + text + "\" instead of \"" + wanted + "\"");
  }
  // The names of the nodes.
  std::string nodes(void)
  {
    std::string text;
    for (int i = 0; i < this->sensor->pickedGeometry.getNum(); i++) {
      const SoNode * node = this->sensor->pickedGeometry[i];
      text += (i ? " " : "") + std::string(node ? node->getName().getString() : "NULL");
    }
    check((this->sensor->isActive.getValue() != 0) == !text.empty(), "active: " + text);
    return text;
  }
  void expect(const std::string & wanted, const std::string & what)
  {
    this->update();
    const std::string found = this->nodes();
    check(found == wanted, what + ": \"" + found + "\" instead of \"" + wanted + "\"");
  }
  User user;
  SoX3DPickSensorNode * sensor;
};

void testLinePick()
{
  const std::string line = "LinePickSensor { pickTarget USE T pickingGeometry LineSet { vertexCount 2 coord DEF C Coordinate { point [ 0 0 0, 12 0 0 ] } } ";
  const std::string boxes = "DEF T Group { children [ Transform { translation 14 0 0 children DEF B Shape { geometry Box { } } } "
                            "DEF M Transform { translation 10 0 0 children DEF A Shape { geometry DEF G Box { } } } ] } ";
  const char * const types[] = { "BOUNDS", "GEOMETRY" };
  for (int i = 0; i < 2; i++) {
    const std::string type = std::string("intersectionType \"") + types[i] + "\" ";
    PickUser u(boxes + "DEF P Transform { translation 5 0 0 children DEF S " + line + type + "sortOrder \"ALL_SORTED\" } }");
    const std::string what = types[i];
    u.expect("A A B B", what + ", shapes");
    u.points("(4 0 0) (6 0 0) (8 0 0) (10 0 0)", what + ", points");
    u.points("(-1 0 0) (1 0 0) (-1 0 0) (1 0 0)", what + ", normals", "pickedNormal");
    const std::string texcoord = i ? "(0.5 0.5 0)" : "(0 0 0)";
    u.points(texcoord + " " + texcoord + " " + texcoord + " " + texcoord, what + ", texture coordinates", "pickedTextureCoordinate");

    // No events if nothing has changed, and only those for what has.
    int nummoves = 0, numnodes = 0;
    SoFieldSensor s1([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &nummoves), s2([](void * closure, SoSensor *) { ++*static_cast<int *>(closure); }, &numnodes);
    s1.setPriority(0);
    s2.setPriority(0);
    s1.attach(u.sensor->getField("pickedPoint"));
    s2.attach(&u.sensor->pickedGeometry);
    u.user.scene->touch();
    u.update();
    u.update();
    check(nummoves == 0 && numnodes == 0, what + ", nothing has changed");
    u.user.get<SoX3DTransform>("M")->translation.setValue(10.5f, 0, 0);
    u.points("(4.5 0 0) (6.5 0 0) (8 0 0) (10 0 0)", what + ", moved");
    check(nummoves == 1 && numnodes == 0, what + ", events after moving");
    u.user.get<SoX3DBox>("G")->size.setValue(1, 1, 1);
    u.points("(5 0 0) (6 0 0) (8 0 0) (10 0 0)", what + ", another size");
    s1.detach();
    s2.detach();

    // The sensor is turned, so it finds the other one first, and scaled.
    SoX3DTransform * place = u.user.get<SoX3DTransform>("P");
    place->translation.setValue(17, 0, 0);
    place->rotation.setValue(SbVec3f(0, 0, 1), float(M_PI));
    place->scale.setValue(2, 3, 4);
    u.expect("B B A A", what + ", turned");
    u.points("(1 0 0) (2 0 0) (3 0 0) (3.5 0 0)", what + ", turned");
    u.points("(-1 0 0) (1 0 0) (-1 0 0) (1 0 0)", what + ", turned, normals", "pickedNormal");
    u.user.get<SoX3DCoordinate>("C")->point.set1Value(1, SbVec3f(0.4f, 0, 0));
    u.expect("", what + ", too short");
    u.points("", what + ", too short");
    // Completely in a box.
    place->translation.setValue(14, 0, 0);
    u.points(i ? "" : "(0 0 0)", what + ", inside");
  }
  const std::string geometry = line + "intersectionType \"GEOMETRY\" ";
  {
    PickUser u(boxes + "Transform { translation 5 0 0 children DEF S " + geometry + "} }");
    u.expect("A", "the closest one");
    u.points("(4 0 0)", "the closest point");
    u.sensor->sortOrder = "ANY";
    check(u.nodes() == "A", "any one");
    u.sensor->sortOrder = "ALL";
    u.expect("B B A A", "all, in the order of the scene");
    u.sensor->enabled = FALSE;
    u.expect("", "disabled");
    u.sensor->enabled = TRUE;
    u.expect("B B A A", "enabled");
    SoX3DPickSensorNode * copy = static_cast<SoX3DPickSensorNode *>(u.sensor->copy());
    copy->ref();
    check(!copy->isActive.getValue() && copy->pickedGeometry.getNum() == 0, "a copy");
    copy->unref();
  }
  {
    // The distance is that to the start of the own line, in the scene.
    const auto expect = [&](const std::string & scale, const std::string & wanted) {
      PickUser u("DEF T Group { children [ Transform { translation 3 0 0 children DEF A Shape { geometry Box { } } } Transform { translation 0 10 0 children DEF B Shape { geometry Box { } } } ] } "
                 "Transform { " + scale + " children DEF S LinePickSensor { intersectionType \"GEOMETRY\" pickTarget USE T pickingGeometry IndexedLineSet { coordIndex [ 0 1 -1 2 3 ] "
                 "coord Coordinate { point [ 0 0 0, 100 0 0, 0 0 0, 0 100 0 ] } } } }");
      u.expect(wanted, "two lines, " + scale);
    };
    expect("scale 1 1 1", "A");
    expect("scale 0.01 1 1", "B"); // the first line ends before the box
  }
}

void testLinePickSurfaces()
{
  // A line in or through a polygon.
  const auto expect = [](const std::string & what, const std::string & shape, const std::string & from, const std::string & to, const std::string & wanted) {
    PickUser u("DEF A Shape { geometry " + shape + " } DEF S LinePickSensor { intersectionType \"GEOMETRY\" sortOrder \"ALL_SORTED\" pickTarget USE A "
               "pickingGeometry LineSet { vertexCount 2 coord Coordinate { point [ " + from + ", " + to + " ] } } }");
    u.points(wanted, what);
  };
  const std::string square = "IndexedFaceSet { coordIndex [ 0 1 2 3 ] coord Coordinate { point [ 0 0 0, 4 0 0, 4 4 0, 0 4 0 ] } }";
  expect("through the middle", square, "2 2 1", "2 2 -1", "(2 2 0)");
  expect("through a corner", square, "4 4 1", "4 4 -1", "(4 4 0)");
  expect("next to it", square, "4.01 4 1", "4.01 4 -1", "");
  expect("ends on it", square, "1 2 1", "1 2 0", "(1 2 0)");
  expect("ends before it", square, "1 2 1", "1 2 0.01", "");
  expect("in the plane, from outside", square, "-1 1 0", "2 1 0", "(0 1 0)");
  expect("in the plane, to the outside", square, "2 1 0", "7 1 0", "(4 1 0)");
  expect("in the plane, inside", square, "1 1 0", "3 1 0", "(1 1 0)");
  expect("in the plane, across", square, "-1 1 0", "5 1 0", "(0 1 0) (4 1 0)");
  expect("in the plane, outside", square, "-1 5 0", "5 5 0", "");
  expect("along an edge", square, "-1 0 0", "5 0 0", "(0 0 0) (4 0 0)");
  const std::string concave = "IndexedFaceSet { convex FALSE coordIndex [ 0 1 2 3 4 5 6 7 ] coord Coordinate { point [ 0 0 0, 6 0 0, 6 4 0, 4 4 0, 4 2 0, 2 2 0, 2 4 0, 0 4 0 ] } }";
  expect("concave, both ends inside", concave, "1 3 0", "5 3 0", "(2 3 0) (4 3 0)");
  expect("concave, not across the gap", concave, "1 1 0", "5 1 0", "(1 1 0)");
  expect("through the gap", concave, "3 3 1", "3 3 -1", "");
  // Two polygons next to each other have the same point.
  expect("on a common edge", "IndexedFaceSet { coordIndex [ 0 1 2 3 -1 1 4 5 2 ] coord Coordinate { point [ 0 0 0, 1 0 0, 1 1 0, 0 1 0, 2 0 0, 2 1 0 ] } }", "1 0.5 1", "1 0.5 -1", "(1 0.5 0)");
  expect("a cylinder", "Cylinder { }", "0.1 5 0.2", "0.1 -5 0.2", "(0.1 1 0.2) (0.1 -1 0.2)");
  expect("a line without a length", square, "2 2 0", "2 2 0", "");
  expect("lines are not surfaces", "IndexedLineSet { coordIndex [ 0 1 ] coord Coordinate { point [ -1 0 0, 1 0 0 ] } }", "0 -1 0", "0 1 0", "");
  // Values at each vertex are used.
  PickUser u("DEF A Shape { geometry IndexedFaceSet { coordIndex [ 0 1 2 ] coord Coordinate { point [ 0 0 0, 4 0 0, 0 4 0 ] } texCoord TextureCoordinate { point [ 0 0, 1 0, 0 2 ] } "
             "normal Normal { vector [ 1 0 0, 1 0 0, 1 0 0 ] } } } "
             "Transform { rotation 0 0 1 1.5707963 children DEF S LinePickSensor { intersectionType \"GEOMETRY\" pickTarget USE A pickingGeometry LineSet { vertexCount 2 coord Coordinate { point [ 1 -2 1, 1 -2 -1 ] } } } }");
  u.points("(1 -2 0)", "in a turned sensor");
  u.points("(0.5 0.5 0)", "interpolated texture coordinates", "pickedTextureCoordinate");
  u.points("(0 -1 0)", "normal of the shape", "pickedNormal");
}

void testPointPick()
{
  const auto expect = [](const std::string & what, const std::string & type, const std::string & shapes, const std::string & points, const std::string & nodes, const std::string & found) {
    PickUser u("DEF T Group { children [ " + shapes + " ] } DEF S PointPickSensor { sortOrder \"ALL\" intersectionType \"" + type + "\" pickTarget USE T "
               "pickingGeometry PointSet { coord Coordinate { point [ " + points + " ] } } }");
    u.expect(nodes, what);
    u.points(found, what);
  };
  const std::string box = "DEF A Shape { geometry Box { } } ", sphere = "DEF B Shape { geometry Sphere { } } ";
  const std::string turned = "Transform { rotation 0 0 1 0.7853982 children DEF C Shape { geometry Box { } } } ";
  expect("inside, on it and outside", "GEOMETRY", box, "0 0 0, 0.5 -0.9 0.9, 1 0 0, 1 1 1, 1.01 0 0, 5 5 5", "A A A A", "(0 0 0) (0.5 -0.9 0.9) (1 0 0) (1 1 1)");
  expect("box, bounds", "BOUNDS", box, "0 0 0, 1.01 0 0", "A", "(0 0 0)");
  expect("sphere", "GEOMETRY", sphere, "0.9 0.9 0, 0.6 0.6 0", "B", "(0.6 0.6 0)");
  expect("sphere, bounds", "BOUNDS", sphere, "0.9 0.9 0, 0.6 0.6 0", "B B", "(0.9 0.9 0) (0.6 0.6 0)");
  expect("turned", "GEOMETRY", turned, "1.3 0 0, 0.9 0.9 0", "C", "(1.3 0 0)");
  expect("turned, bounds", "BOUNDS", turned, "1.3 0 0, 0.9 0.9 0", "C", "(1.3 0 0)");
  expect("each point in each shape", "GEOMETRY", box + turned, "0 0 0, 0.9 0.9 0.9, 1.3 0 0", "A C A C", "(0 0 0) (0 0 0) (0.9 0.9 0.9) (1.3 0 0)");
  expect("no volume", "GEOMETRY", "Shape { geometry IndexedFaceSet { coordIndex [ 0 1 2 3 ] coord Coordinate { point [ 0 0 0, 4 0 0, 4 4 0, 0 4 0 ] } } }", "2 2 0.1, 2 2 -0.1", "", "");
  expect("mirrored", "GEOMETRY", "Transform { scale -1 1 1 children DEF D Shape { geometry Cone { } } }", "0 -0.9 0, 0 0.9 0.5", "D", "(0 -0.9 0)");
  // Points in lines with the edges and corners of the triangles, and an open and a concave surface.
  expect("in line with corners", "GEOMETRY", "DEF E Shape { geometry IndexedFaceSet { coordIndex [ 0 2 1 -1 0 1 3 -1 0 3 2 -1 1 2 3 ] coord Coordinate { point [ 0 0 0, 4 0 0, 0 4 0, 0 0 4 ] } } }",
         "1 1 1, 1 2 0.5, 2 2 2, -1 0 0, 5 0 0, -1 1 1, 1 5 1", "E E", "(1 1 1) (1 2 0.5)");
  expect("one side is open", "GEOMETRY", "DEF F Shape { geometry Cylinder { top FALSE } }", "0 0 0, 0.3 0.5 0.2, 0 1.5 0, 0 -1.5 0, 1.5 0 0", "F F", "(0 0 0) (0.3 0.5 0.2)");
  expect("concave", "GEOMETRY", "DEF H Shape { geometry Extrusion { convex FALSE crossSection [ 0 0, 0 4, 2 4, 2 2, 4 2, 4 4, 6 4, 6 0, 0 0 ] spine [ 0 0 0, 0 2 0 ] } }",
         "1 1 3, 3 1 3, 5 1 3, 3 1 1, 3 3 1", "H H H", "(1 1 3) (5 1 3) (3 1 1)");
  PickUser u("DEF T Group { children [ " + box + sphere + " ] } DEF S PointPickSensor { pickTarget USE T pickingGeometry PointSet { coord Coordinate { point [ 5 0 0, 0 0 0, 0.1 0 0 ] } } }");
  u.points("(0 0 0)", "one of the points");
  u.expect("A", "one of the shapes");
}

void testPrimitivePick()
{
  // Whether the geometry touches a small box around a point, for both types.
  const auto expect = [](const std::string & what, const std::string & geometry, const std::string & point, bool actual, bool bounds, const std::string & sensor = "") {
    for (int i = 0; i < 2; i++) {
      PickUser u("Transform { translation " + point + " children DEF A Shape { geometry Box { size 0.2 0.2 0.2 } } } Transform { " + sensor + " children DEF S PrimitivePickSensor { "
                 "pickTarget USE A intersectionType \"" + (i ? "BOUNDS" : "GEOMETRY") + "\" pickingGeometry " + geometry + " } }");
      u.expect((i ? bounds : actual) ? "A" : "", what + (i ? ", bounds" : ", geometry"));
    }
  };
  expect("sphere", "Sphere { }", "0.8 0.8 0", true, true); // the corner is at 0.99
  expect("sphere, next to it", "Sphere { }", "0.82 0.82 0", false, true); // and here at 1.018
  expect("sphere, inside", "Sphere { }", "0 0 0", true, true);
  expect("sphere, outside", "Sphere { }", "1.2 0 0", false, false);
  expect("box", "Box { size 2 4 6 }", "1.05 2.05 3.05", true, true);
  expect("box, outside", "Box { size 2 4 6 }", "1.15 2.05 3.05", false, false);
  expect("cylinder", "Cylinder { side FALSE top FALSE bottom FALSE }", "0 1.05 0", true, true);
  expect("cylinder, next to it", "Cylinder { }", "0.82 0 0.82", false, true);
  // The cone has a radius of 0.2 where the small box ends.
  expect("cone", "Cone { }", "0.28 0.7 0", true, true);
  expect("cone, next to it", "Cone { }", "0.32 0.7 0", false, true);
  expect("cone, at the bottom", "Cone { }", "1.05 -1 0", true, true);
  expect("cone, above it", "Cone { }", "0 1.2 0", false, false);
  expect("not the same scale", "Sphere { }", "2.9 0 0", true, true, "scale 3 1 1");
  expect("not the same scale, above it", "Sphere { }", "0 1.2 0", false, false, "scale 3 1 1");
  expect("not the same scale, turned", "Sphere { }", "0 2.9 0", true, true, "rotation 0 0 1 1.5707963 scale 3 1 1");
  expect("negative size", "Sphere { radius -1 }", "0 0 0", false, false);

  const auto sorted = [](const std::string & geometry, const std::string & target, const std::string & wanted) {
    PickUser u(target + "DEF S PrimitivePickSensor { sortOrder \"ALL_SORTED\" pickTarget USE T intersectionType \"GEOMETRY\" pickingGeometry " + geometry + " }");
    u.expect(wanted, geometry);
    u.sensor->sortOrder = "CLOSEST";
    u.expect(wanted.substr(0, 1), geometry + ", closest");
  };
  const auto shape = [](const std::string & name, const std::string & place) {
    return "Transform { translation " + place + " children DEF " + name + " Shape { geometry Box { size 0.2 0.2 0.2 } } } ";
  };
  const std::string three = "DEF T Group { children [ " + shape("A", "0 -0.5 0") + shape("B", "0 0.8 0") + shape("C", "0.2 0 0") + "] } ";
  sorted("Cylinder { }", three, "C A B");
  sorted("Sphere { }", three, "C A B");
  sorted("Box { }", three, "C A B");
  sorted("Cone { }", three, "B C A");
  // A closed shape around the sensor, a surface through it, points and lines.
  sorted("Sphere { }", "DEF T Group { children [ DEF A Shape { geometry Sphere { radius 5 } } DEF R Shape { geometry Rectangle2D { } } "
         "DEF B Shape { geometry PointSet { coord Coordinate { point [ 0.5 0 0, 9 9 9 ] } } } DEF C Shape { geometry IndexedLineSet { coordIndex [ 0 1 ] coord Coordinate { point [ -5 0.9 0, 5 0.9 0 ] } } } "
         "Transform { translation 3 0 0 children Shape { geometry Sphere { } } } ] } ", "A R B C");
}

void testVolumePick()
{
  const std::string tetrahedron = "IndexedFaceSet { coordIndex [ 0 1 2 -1 0 3 1 -1 0 2 3 -1 1 3 2 ] coord Coordinate { point [ 0 0 0, 4 0 0, 0 4 0, 0 0 4 ] } }";
  const auto expect = [&](const std::string & what, const std::string & shape, bool actual, bool bounds, const std::string & sensor = "") {
    for (int i = 0; i < 2; i++) {
      PickUser u(shape + " Transform { " + sensor + " children DEF S VolumePickSensor { pickTarget USE T intersectionType \"" + (i ? "BOUNDS" : "GEOMETRY") + "\" pickingGeometry " + tetrahedron + " } }");
      u.expect((i ? bounds : actual) ? "A" : "", what + (i ? ", bounds" : ", geometry"));
    }
  };
  const auto box = [](const std::string & place) { return "DEF T Transform { translation " + place + " children DEF A Shape { geometry Box { size 1 1 1 } } }"; };
  expect("a corner is inside", box("1.7 1.7 1.7"), true, true); // which is 1.2 1.2 1.2
  expect("in the middle", box("1 1 1"), true, true);
  expect("no corner is inside", box("1.9 1.9 1.9"), false, true);
  expect("outside", box("5 0 0"), false, false);
  expect("a triangle through it", "DEF T Group { children DEF A Shape { geometry TriangleSet { coord Coordinate { point [ -50 -50 1, 50 -50 1, 0 50 1 ] } } } }", false, true);
  expect("a point", "DEF T Group { children DEF A Shape { geometry PointSet { coord Coordinate { point [ 9 9 9, 1 1 1 ] } } } }", true, true);
  expect("scaled", box("1.9 1.9 1.9"), true, true, "scale 2 1.5 1");
  // Holes and dents are filled.
  PickUser u("DEF T Transform { translation 2 2 0 children DEF A Shape { geometry PointSet { coord Coordinate { point 0 0 0 } } } } DEF S VolumePickSensor { pickTarget USE T intersectionType \"GEOMETRY\" "
             "pickingGeometry IndexedLineSet { coordIndex [ 0 1 -1 2 3 ] coord Coordinate { point [ 0 0 0, 4 4 0, 0 4 0, 4 0 0 ] } } }");
  u.expect("A", "a flat hull");
  u.user.get<SoX3DTransform>("T")->translation.setValue(2, 2, 0.01f);
  u.expect("", "above a flat hull");
  // The distance is between the centers.
  PickUser v("DEF T Group { children [ Transform { translation 2 0 0 children DEF A Shape { geometry Box { } } } Transform { translation -1.5 0 0 children DEF B Shape { geometry Box { } } } ] } "
             "DEF S VolumePickSensor { sortOrder \"ALL_SORTED\" pickTarget USE T intersectionType \"GEOMETRY\" pickingGeometry Sphere { radius 3 } }");
  v.expect("B A", "sorted");
  // Many points, most of which are outside.
  std::string points;
  for (int i = 0; i < 20000; i++) points += std::to_string(3 + std::cos(i * 0.7) * 2.5) + " " + std::to_string(std::sin(i * 0.7) * 2.95) + " " + std::to_string(i / 10000.0 - 1) + ", ";
  PickUser w("DEF T Group { children DEF A Shape { geometry PointSet { coord Coordinate { point [ " + points + " ] } } } } DEF S VolumePickSensor { pickTarget USE T intersectionType \"GEOMETRY\" pickingGeometry Sphere { } }");
  w.expect("A", "many points");
}

void testPickableGroup()
{
  // Which names of a group are found by those of a sensor.
  const auto matches = [](const std::string & criterion, const std::string & sensor, const std::string & group, bool wanted) {
    PickUser u("DEF T PickableGroup { objectType [ " + group + " ] children DEF A Shape { geometry Box { } } } "
               "DEF S PrimitivePickSensor { matchCriterion \"" + criterion + "\" objectType [ " + sensor + " ] pickTarget USE T pickingGeometry Sphere { } }");
    u.expect(wanted ? "A" : "", criterion + " " + sensor + " in " + group);
  };
  const std::string a = "\"A\" ", b = "\"B\" ", c = "\"C\" ", all = "\"ALL\" ", none = "\"NONE\" ";
  const char * const criteria[] = { "MATCH_ANY", "MATCH_EVERY", "MATCH_ONLY_ONE" };
  for (int i = 0; i < 3; i++) {
    const std::string criterion = criteria[i];
    matches(criterion, all, all, true);
    matches(criterion, a, all, true);
    matches(criterion, all, a, true);
    matches(criterion, a, a, true);
    matches(criterion, a, b, false);
    matches(criterion, a, a + none, false);
    matches(criterion, a, all + none, false);
    matches(criterion, all + none, a, false);
    matches(criterion, none, all, false);
    matches(criterion, a, "", false);
    matches(criterion, "", a, false);
    matches(criterion, a + b, a + c, i != 1);
    matches(criterion, a + b, a + b + c, i != 2);
  }
  // All of the groups above a shape count, but only on the way to it.
  PickUser u("DEF G PickableGroup { children [ DEF T Group { children [ DEF H PickableGroup { objectType \"A\" children DEF A Shape { geometry Box { } } } DEF B Shape { geometry Box { } } ] } ] } "
             "DEF S PrimitivePickSensor { objectType \"A\" sortOrder \"ALL\" pickTarget USE T pickingGeometry Sphere { } }");
  u.expect("A B", "in groups");
  u.user.get<SoX3DPickableGroup>("H")->pickable = FALSE;
  u.expect("B", "not pickable");
  u.user.get<SoX3DPickableGroup>("G")->objectType = "B";
  u.expect("", "the group above the target");
  SoX3DGroup * other = new SoX3DGroup;
  other->addChild(u.user.get<SoX3DGroup>("T"));
  u.user.scene->addChild(other);
  u.expect("B", "another way to the target");
}

void testPickTargets()
{
  const std::string sensor = "DEF S PrimitivePickSensor { sortOrder \"ALL\" pickTarget USE T pickingGeometry Sphere { } } ";
  {
    PickUser u("DEF G Group { children [ DEF W Switch { whichChoice 0 children DEF P Transform { children DEF T Transform { children DEF A Shape { geometry Box { } } } } } ] } " + sensor);
    u.expect("A", "in the scene");
    u.user.get<SoX3DSwitch>("W")->whichChoice = -1;
    u.expect("", "not chosen in a Switch");
    u.user.get<SoX3DSwitch>("W")->whichChoice = 0;
    u.user.get<SoX3DTransform>("P")->translation.setValue(5, 0, 0);
    u.expect("", "moved with its parent");
    // The same target at another place.
    SoX3DGroup * other = new SoX3DGroup;
    other->addChild(u.user.get<SoX3DTransform>("T"));
    u.user.scene->addChild(other);
    u.expect("A", "at two places");
    u.user.scene->removeChild(other);
    u.expect("", "only at the first place again");
    u.user.get<SoX3DTransform>("P")->translation.setValue(0, 0, 0);
    u.expect("A", "back");
    u.sensor->ref();
    SoX3DPickSensorNode * removed = u.sensor;
    u.user.scene->removeChild(removed);
    u.update();
    check(!removed->isActive.getValue() && removed->pickedGeometry.getNum() == 0, "the sensor is removed");
    u.user.scene->addChild(removed);
    u.expect("A", "the sensor is added");
    removed->unref();
    u.user.scene->removeChild(u.user.get<SoX3DGroup>("G"));
    u.expect("", "the target is removed");
  }
  {
    PickUser u("DEF Q Transform { translation 9 0 0 children DEF S PrimitivePickSensor { pickTarget DEF T Group { children DEF A Shape { geometry Box { } } } pickingGeometry Sphere { } } } Transform { translation 1 0 0 children USE Q }");
    u.expect("", "the target is not in the scene");
    u.user.scene->addChild(u.user.get<SoX3DGroup>("T"));
    u.expect("", "the sensor is at two other places");
    u.user.get<SoX3DTransform>("Q")->translation.setValue(-1, 0, 0);
    u.expect("A", "one of the places of the sensor");
  }
  {
    // The transformations of the target and of those above and below it are each used once.
    PickUser u("Transform { translation 10 0 0 children DEF T Transform { rotation 0 0 1 1.5707963 translation 0 3 0 children Transform { translation 4 0 0 children DEF A Shape { geometry Box { } } } } } "
               "DEF S LinePickSensor { pickTarget USE T sortOrder \"ALL_SORTED\" intersectionType \"GEOMETRY\" pickingGeometry LineSet { vertexCount 2 coord Coordinate { point [ 10 0 0, 10 20 0 ] } } }");
    u.points("(10 6 0) (10 8 0)", "a Transform is the target");
    u.sensor->pickTarget = u.user.get<SoX3DShape>("A");
    u.points("(10 6 0) (10 8 0)", "a shape is the target");
  }
  {
    // What is in a prototype or another file is not reported itself.
    PickUser u("PROTO X [ field MFNode others [ ] ] { Group { children [ Shape { geometry Box { } } Group { children IS others } ] } } DEF T Group { children [ DEF I X { } DEF A Shape { geometry Box { } } ] } " + sensor);
    u.update();
    check(u.sensor->pickedGeometry.getNum() == 2 && u.sensor->pickedGeometry[0] == u.user.scene->getNamedNode("I") && u.sensor->pickedGeometry[0]->isOfType(SoX3DGroup::getClassTypeId()), "a prototype");
    u.expect("I A", "a prototype and a shape");
    u.sensor->pickTarget = u.user.scene->getNamedNode("I");
    u.expect("I", "a prototype is the target");
    // For a sensor which is also in it, they are visible.
    PickUser v("PROTO X [ outputOnly MFNode found ] { Group { children [ DEF B Shape { geometry Box { } } DEF K PrimitivePickSensor { pickTarget USE B pickingGeometry Sphere { } pickedGeometry IS found } ] } } "
               "DEF I X { } DEF S PrimitivePickSensor { pickTarget USE I pickingGeometry Sphere { } }");
    v.expect("I", "from the outside");
    const SoX3DGroup * inside = v.user.get<SoX3DGroup>("I");
    const SoX3DPickSensorNode * other = static_cast<SoX3DPickSensorNode *>(inside->getChild(1));
    check(other->pickedGeometry.getNum() == 1 && other->pickedGeometry[0] == inside->getChild(0), "from the inside");
  }
  {
    // The same for a file. A sensor in it can find what is there.
    check(makeDirectory("x3dprototest"), "directory");
    writeFile("picked.x3dv", classicHeader + "Shape { geometry Box { } } DEF K PrimitivePickSensor { pickTarget DEF Q Group { children DEF B Shape { geometry Box { } } } pickingGeometry Sphere { } } Group { children USE Q }");
    PickUser u("DEF T Group { children Transform { translation 0.5 0 0 children DEF I Inline { url \"x3dprototest/picked.x3dv\" } } } " + sensor);
    u.update();
    u.expect("I", "a file");
    const SoX3DInline * file = u.user.get<SoX3DInline>("I");
    const SoX3DPickSensorNode * inside = static_cast<SoX3DPickSensorNode *>(file->getChild(1));
    check(inside->pickedGeometry.getNum() == 1 && inside->pickedGeometry[0]->getName() == "B", "a sensor in a file");
    remove("x3dprototest/picked.x3dv");
  }
  {
    // One warning for each wrong value, not for each update.
    const auto expectWarnings = [](const std::string & text, const std::string & wanted) {
      Messages messages;
      PickUser u("DEF T Group { children DEF A Shape { geometry Box { } } } DEF S " + text);
      for (int i = 0; i < 3; i++) {
        u.user.scene->touch();
        u.update();
      }
      const size_t first = messages.warnings.find(wanted);
      check(first != std::string::npos && messages.warnings.find(wanted, first + 1) == std::string::npos, "one warning: " + wanted + ", " + messages.warnings);
    };
    expectWarnings("LinePickSensor { pickTarget USE T pickingGeometry PointSet { } }", "pickingGeometry can not be a");
    expectWarnings("PointPickSensor { pickTarget USE T pickingGeometry LineSet { } }", "pickingGeometry can not be a");
    expectWarnings("PrimitivePickSensor { pickTarget USE T pickingGeometry LineSet { } }", "pickingGeometry can not be a");
    expectWarnings("PrimitivePickSensor { pickTarget USE T pickingGeometry Box { } sortOrder \"FIRST\" }", "sortOrder");
    expectWarnings("PrimitivePickSensor { pickTarget USE T pickingGeometry Box { } intersectionType \"EXACT\" }", "intersectionType");
    expectWarnings("PrimitivePickSensor { pickTarget USE T pickingGeometry Box { } matchCriterion \"MATCH\" }", "matchCriterion");
    // Nothing to do is not wrong.
    Messages messages;
    PickUser u("DEF S LinePickSensor { } VolumePickSensor { pickingGeometry Box { } } PointPickSensor { pickingGeometry PointSet { } }");
    u.expect("", "nothing");
    check(messages.warnings.empty() && messages.errors.empty(), "messages for nothing");
  }
  {
    // The place which is found is the destination of a follower.
    SoDB::setRealTimeInterval(SbTime::zero());
    setTime(2000);
    PickUser u("DEF T Transform { children DEF A Shape { geometry Box { } } } DEF S LinePickSensor { pickTarget USE T pickingGeometry LineSet { vertexCount 2 coord Coordinate { point [ 5 0 0, -5 0 0 ] } } } "
               "DEF F CoordinateChaser { } ROUTE S.pickedPoint TO F.set_destination");
    setTime(2001);
    SoX3DCoordinateChaser * chaser = u.user.get<SoX3DCoordinateChaser>("F");
    setTime(2002);
    check(near(chaser->value_changed[0], SbVec3f(1, 0, 0)), "at the first place");
    u.user.get<SoX3DTransform>("T")->translation.setValue(2, 0, 0);
    u.update();
    setTime(2002.5);
    check(near(chaser->value_changed[0], SbVec3f(2, 0, 0)), "half of the way");
    setTime(2003);
    check(near(chaser->value_changed[0], SbVec3f(3, 0, 0)), "at the new place");
  }
  {
    // The sensor hides its own target when it finds it.
    PickUser u("DEF T Group { } " + sensor +
               "DEF I IntegerTrigger { integerKey -1 } DEF W Switch { whichChoice 0 children DEF U Transform { children DEF B Shape { geometry Box { } } } } "
               "ROUTE S.isActive TO I.set_boolean ROUTE I.triggerValue TO W.whichChoice");
    u.sensor->pickTarget = u.user.get<SoX3DTransform>("U");
    u.update();
    u.update();
    u.expect("", "the target is hidden when it is found");
  }
}

// ---- begin layers
// A layer with a flat square, which is as large as needed.
std::string square(const std::string & color, float size = 100.0f, const std::string & more = "", const std::string & name = "")
{
  return (name.empty() ? "" : "DEF " + name + " ") + "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor " + color + " " + more +
    " } } geometry Rectangle2D { solid FALSE size " + std::to_string(size) + " " + std::to_string(size) + " } } ";
}

std::string at(const std::string & place, const std::string & nodes)
{
  return "Transform { translation " + place + " children [ " + nodes + "] } ";
}

void expectPixel(CameraView & view, int x, int y, const SbVec3f & wanted, const std::string & what, float tolerance = 0.02f)
{
  const SbVec3f found = view.look(x, y);
  check((found - wanted).length() < tolerance, what + ": " + eventText(found) + " instead of " + eventText(wanted));
}

const SbVec3f RED(1, 0, 0), GREEN(0, 1, 0), BLUE(0, 0, 1), BLACK(0, 0, 0), WHITE(1, 1, 1), YELLOW(1, 1, 0);

void testLayers()
{
  // The default view is at 0 0 10, and the depth does not matter between layers.
  const std::string three = square("0 0 1", 8) + "DEF L LayerSet { order [ 0 1 2 ] layers [ "
    "DEF A Layer { children [ " + at("0 0 -5", square("1 0 0", 6)) + " ] } "
    "DEF B Layer { children [ DEF T " + at("0 0 -10", square("0 1 0", 4)) + " ] } ] }";
  {
    CameraView view(three);
    SoX3DLayerSet * set = view.get<SoX3DLayerSet>("L");
    expectPixel(view, 50, 50, GREEN, "last layer is on top");
    expectPixel(view, 64, 50, RED, "second layer");
    expectPixel(view, 80, 50, BLUE, "first layer");
    expectPixel(view, 98, 50, BLACK, "outside of all");
    const int32_t orders[][3] = { { 2, 1, 0 }, { 1, 2, 7 }, { 0, -1, 1 } };
    set->order.setValues(0, 3, orders[0]);
    expectPixel(view, 50, 50, BLUE, "other order");
    set->order.setValues(0, 3, orders[1]);
    expectPixel(view, 50, 50, GREEN, "number without a layer");
    expectPixel(view, 80, 50, BLACK, "without layer 0");
    set->order.setValues(0, 3, orders[2]);
    expectPixel(view, 50, 50, RED, "negative number");
    set->order.setNum(0);
    expectPixel(view, 50, 50, BLACK, "no layers in the order");
    const int32_t repeated[] = { 1, 2, 1 };
    set->order.setValues(0, 3, repeated);
    expectPixel(view, 50, 50, RED, "repeated layer");
    // Whichever is the active one, they look the same with the same view.
    set->order.setValues(0, 3, orders[1]);
    for (int i = -1; i < 4; i++) {
      set->activeLayer = i;
      expectPixel(view, 50, 50, GREEN, "active layer " + std::to_string(i));
      expectPixel(view, 64, 50, RED, "active layer below " + std::to_string(i));
    }
    set->layers.set1Value(1, new SoX3DLayer);
    expectPixel(view, 50, 50, RED, "replaced layer");
  }
  {
    CameraView view(square("0 0 1", 8) + "LayerSet { layers Layer { children " + square("1 0 0", 6) + " } }");
    expectPixel(view, 50, 50, BLUE, "standard order");
  }

  // Each layer has its own viewpoints, and the camera is for the active one.
  {
    CameraView view("DEF V0 Viewpoint { position 0 0 20 } LayerSet { activeLayer 1 order [ 0 1 2 ] layers [ "
                    "Layer { children [ DEF V1 Viewpoint { position 0 0 30 } DEF V1B Viewpoint { position 50 0 30 } " + square("1 0 0", 2) + " ] } "
                    "DEF B Layer { children [ DEF V2 Viewpoint { position 0 0 5 } DEF V2B Viewpoint { position 0 50 5 } " + square("0 1 0", 1) + " ] } ] } DEF N NavigationInfo { }");
    SoX3DScene * scene = view.user.scene;
    check(scene->getBoundViewpoint() == view.get<SoX3DViewpoint>("V1") && scene->getBoundNavigationInfo() == NULL, "bound in the active layer");
    for (const char * name : { "V0", "V1", "V2" }) check(view.get<SoX3DViewpoint>(name)->isBound.getValue(), std::string("bound: ") + name);
    check(view.get<SoX3DNavigationInfo>("N")->isBound.getValue(), "NavigationInfo of layer 0");
    const SoCamera * camera = scene->getCamera();
    check(camera->position.getValue() == SbVec3f(0, 0, 30), "camera of the active layer");
    expectPixel(view, 50, 50, GREEN, "viewpoint of layer 2");
    expectPixel(view, 57, 50, GREEN, "size in layer 2");
    view.get<SoX3DViewpoint>("V2B")->set_bind = TRUE;
    check(view.get<SoX3DViewpoint>("V1")->isBound.getValue() && !view.get<SoX3DViewpoint>("V2")->isBound.getValue(), "own stack");
    check(scene->getCamera()->position.getValue() == SbVec3f(0, 0, 30), "is not changed by other layers");
    expectPixel(view, 50, 50, RED, "other viewpoint in layer 2");
    // The viewer has moved.
    scene->getCamera()->position.setValue(1, 0, 31);
    (void) view.look();
    SoX3DLayerSet * set = static_cast<SoX3DLayerSet *>(scene->getChild(1));
    set->activeLayer = 2;
    check(scene->getCamera()->position.getValue() == SbVec3f(0, 50, 5) && scene->getBoundViewpoint() == view.get<SoX3DViewpoint>("V2B"), "layer 2 is active");
    set->activeLayer = 0;
    check(scene->getCamera()->position.getValue() == SbVec3f(0, 0, 20) && scene->getBoundNavigationInfo() == view.get<SoX3DNavigationInfo>("N"), "layer 0 is active");
    set->activeLayer = 1;
    check((scene->getCamera()->position.getValue() - SbVec3f(1, 0, 31)).length() < 1e-4f, "where the viewer was");
  }
  // Backgrounds, fog and headlights.
  {
    const std::string lit = "Shape { appearance Appearance { material Material { ambientIntensity 0 } } geometry Rectangle2D { size 4 4 } } ";
    CameraView view("LayerSet { activeLayer 0 order [ 0 1 2 ] layers [ "
                    "Layer { children [ DEF BG Background { skyColor 0 0 1 } Background { skyColor 1 1 1 } " + at("4 0 0", lit) + "] } "
                    "Layer { children [ DEF NI NavigationInfo { headlight FALSE } " + at("-4 0 0", lit) + "Fog { color 1 1 0 visibilityRange 0 } ] } ] } Background { skyColor 1 0 0 }");
    expectPixel(view, 50, 95, BLUE, "background covers what is below");
    expectPixel(view, 85, 50, SbVec3f(0.8f, 0.8f, 0.8f), "headlight");
    expectPixel(view, 15, 50, BLACK, "without a headlight");
    view.get<SoX3DNavigationInfo>("NI")->headlight = TRUE;
    expectPixel(view, 15, 50, SbVec3f(0.8f, 0.8f, 0.8f), "headlight is switched on");
    check(view.user.scene->getBoundBackground() != view.get<SoX3DBackground>("BG"), "background of the active layer");
  }
  // Lights and clip planes are for one layer.
  {
    const std::string lit = "Shape { appearance Appearance { material Material { ambientIntensity 0 diffuseColor 1 1 1 } } geometry Rectangle2D { size 4 4 } } ";
    CameraView view("LayerSet { activeLayer 3 order [ 1 2 ] layers [ "
                    "Layer { children [ NavigationInfo { headlight FALSE } DirectionalLight { global TRUE color 1 0 0 } " + at("-4 0 0", lit) + "] } "
                    "Layer { children [ NavigationInfo { headlight FALSE } DirectionalLight { color 0 1 0 } ClipPlane { plane 0 1 0 0 } " + at("4 0 0", lit) + "] } Layer { } ] }");
    expectPixel(view, 15, 45, RED, "light of layer 1");
    expectPixel(view, 85, 55, GREEN, "light of layer 2");
    expectPixel(view, 85, 45, BLACK, "clip plane of layer 2");
  }
  // Transparent objects are drawn with their layer.
  for (int type = 0; type < 2; type++) {
    for (int active = 0; active < 3; active++) {
      CameraView view("LayerSet { activeLayer " + std::to_string(active) + " order [ 1 2 ] layers [ "
                      "Layer { children [ " + at("0 0 -1", square("0 0 1", 9)) + square("1 0 0", 8, "transparency 0.5") + " ] } "
                      "Layer { children [ " + square("0 1 0", 4) + " ] } ] }");
      view.renderer.getGLRenderAction()->setTransparencyType(type ? SoGLRenderAction::SORTED_OBJECT_BLEND : SoGLRenderAction::BLEND);
      const std::string what = std::to_string(type) + " " + std::to_string(active);
      expectPixel(view, 50, 50, GREEN, "opaque over transparent " + what);
      expectPixel(view, 75, 50, SbVec3f(0.5f, 0, 0.5f), "transparent in its layer " + what);
    }
  }
  // Large distances in one layer do not matter for another one.
  {
    CameraView view("LayerSet { activeLayer 0 order [ 0 1 ] layers Layer { children [ Viewpoint { position 0 0 100000 fieldOfView 0.01 } " +
                    square("1 0 0", 500) + " ] } }" + square("0 1 0", 9));
    expectPixel(view, 50, 50, RED, "far away");
    expectPixel(view, 85, 50, GREEN, "near");
  }
  // A generated cube map shows its own layer.
  for (int active = 0; active < 2; active++) {
    CameraView view("LayerSet { activeLayer " + std::to_string(active) + " order [ 0 1 ] layers Layer { viewport Viewport { clipBoundary [ 0.2 0.8 0.2 0.8 ] } children [ "
                    "Shape { appearance Appearance { material Material { emissiveColor 1 1 1 diffuseColor 0 0 0 } texture DEF CUBE GeneratedCubeMapTexture { size 32 update \"ALWAYS\" } } "
                    "geometry IndexedFaceSet { coord Coordinate { point [ -2 -2 0, 2 -2 0, 2 2 0, -2 2 0 ] } coordIndex [ 0 1 2 3 -1 ] texCoord TextureCoordinateGenerator { mode \"CAMERASPACEREFLECTIONVECTOR\" } } } " +
                    at("0 0 20", square("0 1 0", 200)) + " ] } } " + square("1 0 0", 4));
    (void) view.look();
    if (!view.get<SoX3DGeneratedCubeMapTexture>("CUBE")->hasImages()) throw Skip();
    expectPixel(view, 50, 50, GREEN, "cube map of a layer " + std::to_string(active), 0.05f);
  }

  // The bounding box is that of the active layer.
  {
    CameraView view(three);
    SoX3DLayerSet * set = view.get<SoX3DLayerSet>("L");
    const auto size = [&]() {
      SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
      action.apply(view.user.scene);
      return action.getBoundingBox().isEmpty() ? 0.0f : action.getBoundingBox().getMax()[0] * 2;
    };
    for (int i = 0; i < 3; i++) {
      set->activeLayer = i;
      check(std::fabs(size() - (8 - i * 2)) < 1e-4f, "bounding box of layer " + std::to_string(i));
    }
    SoSearchAction search;
    search.setNode(view.get<SoX3DTransform>("T"));
    search.apply(view.user.root);
    check(search.getPath() != NULL, "search in a layer");
    set->activeLayer = 0;
    SoGetBoundingBoxAction box(SbViewportRegion(100, 100));
    box.apply(search.getPath());
    check(std::fabs(box.getBoundingBox().getMax()[0] - 2) < 1e-4f && std::fabs(box.getBoundingBox().getMax()[2] + 10) < 1e-4f, "bounding box of a path");
    SoGetMatrixAction matrix(SbViewportRegion(100, 100));
    matrix.apply(search.getPath());
    check(matrix.getMatrix()[3][2] == -10, "matrix of a path");
    SoGetPrimitiveCountAction count;
    count.apply(view.user.scene);
    check(count.getTriangleCount() == 6, "triangles of all layers");
    set->order.setNum(1);
    count.apply(view.user.scene);
    check(count.getTriangleCount() == 2, "triangles of the layers which are drawn");
    // Drawing a path only draws the layer it is in.
    set->order.set1Value(1, 1);
    SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
    SoPath * path = search.getPath();
    if (!renderer.render(path)) throw Skip();
    check((pixel(renderer, 50, 50) - GREEN).length() < 0.02f && (pixel(renderer, 80, 50) - BLACK).length() < 0.02f, "path is drawn");
  }
  // Reading, writing and copying.
  {
    CameraView view(three);
    const std::string text = writeX3D(view.user.scene, SoX3DWriteAction::CLASSIC);
    checkWritten(view.user.scene, "layers");
    check(text.find("order [ 0, 1, 2 ]") != std::string::npos || text.find("order [ 0 1 2 ]") != std::string::npos, "written: " + text);
    CameraView again(text.substr(text.find("\n", text.find("PROFILE")) + 1));
    expectPixel(again, 64, 50, RED, "written and read");
    SoX3DScene * copy = static_cast<SoX3DScene *>(view.user.scene->copy());
    copy->ref();
    SoX3DLayerSet * set = static_cast<SoX3DLayerSet *>(copy->getChild(1));
    check(set->layers.getNum() == 2 && set->getChildren()->getLength() == 2 && set->layers[0] != view.get<SoX3DLayer>("A"), "copy");
    view.user.root->replaceChild(1, copy);
    SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
    if (!renderer.render(view.user.root)) throw Skip();
    check((pixel(renderer, 50, 50) - GREEN).length() < 0.02f, "copy is drawn");
    copy->unref();
  }
  {
    // A scene which has no reference yet is not destroyed.
    SoX3DScene * scene = readClassic("Transform { children DEF V Viewpoint { position 1 2 3 } } LayerSet { activeLayer 1 layers Layer { children DEF W Viewpoint { position 4 5 6 } } }");
    scene->unrefNoDelete();
    check((scene->getCamera()->position.getValue() - SbVec3f(4, 5, 6)).length() < 1e-4f && scene->getRefCount() == 0, "scene without a reference");
    scene->ref();
    scene->unref();
  }
  // Children are added and removed with events, and a prototype can have the layers.
  {
    CameraView view("PROTO P [ inputOutput SFInt32 active 1 ] { LayerSet { activeLayer IS active order [ 1 ] layers [ Layer { children " + square("0 1 0", 4) + " } ] } } "
                    "DEF P P { }");
    expectPixel(view, 50, 50, GREEN, "layers in a prototype");
  }
  {
    CameraView view("LayerSet { order 1 layers DEF A Layer { } } DEF G Switch { children DEF X " + square("0 1 0", 4) + " }");
    SoX3DLayer * layer = view.get<SoX3DLayer>("A");
    SoNode * node = view.user.scene->getNamedNode("X");
    layer->addChildren = node;
    check(layer->children.getNum() == 1 && layer->getNumChildren() == 1, "addChildren");
    expectPixel(view, 50, 50, GREEN, "added child");
    layer->removeChildren = node;
    check(layer->children.getNum() == 0, "removeChildren");
    expectPixel(view, 50, 50, BLACK, "removed child");
  }
  // Only the first one which is a root node counts.
  {
    const std::string only = "Only the first LayerSet node is used";
    Messages messages;
    CameraView view("LayerSet { order 1 layers Layer { children " + square("0 1 0", 4) + " } } LayerSet { order 1 layers Layer { children " + square("1 0 0", 4) + " } }");
    expectPixel(view, 50, 50, GREEN, "two LayerSet nodes");
    const size_t first = messages.warnings.find(only);
    check(first != std::string::npos && messages.warnings.find(only, first + 1) == std::string::npos, "one warning: " + messages.warnings);
  }
  {
    check(makeDirectory("x3dprototest"), "directory");
    writeFile("layers.x3dv", "#X3D V3.3 utf8\nPROFILE Full\nLayerSet { order 1 layers Layer { children " + square("0 1 0", 4) + " } } " + at("3 0 0", square("1 0 0", 4)));
    Messages messages;
    CameraView view("Inline { url \"x3dprototest/layers.x3dv\" }");
    SoDB::getSensorManager()->processDelayQueue(TRUE);
    expectPixel(view, 80, 50, RED, "the rest of the file");
    expectPixel(view, 40, 50, BLACK, "layers in an Inline");
  }
}

void testLayerEvents()
{
  // The test events have 10 pixels for one unit with the camera of the application, which is
  // orthographic, while layers without the viewer have a perspective view.
  const std::string sensor = "DEF %S TouchSensor { } ";
  const auto touch = [&](const std::string & name) { return replaceAll(sensor, "%S", name); };
  {
    User user(touch("S0") + square("1 1 1", 8) + "DEF L LayerSet { order [ 0 1 2 ] layers [ "
              "DEF A Layer { children [ DEF V Viewpoint { position 0 0 20 } " + touch("S1") + at("2 0 0", square("1 0 0", 4)) + " ] } "
              "Layer { children [ " + touch("S2") + at("-2 0 0", square("0 1 0", 1)) + " ] } ] }");
    // At 0 0 20 with the standard angle, 20 * tan(pi/8) = 8.28 units are 50 pixels.
    SoX3DTouchSensor * sensors[3] = { user.get<SoX3DTouchSensor>("S0"), user.get<SoX3DTouchSensor>("S1"), user.get<SoX3DTouchSensor>("S2") };
    const auto over = [&]() {
      std::string text;
      for (int i = 0; i < 3; i++) if (sensors[i]->isOver.getValue()) text += std::to_string(i);
      return text;
    };
    user.move(1.2f, 0);
    check(over() == "1", "layer 1: " + over());
    const SbVec3f point = sensors[1]->hitPoint_changed.getValue();
    check(std::fabs(point[0] - 1.2f * 10 / 50 * 20 * std::tan(float(M_PI) / 8)) < 0.1f, "point in layer 1: " + eventText(point));
    user.move(-0.4f, 0);
    check(over() == "0", "layer 0: " + over());
    user.move(-2.4f, 0);
    check(over() == "2", "layer 2: " + over());
    user.move(4.5f, 0);
    check(over() == "", "nothing: " + over());
    user.get<SoX3DLayer>("A")->isPickable = FALSE;
    user.move(1.2f, 0);
    check(over() == "0", "through a layer which can not be picked: " + over());
    user.get<SoX3DLayer>("A")->isPickable = TRUE;
    user.get<SoX3DLayerSet>("L")->order.setNum(1);
    user.move(1.2f, 0.1f);
    check(over() == "0", "only layer 0: " + over());
  }
  // Dragging uses the view of the layer.
  {
    User user("LayerSet { order [ 0 1 ] layers Layer { children [ Viewpoint { position 0 0 20 } DEF P PlaneSensor { } " + square("1 0 0", 4) + " ] } }");
    SoX3DPlaneSensor * plane = user.get<SoX3DPlaneSensor>("P");
    user.button(0, 0, true);
    check(plane->isActive.getValue(), "is dragged");
    user.move(3, 1);
    const float unit = 10.0f / 50 * 20 * std::tan(float(M_PI) / 8);
    check((plane->translation_changed.getValue() - SbVec3f(3 * unit, unit, 0)).length() < 0.2f, "dragged: " + eventText(plane->translation_changed.getValue()));
    user.button(3, 1, false);
    check(!plane->isActive.getValue(), "is released");
  }
  // The ray pick action.
  {
    CameraView view(square("0 0 1", 8, "", "X") + "DEF L LayerSet { order [ 0 1 ] layers Layer { children [ " + at("0 0 -5", square("1 0 0", 3, "", "Y")) + " ] } }");
    (void) view.look();
    const auto pick = [&](SoRayPickAction & action) {
      action.apply(view.user.root);
      const SoPickedPoint * picked = action.getPickedPoint();
      if (!picked) return std::string();
      std::string text;
      const SoFullPath * path = static_cast<const SoFullPath *>(picked->getPath());
      for (int i = 0; i < path->getLength(); i++) if (path->getNode(i)->isOfType(SoX3DShape::getClassTypeId())) text = path->getNode(i)->getName().getString();
      return text + " " + std::to_string(int(std::lround(picked->getPoint()[2]))) + " " + std::to_string(action.getPickedPointList().getLength());
    };
    SoRayPickAction action(SbViewportRegion(100, 100));
    action.setPickAll(TRUE);
    action.setPoint(SbVec2s(52, 50)); // not where two triangles meet
    check(pick(action) == "Y -5 1", "picked in the upper layer: " + pick(action));
    action.setPoint(SbVec2s(75, 50));
    check(pick(action) == "X 0 1", "picked in the lower layer: " + pick(action));
    SoRayPickAction ray(SbViewportRegion(100, 100));
    ray.setRay(SbVec3f(0.5f, 0, 9), SbVec3f(0, 0, -1));
    check(pick(ray) == "X 0 1", "ray is for the active layer: " + pick(ray));
    view.get<SoX3DLayerSet>("L")->activeLayer = 1;
    check(pick(ray) == "Y -5 1", "ray for the other layer: " + pick(ray));
  }
  // Each layer has its own viewer, for the sensors.
  {
    CameraView view("DEF P0 ProximitySensor { size 4 4 4 } DEF L LayerSet { order [ 0 1 ] layers [ Layer { children [ "
                    "DEF V1 Viewpoint { position 1 0 1 } DEF P1 ProximitySensor { size 4 4 4 } DEF VS VisibilitySensor { size 1 1 1 } ] } ] }");
    (void) view.look();
    (void) view.look();
    SoX3DProximitySensor * sensors[2] = { view.get<SoX3DProximitySensor>("P0"), view.get<SoX3DProximitySensor>("P1") };
    check(!sensors[0]->isActive.getValue() && sensors[1]->isActive.getValue(), "viewer of each layer");
    check((sensors[1]->position_changed.getValue() - SbVec3f(1, 0, 1)).length() < 1e-4f, "position in layer 1");
    view.user.scene->getCamera()->position.setValue(0, 0, 1);
    (void) view.look();
    (void) view.look();
    check(sensors[0]->isActive.getValue() && sensors[1]->isActive.getValue(), "viewer moves in layer 0");
    check((sensors[1]->position_changed.getValue() - SbVec3f(1, 0, 1)).length() < 1e-4f, "not in layer 1");
    view.get<SoX3DLayerSet>("L")->order.setNum(1);
    (void) view.look();
    (void) view.look();
    check(sensors[0]->isActive.getValue() && !sensors[1]->isActive.getValue(), "layer is not drawn any more");
  }
  // Pick sensors only find what is in their layer.
  {
    const std::string box = "DEF %N Shape { geometry Box { size 2 2 2 } } ";
    PickUser user(replaceAll(box, "%N", "BOX0") + "DEF L LayerSet { order [ 0 1 2 ] layers [ DEF A Layer { children [ " + replaceAll(box, "%N", "BOX1") +
                  "DEF S LinePickSensor { pickTarget [ USE BOX1 ] pickingGeometry IndexedLineSet { coord Coordinate { point [ 0 0 5, 0 0 -5 ] } coordIndex [ 0 1 ] } } ] } "
                  "DEF B Layer { children [ " + replaceAll(box, "%N", "BOX2") + " ] } ] }");
    user.expect("BOX1", "in the same layer");
    user.user.get<SoX3DLayer>("A")->isPickable = FALSE;
    user.expect("", "layer which can not be picked");
    user.user.get<SoX3DLayer>("A")->isPickable = TRUE;
    user.expect("BOX1", "again");
    SoNode * others[2] = { user.user.scene->getNamedNode("BOX0"), user.user.scene->getNamedNode("BOX2") };
    user.sensor->pickTarget.setNum(2);
    for (int i = 0; i < 2; i++) user.sensor->pickTarget.set1Value(i, others[i]);
    user.expect("", "in other layers");
    user.user.get<SoX3DLayerSet>("L")->order.setNum(1);
    user.user.get<SoX3DLayer>("A")->children.set1Value(0, others[0]);
    user.expect("", "the layer of the sensor is not drawn");
    user.user.get<SoX3DLayerSet>("L")->order = 1;
    user.expect("BOX0", "it is drawn, and layer 0 is not");
  }
  // The browser only uses the viewpoints of the active layer.
  {
    SoX3DBrowser browser;
    SoX3DScene * scene = readClassic("DEF V0 Viewpoint { } DEF W0 Viewpoint { } DEF L LayerSet { order [ 0 1 ] layers Layer { children [ DEF V1 Viewpoint { } DEF W1 Viewpoint { } ] } }");
    browser.replaceWorld(scene);
    const auto name = [&]() { return std::string(scene->getBoundViewpoint()->getName().getString()); };
    check(name() == "V0", "first viewpoint");
    browser.nextViewpoint();
    check(name() == "W0", "second viewpoint");
    browser.nextViewpoint();
    check(name() == "V0", "not one in another layer");
    static_cast<SoX3DLayerSet *>(scene->getNamedNode("L"))->activeLayer = 1;
    browser.nextViewpoint();
    check(name() == "W1", "viewpoint in the active layer");
    scene->unref();
  }
}

void testViewport()
{
  // As a group it only hides.
  {
    CameraView view("DEF V Viewport { clipBoundary [ 0.25 0.5 0.4 1 ] children [ DEF S TouchSensor { } " + square("0 1 0") + " ] } " + at("0 0 -1", square("1 0 0")));
    expectPixel(view, 30, 60, GREEN, "inside");
    expectPixel(view, 24, 60, RED, "left of it");
    expectPixel(view, 25, 60, GREEN, "first column");
    expectPixel(view, 49, 99, GREEN, "last column");
    expectPixel(view, 50, 60, RED, "right of it");
    expectPixel(view, 30, 39, RED, "below it");
    SoX3DViewport * viewport = view.get<SoX3DViewport>("V");
    const auto picked = [&](int x, int y) {
      SoRayPickAction action(SbViewportRegion(100, 100));
      action.setPoint(SbVec2s(short(x), short(y)));
      action.apply(view.user.root);
      return action.getPickedPoint() && std::fabs(action.getPickedPoint()->getPoint()[2]) < 0.01f;
    };
    check(picked(30, 60) && picked(25, 60) && !picked(24, 60) && !picked(50, 60) && picked(49, 60), "picking in the viewport");
    // They limit each other.
    viewport->clipBoundary.setNum(3);
    expectPixel(view, 5, 5, GREEN, "missing values");
    const float empty[] = { 0.6f, 0.4f, 0, 1 }, large[] = { -3, 7, 0, 0.5f };
    viewport->clipBoundary.setValues(0, 4, empty);
    expectPixel(view, 50, 50, RED, "empty");
    viewport->clipBoundary.setValues(0, 4, large);
    expectPixel(view, 5, 5, GREEN, "outside of the window");
    expectPixel(view, 5, 55, RED, "above it");
  }
  {
    CameraView view("Viewport { clipBoundary [ 0 0.5 0 1 ] children Transform { children Viewport { clipBoundary [ 0.4 1 0 0.5 ] children " + square("0 1 0") + " } } }");
    expectPixel(view, 45, 45, GREEN, "in both");
    expectPixel(view, 55, 45, BLACK, "only in one");
    expectPixel(view, 45, 55, BLACK, "only in the other");
  }
  // In a layer, the view is in it.
  for (int active = 0; active < 3; active++) {
    CameraView view("LayerSet { activeLayer " + std::to_string(active) + " order [ 1 2 ] layers [ "
                    "Layer { viewport Viewport { clipBoundary [ 0 0.5 0 0.5 ] } children [ DEF S TouchSensor { } " + square("0 1 0", 4) + " ] } "
                    "Layer { viewport Viewport { clipBoundary [ 0.5 1 0 1 ] } children [ Background { skyColor 0 0 1 } " + square("1 0 0", 4) + " ] } ] }");
    const std::string what = " " + std::to_string(active);
    expectPixel(view, 25, 25, GREEN, "center of the first" + what);
    expectPixel(view, 25, 36, GREEN, "height of the first" + what); // 2 of 4.14 units, for 25 pixels
    expectPixel(view, 25, 39, BLACK, "above the first" + what);
    expectPixel(view, 75, 50, RED, "center of the second" + what);
    // The angle is for the shorter side, which has 50 pixels.
    expectPixel(view, 85, 50, RED, "width of the second" + what);
    expectPixel(view, 89, 50, BLUE, "right of the second" + what);
    expectPixel(view, 75, 60, RED, "height of the second" + what);
    expectPixel(view, 75, 64, BLUE, "background of the second" + what);
    expectPixel(view, 25, 75, BLACK, "without a layer" + what);
    SoRayPickAction action(SbViewportRegion(100, 100));
    action.setPoint(SbVec2s(35, 25));
    action.apply(view.user.root);
    check(action.getPickedPoint() != NULL, "pick in the first" + what);
    check((action.getPickedPoint()->getPoint() - SbVec3f(10.0f / 25 * 10 * std::tan(float(M_PI) / 8), 0, 0)).length() < 0.05f,
          "picked point" + what + ": " + eventText(action.getPickedPoint()->getPoint()));
  }
}

// The part of the window with a color, as left, bottom, right and top.
std::string colored(SoOffscreenRenderer & renderer, const SbVec3f & color, int width = 100, int height = 100)
{
  int box[4] = { width, height, 0, 0 };
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const unsigned char * p = renderer.getBuffer() + 3 * (y * width + x);
      if ((SbVec3f(p[0], p[1], p[2]) / 255.0f - color).length() > 0.02f) continue;
      box[0] = std::min(box[0], x);
      box[1] = std::min(box[1], y);
      box[2] = std::max(box[2], x + 1);
      box[3] = std::max(box[3], y + 1);
    }
  }
  if (box[0] >= box[2]) return "none";
  std::string text;
  for (int i = 0; i < 4; i++) text += (i ? " " : "") + std::to_string(box[i]);
  return text;
}

void expectColored(CameraView & view, const std::string & wanted, const std::string & what, const SbVec3f & color = GREEN)
{
  (void) view.look();
  const std::string found = colored(view.renderer, color);
  check(found == wanted, what + ": " + found + " instead of " + wanted);
}

// A square which is one unit wide shows the scale, and a larger one the region.
void testLayout()
{
  const std::string viewpoint = "Viewpoint { position 3 4 5 orientation 0 1 0 1 } ";
  const struct { const char * layout, * region, * unit; } tests[] = {
    { "", "0 0 100 100", "0 0 100 100" },
    { "Layout { }", "0 0 100 100", "0 0 100 100" },
    { "Layout { size [ 0.5 0.2 ] }", "25 40 75 60", "25 40 75 60" },
    { "Layout { size 0.4 }", "30 30 70 70", "30 30 70 70" },
    { "Layout { size [ 40 20 ] sizeUnits \"PIXEL\" }", "30 40 70 60", "30 40 70 60" },
    { "Layout { size [ 40 0.5 ] sizeUnits [ \"PIXEL\" \"FRACTION\" ] }", "30 25 70 75", "30 25 70 75" },
    { "Layout { size 0.4 align [ \"LEFT\" \"BOTTOM\" ] }", "0 0 40 40", "0 0 40 40" },
    { "Layout { size 0.4 align [ \"RIGHT\" \"TOP\" ] }", "60 60 100 100", "60 60 100 100" },
    { "Layout { size 0.4 align [ \"LEFT\" \"TOP\" ] offset [ 0.1 -0.2 ] }", "10 40 50 80", "10 40 50 80" },
    { "Layout { size 0.4 align [ \"LEFT\" \"TOP\" ] offset [ 5 -7 ] offsetUnits \"PIXEL\" }", "5 53 45 93", "5 53 45 93" },
    { "Layout { size 0.4 offset 0.1 offsetUnits [ \"FRACTION\" \"PIXEL\" ] }", "40 30 80 70", "40 30 80 70" },
    { "Layout { size [ 0.8 0.4 ] scaleMode \"PIXEL\" }", "10 30 90 70", "one" },
    { "Layout { size [ 0.8 0.4 ] scaleMode \"FRACTION\" }", "10 30 90 70", "10 30 90 70" },
    { "Layout { size [ 0.8 0.4 ] scaleMode [ \"STRETCH\" \"FRACTION\" ] }", "10 30 90 70", "30 30 70 70" },
    { "Layout { size [ 0.4 0.8 ] scaleMode [ \"FRACTION\" \"STRETCH\" ] }", "30 10 70 90", "30 30 70 70" },
    { "Layout { size [ 0.8 0.4 ] scaleMode \"STRETCH\" }", "10 30 90 70", "10 30 90 70" },
    { "Layout { size 0 }", "none", "none" },
  };
  for (const auto & test : tests) {
    for (int large = 0; large < 2; large++) {
      for (int active = 0; active < 2; active++) {
        CameraView view("LayerSet { activeLayer " + std::to_string(active) + " order [ 1 ] layers LayoutLayer { " + (*test.layout ? std::string("layout ") + test.layout : "") +
                        " children [ " + viewpoint + square("0 1 0", large ? 1000.0f : 1.0f) + " ] } }");
        (void) view.look();
        const std::string found = colored(view.renderer, GREEN);
        const std::string wanted = large ? test.region : test.unit;
        if (wanted == "one") {
          int left, bottom, right, top;
          check(sscanf(found.c_str(), "%d %d %d %d", &left, &bottom, &right, &top) == 4 && right - left == 1 && top - bottom == 1, "one pixel: " + found);
        }
        else check(found == wanted, std::string(test.layout) + " " + std::to_string(large) + ": " + found + " instead of " + wanted);
      }
    }
  }
  // Groups in it.
  const struct { const char * outer, * layout, * unit; } groups[] = {
    { "", "", "0 0 100 100" },
    { "Layout { size 0.8 }", "", "10 10 90 90" },
    { "Layout { size 0.8 }", "Layout { size 0.5 scaleMode \"FRACTION\" }", "30 30 70 70" },
    { "Layout { size 0.8 }", "Layout { size 0.5 align [ \"LEFT\" \"BOTTOM\" ] scaleMode \"FRACTION\" }", "10 10 50 50" },
    { "Layout { size 0.8 }", "Layout { size 0.5 align [ \"RIGHT\" \"TOP\" ] offset [ -10 -20 ] offsetUnits \"PIXEL\" scaleMode \"FRACTION\" }", "40 30 80 70" },
    { "Layout { size 0.8 }", "Layout { size 0.5 scaleMode \"NONE\" align [ \"LEFT\" \"BOTTOM\" ] }", "0 0 70 70" },
    { "Layout { size 80 sizeUnits \"PIXEL\" scaleMode \"PIXEL\" }", "Layout { size 20 sizeUnits \"WORLD\" offset 10 offsetUnits \"WORLD\" scaleMode \"FRACTION\" }", "50 50 70 70" },
    { "Layout { size 0.8 }", "Layout { size 20 sizeUnits \"PIXEL\" scaleMode \"FRACTION\" }", "40 40 60 60" },
  };
  for (const auto & test : groups) {
    CameraView view(std::string("LayerSet { order 1 layers LayoutLayer { ") + (*test.outer ? std::string("layout ") + test.outer : "") + " children LayoutGroup { " +
                    (*test.layout ? std::string("layout ") + test.layout : "") + " children " + square("0 1 0", 1) + " } } }");
    // The layer hides what is outside of it.
    std::string wanted = test.unit;
    if (wanted == "0 0 70 70") wanted = "10 10 70 70";
    expectColored(view, wanted, std::string(test.outer) + " " + test.layout);
  }
  {
    // A group in a group, with a transformation between them, which the layout is relative to.
    CameraView view("LayerSet { order 1 layers LayoutLayer { children LayoutGroup { layout Layout { size 0.5 scaleMode \"FRACTION\" align [ \"LEFT\" \"BOTTOM\" ] } children "
                    "DEF G LayoutGroup { layout DEF LL Layout { size 0.5 scaleMode \"FRACTION\" align [ \"RIGHT\" \"BOTTOM\" ] } viewport Viewport { clipBoundary [ 0 1 0.1 1 ] } children DEF Q " + square("0 1 0", 1) + " } } } }");
    expectColored(view, "25 10 50 25", "group in a group, with a viewport");
    view.get<SoX3DLayout>("LL")->size.set1Value(0, 1.0f);
    expectColored(view, "0 10 50 50", "changed layout");
    SoSearchAction search;
    search.setNode(view.user.scene->getNamedNode("Q"));
    search.apply(view.user.root);
    SoGetMatrixAction matrix(SbViewportRegion(100, 100));
    matrix.apply(search.getPath());
    const SbMatrix & m = matrix.getMatrix();
    check(std::fabs(m[0][0] - 50) < 1e-3f && std::fabs(m[1][1] - 50) < 1e-3f && std::fabs(m[3][0] + 25) < 1e-3f && std::fabs(m[3][1] + 25) < 1e-3f, "matrix");
    // Picking.
    const auto picked = [&](int x, int y) {
      SoRayPickAction action(SbViewportRegion(100, 100));
      action.setPoint(SbVec2s(short(x), short(y)));
      action.apply(view.user.root);
      return action.getPickedPoint() != NULL;
    };
    check(picked(1, 20) && picked(48, 11) && !picked(20, 8) && !picked(52, 20) && picked(20, 48) && !picked(20, 52), "picking in a layout");
    checkWritten(view.user.scene, "layouts");
  }
  // It does not depend on the camera, and its depth is not limited.
  {
    CameraView view("LayerSet { order [ 0 1 ] layers LayoutLayer { layout Layout { size 0.4 } children [ DEF T TouchSensor { } " + at("0 0 -7", square("0 1 0", 1)) + at("0.25 0 300", square("1 0 0", 0.5f)) + " ] } } " + square("0 0 1", 100));
    view.user.scene->getCamera()->position.setValue(100, 0, 50);
    expectColored(view, "30 30 70 70", "in front of a scene");
    expectColored(view, "50 40 70 60", "in front", RED);
  }
  // The background is in the region.
  for (int active = 0; active < 2; active++) {
    CameraView view("LayerSet { activeLayer " + std::to_string(active) + " order [ 0 1 ] layers LayoutLayer { layout Layout { size [ 0.4 0.6 ] } children [ Background { skyColor 0 1 0 } " +
                    square("0 0 1", 0.5f) + " ] } } " + square("1 0 0", 100));
    expectColored(view, "30 20 70 80", "background in a layout");
    expectColored(view, "40 35 60 65", "in front of it", BLUE);
  }
  // Wherever they are, they only have a region in a layer.
  {
    CameraView view("LayoutGroup { layout Layout { size 0.1 } children " + square("0 1 0", 4) + " }");
    expectPixel(view, 70, 50, GREEN, "LayoutGroup outside of a layer");
  }
  // A window which is not a square.
  {
    CameraView view("LayerSet { order 1 layers LayoutLayer { layout Layout { size [ 0.5 1 ] align \"RIGHT\" scaleMode [ \"FRACTION\" \"STRETCH\" ] } children " + square("0 1 0", 1) + " } }");
    SoOffscreenRenderer renderer(SbViewportRegion(200, 100));
    if (!renderer.render(view.user.root)) throw Skip();
    check(colored(renderer, GREEN, 200) == "100 0 200 100", "wide window: " + colored(renderer, GREEN, 200));
  }
  // The place of the viewport in the window counts.
  {
    CameraView view("LayerSet { order [ 0 1 ] layers [ LayoutLayer { layout Layout { size 0.5 } children " + square("0 1 0", 1) + " } ] }");
    SbViewportRegion region(100, 100);
    region.setViewportPixels(40, 20, 60, 80);
    SoOffscreenRenderer renderer(region);
    if (!renderer.render(view.user.root)) throw Skip();
    // SoOffscreenRenderer makes an image of the viewport only.
    const SbVec2s size = renderer.getViewportRegion().getViewportSizePixels();
    check(colored(renderer, GREEN, size[0], size[1]) == "15 20 45 60", "part of a window: " + colored(renderer, GREEN, size[0], size[1]));
  }
}

void testScreenGroup()
{
  const struct { const char * around, * wanted; } tests[] = {
    { "%", "40 40 60 60" },
    { "Transform { translation 0 0 -50 children % }", "40 40 60 60" },
    { "Transform { translation 0 0 5 scale 3 0.2 1 children % }", "40 40 60 60" },
    { "Transform { translation 0 0 -40 children Transform { scale 0.1 0.1 0.1 children % } }", "40 40 60 60" },
    { "Transform { rotation 0 0 1 1.5707963 children % }", "40 40 60 60" },
  };
  const std::string group = "DEF SG ScreenGroup { children DEF Q " + square("0 1 0", 20) + " }";
  for (const auto & test : tests) {
    CameraView view(replaceAll(test.around, "%", group));
    // The sides are between two pixels, so that rounding does not matter.
    (void) view.look();
    int a[4], b[4];
    const std::string found = colored(view.renderer, GREEN);
    check(sscanf(found.c_str(), "%d %d %d %d", a, a + 1, a + 2, a + 3) == 4 && sscanf(test.wanted, "%d %d %d %d", b, b + 1, b + 2, b + 3) == 4, "group: " + found);
    for (int i = 0; i < 4; i++) check(std::abs(a[i] - b[i]) <= 1, std::string(test.around) + ": " + found);
    // The bounding box and picking use the same size.
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setPoint(SbVec2s(57, 50));
    pick.apply(view.user.root);
    check(pick.getPickedPoint() != NULL, "picked");
    pick.setPoint(SbVec2s(62, 50));
    pick.apply(view.user.root);
    check(pick.getPickedPoint() == NULL, "not picked outside");
  }
  {
    CameraView view("DEF T Transform { translation 0 0 0 children " + group + " }");
    const auto width = [&]() {
      SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
      action.apply(view.user.scene);
      return action.getBoundingBox().getMax()[0] * 2;
    };
    const float unit = 2 * std::tan(float(M_PI) / 8) / 100 * 20; // for each unit of distance
    for (const float z : { 0.0f, -90.0f, 5.0f }) {
      view.get<SoX3DTransform>("T")->translation.setValue(0, 0, z);
      (void) view.look();
      check(std::fabs(width() / (unit * (10 - z)) - 1) < 1e-3f, "bounding box: " + std::to_string(width()));
    }
  }
  // With one unit for a pixel already, it changes nothing.
  {
    CameraView view("LayerSet { order 1 layers LayoutLayer { layout Layout { size 0.8 } children " + group + " } }");
    expectColored(view, "40 40 60 60", "in a layout");
    checkWritten(view.user.scene, "ScreenGroup");
  }
}

void testScreenText()
{
  const auto scene = [](const std::string & around, const std::string & text, const std::string & font) {
    return replaceAll(around, "%", "DEF TS TouchSensor { } Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } texture PixelTexture { image 1 1 3 0xff0000 } } geometry DEF T Text { string [ " +
                      text + " ] fontStyle DEF F ScreenFontStyle { family \"SANS\" " + font + " } } }");
  };
  // The sum of the green in each part of the window, and all of the pixels.
  const auto image = [](CameraView & view) {
    (void) view.look();
    return std::string(reinterpret_cast<const char *>(view.renderer.getBuffer()), 30000);
  };
  {
    User user(scene("Group { children [ % ] }", "\"Hx\" \"y\"", "pointSize 20 spacing 1.5 justify \"END\""));
    checkWritten(user.scene, "ScreenFontStyle");
  }
  const auto bounds = [](const std::string & pixels, int box[4]) {
    box[0] = box[1] = 100;
    box[2] = box[3] = 0;
    for (int i = 0; i < 10000; i++) {
      if (static_cast<unsigned char>(pixels[size_t(i) * 3 + 1]) < 20) continue;
      box[0] = std::min(box[0], i % 100);
      box[1] = std::min(box[1], i / 100);
      box[2] = std::max(box[2], i % 100 + 1);
      box[3] = std::max(box[3], i / 100 + 1);
    }
    return box[0] < box[2];
  };
  std::string first;
  int box[4];
  for (const char * around : { "Group { children [ % ] }", "Transform { translation 0 0 -70 children [ % ] }", "Transform { scale 5 5 5 children [ % ] }",
                               "Transform { translation 0.0002 0.0003 0 children [ % ] }", "ScreenGroup { children [ % ] }" }) {
    CameraView view(scene(around, "\"Hx\"", "pointSize 20"));
    const std::string pixels = image(view);
    check(bounds(pixels, box), "text is visible");
    if (first.empty()) first = pixels;
    int different = 0;
    for (size_t i = 0; i < pixels.size(); i++) different = std::max(different, std::abs(int(static_cast<unsigned char>(pixels[i])) - int(static_cast<unsigned char>(first[i]))));
    check(different <= 3, std::string("same pixels everywhere: ") + around + " " + std::to_string(different));
    for (size_t i = 0; i < pixels.size(); i += 3) check(pixels[i] == 0 && pixels[i + 2] == 0, "only the color of the text");
  }
  check(bounds(first, box) && box[1] == 50 && box[3] - box[1] >= 13 && box[3] - box[1] <= 17, "height of the text: " + std::to_string(box[3] - box[1]));
  check(box[0] >= 50 && box[0] <= 53, "beginning of the text");
  {
    // Layout, sizes, details and picking.
    CameraView view(scene("Group { children [ % ] }", "\"Hx\" \"HxHx\"", "pointSize 10 justify [ \"MIDDLE\" \"BEGIN\" ]"));
    const std::string pixels = image(view);
    check(bounds(pixels, box) && std::abs(box[0] + box[2] - 100) <= 2 && box[3] <= 51 && box[3] >= 49 && box[1] < 40, "centered lines");
    SoX3DText * text = view.get<SoX3DText>("T");
    SoDB::getSensorManager()->processDelayQueue(TRUE);
    check(text->lineBounds.getNum() == 2 && text->lineBounds[1][0] > 1.8f * text->lineBounds[0][0] && std::fabs(text->textBounds.getValue()[0] - (box[2] - box[0])) < 4, "bounds in pixels");
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setPoint(SbVec2s(short(box[2] - 2), short(box[1] + 2)));
    pick.apply(view.user.root);
    check(pick.getPickedPoint() && pick.getPickedPoint()->getDetail(), "picked");
    const SoTextDetail * detail = static_cast<const SoTextDetail *>(pick.getPickedPoint()->getDetail());
    check(detail->getStringIndex() == 1 && detail->getCharacterIndex() == 3, "character");
    text->string.set1Value(1, "");
    view.get<SoX3DScreenFontStyle>("F")->pointSize = 30;
    int larger[4];
    check(bounds(image(view), larger) && larger[3] - larger[1] >= 20, "changed size");
    text->string.setNum(0);
    check(!bounds(image(view), larger), "no text");
  }
  {
    CameraView view(scene("LayerSet { order 1 layers LayoutLayer { children [ % ] } }", "\"Hx\"", "pointSize 20"));
    const std::string pixels = image(view);
    int different = 0;
    for (size_t i = 0; i < pixels.size(); i++) different = std::max(different, std::abs(int(static_cast<unsigned char>(pixels[i])) - int(static_cast<unsigned char>(first[i]))));
    check(different <= 3, "same pixels in a layout: " + std::to_string(different));
  }
  {
    // The number of pixels for an inch is that of the window.
    CameraView view(scene("Group { children [ % ] }", "\"H\"", "pointSize 10"));
    float heights[2];
    for (int i = 0; i < 2; i++) {
      SbViewportRegion region(100, 100);
      region.setPixelsPerInch(i ? 144.0f : 72.0f);
      SoGetBoundingBoxAction action(region);
      action.apply(view.user.root);
      heights[i] = action.getBoundingBox().getMax()[1] - action.getBoundingBox().getMin()[1];
    }
    check(heights[0] > 0 && heights[1] > 1.8f * heights[0] && heights[1] < 2.2f * heights[0], "resolution: " + std::to_string(heights[0]) + " " + std::to_string(heights[1]));
  }
  for (const char * font : { "horizontal FALSE", "leftToRight FALSE", "topToBottom FALSE", "style \"BOLDITALIC\"", "justify [ \"END\" \"END\" ]" }) {
    CameraView view(scene("Transform { rotation 0 0 1 0.3 children [ % ] }", "\"Hx yz\" \"\\u00e4\" \"\"", font));
    int size[4];
    check(bounds(image(view), size), std::string("visible: ") + font);
  }
}

// ---- end layers
// ---- begin geo
double distance(const SbVec3d & a, const SbVec3d & b) { return (a - b).length(); }
std::string text3(const SbVec3d & v) { char buffer[200]; snprintf(buffer, sizeof(buffer), "%.6f %.6f %.6f", v[0], v[1], v[2]); return buffer; }
SbVec3d geocentric(const char * system, const SbVec3d & coords, SoNode * origin = NULL)
{
  SoX3DGeoViewpoint * node = new SoX3DGeoViewpoint;
  node->ref();
  SoInput in;
  const std::string text = std::string("[ ") + system + " ]";
  check(node->geoSystem.set(text.c_str()), "geoSystem");
  node->geoOrigin = origin;
  node->position = coords;
  const SbVec3d result = node->getEye(SbMatrix::identity());
  node->unref();
  return result;
}
// Coordinates which have been calculated with another method, see also 25.2.4 in the standard.
const struct GeoPlace { const char * gd; SbVec3d degrees; const char * utm; SbVec3d meters; } geoPlaces[] = {
  { "\"GD\"", SbVec3d(37.4506, -122.1834, 20), "\"UTM\" \"Z10\"", SbVec3d(4145173.79137, 572227.50188, 20) },
  { "\"GD\" \"WE\"", SbVec3d(-33.9, 18.4, 0), "\"UTM\" \"S\" \"Z34\"", SbVec3d(6245888.04544, 259583.22166, 0) },
  { "\"GD\" \"IN\"", SbVec3d(60.5, 3, -5), "\"UTM\" \"Z32\" \"IN\"", SbVec3d(6722282.67903, 170691.06160, -5) },
  { "\"GDC\" \"CC\"", SbVec3d(83.9, -177.1, 0), "\"UTM\" \"CC\" \"Z1\" \"N\"", SbVec3d(9316820.94283, 498813.55803, 0) },
  { "\"GD\"", SbVec3d(0, -60.5, 1000), "\"UTM\" \"Z20\"", SbVec3d(0, 778276.31683, 1000) }
};

void testGeoSystem()
{
  Messages messages;
  const SbVec3d menlo(-2700301.440783646, -4290762.334836368, 3857212.913065144);
  check(distance(geocentric("\"GD\"", SbVec3d(37.4506, -122.1834, 0)), menlo) < 1e-6, "GD " + text3(geocentric("\"GD\"", SbVec3d(37.4506, -122.1834, 0))));
  check(distance(geocentric("\"GD\" \"longitude_first\"", SbVec3d(-122.1834, 37.4506, 0)), menlo) < 1e-6, "longitude first");
  check(distance(geocentric("\"GD\" \"latitude_first\" \"WE\"", SbVec3d(37.4506, 237.8166, 0)), menlo) < 1e-6, "latitude first, 0 to 360");
  check(distance(geocentric("\"GC\"", menlo), menlo) == 0 && distance(geocentric("\"GCC\"", menlo), menlo) == 0, "GC");
  check(distance(geocentric("", SbVec3d(0, 0, 1)), SbVec3d(6378138, 0, 0)) < 1e-6, "no system");
  check(distance(geocentric("\"GD\" \"AA\"", SbVec3d(90, 0, 0)), SbVec3d(0, 0, 6377563.396 * (1 - 1 / 299.3249646))) < 1e-6, "Airy, pole");
  for (const GeoPlace & place : geoPlaces) {
    const SbVec3d a = geocentric(place.gd, place.degrees), b = geocentric(place.utm, place.meters);
    check(distance(a, b) < 2e-5, std::string(place.utm) + " " + text3(a) + " " + text3(b));
    const SbVec3d swapped(place.meters[1], place.meters[0], place.meters[2]);
    check(distance(geocentric((std::string(place.utm) + " \"easting_first\"").c_str(), swapped), b) == 0, "easting first");
  }
  // The example of 25.2.5 has another point than what it calculates, but this is the distance of the two points in it.
  const SbVec3d first = geocentric("\"UTM\" \"Z13\"", SbVec3d(4361550, 310385, 0)), second = geocentric("\"UTM\" \"Z13\"", SbVec3d(4361600, 310400, 0));
  check(std::fabs(distance(first, second) - std::sqrt(50.0 * 50 + 15 * 15)) < 0.03, "distance");
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);

  // With an origin, the coordinates are relative to it.
  for (const bool rotate : { false, true }) {
    SoX3DGeoOrigin * origin = new SoX3DGeoOrigin;
    origin->ref();
    origin->geoCoords.setValue(37.4506, -122.1834, 0);
    origin->rotateYUp = rotate;
    const SbVec3d up = geocentric("\"GD\"", SbVec3d(37.4506, -122.1834, 100), origin), north = geocentric("\"GD\"", SbVec3d(37.4516, -122.1834, 0), origin);
    const SbVec3d wanted = rotate ? SbVec3d(0, 100, 0) : menlo / menlo.length() * 100;
    check(distance(up, wanted) < (rotate ? 1e-6 : 0.4), "up from the origin: " + text3(up));
    if (rotate) check(std::fabs(north[0]) < 1e-6 && std::fabs(north[1]) < 0.01 && std::fabs(north[2] + 111) < 0.1, "north from the origin: " + text3(north));
    origin->unref();
  }
  const auto warned = [&](const char * system, const char * wanted) {
    messages.warnings.clear();
    (void) geocentric(system, SbVec3d(1, 1, 1));
    const bool found = messages.warnings.find(wanted) != std::string::npos;
    messages.warnings.clear();
    (void) geocentric(system, SbVec3d(1, 1, 1));
    return found && messages.warnings.empty();
  };
  check(warned("\"GX\"", "\"GX\" is not known"), "unknown system");
  check(warned("\"UTM\"", "UTM needs a zone"), "no zone");
  check(warned("\"UTM\" \"Z61\"", "") && warned("\"GD\" \"WGS84\"", "geoid") && warned("\"GD\" \"XX\"", "\"XX\" is not known") && warned("\"GC\" \"WE\"", "\"WE\" is not known"), "options");
  // Nothing which is not a number may come out.
  const double inf = std::numeric_limits<double>::infinity(), nan = std::numeric_limits<double>::quiet_NaN();
  for (const char * system : { "\"GD\"", "\"UTM\" \"Z5\"", "\"GC\"" }) {
    for (const double value : { inf, -inf, nan, 1e300, -1e20, 1e9 }) {
      const SbVec3d result = geocentric(system, SbVec3d(value, value, value));
      check(std::isfinite(result[0]) && std::isfinite(result[1]) && std::isfinite(result[2]), "finite");
    }
  }
}

// Shows something near a place, which is looked at to the north from 10 meters above it.
struct GeoView : public CameraView {
  GeoView(const std::string & content, const std::string & coords = "37.4506 -122.1834 10", const std::string & system = "\"GD\"", const std::string & more = "")
    : CameraView("DEF V GeoViewpoint { position " + coords + " centerOfRotation " + coords + " geoSystem [ " + system + " ] " + more + " }\n" + content) { }
  std::string image(void)
  {
    (void) this->look();
    return std::string(reinterpret_cast<const char *>(this->renderer.getBuffer()), 30000);
  }
  // Where the camera is in geocentric coordinates.
  SbVec3d getPlace(void)
  {
    const SbVec3f position = this->user.scene->getCamera()->position.getValue();
    return this->user.scene->getGeoOrigin() + SbVec3d(position[0], position[1], position[2]);
  }
};
// Without the events which have been sent.
void checkFresh(SoX3DScene * scene, const std::string & what)
{
  SoX3DScene * copy = readText(writeX3D(scene, SoX3DWriteAction::CLASSIC));
  check(copy != NULL, what + " can be read");
  checkWritten(copy, what);
  copy->unref();
}
int countDifferent(const std::string & a, const std::string & b)
{
  int num = 0;
  for (size_t i = 0; i < a.size(); i += 3) {
    int difference = 0;
    for (size_t j = i; j < i + 3; j++) difference = std::max(difference, std::abs(int(static_cast<unsigned char>(a[j])) - int(static_cast<unsigned char>(b[j]))));
    if (difference > 8) num++;
  }
  return num;
}
// Something with a different color in each direction.
const std::string geoObjects =
  "Transform { translation 2 0 -10 children Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } } geometry Box { size 1 1 1 } } }\n"
  "Transform { translation 0 2 -10 children Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } } geometry Box { size 1 1 1 } } }\n"
  "Transform { translation 0 0 -20 children Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 0 1 } } geometry Cone { bottomRadius 1 height 2 } } }\n";

void testGeoLocation()
{
  std::string wanted;
  {
    CameraView plain("Viewpoint { position 0 0 0 }\n" + geoObjects);
    check(nearColor(plain.look(), SbVec3f(0, 0, 1)), "the scene without geographic coordinates");
    wanted = std::string(reinterpret_cast<const char *>(plain.renderer.getBuffer()), 30000);
  }
  const auto location = [&](const std::string & coords, const std::string & system, const std::string & more) {
    return "DEF L GeoLocation { geoCoords " + coords + " geoSystem [ " + system + " ] " + more + " children [ " + geoObjects + " ] }";
  };
  const auto expect = [&](GeoView & view, const std::string & what) {
    const int num = countDifferent(view.image(), wanted);
    check(num <= 6, what + ": " + std::to_string(num) + " different pixels");
  };
  const char * const places[][2] = {
    { "37.4506 -122.1834 10", "\"GD\"" }, { "4145173.79137 572227.50188 10", "\"UTM\" \"Z10\"" }, { "0 0 0", "\"GD\"" }, { "-90 0 5", "\"GD\"" }, { "90 50 5", "\"GD\"" },
    { "20 179.9999 400000", "\"GD\"" }, { "-2700301.440783646 -4290762.334836368 3857212.913065144", "\"GC\"" }
  };
  for (const auto & place : places) {
    GeoView view(location(place[0], place[1], ""), place[0], place[1]);
    expect(view, std::string("without GeoOrigin: ") + place[0]);
    check(view.user.scene->getGeoOrigin().length() > 6e6 && view.user.scene->getCamera()->position.getValue().length() < 2, "origin near the camera");
    checkFresh(view.user.scene, "GeoLocation");
    // Nothing changes with the ways to draw it.
    for (const char * around : { "Group", "Transform", "Collision", "StaticGroup" }) {
      GeoView other(std::string(around) + " { children " + location(place[0], place[1], "") + " }", place[0], place[1]);
      expect(other, std::string(around) + ": " + place[0]);
      expect(other, std::string(around) + " again: " + place[0]);
    }
    for (const char * rotate : { "TRUE", "FALSE" }) {
      Messages messages;
      const std::string origin = "geoOrigin DEF O GeoOrigin { geoCoords " + std::string(place[0]) + " geoSystem [ " + place[1] + " ] rotateYUp " + rotate + " }";
      GeoView other(location(place[0], place[1], "geoOrigin USE O"), place[0], place[1], origin);
      expect(other, std::string("with GeoOrigin, rotateYUp ") + rotate + ": " + place[0]);
      check(other.user.scene->getGeoOrigin().length() == 0, "no other origin");
      check(messages.warnings.find("GeoOrigin is not allowed in X3D 3.3") != std::string::npos, "warning for GeoOrigin");
    }
  }
  {
    // Very small things, which single precision would not have.
    const std::string small = "Transform { scale 0.001 0.001 0.001 children [ " + geoObjects + " ] }";
    CameraView plain("Viewpoint { position 0 0 0 }\n" + small);
    GeoView view("Group { children GeoLocation { geoCoords 37.4506 -122.1834 10 children " + small + " } }");
    for (CameraView * i : { &plain, static_cast<CameraView *>(&view) }) {
      i->user.scene->getCamera()->nearDistance = 0.005f;
      i->user.scene->getCamera()->farDistance = 0.05f;
      (void) i->look();
    }
    const int num = countDifferent(std::string(reinterpret_cast<const char *>(plain.renderer.getBuffer()), 30000), std::string(reinterpret_cast<const char *>(view.renderer.getBuffer()), 30000));
    check(num <= 20, "millimeters: " + std::to_string(num));
  }
  {
    // The box of a group may be larger, but not smaller.
    GeoView view("DEF G Group { children GeoLocation { geoCoords 37.4506 -122.1834 10 children Shape { geometry Box { size 0.01 0.01 0.01 } } } }");
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(view.user.scene);
    const SbVec3f size = action.getBoundingBox().getMax() - action.getBoundingBox().getMin();
    const SbVec3f camera = view.user.scene->getCamera()->position.getValue();
    check(size.length() < 6 && size.length() > 0.01f && action.getBoundingBox().intersect(camera), "bounding box: " + eventText(action.getBoundingBox().getMin()) + " " + eventText(action.getBoundingBox().getMax()) + " " + eventText(camera));
  }
  {
    GeoView view(location("37.4506 -122.1834 10", "\"GD\"", ""));
    expect(view, "before");
    view.get<SoX3DGeoLocation>("L")->geoCoords.setValue(37.4506, -122.1834, 12);
    check(view.look(50, 50) != SbVec3f(0, 0, 1) && nearColor(view.look(50, 62), SbVec3f(0, 0, 1)) , "moved up: " + eventText(view.look(50, 62)));
    view.get<SoX3DGeoLocation>("L")->geoCoords.setValue(38, -122.1834, 12);
    check(view.look(50, 62) == SbVec3f(0, 0, 0), "moved far away");
    view.get<SoX3DGeoViewpoint>("V")->position.setValue(38, -122.1834, 12);
    expect(view, "with the viewpoint");
    check(distance(view.getPlace(), geocentric("\"GD\"", SbVec3d(38, -122.1834, 12))) < 1e-3, "place of the camera");
    // An angle, relative to the north.
    view.get<SoX3DGeoViewpoint>("V")->orientation.setValue(SbVec3f(0, 1, 0), float(M_PI));
    check(view.look() == SbVec3f(0, 0, 0), "to the south");
  }
  {
    GeoView view("GeoTransform { geoCenter 37.4506 -122.1834 10 rotation 0 0 1 1.5708 translation 0 0 -1 scale 0.95 0.95 0.95 children " + location("37.4506 -122.1834 10", "\"GD\"", "") + " }");
    CameraView plain("Viewpoint { position 0 0 0 }\nTransform { rotation 0 0 1 1.5708 translation 0 0 -1 scale 0.95 0.95 0.95 children [ " + geoObjects + " ] }");
    (void) plain.look();
    const int num = countDifferent(view.image(), std::string(reinterpret_cast<const char *>(plain.renderer.getBuffer()), 30000));
    check(num <= 6, "GeoTransform: " + std::to_string(num));
    checkFresh(view.user.scene, "GeoTransform");
    GeoView same("GeoTransform { geoCenter 1 2 3 children " + location("37.4506 -122.1834 10", "\"GD\"", "") + " }");
    expect(same, "GeoTransform without a change");
  }
}

void testGeoOrigin()
{
  // The viewer moves away from the viewpoint, and the origin follows.
  GeoView view("DEF L GeoLocation { geoCoords 37.4506 -122.1834 10 children [ " + geoObjects + " ] }\n"
               "DEF F GeoLocation { geoCoords 38.4506 -122.1834 10 children [ " + geoObjects + " ] }\n"
               "DEF P Viewpoint { position 0 0 7000000 }\nDEF W GeoViewpoint { position 38.4506 -122.1834 10 jump FALSE }");
  const std::string wanted = view.image();
  SoCamera * camera = view.user.scene->getCamera();
  const SbVec3d start = view.getPlace(), origin = view.user.scene->getGeoOrigin();
  const SbVec3d target = geocentric("\"GD\"", SbVec3d(38.4506, -122.1834, 10));
  // A frame may only show the old or the new state.
  const SbVec3f startposition = camera->position.getValue();
  camera->position = startposition + SbVec3f(target - start);
  const SbRotation turn(SbVec3f(0, 1, 0), 0.0f);
  camera->orientation = camera->orientation.getValue() * turn;
  SoOffscreenRenderer & renderer = view.renderer;
  check(renderer.render(view.user.root), "render without processing sensors");
  check(view.user.scene->getGeoOrigin() != origin, "the origin is moved later");
  check(distance(view.getPlace(), target) < 0.02, "the camera stays where it is: " + std::to_string(distance(view.getPlace(), target)));
  camera->orientation = SbRotation(SbVec3f(0, 0, -1), SbVec3f(0, 0, -1));
  SoX3DGeoViewpoint * far = view.get<SoX3DGeoViewpoint>("W");
  far->jump = TRUE;
  far->set_bind = TRUE;
  check(countDifferent(view.image(), wanted) <= 6, "the same at the other place");
  far->set_bind = FALSE;
  (void) view.image();
  view.get<SoX3DViewpoint>("P")->set_bind = TRUE;
  (void) view.image();
  check(view.user.scene->getGeoOrigin().length() == 0 && near(camera->position.getValue(), SbVec3f(0, 0, 7000000)), "no origin for other viewpoints");
  view.get<SoX3DGeoViewpoint>("V")->set_bind = TRUE;
  check(countDifferent(view.image(), wanted) <= 6, "back at the first one");
  // Without a jump, the place stays the same.
  const SbVec3d place = view.getPlace();
  far->jump = FALSE;
  far->set_bind = TRUE;
  (void) view.image();
  check(distance(view.getPlace(), place) < 0.01, "no jump");

  // From space, where the origin moves less often.
  check(std::fabs(view.user.scene->getNavigationSpeed() - 1) < 0.01f, "speed: " + std::to_string(view.user.scene->getNavigationSpeed()));
  view.get<SoX3DGeoViewpoint>("V")->position.setValue(10, 20, 2000000);
  view.get<SoX3DGeoViewpoint>("V")->speedFactor = 2;
  far->set_bind = FALSE;
  (void) view.image();
  view.get<SoX3DGeoViewpoint>("V")->set_bind = TRUE;
  (void) view.image();
  check(std::fabs(view.user.scene->getNavigationSpeed() / 400000 - 1) < 0.01f, "speed in space: " + std::to_string(view.user.scene->getNavigationSpeed()));

  // Something without geographic coordinates is where it has to be: a sphere as large as the earth.
  {
    GeoView earth("Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } } geometry Sphere { radius 6378137 } }", "0 90 6378137", "\"GD\"", "orientation 1 0 0 -1.5707963");
    earth.user.scene->getCamera()->farDistance = 2e7f;
    earth.user.scene->getCamera()->nearDistance = 1e5f;
    // It is seen with an angle of 30 degrees at each side of the middle, and the window has 22.5.
    check(nearColor(earth.look(), GREEN) && nearColor(earth.look(1, 50), GREEN), "earth");
    earth.get<SoX3DGeoViewpoint>("V")->fieldOfView = 2 * 1.0471976f;
    check(nearColor(earth.look(50 + 15, 50), GREEN) && earth.look(50 + 18, 50) == SbVec3f(0, 0, 0) && nearColor(earth.look(50, 50 - 15), GREEN) && earth.look(50, 50 - 18) == SbVec3f(0, 0, 0), "size of the earth");
  }
  // Clip planes, lights and backgrounds are at the same place too.
  {
    GeoView clip("ClipPlane { plane 1 0 0 0 }\nDirectionalLight { direction 0 1 0 }\nBackground { skyColor 0 0 1 }\n"
                 "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } } geometry Sphere { radius 6378137 } }", "0 90 6378137", "\"GD\"", "orientation 1 0 0 -1.5707963");
    clip.user.scene->getCamera()->farDistance = 2e7f;
    clip.user.scene->getCamera()->nearDistance = 1e5f;
    // North is up in the picture and x, which has longitude 0, is on the left.
    check(clip.look(45, 50)[1] > 0.9f && clip.look(55, 50) == SbVec3f(0, 0, 0), "clip plane: " + eventText(clip.look(45, 50)) + " " + eventText(clip.look(55, 50)));
  }
  // A background which is moved is seen as before, and clip planes beside its parents have their own coordinates.
  {
    const std::string sky = "Background { skyColor 0 0 1 }";
    GeoView geo(sky);
    check(nearColor(geo.look(5, 5), SbVec3f(0, 0, 1)) && nearColor(geo.look(95, 95), SbVec3f(0, 0, 1)), "background with a moved origin");
    for (const char * distance : { "0", "3", "1000", "5000000" }) {
      CameraView moved(std::string("Viewpoint { position 0 0 10 }\nTransform { translation ") + distance + " 0 0 children " + sky + " }");
      check(nearColor(moved.look(5, 5), SbVec3f(0, 0, 1)) && nearColor(moved.look(95, 95), SbVec3f(0, 0, 1)), std::string("moved background: ") + distance);
      CameraView clipped(std::string("Viewpoint { position 0 0 10 }\nClipPlane { plane 1 0 0 0 }\nTransform { rotation 0 1 0 3.1415927 translation ") + distance + " 0 0 children " + sky + " }");
      check(nearColor(clipped.look(75, 50), SbVec3f(0, 0, 1)) && clipped.look(25, 50) == SbVec3f(0, 0, 0), std::string("clip plane beside a parent of the background: ") + distance);
    }
  }
  // The scene is not moved if the application has its own camera.
  {
    User user("GeoViewpoint { position 10 20 30 }\nShape { geometry Box { } }", true);
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(user.scene);
    check(action.getBoundingBox().getCenter().length() < 1e-3f, "own camera");
  }
  // Layers have their own.
  {
    CameraView layers("LayerSet { activeLayer 1 order [ 1 2 ] layers [ Layer { children [ GeoViewpoint { position 37.4506 -122.1834 10 } GeoLocation { geoCoords 37.4506 -122.1834 10 children [ " + geoObjects +
                      " ] } ] } Layer { viewport Viewport { clipBoundary [ 0 0.3 0 0.3 ] } children [ GeoViewpoint { position -20 40 10 } GeoLocation { geoCoords -20 40 10 children [ " + geoObjects + " ] } ] } ] }");
    check(nearColor(layers.look(), SbVec3f(0, 0, 1)) && nearColor(layers.look(15, 15), SbVec3f(0, 0, 1)) && nearColor(layers.look(74, 50), SbVec3f(1, 0, 0)), "two layers " + eventText(layers.look()) + eventText(layers.look(15, 15)) + eventText(layers.look(74, 50)));
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setPoint(SbVec2s(15, 15));
    pick.apply(layers.user.root);
    check(pick.getPickedPoint() != NULL, "pick in the second layer");
    SbVec3f local;
    pick.getPickedPoint()->getWorldToObject().multVecMatrix(pick.getPickedPoint()->getPoint(), local);
    check(std::fabs(local[2]) < 1.01f && std::fabs(local[1]) < 1.01f && std::fabs(local[0]) < 0.1f, "point in the second layer: " + eventText(local));
  }
}

void testGeoGeometry()
{
  const std::string look = "appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } }";
  // A square of 4 x 4 meters, 10 meters to the north.
  const std::string north = "4145183.79137";
  const std::string points = "coord DEF C GeoCoordinate { geoSystem [ \"UTM\" \"Z10\" ] point [ " + north + " 572225.50188 8 " + north + " 572229.50188 8 " + north + " 572229.50188 12 " + north + " 572225.50188 12 ] }";
  const auto at = [](CameraView & view, int x, int y) { return view.look(x, y)[1] > 0.5f; };
  for (const std::string & shape : { "IndexedFaceSet { coordIndex [ 0 1 2 3 -1 ] " + points + " }", "QuadSet { " + points + " }", "TriangleFanSet { fanCount 4 " + points + " }" }) {
    for (const std::string & around : { std::string("%"), std::string("Group { children Transform { children % } }"), std::string("GeoTransform { children % }") }) {
      GeoView view(replaceAll(around, "%", "Group { children [ DEF T GeoTouchSensor { geoSystem [ \"UTM\" \"Z10\" ] } Shape { " + look + " geometry " + shape + " } ] }"));
      // 2 / (10 * tan(22.5 degrees)) of half of the window. UTM is turned a bit from the north.
      for (int i = 0; i < 2; i++) {
        check(at(view, 50, 50) && at(view, 28, 28) && at(view, 72, 72) && !at(view, 22, 50) && !at(view, 78, 50) && !at(view, 50, 22) && !at(view, 50, 78), "square " + shape + " " + around);
      }
      checkFresh(view.user.scene, "GeoCoordinate");
      SoRayPickAction pick(SbViewportRegion(100, 100));
      pick.setPoint(SbVec2s(50, 50));
      pick.apply(view.user.root);
      check(pick.getPickedPoint() != NULL, "picked");
      const SbVec3f picked = pick.getPickedPoint()->getPoint();
      const SbVec3d place = view.user.scene->getGeoOrigin() + SbVec3d(picked[0], picked[1], picked[2]);
      const SbVec3d wanted = geocentric("\"UTM\" \"Z10\"", SbVec3d(4145183.79137, 572227.50188, 10));
      check(distance(place, wanted) < 0.15, "place which is picked: " + std::to_string(distance(place, wanted)));
      // The matrix of the path has the same translation.
      SbVec3f local, back;
      pick.getPickedPoint()->getWorldToObject().multVecMatrix(picked, local);
      pick.getPickedPoint()->getObjectToWorld().multVecMatrix(local, back);
      check(local.length() < 5 && (back - picked).length() < 1e-3f, "matrix of the shape");

      SoX3DGeoTouchSensor * touch = view.get<SoX3DGeoTouchSensor>("T");
      view.user.move(0, 0);
      check(touch->isOver.getValue(), "touch");
      const SbVec3d hit = touch->hitGeoCoord_changed.getValue();
      check(std::fabs(hit[0] - 4145183.79137) < 0.002 && std::fabs(hit[1] - 572227.50188) < 0.15 && std::fabs(hit[2] - 10) < 0.11, "hitGeoCoord_changed " + text3(hit));
      check((touch->hitPoint_changed.getValue() - SbVec3f(wanted)).length() < 1.5f, "hitPoint_changed");
      check(std::fabs(touch->hitNormal_changed.getValue().length() - 1) < 1e-3f, "hitNormal_changed");
      view.user.button(0, 0, true);
      view.user.button(0, 0, false);
      check(touch->touchTime.getValue() == SbTime(view.user.time), "touchTime");
    }
  }
  {
    // Lines and points use the same coordinates.
    GeoView view("Shape { " + look + " geometry DEF S IndexedLineSet { coordIndex [ 0 2 -1 ] " + points + " } }");
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(view.user.scene);
    SbVec3f size = action.getBoundingBox().getMax() - action.getBoundingBox().getMin();
    check(size.length() > 5 && size.length() < 8, "bounding box of lines " + std::to_string(size.length()));
    int seen = 0;
    for (int i = 0; i < 100; i++) seen += at(view, i, i) || at(view, i, std::min(i + 1, 99)) || at(view, i, std::max(i - 1, 0));
    check(seen > 40 && seen < 56, "diagonal line: " + std::to_string(seen));
    // The coordinates can be changed, also to others far away and back.
    SoX3DGeoCoordinate * coord = view.get<SoX3DGeoCoordinate>("C");
    const SbVec3d old = coord->point[2];
    coord->point.set1Value(2, SbVec3d(4145183.79137, 572229.50188, 8));
    check(!at(view, 50, 50) && (at(view, 50, 27) || at(view, 50, 26) || at(view, 50, 25) || at(view, 50, 24)), "changed coordinates");
    coord->point.set1Value(2, SbVec3d(0, 500000, 0));
    (void) view.look();
    coord->point.set1Value(2, old);
    check(coord->getPoints()[0].length() < 4 && coord->getOffset().length() > 6e6, "small coordinates");
    coord->point.setNum(0);
    check(coord->getPoints() == NULL && coord->getOffset().length() == 0 && !at(view, 50, 50), "no coordinates");
  }
  {
    // A terrain from above: the corner in the south-west is at the viewpoint.
    const std::string grid = "DEF E GeoElevationGrid { geoSystem [ \"UTM\" \"Z10\" ] geoGridOrigin 4145173.79137 572227.50188 0 xDimension 3 zDimension 2 xSpacing 2 zSpacing 3 height [ 0 1 0 0 1 0 ] % }";
    const std::string down = "orientation 1 0 0 -1.5707963";
    const auto terrain = [&](const std::string & fields) {
      return "Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } } geometry " + replaceAll(grid, "%", fields) + " }";
    };
    GeoView view(terrain(""), "37.4506 -122.1834 10", "\"GD\"", down);
    // 12 pixels for a meter at the height 0, and north is up.
    check(at(view, 60, 60) && at(view, 85, 75) && !at(view, 40, 60) && !at(view, 60, 40) && !at(view, 60, 92), "terrain");
    checkFresh(view.user.scene, "GeoElevationGrid");
    SoX3DGeoElevationGrid * node = view.get<SoX3DGeoElevationGrid>("E");
    SoRayPickAction pick(SbViewportRegion(100, 100));
    const auto height = [&]() {
      pick.setPoint(SbVec2s(short(50 + 2 * 50 / (std::tan(M_PI / 8) * 9)), 65)); // the middle, where the height is 1
      pick.apply(view.user.root);
      check(pick.getPickedPoint() != NULL, "terrain is picked");
      const SbVec3f point = pick.getPickedPoint()->getPoint();
      SoX3DGeoViewpoint * v = view.get<SoX3DGeoViewpoint>("V");
      return v->getSpeed(point, view.get<SoX3DGeoViewpoint>("V") ? [&]() { SbMatrix m; m.setTranslate(SbVec3f(SbVec3d(0, 0, 0) - view.user.scene->getGeoOrigin())); return m; }() : SbMatrix()) * 10;
    };
    check(std::fabs(height() - 1) < 0.1f, "height: " + std::to_string(height()));
    node->yScale = 0.5f;
    (void) view.look();
    check(std::fabs(height() - 0.5f) < 0.1f, "yScale: " + std::to_string(height()));
    node->yScale = 1;
    const double heights[] = { 2, 2, 2, 2, 2, 2 };
    node->set_height.setValues(0, 6, heights);
    (void) view.look();
    check(std::fabs(height() - 2) < 0.01f, "set_height: " + std::to_string(height()));
    node->geoGridOrigin.setValue(4145173.79137, 572227.50188, 1);
    (void) view.look();
    check(std::fabs(height() - 3) < 0.01f, "height of the origin: " + std::to_string(height()));

    // Only the front is seen, unless it is not solid. An image has its bottom in the south.
    GeoView back(terrain("ccw FALSE"), "37.4506 -122.1834 10", "\"GD\"", down), both(terrain("ccw FALSE solid FALSE"), "37.4506 -122.1834 10", "\"GD\"", down);
    check(!at(back, 60, 60) && at(both, 60, 60), "ccw and solid");
    GeoView image(replaceAll(terrain(""), "material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 }", "texture PixelTexture { image 2 2 3 0x000000 0xff0000 0x00ff00 0xffff00 }"), "37.4506 -122.1834 10", "\"GD\"", down);
    const auto parts = [&](int x, int y) { const SbVec3f c = image.look(x, y); return std::string(c[0] > 0.7f ? "r" : c[0] < 0.3f ? "-" : "?") + (c[1] > 0.7f ? "g" : c[1] < 0.3f ? "-" : "?"); };
    check(parts(62, 59) == "--" && parts(86, 59) == "r-" && parts(62, 77) == "-g" && parts(86, 77) == "rg", "image " + parts(62, 59) + " " + parts(86, 59) + " " + parts(62, 77) + " " + parts(86, 77));
    // Large ones follow the curve of the earth.
    GeoView globe("Shape { geometry DEF E GeoElevationGrid { geoGridOrigin -90 -180 0 xDimension 37 zDimension 19 xSpacing 10 zSpacing 10 height [ " + replaceAll(std::string(37 * 19, 'x'), "x", "0 ") + " ] } }");
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(globe.user.scene);
    const SbVec3f half = (action.getBoundingBox().getMax() - action.getBoundingBox().getMin()) / 2;
    check(std::fabs(half[0] - 6378137) < 2 && std::fabs(half[1] - 6378137) < 2 && std::fabs(half[2] - 6356752.3f) < 2, "globe");
    check(globe.get<SoX3DGeoElevationGrid>("E")->getOffset().length() == 0, "no translation for the globe");
    Messages messages;
    GeoView bad("Shape { geometry GeoElevationGrid { geoSystem \"GC\" xDimension 2 zDimension 2 height [ 0 0 0 0 ] } }\nShape { geometry GeoElevationGrid { xDimension 3 zDimension 3 height [ 0 0 0 0 0 0 0 ] } }\nShape { geometry GeoElevationGrid { } }");
    (void) bad.look();
    check(messages.warnings.find("must be \"GD\" or \"UTM\"") != std::string::npos && messages.warnings.find("There are only 7 heights") != std::string::npos, messages.warnings);
  }
}

void testGeoSensors()
{
  const auto idle = []() { SoDB::getSensorManager()->processDelayQueue(TRUE); };
  {
    SoX3DGeoPositionInterpolator * node = new SoX3DGeoPositionInterpolator;
    node->ref();
    const float keys[] = { 0, 1 };
    const SbVec3d values[] = { SbVec3d(10, 20, 0), SbVec3d(20, 40, 1000) };
    node->key.setValues(0, 2, keys);
    node->keyValue.setValues(0, 2, values);
    node->set_fraction = 0.25f;
    check(distance(node->geovalue_changed.getValue(), SbVec3d(12.5, 25, 250)) < 1e-9, "geovalue_changed");
    check((node->value_changed.getValue() - SbVec3f(geocentric("\"GD\"", SbVec3d(12.5, 25, 250)))).length() == 0, "value_changed");
    node->set_fraction = 2;
    check(node->geovalue_changed.getValue() == values[1], "last value");
    node->unref();
  }
  {
    // A tour along a great distance, with everything near to the camera.
    GeoView view("DEF I GeoPositionInterpolator { key [ 0 1 ] keyValue [ 37.4506 -122.1834 10 -20 60 10 ] }\nDEF L GeoLocation { geoCoords 37.4506 -122.1834 10 children [ " + geoObjects + " ] }\n"
                 "ROUTE I.geovalue_changed TO V.position\nROUTE I.geovalue_changed TO L.geoCoords");
    const std::string wanted = view.image();
    for (int i = 1; i <= 20; i++) {
      view.get<SoX3DGeoPositionInterpolator>("I")->set_fraction = i / 20.0f;
      const int num = countDifferent(view.image(), wanted);
      check(num <= 6, "tour " + std::to_string(i) + ": " + std::to_string(num));
      check(view.user.scene->getCamera()->position.getValue().length() < 20000, "the origin follows");
    }
  }
  {
    GeoView view("DEF S GeoProximitySensor { center 37.4506 -122.1834 0 size 10 24 30 }\nDEF U GeoProximitySensor { geoCenter 4145173.79137 572227.50188 0 geoSystem [ \"UTM\" \"Z10\" ] size 10 24 30 }\n"
                 "NavigationInfo { type \"LOOKAT\" }");
    checkFresh(view.user.scene, "GeoProximitySensor");
    SoX3DGeoProximitySensor * sensor = view.get<SoX3DGeoProximitySensor>("S"), * other = view.get<SoX3DGeoProximitySensor>("U");
    (void) view.look();
    idle();
    check(sensor->isActive.getValue() && other->isActive.getValue(), "in the box");
    check(distance(sensor->geoCoord_changed.getValue(), SbVec3d(37.4506, -122.1834, 10)) < 1e-6, "geoCoord_changed " + text3(sensor->geoCoord_changed.getValue()));
    check(distance(other->geoCoord_changed.getValue(), SbVec3d(4145173.79137, 572227.50188, 10)) < 1e-5, "UTM " + text3(other->geoCoord_changed.getValue()));
    const SbVec3d place = geocentric("\"GD\"", SbVec3d(37.4506, -122.1834, 10));
    check((sensor->position_changed.getValue() - SbVec3f(place)).length() < 0.9f, "position_changed");
    check((sensor->centerOfRotation_changed.getValue() - SbVec3f(place)).length() < 0.9f, "centerOfRotation_changed");
    SbVec3f direction;
    sensor->orientation_changed.getValue().multVec(SbVec3f(0, 1, 0), direction);
    check(direction.dot(SbVec3f(place / place.length())) > 0.9999f, "orientation_changed");
    // The camera moves in the direction it sees, to the north, and up. The box is larger in that direction.
    SoCamera * camera = view.user.scene->getCamera();
    const auto move = [&](const SbVec3f & offset) {
      SbVec3f world;
      camera->orientation.getValue().multVec(offset, world);
      camera->position = camera->position.getValue() + world;
      (void) view.look();
      idle();
    };
    move(SbVec3f(0, 0, -14.5f));
    check(sensor->isActive.getValue() && std::fabs((sensor->geoCoord_changed.getValue()[0] - 37.4506) * 111000 - 14.5) < 0.1, "to the north " + text3(sensor->geoCoord_changed.getValue()));
    move(SbVec3f(0, 0.001f, 0));
    check(std::fabs(sensor->geoCoord_changed.getValue()[2] - 10.001) < 2e-4, "a millimeter: " + text3(sensor->geoCoord_changed.getValue()));
    move(SbVec3f(0, 0, -1));
    check(!sensor->isActive.getValue() && !other->isActive.getValue(), "left to the north");
    move(SbVec3f(0, 0, 3));
    check(sensor->isActive.getValue(), "back");
    move(SbVec3f(5.5f, 0, 0));
    check(!sensor->isActive.getValue(), "left to the east");
    move(SbVec3f(-2, 0, 0));
    check(sensor->isActive.getValue(), "back again");
    move(SbVec3f(0, 2.5f, 0));
    check(!sensor->isActive.getValue(), "left upwards");
    // Far away, which moves the origin.
    move(SbVec3f(0, 0, -30000));
    check(!sensor->isActive.getValue(), "far away");
    sensor->center.setValue(4, 5, 6);
    view.get<SoX3DGeoViewpoint>("V")->position.setValue(4, 5, 6);
    (void) view.look();
    camera->position = camera->position.getValue();
    view.get<SoX3DGeoViewpoint>("V")->set_bind = FALSE;
    view.get<SoX3DGeoViewpoint>("V")->set_bind = TRUE;
    (void) view.look();
    idle();
    (void) view.look();
    idle();
    check(!other->isActive.getValue(), "other place");
  }
  {
    // Other sensors are in the same coordinates.
    GeoView view("GeoLocation { geoCoords 37.4506 -122.1834 10 children [ DEF P ProximitySensor { size 4 4 4 } DEF I VisibilitySensor { center 0 0 -10 size 1 1 1 } DEF B VisibilitySensor { center 0 0 10 size 1 1 1 }\n"
                 "DEF T Transform { translation 0 0 -5 children Shape { geometry DEF O Box { size 1 1 1 } } } DEF X TransformSensor { targetObject USE T size 20 20 20 }\n"
                 "DEF K PrimitivePickSensor { pickingGeometry Box { size 1 1 12 } pickTarget USE T } ] }");
    (void) view.look();
    idle();
    (void) view.look();
    idle();
    check(view.get<SoX3DProximitySensor>("P")->isActive.getValue() && view.get<SoX3DProximitySensor>("P")->position_changed.getValue().length() < 1e-3f, "ProximitySensor");
    check(view.get<SoX3DVisibilitySensor>("I")->isActive.getValue() && !view.get<SoX3DVisibilitySensor>("B")->isActive.getValue(), "VisibilitySensor");
    check(view.get<SoX3DTransformSensor>("X")->isActive.getValue() && (view.get<SoX3DTransformSensor>("X")->position_changed.getValue() - SbVec3f(0, 0, -5)).length() < 1e-3f, "TransformSensor");
    check(view.get<SoX3DPrimitivePickSensor>("K")->isActive.getValue(), "PrimitivePickSensor");
  }
}

void testGeoLOD()
{
  check(makeDirectory("x3dgeotest"), "directory");
  const auto write = [](const std::string & name, const std::string & text) {
    FILE * file = fopen(("x3dgeotest/" + name).c_str(), "w");
    check(file != NULL, "file");
    fputs((classicHeader + text).c_str(), file);
    fclose(file);
  };
  const std::string box = "GeoLocation { geoCoords 37.4506 -122.1834 10 children Transform { translation % -10 children Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 1 0 } } geometry Box { size 1 1 1 } } } }";
  write("root.x3dv", replaceAll(box, "%", "0 0"));
  const char * const places[] = { "-2 -2", "2 -2", "-2 2", "2 2" };
  for (int i = 0; i < 4; i++) write("c" + std::to_string(i + 1) + ".x3dv", replaceAll(box, "%", places[i]));
  // It uses itself, so this ends only as that is not allowed.
  write("loop.x3dv", "GeoLOD { center 37.4506 -122.1834 10 range 1000 rootNode Group { } child1Url \"loop.x3dv\" }");
  const auto idle = []() { SoDB::getSensorManager()->processDelayQueue(TRUE); };
  const auto at = [](CameraView & view, int x, int y) { return view.look(x, y)[1] > 0.5f; };
  const std::string children = " child1Url \"x3dgeotest/c1.x3dv\" child2Url [ \"x3dgeotest/none.x3dv\" \"x3dgeotest/c2.x3dv\" ] child3Url \"x3dgeotest/c3.x3dv\" child4Url \"x3dgeotest/c4.x3dv\"";
  for (const std::string & root : { std::string("rootUrl \"x3dgeotest/root.x3dv\""), "rootNode " + replaceAll(box, "%", "0 0") }) {
    GeoView view("DEF D GeoLOD { center 37.4506 -122.1834 0 range 5 " + root + children + " }");
    SoX3DGeoLOD * node = view.get<SoX3DGeoLOD>("D");
    Events events;
    Recorder<SoSFInt32> level(events, node->level_changed, "level");
    check(at(view, 50, 50) && !at(view, 26, 26), "far away");
    idle();
    check(at(view, 50, 50) && node->children.getNum() == 1 && events.text.empty(), "still far away: " + events.text);
    checkFresh(view.user.scene, "GeoLOD");
    node->range = 20;
    (void) view.look();
    idle();
    check(events.text == "level=1", "events: " + events.text);
    check(!at(view, 50, 50) && at(view, 26, 26) && at(view, 74, 26) && at(view, 26, 74) && at(view, 74, 74) && node->children.getNum() == 4, "near");
    checkFresh(view.user.scene, "GeoLOD, near");
    // A copy, and the file format of Open Inventor.
    SoNode * copy = node->copy();
    copy->ref();
    check(copy->isOfType(SoX3DGeoLOD::getClassTypeId()) && static_cast<SoX3DGeoLOD *>(copy)->child2Url == node->child2Url, "copy");
    static_cast<SoX3DGeoLOD *>(copy)->update();
    check(static_cast<SoX3DGeoLOD *>(copy)->children.getNum() == 1, "children of the copy");
    copy->unref();
    events.text.clear();
    view.user.scene->getCamera()->position = view.user.scene->getCamera()->position.getValue() * 1.0f + SbVec3f(0, 0, 100);
    (void) view.look();
    idle();
    check(events.text == "level=0" && node->children.getNum() == 1, "away again: " + events.text);
    node->rootNode.setNum(0);
    node->rootUrl.setNum(0);
    idle();
    check(node->children.getNum() == 0, "no root");
  }
  {
    // One which does not exist.
    Messages messages;
    GeoView view("DEF D GeoLOD { center 37.4506 -122.1834 0 range 20 rootUrl \"x3dgeotest/root.x3dv\" child1Url \"x3dgeotest/c1.x3dv\" child2Url \"x3dgeotest/none.x3dv\" }");
    (void) view.look();
    idle();
    check(at(view, 50, 50) && !at(view, 26, 26) && messages.warnings.find("none.x3dv") != std::string::npos, "the root is kept");
    messages.warnings.clear();
    (void) view.look();
    idle();
    check(messages.warnings.empty(), "only tried once: " + messages.warnings);
  }
  {
    // The application has the file later.
    static std::vector<SoX3DInline *> wanted;
    SoX3DInline::setFetchURLCallBack([](const SbString &, void *, SoX3DInline * node) { wanted.push_back(node); }, NULL);
    GeoView view("DEF D GeoLOD { center 37.4506 -122.1834 0 range 20 rootUrl \"x3dgeotest/root.x3dv\" child1Url \"http://localhost/a.x3dv\" child3Url \"http://localhost/b.x3dv\" }");
    (void) view.look();
    idle();
    check(wanted.size() == 2 && at(view, 50, 50), "asked for two files");
    for (int i = 0; i < 2; i++) {
      SoX3DScene * scene = readClassic(replaceAll(box, "%", places[i * 2]));
      wanted[size_t(i)]->setScene(scene);
      scene->unref();
      idle();
      check(at(view, 50, 50) == (i == 0), "waits for all of them");
    }
    check(at(view, 26, 26) && at(view, 26, 74), "both");
    SoX3DInline::setFetchURLCallBack(NULL, NULL);
  }
  {
    Messages messages;
    GeoView view("Inline { url \"x3dgeotest/loop.x3dv\" }");
    for (int i = 0; i < 5; i++) {
      (void) view.look();
      idle();
    }
    check(messages.warnings.find("inside itself") != std::string::npos, "loop: " + messages.warnings);
  }
  for (const char * name : { "root", "c1", "c2", "c3", "c4", "loop" }) {
    check(remove(("x3dgeotest/" + std::string(name) + ".x3dv").c_str()) == 0, "remove");
  }
  (void) RMDIR("x3dgeotest");

  SoX3DScene * scene = readClassic("GeoMetadata { data DEF G GeoLocation { geoCoords 1 2 3 } summary [ \"title\" \"A\" ] url \"a\" }\nUSE G");
  check(scene != NULL, "GeoMetadata");
  checkWritten(scene, "GeoMetadata");
  scene->unref();
  Messages messages;
  scene = readText("#X3D V3.3 utf8\nPROFILE Full\nUNIT angle degree 0.017453292519943295\nGeoLocation { }");
  check(scene && messages.warnings.find("Units are not used") != std::string::npos, messages.warnings);
  scene->unref();
  messages.warnings.clear();
  scene = readText("#X3D V3.2 utf8\nPROFILE Full\nGeoLocation { geoOrigin GeoOrigin { } }");
  check(scene && messages.warnings.empty(), "GeoOrigin in version 3.2: " + messages.warnings);
  checkWritten(scene, "GeoOrigin");
  scene->unref();
}
// ---- end geo
// ---- begin nurbs
// The definition of the basis functions, to compare with.
double nurbsBasis(const std::vector<double> & knots, int i, int order, double u)
{
  if (order == 1) {
    const bool last = u == knots.back() && knots[i + 1] == u && knots[i] < u;
    return (knots[i] <= u && u < knots[i + 1]) || last ? 1 : 0;
  }
  double sum = 0;
  if (knots[i + order - 1] > knots[i]) sum += (u - knots[i]) / (knots[i + order - 1] - knots[i]) * nurbsBasis(knots, i, order - 1, u);
  if (knots[i + order] > knots[i + 1]) sum += (knots[i + order] - u) / (knots[i + order] - knots[i + 1]) * nurbsBasis(knots, i + 1, order - 1, u);
  return sum;
}
struct NurbsData {
  std::vector<double> uknots, vknots, weights;
  std::vector<SbVec3d> points;
  int uorder, vorder, columns;
  SbVec3f get(double u, double v) const {
    SbVec3d sum(0, 0, 0);
    double weight = 0;
    for (size_t i = 0; i < points.size(); i++) {
      const double factor = nurbsBasis(uknots, int(i) % columns, uorder, u) * nurbsBasis(vknots, int(i) / columns, vorder, v) * (weights.empty() ? 1 : weights[i]);
      sum += points[i] * factor;
      weight += factor;
    }
    return SbVec3f(sum / weight);
  }
};
template <class Value> std::string listOf(const std::vector<Value> & values)
{
  std::ostringstream out;
  out.precision(17);
  out << "[ ";
  for (const Value & value : values) out << value << ' ';
  out << "]";
  return out.str();
}
std::string pointList(const std::vector<SbVec3d> & points)
{
  std::vector<double> values;
  for (const SbVec3d & point : points) values.insert(values.end(), point.getValue(), point.getValue() + 3);
  return listOf(values);
}
// The points of a line, in their order.
std::vector<SbVec3f> linePoints(SoNode * node)
{
  const Triangles t = getTriangles(node);
  std::vector<SbVec3f> result;
  for (size_t i = 0; i < t.points.size(); i += 2) {
    if (i == 0) result.push_back(t.points[0]);
    check(result.back() == t.points[i], "one line");
    result.push_back(t.points[i + 1]);
  }
  return result;
}
double areaOf(const Triangles & t)
{
  double area = 0;
  for (size_t i = 0; i < t.points.size(); i += 3) area += (t.points[i + 1] - t.points[i]).cross(t.points[i + 2] - t.points[i]).length() / 2;
  return area;
}
// How long the border is, which are the sides with only one triangle. No side can have more than two, which must be in opposite directions.
double borderOf(const Triangles & t)
{
  typedef std::array<float, 3> Point;
  std::map<std::pair<Point, Point>, int> sides;
  const auto point = [&](size_t i) { return Point{ { t.points[i][0] + 0.0f, t.points[i][1] + 0.0f, t.points[i][2] + 0.0f } }; };
  for (size_t i = 0; i < t.points.size(); i++) sides[std::make_pair(point(i), point(i % 3 == 2 ? i - 2 : i + 1))]++;
  double length = 0;
  for (const auto & side : sides) {
    const auto other = sides.find(std::make_pair(side.first.second, side.first.first));
    if (other == sides.end()) {
      const Point & a = side.first.first, & b = side.first.second;
      length += (SbVec3f(a[0], a[1], a[2]) - SbVec3f(b[0], b[1], b[2])).length();
    }
    check(side.second == 1, "side of two triangles");
  }
  return length;
}
template <class Type> Type * geometryOf(User & user, const char * name = "G") { return user.get<Type>(name); }

const std::string circleKnots = "[ 0 0 0 1 1 2 2 3 3 4 4 4 ]", circleWeights = "[ 1 0.70710678118654752 1 0.70710678118654752 1 0.70710678118654752 1 0.70710678118654752 1 ]";
const std::string circle2 = "[ 1 0 1 1 0 1 -1 1 -1 0 -1 -1 0 -1 1 -1 1 0 ]", clockwise2 = "[ 1 0 1 -1 0 -1 -1 -1 -1 0 -1 1 0 1 1 1 1 0 ]";
std::string scaled(const std::string & list, double x, double y, double dx = 0, double dy = 0)
{
  std::istringstream in(list.substr(1));
  std::vector<double> values;
  for (double value; in >> value;) values.push_back(values.size() % 2 ? value * y + dy : value * x + dx);
  return listOf(values);
}
std::string circleCurve(const std::string & points, const std::string & more = "") { return "NurbsCurve2D { controlPoint " + points + " knot " + circleKnots + " weight " + circleWeights + " " + more + " }"; }

void testNurbsCurve()
{
  Messages messages;
  {
    // A circle is exact.
    User user("Shape { geometry DEF G NurbsCurve { knot " + circleKnots + " weight " + circleWeights + " controlPoint Coordinate { point [ 1 0 0 1 1 0 0 1 0 -1 1 0 -1 0 0 -1 -1 0 0 -1 0 1 -1 0 1 0 0 ] } } }", true);
    SoX3DNurbsCurve * curve = geometryOf<SoX3DNurbsCurve>(user);
    const std::vector<SbVec3f> points = linePoints(curve);
    check(points.size() == 97, "points: " + std::to_string(points.size()));
    for (const SbVec3f & point : points) check(std::fabs(point.length() - 1) < 1e-6 && point[2] == 0, "on the circle");
    check(points.front() == SbVec3f(1, 0, 0) && points.back() == SbVec3f(1, 0, 0) && near(points[24], SbVec3f(0, 1, 0)), "ends");
    const auto count = [&](int tessellation) {
      curve->tessellation = tessellation;
      return linePoints(curve).size() - 1;
    };
    // Every knot is a vertex, so it is rounded up to a multiple of four.
    check(count(40) == 40 && count(41) == 44 && count(1) == 4 && count(-1) == 12 && count(-4) == 36 && count(0) == 96, "tessellation");
    check(count(2147483647) == 4000 && count(-2147483647 - 1) == 4000, "limit");
    curve->tessellation = 0;
    // Weights which are missing are one.
    curve->weight.setNum(8);
    check(linePoints(curve)[12].length() > 1.05f && messages.warnings.find("weights") != std::string::npos, "few weights: " + messages.warnings);
    messages.warnings.clear();
    curve->weight.setNum(9);
    curve->weight.set1Value(8, 0.0);
    check(linePoints(curve)[12].length() > 1.05f && messages.warnings.find("weights") != std::string::npos, "zero weight: " + messages.warnings);
    messages.warnings.clear();
    checkBox(curve, SbVec3f(-1, -1, 0), SbVec3f(1, 1, 0), "box");
  }
  {
    // Any knots, compared to the definition.
    NurbsData data;
    data.uorder = 4;
    data.vorder = 1;
    data.vknots = { 0, 1 };
    data.uknots = { -2, -2, -1.5, -1, 0, 0, 0.25, 2, 2, 3, 7 };
    data.weights = { 1, 2, 0.5, 1, 3, 1, 1 };
    data.points = { SbVec3d(0, 0, 0), SbVec3d(1, 2, 0), SbVec3d(3, 2, 1), SbVec3d(4, 0, 2), SbVec3d(5, -2, 0), SbVec3d(7, 1, 1), SbVec3d(8, 0, 0) };
    data.columns = 7;
    User user("Shape { geometry DEF G NurbsCurve { order 4 tessellation 40 knot " + listOf(data.uknots) + " weight " + listOf(data.weights) + " controlPoint CoordinateDouble { point " + pointList(data.points) + " } } }", true);
    const std::vector<SbVec3f> points = linePoints(user.get<SoX3DNurbsCurve>("G"));
    const double spans[] = { -1, 0, 0.25, 2 };
    check(points.size() == 43, "three spans");
    for (size_t i = 0; i < points.size(); i++) {
      const size_t span = std::min<size_t>(i / 14, 2);
      const double u = spans[span] + (spans[span + 1] - spans[span]) * (i - span * 14) / 14;
      check((points[i] - data.get(u, 0)).length() < 1e-5, "point " + std::to_string(i));
    }
  }
  {
    // Without knots, the curve goes through the ends.
    User user("Shape { geometry DEF G NurbsCurve { order 4 controlPoint DEF C Coordinate { point [ 0 0 0 1 2 0 3 2 0 4 0 0 ] } } }", true);
    SoX3DNurbsCurve * curve = user.get<SoX3DNurbsCurve>("G");
    std::vector<SbVec3f> points = linePoints(curve);
    check(points.front() == SbVec3f(0, 0, 0) && points.back() == SbVec3f(4, 0, 0) && near(points[points.size() / 2], SbVec3f(2, 1.5f, 0)), "Bezier curve");
    // A closed curve is smooth at the seam.
    user.get<SoX3DCoordinate>("C")->point.setNum(5);
    static const float square[][3] = { { 1, 1, 0 }, { -1, 1, 0 }, { -1, -1, 0 }, { 1, -1, 0 }, { 1, 1, 0 } };
    user.get<SoX3DCoordinate>("C")->point.setValues(0, 5, square);
    points = linePoints(curve);
    check(points.front() == SbVec3f(1, 1, 0), "not closed");
    curve->closed = TRUE;
    points = linePoints(curve);
    check(near(points.front(), points.back()), "closed");
    float least = 10, greatest = 0;
    for (const SbVec3f & point : points) {
      least = std::min(least, point.length());
      greatest = std::max(greatest, point.length());
    }
    // The uniform cubic curve of a square: the points at the knots and between them.
    check(std::fabs(greatest - std::sqrt(2.0) * 2 / 3) < 1e-4 && std::fabs(least - 44.0 / 48) < 1e-4, "round: " + std::to_string(least) + " " + std::to_string(greatest));
    SbVec3f a = points[1] - points[0], b = points.back() - points[points.size() - 2];
    a.normalize();
    b.normalize();
    check(a.dot(b) > 0.995f, "smooth seam");
    // With other weights at the seam, or other knots, it is not.
    static const double weights[] = { 1, 1, 1, 1, 2 };
    curve->weight.setValues(0, 5, weights);
    check(linePoints(curve).front() == SbVec3f(1, 1, 0), "weight at the seam");
    curve->weight.setNum(0);
    static const double periodic[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 }, pinned[] = { 0, 0, 0, 0, 1, 2, 2, 2, 2 };
    curve->knot.setValues(0, 9, periodic);
    check(linePoints(curve).size() == points.size() && near(linePoints(curve)[7], points[7]), "periodic knots");
    curve->knot.setValues(0, 9, pinned);
    check(linePoints(curve).front() == SbVec3f(1, 1, 0), "pinned knots");
    check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
    // What can not be used.
    const auto warned = [&](const char * wanted, bool drawn) {
      messages.warnings.clear();
      check(linePoints(curve).empty() != drawn, std::string("drawn: ") + wanted);
      check(messages.warnings.find(wanted) != std::string::npos, std::string(wanted) + ": " + messages.warnings);
    };
    curve->knot.set1Value(4, 3.0);
    warned("knots are not valid", true);
    curve->knot.setNum(7);
    warned("knots are not valid", true);
    static const double equal[] = { 0, 1, 1, 1, 1, 2, 2, 2, 2 };
    curve->knot.setValues(0, 9, equal);
    warned("knots are not valid", true);
    curve->knot.setNum(0);
    curve->order = 6;
    warned("only 5 control points", false);
    for (const int order : { 1, 0, -2147483647 - 1, 33, 2147483647 }) {
      curve->order = order;
      warned("is not supported", false);
    }
    messages.warnings.clear();
    curve->order = 2;
    check(linePoints(curve).size() == 5, "straight lines");
    curve->controlPoint = NULL;
    check(linePoints(curve).empty() && messages.warnings.empty(), "nothing: " + messages.warnings);
    checkFresh(user.scene, "curve");
  }
  {
    CameraView view("Viewpoint { position 0 0 5 } Shape { appearance Appearance { material Material { emissiveColor 0 1 0 } lineProperties LineProperties { linewidthScaleFactor 5 } }\n"
                    "geometry NurbsCurve { order 3 controlPoint Coordinate { point [ -2 1 0 0 -1 0 2 1 0 ] } } }");
    check(nearColor(view.look(), SbVec3f(0, 1, 0)) && nearColor(view.look(50, 60), SbVec3f(0, 0, 0)), "drawn");
  }
}

void testNurbsSurface()
{
  Messages messages;
  // A sphere with a circle for each parallel.
  std::vector<SbVec3d> points;
  std::vector<double> weights;
  const double half = std::sqrt(0.5);
  const double profile[5][2] = { { 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, ring[9][2] = { { 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 1, 0 } };
  for (int j = 0; j < 5; j++) {
    for (int i = 0; i < 9; i++) {
      points.push_back(SbVec3d(ring[i][0] * profile[j][0], profile[j][1], -ring[i][1] * profile[j][0]));
      weights.push_back((i % 2 ? half : 1) * (j % 2 ? half : 1));
    }
  }
  const std::string sphere = "NurbsPatchSurface { uDimension 9 vDimension 5 uKnot " + circleKnots + " vKnot [ 0 0 0 1 1 2 2 2 ] weight " + listOf(weights) + " controlPoint Coordinate { point " + pointList(points) + " }";
  {
    User user("Shape { geometry DEF G " + sphere + " } }", true);
    SoX3DNurbsPatchSurface * surface = user.get<SoX3DNurbsPatchSurface>("G");
    const Triangles t = getTriangles(surface);
    check(t.points.size() == 3 * (2 * 48 * 24 - 2 * 48), "triangles: " + std::to_string(t.points.size() / 3)); // half of them at the poles have no area
    for (size_t i = 0; i < t.points.size(); i++) {
      check(std::fabs(t.points[i].length() - 1) < 1e-6 && (t.normals[i] - t.points[i]).length() < 2e-3, "sphere " + eventText(t.points[i]) + " " + eventText(t.normals[i]));
      check(triangleNormal(t, i / 3).dot(t.points[i]) > 0.98f, "front");
      check(t.texcoords[i][0] >= 0 && t.texcoords[i][0] <= 1 && std::fabs(t.texcoords[i][1] - (t.points[i][1] == 0 ? 0.5f : t.texcoords[i][1])) < 1e-6, "texture coordinates");
    }
    check(borderOf(t) < 1e-6, "no gaps");
    checkBox(surface, SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "box");
    surface->uTessellation = 10;
    surface->vTessellation = -1;
    check(getTriangles(surface).points.size() == 3 * (2 * 12 * 6 - 2 * 12), "tessellation");
    surface->uTessellation = surface->vTessellation = 2147483647;
    const size_t num = getTriangles(surface).points.size() / 3;
    check(num > 500000 && num < 2100000, "limit: " + std::to_string(num));
    checkFresh(user.scene, "surface");
  }
  {
    // The visible side.
    const auto look = [&](const std::string & view, const std::string & more) {
      return getColor("Viewpoint { position 0 0 " + view + " } NavigationInfo { headlight FALSE } Shape { appearance Appearance { material Material { emissiveColor 0 0 1 diffuseColor 0 0 0 } } geometry NurbsPatchSurface {\n"
                      "uDimension 2 vDimension 2 uOrder 2 vOrder 2 controlPoint Coordinate { point [ -1 -1 0 1 -1 0 -1 1 0 1 1 0 ] } " + more + " } }");
    };
    check(nearColor(look("5", ""), SbVec3f(0, 0, 1)) && nearColor(look("-5 orientation 0 1 0 3.14159265", ""), SbVec3f(0, 0, 0)) &&
          nearColor(look("-5 orientation 0 1 0 3.14159265", "solid FALSE"), SbVec3f(0, 0, 1)), "solid");
  }
  {
    // Compared to the definition, with an edge along u = 1.
    NurbsData data;
    data.uorder = 3;
    data.vorder = 4;
    data.columns = 5;
    data.uknots = { 0, 0, 0, 1, 1, 3, 3, 3 };
    data.vknots = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    for (int i = 0; i < 25; i++) {
      data.points.push_back(SbVec3d(i % 5, i / 5, (i * 7) % 4 - 1.5));
      data.weights.push_back(1 + (i * 5) % 3);
    }
    User user("Shape { geometry DEF G NurbsPatchSurface { uDimension 5 vDimension 5 uOrder 3 vOrder 4 uTessellation 8 vTessellation 6 uKnot " + listOf(data.uknots) + " vKnot " + listOf(data.vknots) +
              " weight " + listOf(data.weights) + " controlPoint CoordinateDouble { point " + pointList(data.points) + " } } }", true);
    const Triangles t = getTriangles(user.get<SoX3DNurbsPatchSurface>("G"));
    check(t.points.size() == 6 * 8 * 6, "number of triangles");
    int edges = 0;
    for (size_t i = 0; i < t.points.size(); i++) {
      const double u = t.texcoords[i][0] * 3.0, v = 3 + t.texcoords[i][1] * 2.0;
      check((t.points[i] - data.get(u, v)).length() < 1e-5, "vertex " + std::to_string(i));
      // The slopes on the side of the triangle.
      const double middle = (t.texcoords[i / 3 * 3][0] + t.texcoords[i / 3 * 3 + 1][0] + t.texcoords[i / 3 * 3 + 2][0]) / 3.0 * 3.0;
      const double du = u < middle ? 1e-3 : -1e-3, dv = v < 4 ? 1e-3 : -1e-3;
      SbVec3f normal = ((data.get(u + du, v) - data.get(u, v)) / float(du)).cross((data.get(u, v + dv) - data.get(u, v)) / float(dv));
      normal.normalize();
      check((normal - t.normals[i]).length() < 0.02f, "normal " + eventText(normal) + " " + eventText(t.normals[i]));
      for (size_t j = 0; j < i; j++) if (t.points[i] == t.points[j] && (t.normals[i] - t.normals[j]).length() > 0.1f) edges++;
    }
    check(edges > 0, "edge");
    check(std::fabs(borderOf(t) - 0) > 1, "border");
  }
  {
    // Closed in both directions.
    std::vector<SbVec3d> torus;
    for (int j = 0; j < 5; j++) for (int i = 0; i < 6; i++) {
      const double a = i % 5 * 2 * M_PI / 5, b = j % 4 * M_PI / 2, r = 3 + std::cos(b);
      torus.push_back(SbVec3d(std::cos(a) * r, std::sin(b), -std::sin(a) * r));
    }
    User user("Shape { geometry DEF G NurbsPatchSurface { uDimension 6 vDimension 5 uClosed TRUE vClosed TRUE vOrder 4 controlPoint Coordinate { point " + pointList(torus) + " } } }", true);
    SoX3DNurbsPatchSurface * surface = user.get<SoX3DNurbsPatchSurface>("G");
    Triangles t = getTriangles(surface);
    check(borderOf(t) < 1e-5, "closed: " + std::to_string(borderOf(t)));
    std::map<std::array<int, 3>, SbVec3f> normals;
    for (size_t i = 0; i < t.points.size(); i++) {
      const std::array<int, 3> key = { { int(std::floor(t.points[i][0] * 1e4 + 0.5)), int(std::floor(t.points[i][1] * 1e4 + 0.5)), int(std::floor(t.points[i][2] * 1e4 + 0.5)) } };
      if (!normals.insert(std::make_pair(key, t.normals[i])).second) check((normals[key] - t.normals[i]).length() < 1e-3f, "smooth");
    }
    surface->vClosed = FALSE;
    check(borderOf(getTriangles(surface)) < 1e-5, "it still meets itself");
  }
  {
    // Changes, and what can not be used.
    User user("Shape { geometry DEF G NurbsPatchSurface { uDimension 3 vDimension 3 controlPoint DEF C Coordinate { point [ 0 0 0 1 0 0 2 0 0 0 1 0 1 1 0 2 1 0 0 2 0 1 2 0 2 2 0 ] } } }", true);
    SoX3DNurbsPatchSurface * surface = user.get<SoX3DNurbsPatchSurface>("G");
    check(std::fabs(areaOf(getTriangles(surface)) - 4) < 1e-4, "flat");
    user.get<SoX3DCoordinate>("C")->point.set1Value(8, SbVec3f(2, 2, 3));
    checkBox(surface, SbVec3f(0, 0, 0), SbVec3f(2, 2, 3), "changed");
    check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
    Messages messages; // the last ones have replaced the handler
    const auto none = [&](const char * wanted) {
      messages.warnings.clear();
      check(getTriangles(surface).points.empty(), std::string("not drawn: ") + wanted);
      check(messages.warnings.find(wanted) != std::string::npos || !*wanted, std::string(wanted) + ": " + messages.warnings);
    };
    surface->uDimension = 4;
    none("only 9 control points");
    surface->uDimension = surface->vDimension = 2147483647;
    none("only 9 control points");
    surface->uDimension = -3;
    surface->vDimension = -3;
    none("");
    surface->uDimension = surface->vDimension = 3;
    surface->vOrder = 4;
    none("only 3 control points");
    surface->vOrder = 1;
    none("is not supported");
    surface->vOrder = -2147483647 - 1;
    surface->vClosed = TRUE;
    none("is not supported");
    surface->vOrder = 3;
    surface->controlPoint = NULL;
    none("");
  }
  {
    // Geographic control points.
    GeoView view("Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } } geometry NurbsPatchSurface { solid FALSE uDimension 2 vDimension 2 uOrder 2 vOrder 2\n"
                 "controlPoint GeoCoordinate { point [ 37.4506 -122.18345 5 37.4506 -122.18335 5 37.4507 -122.18345 5 37.4507 -122.18335 5 ] } } }", "37.45065 -122.1834 30");
    view.user.get<SoX3DGeoViewpoint>("V")->orientation.setValue(SbVec3f(1, 0, 0), -float(M_PI) / 2);
    check(nearColor(view.look(), SbVec3f(1, 0, 0)) && nearColor(view.look(1, 1), SbVec3f(0, 0, 0)), "geographic");
  }
}

void testNurbsTexCoords()
{
  Messages messages;
  const std::string start = "Shape { geometry DEF G NurbsPatchSurface { uDimension 3 vDimension 2 vOrder 2 uKnot [ 0 0 0 5 5 5 ] weight [ 1 2 1 1 2 1 ] controlPoint Coordinate { point [ 0 0 0 1 0 0 2 0 0 0 1 0 1 1 0 2 1 0 ] } texCoord ";
  const auto get = [&](const std::string & node) {
    User user(start + node + " } }", true);
    checkFresh(user.scene, "texture coordinates");
    return getTriangles(user.get<SoX3DNurbsPatchSurface>("G"));
  };
  // With the same weights, a value for each control point is the same as the position.
  Triangles t = get("TextureCoordinate { point [ 0 0 1 0 2 0 0 1 1 1 2 1 ] }");
  for (size_t i = 0; i < t.points.size(); i++) check(std::fabs(t.texcoords[i][0] - t.points[i][0]) < 1e-5 && std::fabs(t.texcoords[i][1] - t.points[i][1]) < 1e-5, "values for the control points");
  // This one has its own weights and knots, which are not in the same range here.
  t = get("NurbsTextureCoordinate { uDimension 2 vDimension 2 uOrder 2 vOrder 2 controlPoint [ 0 0 5 0 0 1 5 1 ] uKnot [ 0 0 2.5 2.5 ] }");
  const Triangles u = get("NULL");
  bool ends = false;
  for (size_t i = 0; i < t.points.size(); i++) {
    check(std::fabs(t.texcoords[i][0] - std::min(5.0f, u.texcoords[i][0] * 10)) < 1e-5 && std::fabs(t.texcoords[i][1] - u.texcoords[i][1]) < 1e-6, "NurbsTextureCoordinate");
    ends = ends || (u.texcoords[i][0] == 1 && t.points[i][0] == 2);
  }
  check(ends, "unit square");
  t = get("NurbsTextureCoordinate { uDimension 2 vDimension 2 uOrder 2 vOrder 2 controlPoint [ 0 0 5 0 0 1 5 1 ] }");
  for (size_t i = 0; i < t.points.size(); i++) check(std::fabs(t.texcoords[i][0] - u.texcoords[i][0] * 5) < 1e-5, "range of the surface");
  // Other nodes.
  t = get("MultiTextureCoordinate { texCoord [ TextureCoordinate { point [ 0 0 1 0 2 0 0 1 1 1 2 1 ] } TextureCoordinateGenerator { } ] }");
  check(!t.points.empty() && std::fabs(t.texcoords[1][0] - t.points[1][0]) < 1e-5, "MultiTextureCoordinate");
  check(!get("TextureCoordinateGenerator { mode \"COORD\" }").points.empty(), "TextureCoordinateGenerator");
  t = get("TextureCoordinate3D { point [ 0 0 0 1 0 0 2 0 0 0 1 0 1 1 0 2 1 0 ] }");
  check(!t.points.empty(), "TextureCoordinate3D");
  t = get("TextureCoordinate4D { point [ 0 0 0 1 1 0 0 1 2 0 0 1 0 1 0 1 1 1 0 1 2 1 0 1 ] }");
  check(!t.points.empty(), "TextureCoordinate4D");
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
  const auto warned = [&](const std::string & node, const char * wanted) {
    User user(start + node + " } }", true);
    Messages expected;
    t = getTriangles(user.get<SoX3DNurbsPatchSurface>("G"));
    check(expected.warnings.find(wanted) != std::string::npos && t.texcoords[2][0] == u.texcoords[2][0], "not enough: " + expected.warnings);
  };
  warned("TextureCoordinate { point [ 0 0 1 0 2 0 0 1 1 1 ] }", "texCoord");
  warned("NurbsTextureCoordinate { uDimension 2 vDimension 3 uOrder 2 vOrder 2 controlPoint [ 0 0 5 0 0 1 5 1 ] }", "only 4 control points");
  // An image on a surface: red on the left and green on the right.
  const auto look = [&](const std::string & more, int x) {
    return getColor("Viewpoint { position 1 0.5 3 } Shape { appearance Appearance { texture PixelTexture { image 2 1 3 0xff0000 0x00ff00 repeatS FALSE repeatT FALSE } }\n"
                    "geometry NurbsPatchSurface { uDimension 2 vDimension 2 uOrder 2 vOrder 2 controlPoint Coordinate { point [ 0 0 0 2 0 0 0 1 0 2 1 0 ] } " + more + " } }", x);
  };
  check(look("", 30)[0] > 0.9f && look("", 70)[1] > 0.9f, "image");
  check(look("texCoord TextureCoordinate { point [ 1 0 0 0 1 1 0 1 ] }", 30)[1] > 0.9f, "the other way");
}

const std::string flatSurface = "uDimension 2 vDimension 2 uOrder 2 vOrder 2 controlPoint Coordinate { point [ -4 -4 0 4 -4 0 -4 4 0 4 4 0 ] } uKnot [ -4 -4 4 4 ] vKnot [ -4 -4 4 4 ] ";

void testNurbsTrimming()
{
  Messages messages;
  const std::string square = "ContourPolyline2D { controlPoint [ -3 -3 3 -3 3 3 -3 3 -3 -3 ] }";
  const auto get = [&](const std::string & contours, const std::string & more = "") {
    User user("Shape { geometry DEF G NurbsTrimmedSurface { " + flatSurface + more + " trimmingContour [ " + contours + " ] } }", true);
    checkFresh(user.scene, "trimmed surface");
    const Triangles t = getTriangles(user.get<SoX3DNurbsTrimmedSurface>("G"));
    for (size_t i = 0; i < t.points.size() / 3; i++) check(triangleNormal(t, i)[2] > 0.99f || (t.points[i * 3 + 1] - t.points[i * 3]).cross(t.points[i * 3 + 2] - t.points[i * 3]).length() < 1e-4f, "front");
    for (size_t i = 0; i < t.points.size(); i++) {
      check(near(t.normals[i], SbVec3f(0, 0, 1)), "normal");
      check(std::fabs(t.texcoords[i][0] * 8 - 4 - t.points[i][0]) < 1e-5, "texture coordinates");
    }
    return t;
  };
  const auto measure = [&](const std::string & what, const std::string & contours, double area, double border, const std::string & more = "", double tolerance = 0.01) {
    const Triangles t = get(contours, more);
    check(std::fabs(areaOf(t) - area) < tolerance && std::fabs(borderOf(t) - border) < tolerance * 2, what + ": " + std::to_string(areaOf(t)) + " " + std::to_string(borderOf(t)));
  };
  const auto contour = [](const std::string & children) { return "Contour2D { children [ " + children + " ] } "; };
  const std::string fine = "tessellation 200", hole = circleCurve(clockwise2, fine), ring = circleCurve(circle2, fine);
  measure("no contours", "", 64, 32);
  measure("empty contour", contour(""), 64, 32);
  measure("square", contour(square), 36, 24);
  measure("circle", contour(ring), M_PI, 2 * M_PI);
  measure("hole", contour(square) + contour(hole), 36 - M_PI, 24 + 2 * M_PI);
  measure("hole first, with many steps", contour(hole) + contour(square), 36 - M_PI, 24 + 2 * M_PI, " uTessellation 37 vTessellation 23");
  measure("island in the hole", contour(square) + contour(circleCurve(scaled(clockwise2, 2, 2), fine)) + contour(ring), 36 - 3 * M_PI, 24 + 6 * M_PI);
  measure("two parts", contour(circleCurve(scaled(circle2, 1, 1, -2, 0), fine)) + contour(circleCurve(scaled(circle2, 1, 1, 2, 1), fine)), 2 * M_PI, 4 * M_PI);
  measure("only a hole", contour(hole), 64 - M_PI, 32 + 2 * M_PI);
  measure("over the border", contour(circleCurve(scaled(circle2, 2, 2, 4, 0), fine)), 2 * M_PI, 4 + 2 * M_PI);
  measure("larger than the surface", contour("ContourPolyline2D { controlPoint [ -9 -9 9 -9 9 9 -9 9 -9 -9 ] }"), 64, 32);
  measure("several curves", contour("ContourPolyline2D { controlPoint [ 0 -2 2 -2 2 2 0 2 ] } NurbsCurve2D { " + fine + " knot [ 0 0 0 1 1 1 ] controlPoint [ 0 2 -2 0 0 -2 ] }"), 8 + 8.0 / 3, 0, "", 100);
  check(std::fabs(areaOf(get(contour("ContourPolyline2D { controlPoint [ 0 -2 2 -2 2 2 0 2 ] } NurbsCurve2D { " + fine + " knot [ 0 0 0 1 1 1 ] controlPoint [ 0 2 -2 0 0 -2 ] }"))) - 8 - 8.0 / 3) < 0.01, "several curves");
  measure("triangle", contour("ContourPolyline2D { controlPoint [ -3 -3 3 0 -2 3.1 -3 -3 ] }"), 0.5 * std::fabs(6 * 6.1 - 1 * 3), std::sqrt(45.0) + std::sqrt(25 + 3.1 * 3.1) + std::sqrt(1 + 6.1 * 6.1), " uTessellation 9 vTessellation 14");
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
  {
    User user("Shape { geometry DEF G NurbsTrimmedSurface { " + flatSurface + " trimmingContour " + contour("ContourPolyline2D { controlPoint [ -3 -3 3 -3 3 3 -3 3 ] }") + " } }", true);
    Messages expected;
    check(std::fabs(areaOf(getTriangles(user.scene)) - 36) < 1e-4 && expected.warnings.find("not closed") != std::string::npos, "open contour: " + expected.warnings);
  }
  // Contours which are not allowed must not do any harm.
  (void) areaOf(get(contour("ContourPolyline2D { controlPoint [ -3 -3 3 3 3 -3 -3 3 -3 -3 ] }")));
  (void) areaOf(get(contour(square) + contour(square) + contour(ring) + contour(circleCurve(scaled(circle2, 1, 1, 0.5, 0)))));
  check(get(contour("ContourPolyline2D { controlPoint [ 5 5 6 5 6 6 5 5 ] }")).points.empty(), "beside the surface");
  {
    // A curved surface has no gaps either.
    User user("Shape { geometry DEF G NurbsTrimmedSurface { uDimension 3 vDimension 3 controlPoint Coordinate { point [ -1 -1 0 0 -1 2 1 -1 0 -1 0 2 0 0 4 1 0 2 -1 1 0 0 1 2 1 1 0 ] }\n"
              "trimmingContour DEF C Contour2D { children " + circleCurve(scaled(circle2, 0.3, 0.3, 0.5, 0.5)) + " } } }", true);
    SoX3DNurbsTrimmedSurface * surface = user.get<SoX3DNurbsTrimmedSurface>("G");
    Triangles t = getTriangles(surface);
    const double border = borderOf(t);
    check(std::fabs(border - 2 * M_PI * 0.6) < 0.01, "border: " + std::to_string(border));
    for (size_t i = 0; i < t.points.size(); i++) check(t.normals[i][2] > 0.1f && std::hypot(t.texcoords[i][0] - 0.5, t.texcoords[i][1] - 0.5) < 0.3001, "inside");
    // The events.
    SoX3DContour2D * contourNode = user.get<SoX3DContour2D>("C");
    surface->removeTrimmingContour.setValue(contourNode);
    check(surface->trimmingContour.getNum() == 0 && std::fabs(borderOf(getTriangles(surface)) - border) > 1, "removed");
    surface->addTrimmingContour.setValue(contourNode);
    surface->addTrimmingContour.setValue(contourNode);
    check(surface->trimmingContour.getNum() == 1 && std::fabs(borderOf(getTriangles(surface)) - border) < 1e-6, "added once");
    SoNode * curve = contourNode->children[0];
    curve->ref();
    contourNode->removeChildren.setValue(curve);
    check(contourNode->children.getNum() == 0 && std::fabs(borderOf(getTriangles(surface)) - border) > 1, "no curve");
    contourNode->addChildren.setValue(curve);
    curve->unref();
    check(contourNode->children.getNum() == 1 && std::fabs(borderOf(getTriangles(surface)) - border) < 1e-6, "curve added: " + std::to_string(contourNode->children.getNum()) + " " + std::to_string(borderOf(getTriangles(surface))) + " " + std::to_string(border));
    static_cast<SoX3DNurbsCurve2D *>(contourNode->children[0])->tessellation = 200;
    check(getTriangles(surface).points.size() != t.points.size(), "a change of the curve");
  }
  const auto look = [&](int x) {
    return getColor("Viewpoint { position 0 0 10 } Shape { appearance Appearance { material Material { diffuseColor 0 0 0 emissiveColor 0 0 1 } } geometry NurbsTrimmedSurface { " + flatSurface +
                    " trimmingContour [ " + contour(square) + contour(hole) + " ] } }", x);
  };
  check(nearColor(look(50), SbVec3f(0, 0, 0)) && nearColor(look(70), SbVec3f(0, 0, 1)) && nearColor(look(95), SbVec3f(0, 0, 0)), "drawn");
}

void testNurbsSweeps()
{
  Messages messages;
  // Seen from above, z goes down, so this path is counterclockwise.
  const std::string circle3 = "NurbsCurve { knot " + circleKnots + " weight " + circleWeights + " controlPoint Coordinate { point [ 3 0 0 3 0 -3 0 0 -3 -3 0 -3 -3 0 0 -3 0 3 0 0 3 3 0 3 3 0 0 ] } }";
  const auto get = [&](const std::string & node) {
    User user("Shape { geometry DEF G " + node + " }", true);
    checkFresh(user.scene, "sweep");
    return getTriangles(user.scene);
  };
  // The part of the normals and triangles which is on the side of a point.
  const auto torus = [&](const Triangles & t, const std::string & what, bool outside, bool closed = true) {
    check(!t.points.empty(), what + ": empty");
    for (size_t i = 0; i < t.points.size(); i++) {
      SbVec3f center(t.points[i][0], 0, t.points[i][2]);
      center.normalize();
      SbVec3f out = t.points[i] - center * 3;
      check(std::fabs(out.length() - 1) < 1e-4, what + ": radius " + std::to_string(out.length()));
      if (!outside) out = -out;
      check((out - t.normals[i]).length() < 0.01f, what + ": normal " + eventText(out) + " " + eventText(t.normals[i]));
      check(triangleNormal(t, i / 3).dot(out) * (outside == t.normals[i].dot(triangleNormal(t, i / 3)) > 0 ? 1 : -1) != 0, what);
    }
    if (closed) check(borderOf(t) < 1e-4, what + ": gaps " + std::to_string(borderOf(t)));
  };
  // A torus. The outside of a closed cross section is the front in both directions.
  for (const std::string & section : { circle2, clockwise2 }) {
    torus(get("NurbsSweptSurface { crossSectionCurve " + circleCurve(section) + " trajectoryCurve " + circle3 + " }"), "swept torus", true);
    torus(get("NurbsSweptSurface { ccw FALSE crossSectionCurve " + circleCurve(section) + " trajectoryCurve " + circle3 + " }"), "ccw FALSE", false);
    for (const bool reverse : { false, true }) {
      const std::string path = circleCurve(scaled(reverse ? circle2 : clockwise2, 3, 3)); // the second coordinate is z
      torus(get("NurbsSwungSurface { profileCurve " + circleCurve(section) + " trajectoryCurve " + path + " }"), "swung torus", true);
      torus(get("NurbsSwungSurface { ccw FALSE profileCurve " + circleCurve(section) + " trajectoryCurve " + path + " }"), "swung, ccw FALSE", false);
    }
  }
  // What is seen from the outside: the front of a cylinder, and only its inside with a clockwise path.
  const auto look = [&](const std::string & geometry) {
    return getColor("Viewpoint { position 0 0 10 } NavigationInfo { headlight FALSE } DirectionalLight { direction 0 0 -1 } Shape { appearance Appearance { material Material { diffuseColor 0 1 0 } } geometry " + geometry + " }")[1];
  };
  const std::string up = "ContourPolyline2D { controlPoint [ 0 -1 0 1 ] }", down = "ContourPolyline2D { controlPoint [ 0 1 0 -1 ] }";
  for (const std::string & profile : { up, down }) {
    const std::string start = "NurbsSwungSurface { profileCurve " + profile + " trajectoryCurve ";
    check(look(start + circleCurve(clockwise2) + " }") > 0.95f, "outside of a cylinder"); // z is down, so it is counterclockwise from above
    // The side which is far from the viewer has its front to the inside.
    check(look(start + circleCurve(circle2) + " }") > 0.95f, "inside of a cylinder");
    User user("Shape { geometry DEF G " + start + circleCurve(clockwise2) + " } }", true), other("Shape { geometry DEF G " + start + circleCurve(circle2) + " } }", true);
    const Triangles a = getTriangles(user.get<SoX3DNurbsSwungSurface>("G")), b = getTriangles(other.get<SoX3DNurbsSwungSurface>("G"));
    for (size_t i = 0; i < a.points.size(); i++) check(a.normals[i].dot(SbVec3f(a.points[i][0], 0, a.points[i][2])) > 0.99f, "facing away from the axis");
    for (size_t i = 0; i < b.points.size(); i++) check(b.normals[i].dot(SbVec3f(b.points[i][0], 0, b.points[i][2])) < -0.99f, "facing the axis");
    checkBox(user.get<SoX3DNurbsSwungSurface>("G"), SbVec3f(-1, -1, -1), SbVec3f(1, 1, 1), "cylinder");
  }
  {
    // A hemisphere, whose pole is on the axis: the profile is at the distance -1 from the path there.
    const Triangles t = get("NurbsSwungSurface { trajectoryCurve " + circleCurve(clockwise2) + " profileCurve NurbsCurve2D { knot [ 0 0 0 1 1 1 ] weight [ 1 0.70710678118654752 1 ] controlPoint [ 0 0 0 1 -1 1 ] } }");
    for (size_t i = 0; i < t.points.size(); i++) check(std::fabs(t.points[i].length() - 1) < 1e-5 && (t.points[i] - t.normals[i]).length() < 0.03f, "hemisphere " + eventText(t.points[i]) + " " + eventText(t.normals[i]));
  }
  {
    // A straight path, and one with an edge, as for an Extrusion.
    const std::string section = "ContourPolyline2D { controlPoint [ 1 1 1 -1 -1 -1 -1 1 1 1 ] }";
    const Triangles t = get("NurbsSweptSurface { crossSectionCurve " + section + " trajectoryCurve NurbsCurve { order 2 controlPoint Coordinate { point [ 0 0 0 0 5 0 ] } } }");
    check(std::fabs(areaOf(t) - 40) < 1e-4 && std::fabs(borderOf(t) - 16) < 1e-4, "box");
    for (size_t i = 0; i < t.points.size(); i++) check(t.normals[i].dot(SbVec3f(t.points[i][0], 0, t.points[i][2])) > 0.99f, "outside of the box");
    User user("Shape { geometry DEF G NurbsSweptSurface { crossSectionCurve " + section + " trajectoryCurve NurbsCurve { order 2 tessellation 1 controlPoint Coordinate { point [ 0 0 0 0 5 0 5 5 0 5 9 3 ] } } } }\n"
              "Shape { geometry DEF E Extrusion { spine [ 0 0 0 0 5 0 5 5 0 5 9 3 ] beginCap FALSE endCap FALSE } }", true);
    std::vector<SbVec3f> a = getTriangles(user.get<SoX3DNurbsSweptSurface>("G")).points, b = getTriangles(user.get<SoX3DExtrusion>("E")).points;
    const auto unique = [](std::vector<SbVec3f> & points) {
      std::vector<SbVec3f> result;
      for (const SbVec3f & point : points) {
        if (std::none_of(result.begin(), result.end(), [&](const SbVec3f & other) { return (point - other).length() < 1e-4f; })) result.push_back(point);
      }
      points = result;
    };
    unique(a);
    unique(b);
    check(a.size() == 16 && b.size() == 16, "number of points: " + std::to_string(a.size()) + " " + std::to_string(b.size()));
    for (const SbVec3f & point : a) check(std::any_of(b.begin(), b.end(), [&](const SbVec3f & other) { return (point - other).length() < 1e-3f; }), "as an Extrusion: " + eventText(point));
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
  {
    // Changes.
    User user("Shape { geometry DEF G NurbsSweptSurface { crossSectionCurve DEF S " + circleCurve(circle2) + " trajectoryCurve DEF T " + circle3 + " } }", true);
    SoX3DNurbsSweptSurface * surface = user.get<SoX3DNurbsSweptSurface>("G");
    const size_t num = getTriangles(surface).points.size();
    user.get<SoX3DNurbsCurve2D>("S")->tessellation = 8;
    user.get<SoX3DNurbsCurve>("T")->tessellation = 12;
    check(num > 6 * 96 && getTriangles(surface).points.size() == 6 * 96, "tessellation of the curves");
    user.get<SoX3DNurbsCurve2D>("S")->tessellation = user.get<SoX3DNurbsCurve>("T")->tessellation = 2147483647;
    Messages expected;
    check(getTriangles(surface).points.empty() && expected.warnings.find("too many points") != std::string::npos, "limit: " + expected.warnings);
    surface->trajectoryCurve = NULL;
    check(getTriangles(surface).points.empty(), "no path");
  }
  {
    CameraView view("Viewpoint { position 0 0 10 } Shape { appearance Appearance { texture PixelTexture { image 1 1 3 0x00ff00 } } geometry NurbsSweptSurface { solid FALSE crossSectionCurve " + up + "\n"
                    "trajectoryCurve NurbsCurve { order 2 controlPoint Coordinate { point [ -3 0 0 3 0 0 ] } } } }");
    (void) view.look(); // it can be seen from the side, this is only for the texture coordinates
    const Triangles t = getTriangles(view.user.scene);
    for (size_t i = 0; i < t.points.size(); i++) check(std::fabs(t.texcoords[i][1] - (t.points[i][0] + 3) / 6) < 1e-5, "texture coordinates");
  }
}

void testNurbsSet()
{
  Messages messages;
  // Two surfaces with a common border, which is along u of the first and against v of the second.
  const std::string scene =
    "Shape { geometry DEF A NurbsPatchSurface { solid FALSE uDimension 3 vDimension 2 vOrder 2 uTessellation 5 vTessellation 3 controlPoint DEF CA Coordinate { point [ 0 0 0 1 2 0 2 0 0 0 0 1 1 2 1 2 0 1 ] } } }\n"
    "Shape { geometry DEF B NurbsPatchSurface { solid FALSE uDimension 2 vDimension 3 uOrder 2 uTessellation 4 vTessellation 9 controlPoint Coordinate { point [ 2 0 -1 2 0 0 1 2 -1 1 2 0 0 0 -1 0 0 0 ] } } }\n";
  const auto border = [](User & user) { return borderOf(getTriangles(user.scene)); };
  User without(scene, true);
  check(border(without) > 9, "gap without the set: " + std::to_string(border(without)));
  User user(scene + "DEF S NurbsSet { geometry [ USE A USE B ] }", true);
  SoX3DNurbsSet * set = user.get<SoX3DNurbsSet>("S");
  SoX3DNurbsPatchSurface * a = user.get<SoX3DNurbsPatchSurface>("A"), * b = user.get<SoX3DNurbsPatchSurface>("B");
  const auto count = [](SoNode * node) { return getTriangles(node).points.size() / 3; };
  // The outer border is what remains: two curves and four sides of the length one.
  const auto together = [&](size_t acount, size_t bcount, const std::string & what) {
    checkFresh(user.scene, "set");
    const double length = linePoints(User("Shape { geometry DEF G NurbsCurve { tessellation 200 controlPoint Coordinate { point [ 0 0 0 1 2 0 2 0 0 ] } } }", true).get<SoX3DNurbsCurve>("G")).empty() ? 0 : 2.9579;
    check(count(a) == acount && count(b) == bcount, what + ": " + std::to_string(count(a)) + " " + std::to_string(count(b)));
    check(std::fabs(border(user) - 4 - 2 * length) < 0.05, what + ": border " + std::to_string(border(user)));
  };
  check(getTriangles(set).points.empty(), "it draws nothing");
  together(2 * 9 * 3, 2 * 9 * 4, "the larger one");
  a->uTessellation = 20;
  together(2 * 20 * 3, 2 * 20 * 4, "after a change");
  set->tessellationScale = 0.5f;
  together(2 * 10 * 2, 2 * 10 * 2, "scale");
  set->tessellationScale = -1.0f;
  together(2 * 20 * 3, 2 * 20 * 4, "invalid scale");
  // Those which are not next to each other are left as they are.
  user.get<SoX3DCoordinate>("CA")->point.set1Value(1, SbVec3f(1, 2.5f, 0));
  check(count(a) == 2 * 20 * 3 && count(b) == 2 * 9 * 4, "another border");
  user.get<SoX3DCoordinate>("CA")->point.set1Value(1, SbVec3f(1, 2, 0));
  together(2 * 20 * 3, 2 * 20 * 4, "the same again");
  // The other surfaces are drawn again when one changes.
  processSensors();
  int touched = 0;
  SoNodeSensor sensor([](void * data, SoSensor *) { ++*static_cast<int *>(data); }, &touched);
  sensor.setPriority(0);
  sensor.attach(b);
  a->uTessellation = 30;
  processSensors();
  check(touched == 1, "notified: " + std::to_string(touched));
  a->solid = TRUE;
  processSensors();
  check(touched == 1, "not without a change");
  set->removeGeometry.setValue(b);
  processSensors();
  check(touched == 2 && set->geometry.getNum() == 1 && count(b) == 2 * 9 * 4 && count(a) == 2 * 30 * 3, "removed");
  set->addGeometry.setValue(b);
  processSensors();
  check(touched == 3 && set->geometry.getNum() == 2 && count(b) == 2 * 30 * 4, "added");
  sensor.detach();
  {
    // In a second set, and one which is destroyed.
    SoX3DNurbsSet * other = new SoX3DNurbsSet;
    other->ref();
    other->geometry.setValue(b);
    other->tessellationScale = 5.0f;
    check(count(b) == 2 * 45 * 20, "the larger one of two sets: " + std::to_string(count(b)));
    SoX3DNurbsSet * copy = static_cast<SoX3DNurbsSet *>(other->copy());
    copy->ref();
    check(copy->geometry[0] != b && count(copy->geometry[0]) == 2 * 45 * 20, "copy");
    copy->unref();
    other->unref();
    check(count(b) == 2 * 30 * 4, "without the second set");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testNurbsInterpolators()
{
  Messages messages;
  const std::string circle3 = "knot " + circleKnots + " weight " + circleWeights + " controlPoint DEF C Coordinate { point [ 1 0 0 1 1 0 0 1 0 -1 1 0 -1 0 0 -1 -1 0 0 -1 0 1 -1 0 1 0 0 ] }";
  {
    User user("DEF P NurbsPositionInterpolator { " + circle3 + " } DEF O NurbsOrientationInterpolator { knot " + circleKnots + " weight " + circleWeights + " controlPoint USE C }", true);
    SoX3DNurbsPositionInterpolator * position = user.get<SoX3DNurbsPositionInterpolator>("P");
    SoX3DNurbsOrientationInterpolator * orientation = user.get<SoX3DNurbsOrientationInterpolator>("O");
    Events events;
    Recorder<SoSFVec3f> recorder(events, position->value_changed, "position");
    // The fraction is compared to the knots, as the standard says.
    for (int i = -4; i <= 40; i++) {
      const float fraction = i / 8.0f, clamped = std::min(std::max(fraction, 0.0f), 4.0f);
      events.text.clear();
      position->set_fraction = fraction;
      orientation->set_fraction = fraction;
      const SbVec3f place = position->value_changed.getValue();
      check(events.text.find("position") != std::string::npos && events.text.find("position") == events.text.rfind("position") && std::fabs(place.length() - 1) < 1e-6, "one event on the circle");
      if (i % 8 == 0) check(near(place, SbVec3f(float(std::cos(clamped * M_PI / 2)), float(std::sin(clamped * M_PI / 2)), 0)), "quarter " + eventText(place));
      SbVec3f direction;
      orientation->value_changed.getValue().multVec(SbVec3f(0, 0, 1), direction);
      check(near(direction, SbVec3f(-place[1], place[0], 0)), "direction " + eventText(direction));
    }
    user.get<SoX3DCoordinate>("C")->point.set1Value(0, SbVec3f(5, 0, 0));
    position->set_fraction = 0.0f;
    check(near(position->value_changed.getValue(), SbVec3f(5, 0, 0)), "after a change of the points");
    position->order = 2;
    position->knot.setNum(0);
    position->weight.setNum(0);
    position->set_fraction = 1.0f;
    check(near(position->value_changed.getValue(), SbVec3f(1, 0, 0)), "uniform knots are from 0 to 1");
    checkFresh(user.scene, "interpolators");
    check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
    Messages messages;
    events.text.clear();
    position->order = 1;
    position->set_fraction = 0.5f;
    check(events.text.empty() && messages.warnings.find("is not supported") != std::string::npos, "no event: " + messages.warnings);
    messages.warnings.clear();
    position->controlPoint = NULL;
    position->set_fraction = 0.25f;
    check(events.text.empty() && messages.warnings.empty(), "no control points");
  }
  {
    // Points at the same place at the end, and only one place.
    User user("DEF O NurbsOrientationInterpolator { order 3 controlPoint DEF C Coordinate { point [ 0 0 0 0 0 0 1 0 0 ] } }", true);
    SoX3DNurbsOrientationInterpolator * orientation = user.get<SoX3DNurbsOrientationInterpolator>("O");
    orientation->set_fraction = 0.0f;
    SbVec3f direction;
    orientation->value_changed.getValue().multVec(SbVec3f(0, 0, 1), direction);
    check(near(direction, SbVec3f(1, 0, 0)), "at the start");
    user.get<SoX3DCoordinate>("C")->point.set1Value(2, SbVec3f(0, 0, 0));
    orientation->set_fraction = 0.5f;
    orientation->value_changed.getValue().multVec(SbVec3f(0, 0, 1), direction);
    check(near(direction, SbVec3f(1, 0, 0)), "no direction");
  }
  {
    User user("DEF N NurbsSurfaceInterpolator { uDimension 3 vDimension 2 vOrder 2 uKnot [ 0 0 0 2 2 2 ] controlPoint DEF C Coordinate { point [ 0 0 0 1 0 2 2 0 0 0 1 0 1 1 2 2 1 0 ] } }\n"
              "Shape { geometry DEF G NurbsPatchSurface { uDimension 3 vDimension 2 vOrder 2 uKnot [ 0 0 0 2 2 2 ] controlPoint USE C uTessellation 8 vTessellation 4 } }\n"
              "DEF T Transform { } ROUTE N.position_changed TO T.translation", true);
    SoX3DNurbsSurfaceInterpolator * interpolator = user.get<SoX3DNurbsSurfaceInterpolator>("N");
    const Triangles t = getTriangles(user.get<SoX3DNurbsPatchSurface>("G"));
    for (size_t i = 0; i < t.points.size(); i++) {
      interpolator->set_fraction.setValue(t.texcoords[i][0] * 2, t.texcoords[i][1]);
      check(near(interpolator->position_changed.getValue(), t.points[i]) && near(interpolator->normal_changed.getValue(), t.normals[i]), "as the surface");
      check(near(user.get<SoX3DTransform>("T")->translation.getValue(), t.points[i]), "route");
    }
    interpolator->set_fraction.setValue(9, -9);
    check(near(interpolator->position_changed.getValue(), SbVec3f(2, 0, 0)), "outside of the range");
    checkFresh(user.scene, "surface interpolator");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}
// ---- end nurbs
// ---- begin hanim
// The matrix of a node in the scene.
SbMatrix matrixTo(SoNode * root, SoNode * node)
{
  SoSearchAction search;
  search.setNode(node);
  search.apply(root);
  check(search.getPath() != NULL, "no path");
  SoGetMatrixAction action(SbViewportRegion(100, 100));
  action.apply(search.getPath());
  const SbMatrix product = action.getMatrix() * action.getInverse();
  check(product.equals(SbMatrix::identity(), 1e-3f), "inverse");
  return action.getMatrix();
}
SbVec3f placed(const SbMatrix & matrix, const SbVec3f & point)
{
  SbVec3f result;
  matrix.multVecMatrix(point, result);
  return result;
}

void testHAnimSkeleton()
{
  Messages messages;
  User user("DEF H HAnimHumanoid { name \"test\" translation 1 0 0 scale 2 2 2 center 0 0 0\n"
            "  skeleton DEF Root HAnimJoint { name \"HumanoidRoot\" center 0 1 0 children [\n"
            "    DEF Knee HAnimJoint { name \"l_knee\" center 0 0.5 0 children DEF Shin HAnimSegment { name \"l_calf\" children [\n"
            "      DEF S Shape { geometry DEF G IndexedFaceSet { coord Coordinate { point [ 0 0 0 0.1 0 0 0 0.1 0 ] } coordIndex [ 0 1 2 -1 ] } }\n"
            "      DEF Tip HAnimSite { name \"l_calf_tip\" translation 0 0.25 0 children DEF M Shape { geometry DEF B Box { size 0.1 0.1 0.1 } } } ] } }\n"
            "    DEF Direct HAnimSite { name \"HumanoidRoot_pt\" } ] }\n"
            "  viewpoints DEF View HAnimSite { name \"test_view\" translation 0 0 5 children DEF V Viewpoint { position 0 0 0 description \"front\" } }\n"
            "  joints [ USE Root USE Knee ] segments USE Shin sites [ USE Tip USE View ] }\n"
            "DEF T Transform { translation 5 0 0 }", true);
  SoX3DHAnimHumanoid * humanoid = user.get<SoX3DHAnimHumanoid>("H");
  SoX3DHAnimJoint * root = user.get<SoX3DHAnimJoint>("Root"), * knee = user.get<SoX3DHAnimJoint>("Knee");
  SoNode * geometry = user.get<SoNode>("G");
  check(messages.warnings.empty(), messages.warnings);
  check(humanoid->getChildren()->getLength() == 2 && humanoid->skeleton.getNum() == 1 && humanoid->joints.getNum() == 2, "children");
  // Each shape is only drawn once, although the segments are in two fields.
  SoSearchAction search;
  search.setNode(user.get<SoNode>("S"));
  search.setInterest(SoSearchAction::ALL);
  search.apply(user.scene);
  check(search.getPaths().getLength() == 1, "one shape");
  check(near(placed(matrixTo(user.scene, geometry), SbVec3f(0.1f, 0, 0)), SbVec3f(1.2f, 0, 0)), "at rest");
  check(near(placed(matrixTo(user.scene, user.get<SoNode>("B")), SbVec3f(0, 0, 0)), SbVec3f(1, 0.5f, 0)), "site");

  // The joints turn around their center.
  const SbBox3f before = [&] {
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(user.root);
    return action.getBoundingBox();
  }();
  knee->rotation.setValue(SbVec3f(1, 0, 0), float(M_PI / 2));
  check(near(placed(matrixTo(user.scene, geometry), SbVec3f(0, 0, 0)), SbVec3f(1, 1, -1)), "knee");
  root->rotation.setValue(SbVec3f(0, 0, 1), float(M_PI));
  check(near(placed(matrixTo(user.scene, geometry), SbVec3f(0, 0, 0)), SbVec3f(1, 3, -1)), "root and knee");
  SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
  boxes.apply(user.root);
  check(!(boxes.getBoundingBox() == before) && std::fabs(boxes.getBoundingBox().getMin()[2] + 1.0f) < 1e-3f, "bounding box");
  // What the callback action finds is the same.
  const Triangles t = getTriangles(user.scene);
  check(t.points.size() == 3 + 36, "triangles");
  // Picking.
  SoRayPickAction pick(SbViewportRegion(100, 100));
  const SbVec3f tip = placed(matrixTo(user.scene, user.get<SoNode>("B")), SbVec3f(0, 0, 0));
  pick.setRay(tip + SbVec3f(0, 0, 9), SbVec3f(0, 0, -1));
  pick.apply(user.root);
  check(pick.getPickedPoint() && pick.getPickedPoint()->getPath()->getTail() == user.get<SoNode>("B") &&
        std::fabs(pick.getPickedPoint()->getPoint()[2] - tip[2] - 0.1f) < 1e-3f, "pick");
  // The viewpoint moves with the humanoid.
  check(near(user.scene->getCamera()->position.getValue(), SbVec3f(1, 0, 10)), "viewpoint");
  humanoid->translation.setValue(3, 0, 0);
  check(near(user.scene->getCamera()->position.getValue(), SbVec3f(3, 0, 10)), "viewpoint moved");

  // Nodes can be added, and only the fields which are for that are drawn.
  SoX3DHAnimJoint * more = new SoX3DHAnimJoint;
  humanoid->joints.addNode(more);
  check(humanoid->getChildren()->getLength() == 2, "joints are not children");
  root->addChildren = more;
  check(root->children.getNum() == 3 && root->children[2] == more, "addChildren");
  root->removeChildren = more;
  check(root->children.getNum() == 2, "removeChildren");
  humanoid->skeleton.set1Value(1, new SoX3DHAnimSite);
  check(humanoid->getChildren()->getLength() == 3, "another in the skeleton");
  humanoid->skeleton.setNum(1);
  root->addChildren.setNum(0);
  root->removeChildren.setNum(0);
  user.get<SoX3DHAnimSite>("View")->children.setNum(0); // the time of the viewpoint is not written
  checkFresh(user.scene, "skeleton");
  checkWritten(user.scene, "skeleton");
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

const std::string skinScene =
  "DEF H HAnimHumanoid { name \"test\" skinCoord DEF C Coordinate { point [ 0 0 0 1 0 0 0 1 0 1 1 0 0 2 0 1 2 0 ] }\n"
  "  skeleton DEF A HAnimJoint { name \"HumanoidRoot\" skinCoordIndex [ 0 1 2 3 ] skinCoordWeight [ 1 1 0.5 0.25 ]\n"
  "    children DEF B HAnimJoint { name \"b\" center 0 1 0 skinCoordIndex [ 2 3 4 5 ] skinCoordWeight [ 0.5 0.75 1 1 ] } }\n"
  "  skin DEF S Shape { geometry DEF G IndexedFaceSet { solid FALSE coord USE C coordIndex [ 0 1 3 2 -1 2 3 5 4 -1 ] MORE } } }\n";

void testHAnimSkin()
{
  Messages messages;
  {
    User user(replaceAll(skinScene, "MORE", ""), true);
    SoX3DHAnimJoint * a = user.get<SoX3DHAnimJoint>("A"), * b = user.get<SoX3DHAnimJoint>("B");
    SoX3DCoordinate * coord = user.get<SoX3DCoordinate>("C");
    SoNode * shape = user.get<SoNode>("S");
    const std::vector<SbVec3f> rest(coord->point.getValues(0), coord->point.getValues(0) + 6);
    const std::vector<SbVec3f> original = getTriangles(shape).points;
    check(original.size() == 12, "triangles");
    // Compares each point with what the weights give.
    const auto compare = [&](const SbMatrix & ma, const SbMatrix & mb, const std::string & what) {
      const float wa[] = { 1, 1, 0.5f, 0.25f, 0, 0 };
      const std::vector<SbVec3f> now = getTriangles(shape).points;
      SbBox3f box;
      for (size_t i = 0; i < now.size(); i++) {
        const int index = int(std::find(rest.begin(), rest.end(), original[i]) - rest.begin());
        const SbVec3f expected = placed(ma, rest[index]) * wa[index] + placed(mb, rest[index]) * (1 - wa[index]);
        check(near(now[i], expected), what + " " + std::to_string(index));
        box.extendBy(now[i]);
      }
      checkBox(user.scene, box.getMin(), box.getMax(), what + " box");
      for (int i = 0; i < 6; i++) check(coord->point[i] == rest[i], what + ": the field changes");
    };
    SbMatrix ma = SbMatrix::identity(), mb = ma;
    compare(ma, mb, "at rest");
    b->rotation.setValue(SbVec3f(1, 0, 0), 1.0f);
    mb.setTransform(SbVec3f(0, 0, 0), b->rotation.getValue(), SbVec3f(1, 1, 1), SbRotation::identity(), SbVec3f(0, 1, 0));
    compare(ma, mb, "b");
    a->translation.setValue(0, 0, 3);
    a->scale.setValue(1, 2, 1);
    ma.setTransform(SbVec3f(0, 0, 3), SbRotation::identity(), SbVec3f(1, 2, 1));
    compare(ma, mb * ma, "a and b");
    // The humanoid's own transformation is not part of it.
    user.get<SoX3DHAnimHumanoid>("H")->translation.setValue(7, 0, 0);
    const std::vector<SbVec3f> moved = getTriangles(shape).points;
    check(std::fabs(placed(matrixTo(user.scene, user.get<SoNode>("G")), moved[0])[0] - moved[0][0] - 7) < 1e-4f, "humanoid moved");
    checkFresh(user.scene, "skin");
    // Generated normals are those of the moved triangles.
    const Triangles t = getTriangles(shape);
    for (size_t i = 0; i < t.points.size(); i += 3) check(triangleNormal(t, i / 3).dot(t.normals[i]) > 0.99f, "normals");

    // Values which can not be used.
    a->skinCoordIndex.set1Value(4, 99);
    a->skinCoordIndex.set1Value(5, -7);
    a->skinCoordIndex.set1Value(6, 5);
    const float many[] = { 1, 1, 0.5f, 0.25f, 1, 1 };
    a->skinCoordWeight.setValues(0, 6, many);
    user.get<SoX3DHAnimHumanoid>("H")->translation.setValue(0, 0, 0);
    compare(ma, mb * ma, "bad indices");
    // At rest again, and without a skeleton.
    b->rotation.setValue(SbRotation::identity());
    a->translation.setValue(0, 0, 0);
    a->scale.setValue(1, 1, 1);
    compare(SbMatrix::identity(), SbMatrix::identity(), "back");
    a->translation.setValue(0, 0, 3);
    user.get<SoX3DHAnimHumanoid>("H")->skeleton.setNum(0);
    compare(SbMatrix::identity(), SbMatrix::identity(), "no skeleton");
  }
  {
    // Everything which depends on the skin gets to know when a joint moves, and nothing else does.
    User user(replaceAll(skinScene, "MORE", "") + "DEF O Shape { geometry DEF P PointSet { coord USE C } }", true);
    SoX3DHAnimJoint * b = user.get<SoX3DHAnimJoint>("B");
    int changes = 0;
    SoNodeSensor sensor([](void * data, SoSensor *) { ++*static_cast<int *>(data); }, &changes);
    sensor.setPriority(0);
    sensor.attach(user.get<SoNode>("P"));
    checkBox(user.get<SoNode>("O"), SbVec3f(0, 0, 0), SbVec3f(1, 2, 0), "points");
    b->translation.setValue(0, 0, 1);
    check(changes >= 1, "points are notified");
    checkBox(user.get<SoNode>("O"), SbVec3f(0, 0, 0), SbVec3f(1, 2, 1), "points moved");
    changes = 0;
    b->name = "other";
    b->translation.setValue(0, 0, 2);
    b->translation.setValue(0, 0, 3);
    check(changes >= 1 && changes <= 2, "notified as few times as possible: " + std::to_string(changes));
    // A node which is not used any more has its own values.
    user.get<SoX3DHAnimHumanoid>("H")->skinCoord = NULL;
    checkBox(user.get<SoNode>("O"), SbVec3f(0, 0, 0), SbVec3f(1, 2, 0), "no skinCoord");
    user.get<SoX3DHAnimHumanoid>("H")->skinCoord = user.get<SoNode>("C");
    checkBox(user.get<SoNode>("O"), SbVec3f(0, 0, 0), SbVec3f(1, 2, 3), "skinCoord again");
    user.scene->removeAllChildren();
    // Copies have their own joints and skin.
    User first(replaceAll(skinScene, "MORE", ""), true);
    first.get<SoX3DHAnimJoint>("B")->translation.setValue(0, 0, 1);
    SoNode * copy = first.get<SoNode>("H")->copy();
    copy->ref();
    checkBox(copy, SbVec3f(0, 0, 0), SbVec3f(1, 2, 1), "copy");
    first.get<SoX3DHAnimJoint>("B")->translation.setValue(0, 0, 5);
    checkBox(copy, SbVec3f(0, 0, 0), SbVec3f(1, 2, 1), "copy has its own");
    checkBox(first.scene, SbVec3f(0, 0, 0), SbVec3f(1, 2, 5), "original");
    copy->unref();
  }
  // Normals, with the same index as the points, with their own, and for faces.
  const char * const normals[] = {
    "normal DEF N Normal { vector [ 0 0 1 0 0 1 0 0 1 0 0 1 0 0 1 0 0 1 ] }",
    "normalIndex [ 1 1 0 0 -1 0 0 2 2 -1 ] normal DEF N Normal { vector [ 0 0 1 0 0 1 0 0 1 ] }",
    "normalPerVertex FALSE normal DEF N Normal { vector [ 0 0 1 0 0 1 ] }"
  };
  for (int i = 0; i < 3; i++) {
    User user(replaceAll(replaceAll(skinScene, "MORE } } }", "MORE } } skinNormal USE N }"), "MORE", normals[i]), true);
    check(messages.warnings.empty(), messages.warnings);
    user.get<SoX3DHAnimJoint>("B")->rotation.setValue(SbVec3f(1, 0, 0), 1.0f);
    const Triangles t = getTriangles(user.get<SoNode>("S"));
    const SbVec3f turned(0, -std::sin(1.0f), std::cos(1.0f));
    const SbVec3f half = [](SbVec3f v) { v.normalize(); return v; }(SbVec3f(0, 0, 1) + turned);
    bool found[3] = { false, false, false };
    for (size_t j = 0; j < t.points.size(); j++) {
      const float height = t.points[j][1];
      if (i == 2) {
        // The first point of a face is what counts.
        const bool upper = j >= 6;
        check(near(t.normals[j], upper ? half : SbVec3f(0, 0, 1)), "normal of face");
      }
      else if (height < 0.5f) check(near(t.normals[j], SbVec3f(0, 0, 1)), "normal at the bottom"), found[0] = true;
      else if (height > 1.1f) check(near(t.normals[j], turned), "normal at the top"), found[1] = true;
      else check(t.normals[j][1] < -0.1f && t.normals[j][1] > turned[1] + 0.05f, "normal between"), found[2] = true;
    }
    check(i == 2 || (found[0] && found[1] && found[2]), "all normals");
    // With a scale the normals are still at right angles.
    user.get<SoX3DHAnimJoint>("B")->rotation.setValue(SbRotation::identity());
    user.get<SoX3DHAnimJoint>("A")->scale.setValue(-1, 3, 2);
    for (const SbVec3f & normal : getTriangles(user.get<SoNode>("S")).normals) check(near(normal, SbVec3f(0, 0, 1)), "scaled");
    checkFresh(user.scene, "skin normals");
    checkWritten(user.scene, "skin normals");
  }
  {
    // A skeleton which contains itself is found out when reading, but not in a scene which is made by a program.
    SoX3DHAnimHumanoid * humanoid = new SoX3DHAnimHumanoid;
    humanoid->ref();
    SoX3DCoordinate * coord = new SoX3DCoordinate;
    coord->point.setValue(1, 2, 3);
    humanoid->skinCoord = coord;
    SoX3DHAnimJoint * joint = new SoX3DHAnimJoint, * child = new SoX3DHAnimJoint;
    joint->children.set1Value(0, child);
    joint->children.set1Value(1, child);
    humanoid->skeleton = joint;
    child->skinCoordIndex = 0;
    child->skinCoordWeight = 1.0f;
    child->translation.setValue(1, 0, 0);
    SoX3DPointSet * points = new SoX3DPointSet;
    points->coord = coord;
    humanoid->skin = points;
    checkBox(humanoid, SbVec3f(2, 2, 3), SbVec3f(2, 2, 3), "the same joint twice moves only once");
    humanoid->unref();
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testHAnimDisplacers()
{
  Messages messages;
  {
    User user(replaceAll(replaceAll(skinScene, "MORE", ""), "center 0 1 0", "center 0 1 0 displacers DEF D HAnimDisplacer { name \"x_action\" coordIndex [ 4 0 77 -1 5 ] displacements [ 0 0 1 0 0 2 9 9 9 9 9 9 ] }"), true);
    SoX3DHAnimDisplacer * displacer = user.get<SoX3DHAnimDisplacer>("D");
    check(displacer->weight.getValue() == 0.0f, "default weight");
    checkBox(user.scene, SbVec3f(0, 0, 0), SbVec3f(1, 2, 0), "no weight");
    displacer->weight = 0.5f;
    checkBox(user.scene, SbVec3f(0, 0, 0), SbVec3f(1, 2, 1), "weight");
    // The displacement turns with the joint.
    user.get<SoX3DHAnimJoint>("B")->rotation.setValue(SbVec3f(0, 1, 0), float(M_PI / 2));
    float least = 0, most = 0;
    for (const SbVec3f & point : getTriangles(user.get<SoNode>("S")).points) {
      least = std::min(least, point[2]);
      most = std::max(most, point[0]);
      if (point == SbVec3f(0, 0, 0)) check(false, "point 0 is moved");
    }
    check(std::fabs(least + 1) < 1e-4f && std::fabs(most - 1) < 1e-4f, "turned");
    checkFresh(user.scene, "displacers");
    checkWritten(user.scene, "displacers");
  }
  {
    User user("DEF H HAnimHumanoid { skeleton HAnimJoint { children DEF G HAnimSegment { coord DEF C Coordinate { point [ 0 0 0 1 0 0 0 1 0 ] }\n"
              "  children Shape { geometry TriangleSet { coord USE C } }\n"
              "  displacers [ DEF D HAnimDisplacer { coordIndex [ 1 2 ] displacements [ 1 0 0 0 1 0 ] weight 1 } DEF E HAnimDisplacer { coordIndex 1 displacements 0 0 4 } ] } } }", true);
    SoX3DHAnimSegment * segment = user.get<SoX3DHAnimSegment>("G");
    checkBox(user.scene, SbVec3f(0, 0, 0), SbVec3f(2, 2, 0), "segment");
    user.get<SoX3DHAnimDisplacer>("E")->weight = 0.25f;
    checkBox(user.scene, SbVec3f(0, 0, 0), SbVec3f(2, 2, 1), "both");
    user.get<SoX3DCoordinate>("C")->point.set1Value(0, SbVec3f(-1, 0, 0));
    checkBox(user.scene, SbVec3f(-1, 0, 0), SbVec3f(2, 2, 1), "other coordinates");
    segment->displacers.deleteValues(1);
    checkBox(user.scene, SbVec3f(-1, 0, 0), SbVec3f(2, 2, 0), "one");
    checkFresh(user.scene, "segment");
    segment->displacers.setNum(0);
    checkBox(user.scene, SbVec3f(-1, 0, 0), SbVec3f(1, 1, 0), "none");
    checkWritten(user.scene, "segment");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

// A particle system with the given fields. Nothing varies unless they say so.
std::string particleScene(const std::string & type, const std::string & more, const std::string & emitter)
{
  return "DEF P ParticleSystem { geometryType \"" + type + "\" " + (more.find("lifetimeVariation") == std::string::npos ? "lifetimeVariation 0 " : "") + more +
    " emitter DEF E " + emitter + " }";
}
double particleTime = 1000;
// Starts the system at a new time, and lets the time pass in steps.
void startParticles() { setTime(particleTime += 100); }
void runParticles(double seconds, int steps = 1)
{
  const double start = particleTime;
  for (int i = 1; i <= steps; i++) setTime(start + seconds * i / steps);
  particleTime = start + seconds;
}
std::vector<SbVec3f> particlePoints(User & user) { return getTriangles(user.get<SoNode>("P")).points; }

void testParticleEmitters()
{
  Messages messages;
  {
    // 40 particles in each second, which go up.
    User user(particleScene("POINT", "", "PointEmitter { speed 2 variation 0 position 1 0 0 }"), true);
    check(particlePoints(user).empty(), "not started");
    startParticles();
    check(particlePoints(user).empty(), "just started");
    runParticles(1.0125, 7);
    std::vector<SbVec3f> points = particlePoints(user);
    check(points.size() == 40, "number: " + std::to_string(points.size()));
    for (size_t i = 0; i < points.size(); i++) check(near(points[i], SbVec3f(1, 2 * (1.0125f - (float(i) + 1) / 40), 0)), "in regular intervals");
    // After a lifetime, there are as many as possible.
    runParticles(20.0, 3);
    points = particlePoints(user);
    check(points.size() >= 199 && points.size() <= 200, "all: " + std::to_string(points.size()));
    float highest = 0;
    for (const SbVec3f & point : points) highest = std::max(highest, point[1]);
    check(highest <= 10 && highest > 9.8f, "lifetime");
    runParticles(0.7, 50);
    check(particlePoints(user).size() >= 198, "stays full");
    // The direction does not have to have the length 1.
    user.get<SoX3DPointEmitter>("E")->direction.setValue(0, 0, -7);
    runParticles(6);
    for (const SbVec3f & point : particlePoints(user)) check(point[0] == 1 && point[1] == 0 && point[2] <= 0 && point[2] >= -10, "other direction");
  }
  {
    // Speed and lifetime with variations, and all directions.
    User user(particleScene("POINT", "maxParticles 20000 particleLifetime 1 lifetimeVariation 0.5", "PointEmitter { speed 10 variation 0.2 direction 0 0 0 }"), true);
    startParticles();
    runParticles(0.4);
    std::vector<SbVec3f> points = particlePoints(user);
    check(points.size() >= 7999 && points.size() <= 8000, "none is gone yet");
    SbVec3f sum(0, 0, 0);
    float farthest = 0;
    int octants[8] = { 0 };
    for (const SbVec3f & point : points) {
      sum += point;
      farthest = std::max(farthest, point.length());
      octants[(point[0] > 0) + 2 * (point[1] > 0) + 4 * (point[2] > 0)]++;
    }
    check(farthest <= 4.8f && farthest > 4.6f && (sum / float(points.size())).length() < 0.1f, "all directions");
    for (const int number : octants) check(number > 800 && number < 1200, "octant: " + std::to_string(number));
    runParticles(10);
    points = particlePoints(user);
    check(points.size() > 18000 && points.size() <= 20000, "steady: " + std::to_string(points.size()));
    // Those which have the longest life got away farthest.
    farthest = 0;
    for (const SbVec3f & point : points) farthest = std::max(farthest, point.length());
    check(farthest > 15 && farthest <= 18, "longest: " + std::to_string(farthest));
  }
  {
    User user(particleScene("POINT", "maxParticles 10000 particleLifetime 1000", "ConeEmitter { speed 1 variation 0 angle 0.5 direction 3 0 0 position 0 1 0 }"), true);
    startParticles();
    runParticles(500);
    const std::vector<SbVec3f> points = particlePoints(user);
    float widest = 0;
    double height = 0;
    for (const SbVec3f & point : points) {
      const SbVec3f way = point - SbVec3f(0, 1, 0);
      if (way.length() < 1) continue;
      const float angle = std::acos(std::min(way[0] / way.length(), 1.0f));
      widest = std::max(widest, angle);
      height += way[0] / way.length() / points.size();
    }
    check(widest < 0.501f && widest > 0.49f, "cone: " + std::to_string(widest));
    check(std::fabs(height - (1 + std::cos(0.5)) / 2) < 0.005, "solid angle: " + std::to_string(height));
  }
  {
    // A line whose second part is three times as long.
    User user(particleScene("POINT", "maxParticles 8000", "PolylineEmitter { speed 0 coord DEF C Coordinate { point [ 0 0 0 1 0 0 1 3 0 9 9 9 ] } coordIndex [ 0 1 2 -1 77 3 ] }"), true);
    startParticles();
    runParticles(5);
    std::vector<SbVec3f> points = particlePoints(user);
    int first = 0;
    for (const SbVec3f & point : points) {
      const bool along = point[1] == 0 && point[0] >= 0 && point[0] <= 1;
      check(point[2] == 0 && (along || (std::fabs(point[0] - 1) < 1e-6f && point[1] >= 0 && point[1] <= 3)), "on the line");
      if (along) first++;
    }
    check(points.size() > 7900 && first > 1800 && first < 2200, "in proportion to the length: " + std::to_string(first));
    user.get<SoX3DPolylineEmitter>("E")->set_coordIndex.setValue(-1);
    runParticles(6);
    points = particlePoints(user);
    check(points.size() > 7900, "still there");
    for (const SbVec3f & point : points) check(point == SbVec3f(0, 0, 0), "at the origin");
  }
  {
    // A surface with normals, seen from both sides or not.
    for (int solid = 0; solid < 2; solid++) {
      User user(particleScene("POINT", "maxParticles 8000", std::string("SurfaceEmitter { speed 0.1 variation 0 surface Sphere { radius 2 solid ") + (solid ? "TRUE" : "FALSE") + " } }"), true);
      startParticles();
      runParticles(5);
      int inside = 0, top = 0;
      const std::vector<SbVec3f> points = particlePoints(user);
      for (const SbVec3f & point : points) {
        check(point.length() > 1.45f && point.length() < 2.51f, "near the surface");
        if (point.length() < 1.9f) inside++;
        if (point[1] > 0) top++;
      }
      check(points.size() > 7900 && top > 3700 && top < 4300, "top: " + std::to_string(top));
      check(solid ? inside == 0 : inside > 2000 && inside < 3800, "sides: " + std::to_string(inside));
    }
    User user(particleScene("POINT", "", "SurfaceEmitter { surface IndexedLineSet { } }"), true);
    startParticles();
    runParticles(5);
    check(particlePoints(user).empty(), "no surface");
  }
  {
    // A volume with the shape of an L, whose corner must stay empty.
    User user(particleScene("POINT", "maxParticles 8000", "VolumeEmitter { speed 0 coord DEF C Coordinate { point [ 0 0 0 2 0 0 2 1 0 1 1 0 1 2 0 0 2 0  0 0 1 2 0 1 2 1 1 1 1 1 1 2 1 0 2 1 ] }\n"
                            "  coordIndex [ 5 4 3 2 1 0 -1 6 7 8 9 10 11 -1 0 1 7 6 -1 1 2 8 7 -1 2 3 9 8 -1 3 4 10 9 -1 4 5 11 10 -1 5 0 6 11 ] }"), true);
    startParticles();
    runParticles(5);
    std::vector<SbVec3f> points = particlePoints(user);
    int parts[4] = { 0 };
    for (const SbVec3f & point : points) {
      check(point[2] >= 0 && point[2] <= 1, "inside");
      parts[(point[0] > 1) + 2 * (point[1] > 1)]++;
    }
    check(points.size() > 7900 && parts[3] == 0, "corner: " + std::to_string(parts[3]));
    for (int i = 0; i < 3; i++) check(parts[i] > 2400 && parts[i] < 2900, "part: " + std::to_string(parts[i]));
    // An open one, and none.
    SoX3DVolumeEmitter * emitter = user.get<SoX3DVolumeEmitter>("E");
    const int32_t open[] = { 0, 1, 7, 6, -1 };
    emitter->coordIndex.setNum(5);
    emitter->coordIndex.setValues(0, 5, open);
    runParticles(6);
    check(particlePoints(user).empty(), "not closed");
    emitter->coord = NULL;
    runParticles(6);
    points = particlePoints(user);
    check(points.size() > 7900 && points[0] == SbVec3f(0, 0, 0), "no coordinates");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testParticlePhysics()
{
  Messages messages;
  const std::string up = "PointEmitter { speed 10 variation 0 mass 2 surfaceArea 0.5 }";
  // Where the one particle of a system is.
  const auto place = [](User & user) {
    const std::vector<SbVec3f> points = particlePoints(user);
    check(points.size() == 1, "one particle: " + std::to_string(points.size()));
    return points[0];
  };
  const std::string one = "maxParticles 1 particleLifetime 100 ";
  const std::string explosion = "ExplosionEmitter { speed 0 mass 2 surfaceArea 0.5 position 0 10 0 }";
  {
    // Free fall does not depend on how often it is computed.
    for (int steps = 1; steps < 200; steps += 66) {
      User user(particleScene("POINT", one + "physics [ DEF F ForcePhysicsModel { force 0 -4 0 } DEF G ForcePhysicsModel { force 6 0 0 enabled FALSE } ]", explosion), true);
      startParticles();
      runParticles(3, steps);
      check((place(user) - SbVec3f(0, 1, 0)).length() < 1e-3f, "fall: " + eventText(place(user)));
      // Two models.
      user.get<SoX3DForcePhysicsModel>("G")->enabled = TRUE;
      user.get<SoX3DForcePhysicsModel>("F")->force.setValue(0, 0, 0);
      runParticles(2, steps);
      check((place(user) - SbVec3f(6, -11, 0)).length() < 2e-3f, "two: " + eventText(place(user)));
    }
    User user(particleScene("POINT", one + "physics [ ForcePhysicsModel { } WindPhysicsModel { direction 1 0 0 speed 10 } ]", "ExplosionEmitter { speed 0 surfaceArea 1 }"), true);
    startParticles();
    runParticles(3);
    check(place(user) == SbVec3f(0, 0, 0), "no mass");
  }
  {
    // Force is 0.64615 * 10 * 10 * 0.5, for a mass of 2.
    User user(particleScene("POINT", one + "physics DEF W WindPhysicsModel { direction 0 0 5 speed 10 gustiness 0 }", explosion), true);
    startParticles();
    runParticles(2, 10);
    check(std::fabs(place(user)[2] - 0.64615f * 100 * 0.5f) < 1e-2f && place(user)[0] == 0 && place(user)[1] == 10, "wind: " + eventText(place(user)));
    SoX3DWindPhysicsModel * wind = user.get<SoX3DWindPhysicsModel>("W");
    // Without a direction, there is none.
    const float before = place(user)[2];
    wind->direction.setValue(0, 0, 0);
    runParticles(1);
    check(std::fabs(place(user)[2] - before - 0.64615f * 100 * 0.5f / 2 * 2) < 1e-2f, "no direction");
  }
  {
    // Turbulence spreads the particles, and gusts are the same for all of them.
    for (int turbulence = 0; turbulence < 2; turbulence++) {
      User user(particleScene("POINT", "maxParticles 1000 particleLifetime 100 physics WindPhysicsModel { direction 1 0 0 speed 3 gustiness 0.5 turbulence " + std::string(turbulence ? "0.25" : "0") + " }", explosion), true);
      startParticles();
      runParticles(1, 5);
      const std::vector<SbVec3f> points = particlePoints(user);
      SbBox3f box;
      for (const SbVec3f & point : points) box.extendBy(point);
      const SbVec3f size = box.getMax() - box.getMin();
      check(points.size() == 1000 && box.getMin()[0] > 0, "wind on all");
      check(turbulence ? size[1] > 0.05f && size[2] > 0.05f : size == SbVec3f(0, 0, 0), "turbulence");
    }
  }
  {
    // A ball on a floor comes back to the same height each time.
    User user(particleScene("POINT", one + "physics [ ForcePhysicsModel { force 0 -20 0 } DEF B BoundedPhysicsModel { geometry DEF G IndexedFaceSet { coord Coordinate { point [ -9 0 9 9 0 9 9 0 -9 -9 0 -9 ] } coordIndex [ 0 1 2 3 ] } } ]",
                            "ExplosionEmitter { speed 0 mass 2 position 0 5 0 }"), true);
    startParticles();
    const auto height = [](double time) {
      // The first time takes one second, and then it is two seconds for each.
      const double phase = std::fabs(time - 2 * std::floor(time / 2 + 0.5));
      return 5 - 5 * phase * phase;
    };
    for (int i = 1; i <= 400; i++) {
      runParticles(0.05);
      const SbVec3f p = place(user);
      check(std::fabs(p[1] - height(i * 0.05)) < 0.05 && p[1] >= 0, "bounce " + std::to_string(i * 0.05) + ": " + std::to_string(p[1]) + ", not " + std::to_string(height(i * 0.05)));
    }
    // It does not matter which side.
    runParticles(1);
    user.get<SoX3DExplosionEmitter>("E")->position.setValue(0, -5, 0);
    SoX3DParticleSystem * system = user.get<SoX3DParticleSystem>("P");
    system->enabled = FALSE;
    static_cast<SoX3DForcePhysicsModel *>(system->physics[0])->force.setValue(0, 20, 0);
    system->enabled = TRUE;
    startParticles();
    runParticles(1.5, 20);
    check(std::fabs(place(user)[1] + height(1.5)) < 0.05, "from below");
    user.get<SoX3DBoundedPhysicsModel>("B")->enabled = FALSE;
    runParticles(2);
    check(place(user)[1] > 0, "no bounds");
  }
  {
    // Particles stay in a closed volume, or outside of it.
    User user(particleScene("POINT", "maxParticles 2000 particleLifetime 50 physics [ BoundedPhysicsModel { geometry Sphere { radius 3 } } BoundedPhysicsModel { geometry Box { size 1 1 1 } } ]",
                            "ExplosionEmitter { speed 4 position 1 0 0 }"), true);
    startParticles();
    float farthest = 0;
    for (int i = 0; i < 40; i++) {
      runParticles(0.5, 4);
      const std::vector<SbVec3f> points = particlePoints(user);
      check(points.size() == 2000, "all are there");
      for (const SbVec3f & p : points) {
        farthest = std::max(farthest, p.length());
        check(std::max(std::fabs(p[0]), std::max(std::fabs(p[1]), std::fabs(p[2]))) > 0.4999f, "outside of the box");
      }
    }
    check(farthest <= 3.0001f && farthest > 2.9f, "inside of the sphere: " + std::to_string(farthest));
  }
  {
    // The bounds can change.
    User user(particleScene("POINT", one + "physics BoundedPhysicsModel { geometry DEF G Box { size 2 2 2 } }", "PointEmitter { speed 0 }") +
              "\nDEF Q ParticleSystem { geometryType \"POINT\" maxParticles 1 particleLifetime 100 lifetimeVariation 0 emitter PointEmitter { speed 1 variation 0 } physics BoundedPhysicsModel { geometry USE G } }", true);
    startParticles();
    runParticles(100.5);
    const Triangles t = getTriangles(user.get<SoNode>("Q"));
    check(t.points.size() == 1 && std::fabs(t.points[0][1] - 0.5f) < 1e-3f, "in the box");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testParticleDrawing()
{
  Messages messages;
  const std::string still = "ExplosionEmitter { speed 0 position 1 2 3 }", one = "maxParticles 1 particleLifetime 10 particleSize 0.4 0.2 ";
  const auto begin = [](User & user, double time = 1) {
    startParticles();
    runParticles(time);
    return getTriangles(user.get<SoNode>("P"));
  };
  for (const char * type : { "QUAD", "TRIANGLE" }) {
    User user(particleScene(type, one, still), true);
    const Triangles t = begin(user);
    check(t.points.size() == 6 && near(t.points[0], SbVec3f(0.8f, 1.9f, 3)) && near(t.points[1], SbVec3f(1.2f, 1.9f, 3)) && near(t.points[2], SbVec3f(1.2f, 2.1f, 3)) &&
          near(t.points[3], t.points[0]) && near(t.points[4], t.points[2]) && near(t.points[5], SbVec3f(0.8f, 2.1f, 3)), "rectangle");
    for (const SbVec3f & normal : t.normals) check(near(normal, SbVec3f(0, 0, 1)), "normal");
    check(near(t.texcoords[0].getValue(), SbVec3f(0, 0, 0)) && t.texcoords[2][0] == 1 && t.texcoords[2][1] == 1 && t.texcoords[5][0] == 0 && t.texcoords[5][1] == 1, "whole texture");
    checkBox(user.scene, SbVec3f(0.8f, 1.9f, 3), SbVec3f(1.2f, 2.1f, 3), "rectangle box");
    // Can be picked from both sides.
    for (int side = -1; side < 2; side += 2) {
      SoRayPickAction pick(SbViewportRegion(100, 100));
      pick.setRay(SbVec3f(1.1f, 2, 3.0f + side), SbVec3f(0, 0, float(-side)));
      pick.apply(user.root);
      check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(1.1f, 2, 3)), "pick");
      check(pick.getPickedPoint()->getPath()->containsNode(user.get<SoNode>("P")), "path");
    }
  }
  {
    // A sprite is turned to the screen.
    User user("Transform { rotation 0 1 0 0.7 scale 2 2 2 children " + particleScene("SPRITE", one, still) + " }", true);
    startParticles();
    runParticles(1);
    const Triangles t = getTriangles(user.root);
    const SbMatrix matrix = matrixTo(user.root, user.get<SoNode>("P"));
    check(t.points.size() == 6, "sprite");
    const SbVec3f right = placed(matrix, t.points[1]) - placed(matrix, t.points[0]), up = placed(matrix, t.points[5]) - placed(matrix, t.points[0]);
    check(near(right, SbVec3f(0.8f, 0, 0)) && near(up, SbVec3f(0, 0.4f, 0)), "parallel to the screen: " + eventText(right));
    SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
    boxes.apply(user.root);
    const SbBox3f box = boxes.getBoundingBox();
    for (const SbVec3f & point : t.points) check(box.intersect(placed(matrix, point)), "in the box");
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setRay(placed(matrix, SbVec3f(1, 2, 3)) + SbVec3f(0, 0, 1), SbVec3f(0, 0, -1));
    pick.apply(user.root);
    check(pick.getPickedPoint() == NULL, "sprites can not be picked");
  }
  {
    User user(particleScene("LINE", "maxParticles 1 particleLifetime 10 particleSize 9 0.5", "ExplosionEmitter { speed 3 variation 0 }"), true);
    const Triangles t = begin(user);
    check(t.lines == 1 && t.points.size() == 2, "line");
    const SbVec3f middle = (t.points[0] + t.points[1]) / 2, way = t.points[1] - t.points[0];
    check(std::fabs(middle.length() - 3) < 1e-4f && std::fabs(way.length() - 0.5f) < 1e-4f && near(way * 6, middle), "along the way");
    checkBox(user.scene, SbVec3f(std::min(t.points[0][0], t.points[1][0]), std::min(t.points[0][1], t.points[1][1]), std::min(t.points[0][2], t.points[1][2])),
             SbVec3f(std::max(t.points[0][0], t.points[1][0]), std::max(t.points[0][1], t.points[1][1]), std::max(t.points[0][2], t.points[1][2])), "line box");
  }
  {
    // Any geometry, which old particles keep.
    User user(particleScene("GEOMETRY", "maxParticles 10 particleLifetime 10 geometry DEF G Box { size 1 1 1 }", "PointEmitter { speed 1 variation 0 direction 1 0 0 }"), true);
    startParticles();
    runParticles(3.5);
    Triangles t = getTriangles(user.scene);
    check(t.points.size() == 3 * 36, "three boxes: " + std::to_string(t.points.size()));
    checkBox(user.scene, SbVec3f(0, -0.5f, -0.5f), SbVec3f(3, 0.5f, 0.5f), "boxes");
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setRay(SbVec3f(1.5f, 0, 9), SbVec3f(0, 0, -1));
    pick.apply(user.root);
    check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(1.5f, 0, 0.5f)), "pick a box");
    check(near(pick.getPickedPoint()->getObjectPoint(), SbVec3f(0, 0, 0.5f)) && pick.getPickedPoint()->getDetail(user.get<SoNode>("G")) != NULL, "detail");
    // The path which was found can be used.
    SoPath * path = pick.getPickedPoint()->getPath()->copy();
    path->ref();
    SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
    boxes.apply(path);
    check(!boxes.getBoundingBox().isEmpty(), "box of the path");
    SoGetPrimitiveCountAction count;
    count.apply(user.root);
    check(count.getTriangleCount() == 36, "count");
    SoX3DParticleSystem * system = user.get<SoX3DParticleSystem>("P");
    system->geometry = new SoX3DTriangleSet;
    runParticles(2);
    check(getTriangles(user.scene).points.size() == 3 * 36, "old ones keep it");
    runParticles(6);
    check(getTriangles(user.scene).points.size() == 2 * 36, "one is gone: " + std::to_string(getTriangles(user.scene).points.size()));
    runParticles(10);
    check(getTriangles(user.scene).points.empty(), "all have the new one");
    path->unref();
    system->geometry = NULL;
    runParticles(3);
    check(getTriangles(user.scene).points.empty(), "no geometry");
  }
  {
    // The size is for new particles.
    User user(particleScene("QUAD", "maxParticles 10 particleLifetime 10 particleSize 1 1", "PointEmitter { speed 0 }"), true);
    startParticles();
    runParticles(1.5);
    user.get<SoX3DParticleSystem>("P")->particleSize.setValue(3, 3);
    runParticles(1);
    const Triangles t = getTriangles(user.scene);
    check(t.points.size() == 12 && t.points[0][0] == -0.5f && t.points[6][0] == -1.5f, "size");
  }
  {
    // Colors, in HSV. The time is in seconds.
    const std::string ramp = one + "colorKey [ 1 3 4 ] colorRamp ColorRGBA { color [ 1 0 0 1 0 1 0 0.5 0 0 1 0.5 1 1 1 1 ] } ";
    User user(particleScene("QUAD", ramp, still), true);
    const SbColor wanted[] = { SbColor(1, 0, 0), SbColor(1, 0, 0), SbColor(1, 1, 0), SbColor(0, 1, 0), SbColor(0, 0, 1), SbColor(0, 0, 1) };
    startParticles();
    for (int i = 0; i < 6; i++) {
      runParticles(i ? 1 : 0.0001);
      const Triangles t = getTriangles(user.scene);
      check(t.colors.size() == 6 && (t.colors[0] - wanted[i]).length() < 0.02f && t.colors[5] == t.colors[0], "color " + std::to_string(i) + ": " + eventText(SbVec3f(t.colors[0])));
    }
    // A material replaces them.
    User other(particleScene("QUAD", ramp + "appearance Appearance { material Material { diffuseColor 0.2 0.4 0.6 } }", still), true);
    check(near(begin(other).colors[0], SbColor(0.2f, 0.4f, 0.6f)), "material");
    User plain(particleScene("QUAD", one, still), true);
    check(near(begin(plain).colors[0], SbColor(1, 1, 1)), "no colors");
  }
  {
    const std::string coords = "texCoordKey [ 0 2 5 ] texCoordRamp TextureCoordinate { point [ 0 0 0.5 0 0.5 0.5 0 0.5  0.5 0 1 0 1 0.5 0.5 0.5 ] } ";
    User user(particleScene("QUAD", one + coords, still), true);
    Triangles t = begin(user, 1.9);
    check(t.texcoords[0][0] == 0 && t.texcoords[2][0] == 0.5f && t.texcoords[2][1] == 0.5f, "first group");
    runParticles(0.2);
    t = getTriangles(user.scene);
    check(t.texcoords[0][0] == 0.5f && t.texcoords[2][0] == 1 && t.texcoords[5][0] == 0.5f && t.texcoords[5][1] == 0.5f, "second group");
    runParticles(5);
    check(getTriangles(user.scene).texcoords[0][0] == 0.5f, "not enough points for the third");
    User lines(particleScene("LINE", one + coords, "ExplosionEmitter { speed 1 }"), true);
    t = begin(lines, 2.5);
    check(t.points[0].length() < t.points[1].length() && t.texcoords[0][0] == 0.5f && t.texcoords[0][1] == 0.5f && t.texcoords[1][0] == 0 && t.texcoords[1][1] == 0.5f, "line");
    User sprite(particleScene("SPRITE", one + coords, still), true);
    t = begin(sprite);
    check(t.texcoords[0][0] == 0 && t.texcoords[2][0] == 1 && t.texcoords[2][1] == 1, "sprites have the whole texture");
  }
  check(messages.warnings.empty(), messages.warnings);
  {
    User user(particleScene("STARS", one, still), true);
    check(begin(user).points.size() == 6 && messages.warnings.find("\"STARS\" is not supported") != std::string::npos, "unknown type");
    messages.warnings.clear();
    runParticles(1);
    check(messages.warnings.empty(), "only one warning");
  }
  {
    SoOffscreenRenderer renderer(SbViewportRegion(100, 100));
    renderer.setComponents(SoOffscreenRenderer::RGB);
    renderer.setBackgroundColor(SbColor(0, 0, 0));
    const auto draw = [&](User & user) {
      startParticles();
      runParticles(1);
      if (!renderer.render(user.root)) throw Skip();
    };
    const std::string big = "maxParticles 1 particleLifetime 10 particleSize 4 4 ", center = "ExplosionEmitter { speed 0 }";
    const std::string red = "colorKey 0 colorRamp Color { color 1 0 0 } ";
    for (const char * type : { "QUAD", "TRIANGLE", "SPRITE" }) {
      User user(particleScene(type, big + red, center));
      draw(user);
      check(near(pixel(renderer, 50, 50), SbVec3f(1, 0, 0)) && near(pixel(renderer, 32, 68), SbVec3f(1, 0, 0)) && near(pixel(renderer, 27, 50), SbVec3f(0, 0, 0)), std::string("draw ") + type);
      // Something in front.
      SoX3DScene * front = readClassic("Transform { translation 0 0 2 children Shape { geometry Box { size 1 1 1 } } }");
      user.scene->addChild(front);
      front->unref();
      if (!renderer.render(user.root)) throw Skip();
      check(near(pixel(renderer, 50, 50), SbVec3f(1, 1, 1)) && near(pixel(renderer, 32, 68), SbVec3f(1, 0, 0)), "depth");
    }
    {
      User user("Transform { rotation 0 1 0 3.14159 children " + particleScene("QUAD", big + red, center) + " }");
      draw(user);
      check(near(pixel(renderer, 50, 50), SbVec3f(1, 0, 0)), "from behind");
    }
    {
      // Different colors for each particle, with geometry.
      User user(particleScene("GEOMETRY", "maxParticles 2 particleLifetime 2 geometry Box { size 1 1 1 } colorKey [ 0 1 1 ] colorRamp Color { color [ 0 1 0 0 1 0 0 0 1 ] } ", "PointEmitter { speed 2 variation 0 direction 1 0 0 }"));
      startParticles();
      runParticles(2.5, 5);
      if (!renderer.render(user.root)) throw Skip();
      check(near(pixel(renderer, 60, 50), SbVec3f(0, 1, 0)) && near(pixel(renderer, 80, 50), SbVec3f(0, 0, 1)), "colors of geometry: " + eventText(pixel(renderer, 60, 50)) + ", " + eventText(pixel(renderer, 80, 50)));
    }
    {
      // Half transparent, two of them at the same place. What is behind is drawn first.
      User user(particleScene("QUAD", "maxParticles 2 particleLifetime 4 lifetimeVariation 0 particleSize 4 4 colorKey [ 0 2 2 ] colorRamp ColorRGBA { color [ 1 0 0 0.5 1 0 0 0.5 0 0 1 0.5 ] } ",
                              "PointEmitter { speed 1 variation 0 direction 0 0 -1 }"));
      startParticles();
      runParticles(4.0 + 1.0 / 64, 9);
      renderer.getGLRenderAction()->setTransparencyType(SoGLRenderAction::SORTED_OBJECT_BLEND);
      if (!renderer.render(user.root)) throw Skip();
      const SbVec3f color = pixel(renderer, 50, 50);
      check((color - SbVec3f(0.5f, 0, 0.25f)).length() < 0.02f, "order: " + eventText(color));
    }
    {
      // The texture is seen as in an image.
      User user(particleScene("QUAD", big + "appearance Appearance { texture PixelTexture { image 2 2 3 0xff0000 0x00ff00 0x0000ff 0xffffff textureProperties TextureProperties { magnificationFilter \"NEAREST_PIXEL\" minificationFilter \"NEAREST_PIXEL\" } } } ", center));
      draw(user);
      check(near(pixel(renderer, 40, 40), SbVec3f(1, 0, 0)) && near(pixel(renderer, 60, 40), SbVec3f(0, 1, 0)) && near(pixel(renderer, 40, 60), SbVec3f(0, 0, 1)) &&
            near(pixel(renderer, 60, 60), SbVec3f(1, 1, 1)), "texture");
    }
    for (const char * type : { "LINE", "POINT" }) {
      User user(particleScene(type, big + red, type[0] == 'L' ? "PointEmitter { speed 0.0001 variation 0 }" : center));
      startParticles();
      runParticles(11);
      if (!renderer.render(user.root)) throw Skip();
      int found = 0;
      for (int x = 0; x < 100; x++) for (int y = 0; y < 100; y++) if (pixel(renderer, x, y)[0] > 0.5f) found++;
      check(type[0] == 'L' ? found >= 35 && found <= 45 : found == 0 || found == 1, std::string("draw ") + type + ": " + std::to_string(found));
    }
  }
}

void testParticleEvents()
{
  Messages messages;
  const auto record = [](void * data, SoSensor * sensor) {
    *static_cast<std::string *>(data) += static_cast<SoSFBool *>(static_cast<SoFieldSensor *>(sensor)->getAttachedField())->getValue() ? 'T' : 'F';
  };
  {
    User user(particleScene("POINT", "", "PointEmitter { speed 1 }"), true);
    SoX3DParticleSystem * system = user.get<SoX3DParticleSystem>("P");
    std::string events;
    SoFieldSensor sensor(record, &events);
    sensor.setPriority(0);
    sensor.attach(&system->isActive);
    check(!system->isActive.getValue(), "not active");
    startParticles();
    runParticles(2);
    check(events == "T" && particlePoints(user).size() == 80, "active: " + events);
    // Without new ones, those which are there go on.
    system->createParticles = FALSE;
    runParticles(2);
    check(particlePoints(user).size() == 80 && particlePoints(user)[0][1] > 2, "no new ones");
    runParticles(4);
    check(particlePoints(user).empty() && events == "T", "still active");
    system->createParticles = TRUE;
    runParticles(1);
    check(particlePoints(user).size() == 40, "new ones again");
    system->enabled = FALSE;
    check(particlePoints(user).empty() && events == "TF", "disabled: " + events);
    runParticles(1);
    check(particlePoints(user).empty() && events == "TF", "stays disabled");
    system->enabled = TRUE;
    startParticles();
    runParticles(1);
    check(events == "TFT" && particlePoints(user).size() == 40, "starts again: " + events);
    system->enabled = TRUE;
    check(events == "TFT" && particlePoints(user).size() == 40, "goes on");
    // Fewer, and other emitters.
    system->maxParticles = 10;
    runParticles(1);
    check(particlePoints(user).size() == 40, "too many already");
    runParticles(20);
    check(particlePoints(user).size() == 10 || particlePoints(user).size() == 9, "fewer");
    SoNode * emitter = system->emitter.getValue();
    emitter->ref();
    system->emitter = NULL;
    runParticles(1);
    check(events == "TFTF" && particlePoints(user).empty(), "no emitter: " + events);
    system->emitter = emitter;
    emitter->unref();
    startParticles();
    check(events == "TFTFT", "emitter: " + events);
    // The clock can be set back.
    setTime(5);
    setTime(5.5);
    particleTime += 1;
    check(events == "TFTFT", "clock");
  }
  {
    // An explosion ends, and can be started again.
    User user("DEF P ParticleSystem { geometryType \"POINT\" maxParticles 500 particleLifetime 2 lifetimeVariation 0.5 emitter ExplosionEmitter { speed 3 variation 0 } }", true);
    SoX3DParticleSystem * system = user.get<SoX3DParticleSystem>("P");
    std::string events;
    SoFieldSensor sensor(record, &events);
    sensor.setPriority(0);
    sensor.attach(&system->isActive);
    system->createParticles = FALSE;
    startParticles();
    runParticles(1);
    check(events == "T" && particlePoints(user).empty(), "waits");
    system->createParticles = TRUE;
    startParticles();
    check(particlePoints(user).size() == 500, "all at once");
    runParticles(0.5);
    for (const SbVec3f & point : particlePoints(user)) check(std::fabs(point.length() - 1.5f) < 1e-3f, "on a sphere");
    runParticles(1.5);
    check(particlePoints(user).size() > 200 && particlePoints(user).size() < 300, "half of them");
    runParticles(1.1);
    check(particlePoints(user).empty() && events == "TF", "over: " + events);
    runParticles(5, 5);
    check(particlePoints(user).empty() && events == "TF", "stays over");
    system->enabled = TRUE;
    startParticles();
    check(particlePoints(user).size() == 500 && events == "TFT", "again: " + events);
    // A copy is on its own.
    SoX3DParticleSystem * copy = static_cast<SoX3DParticleSystem *>(system->copy());
    copy->ref();
    check(!copy->isActive.getValue() && getTriangles(copy).points.empty() && copy->getChildren()->getLength() == 1, "copy");
    startParticles();
    check(copy->isActive.getValue() && getTriangles(copy).points.size() == 500 && particlePoints(user).empty(), "copy starts");
    copy->unref();
  }
  {
    // A route from the system, and it is drawn again when it changes.
    User user("DEF T Transform { children " + particleScene("POINT", "", "PointEmitter { }") + " }\nDEF S Switch { whichChoice 0 }\nDEF L PointLight { on FALSE }\nROUTE P.isActive TO L.on", true);
    startParticles();
    check(user.get<SoX3DPointLight>("L")->on.getValue(), "route");
    int changes = 0;
    SoNodeSensor sensor([](void * data, SoSensor *) { ++*static_cast<int *>(data); }, &changes);
    sensor.setPriority(0);
    sensor.attach(user.root);
    runParticles(1);
    check(changes > 0, "drawn again");
    user.get<SoX3DParticleSystem>("P")->enabled = FALSE;
    check(!user.get<SoX3DPointLight>("L")->on.getValue(), "route when disabled");
    changes = 0;
    runParticles(1, 5);
    check(changes == 0, "nothing to draw");
  }
  {
    // Values which are not useful.
    const char * const fields[] = { "particleLifetime 0", "particleLifetime -3", "maxParticles 0", "maxParticles -5", "particleLifetime 1e-30", "particleLifetime 1e30", "particleSize -1 1", "lifetimeVariation 99",
                                    "colorKey [ 3 2 1 ] colorRamp Color { color [ 1 0 0 0 1 0 ] }", "texCoordKey [ 1 ] texCoordRamp TextureCoordinate { point [ 1 1 ] }", "physics [ ForcePhysicsModel { force 1e38 1e38 1e38 } ]",
                                    "physics [ BoundedPhysicsModel { } WindPhysicsModel { speed 1e30 direction 1 0 0 } ]" };
    for (const char * field : fields) {
      for (const char * emitter : { "PointEmitter { mass 1 surfaceArea 1 speed 1 }", "ExplosionEmitter { mass 1e-20 speed 1e30 variation 5 }", "ConeEmitter { angle -4 variation -1 speed -1 }" }) {
        for (const char * type : { "QUAD", "SPRITE", "LINE", "GEOMETRY" }) {
          User user(particleScene(type, field, emitter), true);
          startParticles();
          runParticles(3, 3);
          runParticles(1e6);
          check(getTriangles(user.scene).points.size() <= 1200, "number");
          SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
          boxes.apply(user.scene);
        }
      }
    }
  }
  {
    // The standard requires 10,000.
    User user(particleScene("QUAD", "maxParticles 10000 particleLifetime 1 physics [ ForcePhysicsModel { } BoundedPhysicsModel { geometry Sphere { } } ]", "PointEmitter { speed 5 mass 1 direction 0 0 0 }"), true);
    startParticles();
    runParticles(2, 30);
    const size_t num = getTriangles(user.scene).points.size() / 6;
    check(num >= 9990 && num <= 10000, "many: " + std::to_string(num));
    user.get<SoX3DParticleSystem>("P")->maxParticles = 2147483647;
    runParticles(1, 5);
    check(getTriangles(user.scene).points.size() / 6 <= 100000, "limit");
  }
  {
    User user(particleScene("LINE", "colorKey [ 0 1 ] colorRamp Color { color [ 1 0 0 0 1 0 ] } physics [ ForcePhysicsModel { force 1 2 3 } WindPhysicsModel { speed 3 } BoundedPhysicsModel { geometry Box { } } ]",
                            "SurfaceEmitter { surface Sphere { } }") +
              "\nParticleSystem { geometryType \"GEOMETRY\" emitter VolumeEmitter { coord Coordinate { point 1 2 3 } coordIndex [ 0 0 0 ] } }", true);
    checkFresh(user.scene, "particles");
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}
// ---- end hanim

// ---- begin physics
// There are 60 frames in a second.
void runBodies(double seconds, int steps = 0) { runParticles(seconds, steps ? steps : SbMax(1, int(seconds * 60 + 0.5))); }

// A body with a sphere, and its collidable node in the scene.
std::string ballBody(const std::string & name, const std::string & fields, const std::string & geometry = "Sphere { }")
{
  return "DEF " + name + " RigidBody { " + fields + " geometry DEF " + name + "Shape CollidableShape { shape Shape { geometry " + geometry + " } } }";
}

void testCollidables()
{
  Messages messages;
  {
    User user("Transform { translation 0 5 0 children DEF C CollidableShape { translation 1 2 3 rotation 0 0 1 1.5707963 shape DEF S Shape { geometry Box { size 4 2 2 } } } }");
    SoX3DCollidableShape * shape = user.get<SoX3DCollidableShape>("C");
    SbVec3f low, high;
    const auto box = [&](SoNode * node) {
      SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
      boxes.apply(node);
      low = boxes.getBoundingBox().getMin();
      high = boxes.getBoundingBox().getMax();
    };
    box(user.scene);
    check(near(low, SbVec3f(0, 5, 2)) && near(high, SbVec3f(2, 9, 4)), "place");
    check(shape->getChildren()->getLength() == 1 && (*shape->getChildren())[0] == shape->shape.getValue(), "child");
    // Drawn from the front, picked, and with its matrix.
    SoRayPickAction pick(SbViewportRegion(100, 100));
    pick.setRay(SbVec3f(1, 8.5f, 20), SbVec3f(0, 0, -1));
    pick.apply(user.scene);
    check(pick.getPickedPoint() && near(pick.getPickedPoint()->getPoint(), SbVec3f(1, 8.5f, 4)), "picked");
    SoSearchAction search;
    search.setNode(shape->shape.getValue());
    search.apply(user.scene);
    check(search.getPath() != NULL, "found");
    SoGetMatrixAction matrix(SbViewportRegion(100, 100));
    matrix.apply(search.getPath());
    SbVec3f moved;
    matrix.getMatrix().multVecMatrix(SbVec3f(1, 0, 0), moved);
    check(near(moved, SbVec3f(1, 8, 3)), "matrix");
    matrix.getInverse().multVecMatrix(moved, moved);
    check(near(moved, SbVec3f(1, 0, 0)), "inverse");
    shape->translation.setValue(0, 0, 0);
    box(user.scene);
    check(near(low, SbVec3f(-1, 3, -1)), "moved");
    // Not enabled is still drawn.
    shape->enabled = FALSE;
    box(user.scene);
    check(near(low, SbVec3f(-1, 3, -1)), "not enabled");
    SoX3DCollidableShape * copy = static_cast<SoX3DCollidableShape *>(shape->copy());
    copy->ref();
    check(copy->getChildren()->getLength() == 1 && (*copy->getChildren())[0] == copy->shape.getValue() && copy->shape.getValue() != shape->shape.getValue(), "copy");
    shape->shape = NULL;
    check(shape->getChildren()->getLength() == 0, "no child");
    box(copy);
    check(near(low, SbVec3f(-1, -2, -1)), "copy has its own");
    copy->unref();
  }
  {
    User user("CollidableOffset { translation 0 1 0 collidable CollidableOffset { translation 2 0 0 rotation 0 0 1 3.14159265 collidable DEF C CollidableShape { translation 1 0 0 shape Shape { geometry Box { } } } } }");
    SoGetBoundingBoxAction boxes(SbViewportRegion(100, 100));
    boxes.apply(user.scene);
    check(near(boxes.getBoundingBox().getCenter(), SbVec3f(1, 1, 0)), "offsets");
    checkFresh(user.scene, "collidables");
  }
  {
    User user("DEF R RigidBodyCollection { bodies [ " + ballBody("A", "mass 2 forces [ 1 2 3 4 5 6 ] massDensityModel Box { }") + ballBody("B", "fixed TRUE inertia 1 0 0 0 2 0 0 0 3") + " ] collider CollisionCollection { "
              "appliedParameters [ \"BOUNCE\" \"SLIP-1\" ] collidables [ USE AShape CollisionSpace { useGeometry TRUE collidables USE BShape } ] } joints [ BallJoint { body1 USE A body2 USE B } "
              "SingleAxisHingeJoint { axis 0 1 0 body1 USE A } DoubleAxisHingeJoint { axis1 1 0 0 axis2 0 1 0 } UniversalJoint { forceOutput [ \"ALL\" ] } MotorJoint { enabledAxes 2 } SliderJoint { sliderForce 3 } ] }\n"
              "CollisionSensor { collider CollisionCollection { } }\nGroup { children USE AShape }");
    checkFresh(user.scene, "bodies");
    check(user.get<SoX3DRigidBodyCollection>("R")->joints.getNum() == 6, "joints");
    SoNode * copy = user.scene->copy();
    copy->ref();
    copy->unref();
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

#ifndef HAVE_X3D_PHYSICS
void testNoPhysics()
{
  // Everything can be read and drawn, but nothing moves, and there is one message.
  Messages messages;
  User user("DEF R RigidBodyCollection { bodies " + ballBody("A", "position 0 3 0") + " }\nCollisionSensor { collider CollisionCollection { collidables USE AShape } }\nDEF R2 RigidBodyCollection { bodies RigidBody { } }");
  startParticles();
  runBodies(2);
  check(user.get<SoX3DRigidBody>("A")->position.getValue() == SbVec3f(0, 3, 0), "does not move");
  check(messages.warnings.find("HAVE_X3D_PHYSICS") != std::string::npos && messages.warnings.find('\n') == messages.warnings.length() - 1, "one message: " + messages.warnings);
}
#else // HAVE_X3D_PHYSICS
bool about(const SbVec3f & value, const SbVec3f & wanted, float error = 0.02f)
{
  return (value - wanted).length() <= error * SbMax(1.0f, wanted.length());
}

SbVec3f bodyPlace(User & user, const char * name) { return user.get<SoX3DRigidBody>(name)->position.getValue(); }

void checkPlace(User & user, const char * name, const SbVec3f & wanted, const std::string & what, float error = 0.02f)
{
  const SbVec3f place = bodyPlace(user, name);
  check(about(place, wanted, error), what + ": " + eventText(place) + " instead of " + eventText(wanted));
}

void testRigidBodies()
{
  Messages messages;
  {
    // Free fall does not depend on the frames. The time for a step can be left over.
    for (int steps : { 5, 60, 77, 400 }) {
      User user("RigidBodyCollection { bodies [ " + ballBody("A", "position 0 10 0") + ballBody("B", "position 0 0 0 useGlobalGravity FALSE linearVelocity 1 2 3") +
                ballBody("C", "useGlobalGravity FALSE mass 2 forces [ 1 0 0 3 0 0 ]") + ballBody("D", "fixed TRUE position 1 1 1 linearVelocity 4 4 4") + " ] }\nGroup { children USE AShape }");
      startParticles();
      runBodies(1, steps);
      checkPlace(user, "A", SbVec3f(0, 10 - 4.9f, 0), "falls");
      checkPlace(user, "B", SbVec3f(1, 2, 3), "no force");
      checkPlace(user, "C", SbVec3f(1, 0, 0), "forces");
      checkPlace(user, "D", SbVec3f(1, 1, 1), "fixed", 0);
      check(about(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue(), SbVec3f(0, -9.8f, 0)), "velocity");
      check(user.get<SoX3DCollidableShape>("AShape")->translation.getValue() == bodyPlace(user, "A"), "geometry");
      check(user.get<SoX3DCollidableShape>("DShape")->translation.getValue() == SbVec3f(1, 1, 1), "geometry of a fixed one");
    }
  }
  {
    // Rotation: the torque is divided by the inertia.
    User user("DEF R RigidBodyCollection { gravity 0 0 0 bodies [ " + ballBody("A", "torques 0 0 2 inertia 1 0 0 0 1 0 0 0 4") + ballBody("B", "torques [ 0 1 0 0 1 0 ] mass 3 massDensityModel Sphere { radius 2 }") +
              ballBody("C", "torques 1 0 0 mass 12 massDensityModel Box { size 1 2 3 }") + ballBody("D", "torques 0 1 0 mass 10 massDensityModel Cone { bottomRadius 1 }") + ballBody("E", "angularVelocity 0 3 0") +
              ballBody("F", "angularVelocity 0 0 1.5707963 centerOfMass 1 0 0") + " ] }");
    startParticles();
    runBodies(1);
    const auto speed = [&user](const char * name) { return user.get<SoX3DRigidBody>(name)->angularVelocity.getValue(); };
    check(about(speed("A"), SbVec3f(0, 0, 0.5f)), "inertia: " + eventText(speed("A")));
    check(about(speed("B"), SbVec3f(0, 2 / 4.8f, 0)), "sphere: " + eventText(speed("B")));
    check(about(speed("C"), SbVec3f(1 / 13.0f, 0, 0), 1e-3f), "box: " + eventText(speed("C")));
    check(about(speed("D"), SbVec3f(0, 1 / 3.0f, 0), 5e-3f), "cone: " + eventText(speed("D")));
    SbVec3f axis;
    float angle;
    user.get<SoX3DRigidBody>("E")->orientation.getValue().getValue(axis, angle);
    check(near(axis, SbVec3f(0, 1, 0)) && std::fabs(angle - 3) < 0.03f, "angle");
    checkPlace(user, "F", SbVec3f(1, -1, 0), "center of mass");
    // Setting the place keeps the velocity.
    SoX3DRigidBody * body = user.get<SoX3DRigidBody>("E");
    body->position.setValue(5, 0, 0);
    body->linearVelocity.setValue(0, 1, 0);
    runBodies(1);
    checkPlace(user, "E", SbVec3f(5, 1, 0), "set");
    check(about(speed("E"), SbVec3f(0, 3, 0)), "still turns");
    // A body which becomes fixed stops, and then goes on with the velocity in the field.
    body->fixed = TRUE;
    runBodies(1);
    checkPlace(user, "E", SbVec3f(5, 1, 0), "becomes fixed");
    body->fixed = FALSE;
    runBodies(1);
    checkPlace(user, "E", SbVec3f(5, 2, 0), "goes on");
    body->enabled = FALSE;
    runBodies(1);
    checkPlace(user, "E", SbVec3f(5, 2, 0), "not enabled");
    body->enabled = TRUE;
    user.get<SoX3DRigidBodyCollection>("R")->enabled = FALSE;
    runBodies(3);
    checkPlace(user, "E", SbVec3f(5, 2, 0), "collection not enabled");
    user.get<SoX3DRigidBodyCollection>("R")->enabled = TRUE;
    startParticles();
    runBodies(1);
    checkPlace(user, "E", SbVec3f(5, 3, 0), "enabled again");
    user.get<SoX3DRigidBodyCollection>("R")->gravity.setValue(2, 0, 0);
    runBodies(1);
    checkPlace(user, "E", SbVec3f(6, 4, 0), "gravity", 0.03f);
  }
  {
    // Damping: exp(-factor / mass * time).
    User user("RigidBodyCollection { gravity 0 0 0 bodies [ " + ballBody("A", "linearVelocity 1 0 0 angularVelocity 0 1 0 autoDamp TRUE linearDampingFactor 1 angularDampingFactor 0.5 mass 2") +
              ballBody("B", "linearVelocity 1 0 0 linearDampingFactor 1") + ballBody("C", "linearVelocity 1 0 0 autoDamp TRUE linearDampingFactor 1 mass 0.0001") + " ] }");
    startParticles();
    runBodies(2);
    check(std::fabs(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue()[0] - std::exp(-1.0f)) < 5e-3f, "damping");
    check(std::fabs(user.get<SoX3DRigidBody>("A")->angularVelocity.getValue()[1] - std::exp(-1.0f)) < 5e-3f, "angular damping");
    check(user.get<SoX3DRigidBody>("B")->linearVelocity.getValue()[0] == 1, "no damping");
    check(std::fabs(user.get<SoX3DRigidBody>("C")->linearVelocity.getValue()[0]) < 1e-3f, "strong damping");
  }
  {
    // A slow one rests after a while, until something changes.
    User user("DEF R RigidBodyCollection { gravity 0 0 0 bodies [ " + ballBody("A", "linearVelocity 0.1 0 0 autoDisable TRUE disableLinearSpeed 0.2 disableTime 1") +
              ballBody("B", "linearVelocity 0.1 0 0") + ballBody("C", "linearVelocity 0.1 0 0 autoDisable TRUE") + " ] }");
    startParticles();
    runBodies(3);
    checkPlace(user, "A", SbVec3f(0.1f, 0, 0), "rests", 2e-3f);
    check(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue() == SbVec3f(0, 0, 0), "speed is 0");
    checkPlace(user, "B", SbVec3f(0.3f, 0, 0), "goes on", 2e-3f);
    checkPlace(user, "C", SbVec3f(0.3f, 0, 0), "no limits", 2e-3f);
    user.get<SoX3DRigidBody>("A")->forces.setValue(SbVec3f(0, 2, 0));
    runBodies(1);
    checkPlace(user, "A", SbVec3f(0.1f, 1, 0), "wakes up");
    SoX3DRigidBodyCollection * collection = user.get<SoX3DRigidBodyCollection>("R");
    collection->disableLinearSpeed = 0.5f;
    collection->autoDisable = TRUE;
    runBodies(1);
    const SbVec3f place = bodyPlace(user, "B");
    runBodies(1);
    check(bodyPlace(user, "B") == place, "limits of the collection");
  }
  {
    // Routes to and from bodies. The events of a frame are used in it, and there is one for each output.
    User user("DEF T Transform { } DEF I PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0 0 8 0 ] }\nRigidBodyCollection { gravity 0 0 0 bodies [ " +
              ballBody("A", "linearVelocity 1 0 0") + ballBody("B", "fixed TRUE") + " ] }\nROUTE A.position TO T.translation\nROUTE I.value_changed TO B.position");
    Events events;
    Recorder<SoSFVec3f> recorder(events, user.get<SoX3DTransform>("T")->translation, "t");
    startParticles();
    events.text = "";
    particleTime += 0.05;
    setTime(particleTime);
    check(events.text.find("t=") == 0 && events.text.find("t=", 1) == std::string::npos, "one event: " + events.text);
    check(user.get<SoX3DTransform>("T")->translation.getValue() == bodyPlace(user, "A"), "route");
    user.get<SoX3DPositionInterpolator>("I")->set_fraction = 0.5f;
    runBodies(0.1);
    check(user.get<SoX3DCollidableShape>("BShape")->translation.getValue() == SbVec3f(0, 4, 0), "moved by a route");
    // A copy is on its own.
    SoNode * copy = user.scene->copy();
    copy->ref();
    startParticles();
    runBodies(1);
    copy->unref();
    runBodies(1);
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

const std::string groundShape = "DEF Ground CollidableShape { translation 0 -0.5 0 shape Shape { geometry Box { size 50 1 50 } } }";

void testContacts()
{
  Messages messages;
  {
    // Something without a body does not move. How high it bounces depends on the square of the factor.
    for (int bounce = 0; bounce < 3; bounce++) {
      for (const char * parameters : { "", "appliedParameters [ ]" }) {
        for (const char * ground : { "Box { size 50 1 50 }", "IndexedFaceSet { coordIndex [ 0 1 2 3 -1 ] coord Coordinate { point [ -25 0.5 25 25 0.5 25 25 0.5 -25 -25 0.5 -25 ] } }" }) {
          User user("RigidBodyCollection { bodies " + ballBody("A", "position 0 6 0") + " collider CollisionCollection { " + parameters + " bounce " + std::to_string(bounce * 0.5) +
                    " collidables [ USE AShape CollidableShape { translation 0 -0.5 0 shape Shape { geometry " + ground + " } } ] } }");
          startParticles();
          runBodies(1.01); // on the ground
          float highest = 0;
          for (int i = 0; i < 60; i++) {
            runBodies(1 / 30.0, 1);
            highest = SbMax(highest, bodyPlace(user, "A")[1] - 1);
          }
          const float wanted = parameters[0] ? 0 : 5 * bounce * bounce * 0.25f;
          check(std::fabs(highest - wanted) < 0.35f && bodyPlace(user, "A")[1] > 0.8f, "bounce " + std::to_string(bounce) + ground + ": " + std::to_string(highest));
        }
      }
    }
  }
  {
    // On a slope of 45 degrees, it only slides if there is not enough friction. A box on a belt is moved by it.
    const char * const parameters[] = { "", "appliedParameters \"FRICTION_COEFFICIENT-2\" frictionCoefficients 2 2", "appliedParameters \"FRICTION_COEFFICIENT_2\" frictionCoefficients 0.2 0.2",
                                        "appliedParameters [ \"FRICTION_COEFFICIENT-2\" \"SPEED-1\" \"SPEED-2\" ] frictionCoefficients 2 2 surfaceSpeed 1 0" };
    float distances[4];
    for (int i = 0; i < 4; i++) {
      const float side = std::sqrt(0.5f);
      User user("RigidBodyCollection { " + std::string(i < 3 ? "gravity 6.93 -6.93 0" : "") + " bodies " + ballBody("A", "position 0 0.5 0 massDensityModel Box { size 1 1 1 }", "Box { size 1 1 1 }") + " collider CollisionCollection { " + parameters[i] +
                " collidables [ USE AShape " + groundShape + " ] } }");
      startParticles();
      runBodies(1);
      distances[i] = SbVec2f(bodyPlace(user, "A")[0], bodyPlace(user, "A")[2]).length();
      check(std::fabs(bodyPlace(user, "A")[1] - 0.5f) < 0.03f && side > 0, "stays on the ground: " + eventText(bodyPlace(user, "A")));
    }
    check(std::fabs(distances[0] - 3.465f) < 0.06f, "no friction: " + std::to_string(distances[0]));
    check(distances[1] < 0.02f, "friction: " + std::to_string(distances[1]));
    check(std::fabs(distances[2] - 0.8f * 3.465f) < 0.1f, "less friction: " + std::to_string(distances[2]));
    check(std::fabs(distances[3] - 1) < 0.15f, "belt: " + std::to_string(distances[3]));
  }
  {
    // Boxes on top of each other stay there. They rest after a while.
    std::string bodies, shapes;
    for (int i = 0; i < 5; i++) {
      bodies += ballBody("B" + std::to_string(i), "massDensityModel Box { size 1 1 1 } position 0 " + std::to_string(i + 0.5) + " 0", "Box { size 1 1 1 }");
      shapes += "USE B" + std::to_string(i) + "Shape ";
    }
    User user("RigidBodyCollection { autoDisable TRUE disableLinearSpeed 0.05 disableAngularSpeed 0.05 disableTime 0.5 contactSurfaceThickness 0.001 bodies [ " + bodies + " ] collider CollisionCollection { "
              "appliedParameters \"FRICTION_COEFFICIENT-2\" frictionCoefficients 1 1 collidables [ " + shapes + groundShape + " ] } }");
    startParticles();
    runBodies(5);
    for (int i = 0; i < 5; i++) checkPlace(user, ("B" + std::to_string(i)).c_str(), SbVec3f(0, i + 0.5f, 0), "stack");
    check(user.get<SoX3DRigidBody>("B4")->linearVelocity.getValue() == SbVec3f(0, 0, 0), "stack rests");
    const SbUniqueId id = user.scene->getNodeId();
    runBodies(1);
    check(user.scene->getNodeId() == id, "no events");
  }
  {
    // A fixed body which is moved takes others with it, and does not go through them.
    User user("RigidBodyCollection { bodies [ " + ballBody("A", "position 0 0.5 0 massDensityModel Box { size 1 1 1 }", "Box { size 1 1 1 }") + ballBody("P", "fixed TRUE position 0 -0.5 0", "Box { size 5 1 5 }") +
              " ] collider CollisionCollection { appliedParameters \"FRICTION_COEFFICIENT-2\" frictionCoefficients 3 3 collidables [ USE AShape USE PShape ] } }");
    startParticles();
    for (int i = 1; i <= 120; i++) {
      user.get<SoX3DRigidBody>("P")->position.setValue(i / 60.0f, i / 60.0f - 0.5f, 0);
      runBodies(1 / 60.0, 1);
    }
    checkPlace(user, "A", SbVec3f(2, 2.5f, 0), "platform", 0.05f);
    checkPlace(user, "P", SbVec3f(2, 1.5f, 0), "exact place", 0);
  }
  {
    // What is used for collisions: the bounding box of the author, that of a space, the offset, and only enabled ones.
    const std::string cone = "CollidableShape { translation 0 -1 0 shape Shape { %s geometry Cone { bottomRadius 1 height 2 } } }";
    const auto rest = [&](const std::string & other, const std::string & body, double seconds = 2) {
      User user("RigidBodyCollection { bodies DEF A RigidBody { position 0.6 0.6 0 angularDampingFactor 100 autoDamp TRUE inertia 1e6 0 0 0 1e6 0 0 0 1e6 geometry " + body + " } collider CollisionCollection { collidables [ USE S " + other + " ] } }");
      startParticles();
      runBodies(seconds);
      return bodyPlace(user, "A")[1];
    };
    const std::string ball = "DEF S CollidableShape { shape Shape { geometry Sphere { radius 0.5 } } }";
    const auto with = [&cone](const std::string & fields) { std::string text = cone; return text.replace(text.find("%s"), 2, fields); };
    check(std::fabs(rest(with("bboxSize 4 2 4"), ball) - 0.5f) < 0.02f, "bounding box");
    check(rest(with(""), ball) < -1, "slides from the cone");
    check(std::fabs(rest("CollisionSpace { collidables " + with("") + " }", ball) - 0.5f) < 0.02f, "space with boxes");
    check(rest("CollisionSpace { useGeometry TRUE collidables " + with("") + " }", ball) < -1, "space with geometry");
    check(rest("CollisionSpace { enabled FALSE collidables " + with("bboxSize 4 2 4") + " }", ball) < -10, "space not enabled");
    check(std::fabs(rest(groundShape, "DEF S CollidableOffset { translation 0 -7 0 collidable CollidableShape { translation 0 -0.5 0 shape Shape { geometry Sphere { radius 0.5 } } } }", 3) - 1) < 0.02f, "offset");
    check(rest(groundShape, "DEF S CollidableShape { enabled FALSE shape Shape { geometry Sphere { } } }") < -10, "not enabled");
    check(rest(groundShape, "DEF S CollidableShape { shape Shape { geometry PointSet { coord Coordinate { point 0 0 0 } } } }") < -10, "points");
    check(rest(groundShape, "DEF S CollidableShape { }") < -10, "no shape");
    check(std::fabs(rest(groundShape, "DEF S CollidableShape { shape Shape { geometry Cylinder { radius 0.2 height 1.4 } } }") - 0.7f) < 0.02f, "cylinder");
    check(std::fabs(rest(groundShape, "DEF S CollidableShape { shape Shape { geometry IndexedFaceSet { coordIndex [ 0 2 1 -1 0 1 3 -1 1 2 3 -1 2 0 3 ] coord Coordinate { point [ -1 0 1 1 0 1 0 0 -1 0 1 0 ] } } } }")) < 0.05f, "triangles");
  }
  {
    // Contacts from outside are used for one frame.
    User user("DEF R RigidBodyCollection { bodies " + ballBody("A", "linearVelocity 0 -3 0 useGlobalGravity FALSE") + " }");
    startParticles();
    SoX3DContact * contact = new SoX3DContact;
    contact->ref();
    contact->body2 = user.get<SoX3DRigidBody>("A");
    contact->bounce = 0.5f;
    contact->position.setValue(0, -1, 0);
    contact->depth = 0.01f;
    user.get<SoX3DRigidBodyCollection>("R")->set_contacts = contact;
    runBodies(0.1, 10);
    check(about(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue(), SbVec3f(0, 1.5f, 0), 0.05f), "contact: " + eventText(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue()));
    user.get<SoX3DRigidBody>("A")->linearVelocity.setValue(0, -3, 0);
    runBodies(0.1, 10);
    check(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue() == SbVec3f(0, -3, 0), "only once: " + eventText(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue()));
    // The normal is from the first body to the second one.
    contact->body1 = contact->body2.getValue();
    contact->body2 = NULL;
    user.get<SoX3DRigidBodyCollection>("R")->set_contacts = contact;
    runBodies(0.1, 10);
    check(user.get<SoX3DRigidBody>("A")->linearVelocity.getValue()[1] <= -2.99f, "normal");
    contact->unref();
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testCollisionSensor()
{
  Messages messages;
  {
    User user("DEF S CollisionSensor { collider DEF C CollisionCollection { bounce 0.25 collidables [ DEF X CollidableShape { translation 0 0.9 0 shape Shape { geometry Sphere { } } } DEF Y CollidableShape { translation 9 0 0 shape Shape { geometry Sphere { } } } " + groundShape + " ] } }");
    SoX3DCollisionSensor * sensor = user.get<SoX3DCollisionSensor>("S");
    Events events;
    Recorder<SoSFBool> recorder(events, sensor->isActive, "a");
    startParticles();
    // The second one touches it exactly at its center.
    user.get<SoX3DCollidableShape>("Y")->translation.setValue(9, 5, 0);
    runBodies(0.1, 1);
    check(sensor->isActive.getValue() && events.text == "a=TRUE" && sensor->contacts.getNum() == 1 && sensor->intersections.getNum() == 2, "active: " + events.text);
    const SoX3DContact * contact = static_cast<SoX3DContact *>(sensor->contacts[0]);
    check(contact->isOfType(SoX3DContact::getClassTypeId()) && contact->geometry1.getValue() == user.get<SoNode>("X") && contact->geometry2.getValue() == user.get<SoNode>("Ground"), "geometry");
    check(contact->body1.getValue() == NULL && contact->body2.getValue() == NULL && contact->bounce.getValue() == 0.25f, "values");
    check(near(contact->contactNormal.getValue(), SbVec3f(0, -1, 0)) && std::fabs(contact->depth.getValue() - 0.1f) < 1e-3f, "normal: " + eventText(contact->contactNormal.getValue()));
    check(std::fabs(contact->position.getValue()[0]) < 1e-3f && std::fabs(contact->position.getValue()[1]) < 0.11f, "position");
    check(std::fabs(contact->frictionDirection.getValue().dot(contact->contactNormal.getValue())) < 1e-5f, "direction");
    // Each frame has an event, with the nodes of the one before if they are not used.
    int changes = 0;
    SoFieldSensor counter([](void * data, SoSensor *) { ++*static_cast<int *>(data); }, &changes);
    counter.setPriority(0);
    counter.attach(&sensor->contacts);
    SoNode * kept = sensor->contacts[0];
    runBodies(1, 5);
    check(changes >= 5 && events.text == "a=TRUE", "each frame: " + std::to_string(changes));
    check(sensor->contacts[0] == kept, "used again");
    kept->ref();
    runBodies(1, 1);
    check(sensor->contacts[0] != kept, "not used again");
    kept->unref();
    user.get<SoX3DCollidableShape>("X")->translation.setValue(0, 3, 0);
    runBodies(0.1, 1);
    check(events.text == "a=TRUE a=FALSE" && sensor->contacts.getNum() == 0 && sensor->intersections.getNum() == 0, "not active: " + events.text);
    changes = 0;
    runBodies(1, 5);
    check(changes == 0, "nothing");
    user.get<SoX3DCollidableShape>("X")->translation.setValue(0, 0.5f, 0);
    runBodies(0.1, 1);
    user.get<SoX3DCollisionCollection>("C")->enabled = FALSE;
    runBodies(0.1, 1);
    check(events.text == "a=TRUE a=FALSE a=TRUE a=FALSE", "collection not enabled: " + events.text);
    user.get<SoX3DCollisionCollection>("C")->enabled = TRUE;
    runBodies(0.1, 1);
    sensor->enabled = FALSE;
    runBodies(0.1, 1);
    check(events.text == "a=TRUE a=FALSE a=TRUE a=FALSE a=TRUE a=FALSE", "not enabled: " + events.text);
  }
  {
    // Bodies, and the contacts are sent back to them. Those which are connected are not reported.
    for (int joint = 0; joint < 2; joint++) {
      User user("DEF R RigidBodyCollection { bodies [ " + ballBody("A", "position 0 6 0") + ballBody("B", "position 1.9 6 0 useGlobalGravity FALSE") + " ] " +
                (joint ? "joints SliderJoint { axis 0 1 0 body1 USE A body2 USE B minSeparation 1 maxSeparation 0 }" : "") +
                " }\nDEF S CollisionSensor { collider CollisionCollection { bounce 1 collidables [ USE AShape USE BShape " + groundShape + " ] } }\nROUTE S.contacts TO R.set_contacts");
      SoX3DCollisionSensor * sensor = user.get<SoX3DCollisionSensor>("S");
      startParticles();
      runBodies(0.1, 1);
      check(sensor->isActive.getValue() == !joint, "connected");
      if (joint) continue;
      const SoX3DContact * contact = static_cast<SoX3DContact *>(sensor->contacts[0]);
      check(contact->body1.getValue() == user.get<SoNode>("A") && contact->body2.getValue() == user.get<SoNode>("B"), "bodies");
      user.get<SoX3DRigidBody>("B")->enabled = FALSE;
      user.get<SoX3DRigidBody>("B")->position.setValue(20, 0, 0);
      user.get<SoX3DRigidBody>("A")->position.setValue(0, 6, 0);
      user.get<SoX3DRigidBody>("A")->linearVelocity.setValue(0, 0, 0);
      user.get<SoX3DRigidBody>("A")->angularVelocity.setValue(0, 0, 0);
      float lowest = 9;
      for (int i = 0; i < 122; i++) {
        runBodies(1 / 60.0, 1);
        lowest = SbMin(lowest, bodyPlace(user, "A")[1]);
      }
      checkPlace(user, "A", SbVec3f(bodyPlace(user, "A")[0], 6, 0), "comes back", 0.1f);
      check(lowest > 0.7f && lowest < 1.1f, "touches the ground");
    }
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testJoints()
{
  Messages messages;
  const auto scene = [](const std::string & fields1, const std::string & fields2, const std::string & joint, const std::string & gravity = "0 0 0") {
    return "DEF R RigidBodyCollection { gravity " + gravity + " bodies [ " + ballBody("A", fields1) + ballBody("B", fields2) + " ] joints DEF J " + joint + " }";
  };
  {
    // A pendulum: the distance does not change.
    User user(scene("position 2 0 0", "fixed TRUE", "BallJoint { body1 USE A body2 USE B anchorPoint 0 0 0 forceOutput \"ALL\" }", "0 -9.8 0"));
    startParticles();
    bool low = false;
    for (int i = 0; i < 300; i++) {
      runBodies(1 / 60.0, 1);
      const SbVec3f place = bodyPlace(user, "A");
      check(std::fabs(place.length() - 2) < 0.02f && std::fabs(place[2]) < 1e-3f, "distance: " + eventText(place));
      if (place[1] < -1.9f) low = true;
    }
    check(low, "swings");
    const SoX3DBallJoint * joint = user.get<SoX3DBallJoint>("J");
    check(about(joint->body1AnchorPoint.getValue(), SbVec3f(0, 0, 0)) && about(joint->body2AnchorPoint.getValue(), SbVec3f(0, 0, 0)), "anchor");
    // Without the joint, it falls.
    user.get<SoX3DRigidBodyCollection>("R")->joints.setNum(0);
    runBodies(2);
    check(bodyPlace(user, "A").length() > 5, "removed");
  }
  {
    // One body, and the world.
    for (int second = 0; second < 2; second++) {
      User user(scene("position 2 0 0", "position 9 9 9", std::string("BallJoint { ") + (second ? "body2" : "body1") + " USE A }", "0 -9.8 0"));
      startParticles();
      runBodies(3.3);
      check(std::fabs(bodyPlace(user, "A").length() - 2) < 0.02f, "world");
      check(user.get<SoX3DBallJoint>("J")->body1AnchorPoint.getValue() == SbVec3f(0, 0, 0), "no output");
    }
  }
  {
    // A hinge: angle and speed, and the limits.
    User user(scene("angularVelocity 0 0 0.5", "fixed TRUE", "SingleAxisHingeJoint { body1 USE A body2 USE B axis 0 0 3 forceOutput [ \"angle\" \"angleRate\" ] maxAngle 1 }"));
    startParticles();
    const SoX3DSingleAxisHingeJoint * joint = user.get<SoX3DSingleAxisHingeJoint>("J");
    runBodies(1);
    check(std::fabs(joint->angle.getValue() - 0.5f) < 0.01f && std::fabs(joint->angleRate.getValue() - 0.5f) < 0.01f, "angle: " + std::to_string(joint->angle.getValue()));
    runBodies(3);
    check(std::fabs(joint->angle.getValue() - 1) < 0.02f && std::fabs(joint->angleRate.getValue()) < 0.01f, "limit: " + std::to_string(joint->angle.getValue()));
    user.get<SoX3DRigidBody>("A")->angularVelocity.setValue(0, 0, -1);
    user.get<SoX3DRigidBody>("A")->torques.setValue(SbVec3f(3, 0, 0));
    runBodies(1);
    check(std::fabs(joint->angle.getValue()) < 0.03f, "back: " + std::to_string(joint->angle.getValue()));
    SbVec3f axis;
    user.get<SoX3DRigidBody>("A")->orientation.getValue().multVec(SbVec3f(0, 0, 1), axis);
    check(about(axis, SbVec3f(0, 0, 1)), "only one axis");
  }
  {
    // A slider: a positive force moves the bodies apart, for any order and axis.
    for (int i = 0; i < 4; i++) {
      User user(scene(i & 1 ? "position 3 0 0" : "position -3 0 0", "fixed TRUE", std::string("SliderJoint { body1 USE A body2 USE B sliderForce 2 axis ") + (i & 2 ? "1" : "-1") + " 0 0 maxSeparation 5 forceOutput \"ALL\" }", "0 -9.8 0"));
      startParticles();
      runBodies(1);
      const SoX3DSliderJoint * joint = user.get<SoX3DSliderJoint>("J");
      checkPlace(user, "A", SbVec3f(i & 1 ? 4.0f : -4.0f, 0, 0), "slider");
      check(std::fabs(joint->separation.getValue() - 1) < 0.02f && std::fabs(joint->separationRate.getValue() - 2) < 0.03f, "separation: " + std::to_string(joint->separation.getValue()));
      runBodies(3);
      checkPlace(user, "A", SbVec3f(i & 1 ? 8.0f : -8.0f, 0, 0), "largest separation");
      user.get<SoX3DSliderJoint>("J")->sliderForce = -20;
      runBodies(3);
      checkPlace(user, "A", SbVec3f(i & 1 ? 3.0f : -3.0f, 0, 0), "smallest separation");
      user.get<SoX3DSliderJoint>("J")->minSeparation = 9;
      runBodies(1);
      check(joint->separation.getValue() < -5, "no limits");
    }
  }
  {
    // The axes of a wheel: a motor for each.
    User user(scene("fixed TRUE", "position 1 0 0 massDensityModel Sphere { }", "DoubleAxisHingeJoint { body1 USE A body2 USE B anchorPoint 1 0 0 axis1 0 1 0 axis2 0 0 1 desiredAngularVelocity2 2 maxTorque2 50 forceOutput \"ALL\" }"));
    startParticles();
    runBodies(1);
    SoX3DDoubleAxisHingeJoint * joint = user.get<SoX3DDoubleAxisHingeJoint>("J");
    check(std::fabs(std::fabs(joint->hinge2AngleRate.getValue()) - 2) < 0.02f && std::fabs(joint->hinge1Angle.getValue()) < 0.01f, "motor 2: " + std::to_string(joint->hinge2AngleRate.getValue()));
    check(about(joint->body1Axis.getValue(), SbVec3f(0, 1, 0)) && about(joint->body2Axis.getValue(), SbVec3f(0, 0, 1)), "axes");
    checkPlace(user, "B", SbVec3f(1, 0, 0), "place of the wheel");
    joint->desiredAngularVelocity1 = 1;
    joint->maxTorque1 = 50;
    joint->maxAngle1 = 0.5f;
    joint->minAngle1 = -0.5f;
    joint->desiredAngularVelocity2 = 0;
    runBodies(2);
    check(std::fabs(std::fabs(joint->hinge1Angle.getValue()) - 0.5f) < 0.03f, "limit of the first axis: " + std::to_string(joint->hinge1Angle.getValue()));
    check(std::fabs(joint->body2Axis.getValue()[1]) < 0.01f && std::fabs(joint->body2Axis.getValue()[0]) > 0.4f, "second axis is turned");
  }
  {
    // The rotation of the first one about its axis is that of the second one.
    User user(scene("angularVelocity 1 0 0 massDensityModel Sphere { }", "position 4 0 0 angularVelocity 0 0 0 massDensityModel Sphere { }", "UniversalJoint { body1 USE A body2 USE B anchorPoint 2 0 0 axis1 0 1 0 axis2 0 0 1 forceOutput [ \"body1Axis\" \"body2Axis\" ] }"));
    startParticles();
    runBodies(2);
    check(about(user.get<SoX3DRigidBody>("B")->angularVelocity.getValue(), SbVec3f(0.5f, 0, 0), 0.05f), "shaft: " + eventText(user.get<SoX3DRigidBody>("B")->angularVelocity.getValue()));
    const SoX3DUniversalJoint * joint = user.get<SoX3DUniversalJoint>("J");
    check(std::fabs(joint->body1Axis.getValue().dot(joint->body2Axis.getValue())) < 0.01f && joint->body1Axis.getValue().length() > 0.99f, "perpendicular");
    check(joint->body1AnchorPoint.getValue() == SbVec3f(0, 0, 0), "not wanted");
  }
  {
    // A motor turns the bodies in opposite directions.
    for (int automatic = 0; automatic < 2; automatic++) {
      User user(scene("", "position 5 0 0", "MotorJoint { body1 USE A body2 USE B motor1Axis 0 0 2 axis1Torque 0.5 motor2Axis 0 0 1 axis2Torque 0.25 axis1Angle 0.75 forceOutput [ \"motor1Angle\" \"motor1AngleRate\" ] autoCalc " + std::string(automatic ? "TRUE" : "FALSE") + " }"));
      startParticles();
      runBodies(1);
      const float speed = automatic ? 0.75f : 0.5f;
      check(about(user.get<SoX3DRigidBody>("A")->angularVelocity.getValue(), SbVec3f(0, 0, speed)) && about(user.get<SoX3DRigidBody>("B")->angularVelocity.getValue(), SbVec3f(0, 0, -speed)), "motor");
      const SoX3DMotorJoint * joint = user.get<SoX3DMotorJoint>("J");
      check(std::fabs(joint->motor1AngleRate.getValue() - 2 * speed) < 0.03f && std::fabs(joint->motor1Angle.getValue() - 0.75f) < 0.03f, "motor angle: " + std::to_string(joint->motor1Angle.getValue()));
      checkPlace(user, "B", SbVec3f(5, 0, 0), "not connected", 0);
      user.get<SoX3DMotorJoint>("J")->enabledAxes = 0;
      runBodies(1);
      check(automatic || about(user.get<SoX3DRigidBody>("A")->angularVelocity.getValue(), SbVec3f(0, 0, speed)), "no axes");
    }
  }
  {
    // A long chain, exact or not.
    for (int exact = 0; exact < 2; exact++) {
      std::string bodies, joints;
      for (int i = 0; i < 20; i++) {
        const std::string name = "C" + std::to_string(i);
        bodies += ballBody(name, "massDensityModel Sphere { radius 0.5 } position " + std::to_string(i + 1) + " 0 0", "Sphere { radius 0.5 }");
        joints += "BallJoint { anchorPoint " + std::to_string(i + 0.5) + " 0 0 body1 USE " + name + (i ? " body2 USE C" + std::to_string(i - 1) : "") + " } ";
      }
      User user("RigidBodyCollection { iterations 50 preferAccuracy " + std::string(exact ? "TRUE" : "FALSE") + " bodies [ " + bodies + " ] joints [ " + joints + " ] }");
      startParticles();
      runBodies(3);
      for (int i = 1; i < 20; i++) {
        const float distance = (bodyPlace(user, ("C" + std::to_string(i)).c_str()) - bodyPlace(user, ("C" + std::to_string(i - 1)).c_str())).length();
        check(distance < (exact ? 1.02f : 1.2f), "chain: " + std::to_string(distance));
      }
      check(bodyPlace(user, "C19")[1] < -5, "chain falls");
    }
  }
  check(messages.warnings.empty() && messages.errors.empty(), messages.warnings);
}

void testPhysicsErrors()
{
  Messages messages;
  {
    // Values which are not useful must not stop the program.
    const char * const bodies[] = { "mass 0", "mass -1", "mass 1e38", "inertia 0 0 0 0 0 0 0 0 0", "inertia -1 2 3 4 5 6 7 8 9", "inertia 1 9 0 9 1 0 0 0 1", "massDensityModel Box { size 0 0 0 }", "massDensityModel Sphere { radius -1 }", "massDensityModel Cone { bottomRadius 0 height 0 }",
                                    "position 1e38 1e38 1e38", "linearVelocity 1e38 0 0", "angularVelocity 0 1e38 1e10", "forces 1e38 1e38 1e38", "torques [ 1e38 0 0 1e38 0 0 ]", "centerOfMass 1e30 0 0", "orientation 0 0 0 0", "useFiniteRotation TRUE",
                                    "useFiniteRotation TRUE finiteRotationAxis 1e20 0 1 angularVelocity 100 1000 3", "autoDamp TRUE linearDampingFactor 1e30 angularDampingFactor -4", "autoDisable TRUE disableTime -1 disableLinearSpeed 1e30" };
    const char * const collections[] = { "", "errorCorrection -3 constantForceMix 0", "errorCorrection 9 constantForceMix 1e30 iterations -5", "gravity 1e38 0 1e38", "maxCorrectionSpeed 0 contactSurfaceThickness 1e30", "preferAccuracy TRUE constantForceMix 0 iterations 0" };
    for (const char * body : bodies) {
      for (const char * collection : collections) {
        User user("DEF R RigidBodyCollection { " + std::string(collection) + " bodies [ " + ballBody("A", body) + ballBody("B", "position 1 0.1 0", "Box { }") + " ] joints [ BallJoint { body1 USE A body2 USE B } ] "
                  "collider CollisionCollection { collidables [ USE AShape " + groundShape + " ] } }");
        startParticles();
        runBodies(0.5, 10);
        const SbVec3f place = bodyPlace(user, "A");
        check(std::isfinite(place[0] + place[1] + place[2]), std::string(body) + " " + collection + ": " + eventText(place));
      }
    }
  }
  {
    const char * const shapes[] = { "Box { size 0 0 0 }", "Box { size -1 -1 -1 }", "Sphere { radius 0 }", "Cylinder { radius 0 height -1 }", "Sphere { radius 1e38 }", "IndexedFaceSet { }", "IndexedFaceSet { coordIndex [ 0 0 0 ] coord Coordinate { point 0 0 0 } }",
                                    "IndexedFaceSet { coordIndex [ 0 1 2 ] coord Coordinate { point [ 0 0 0 1e38 0 0 0 1e38 0 ] } }", "Text { string \"abc\" }", "ElevationGrid { xDimension 3 zDimension 3 height [ 0 1 0 1 0 1 0 1 0 ] }", "Cone { }", "Rectangle2D { }" };
    for (const char * shape : shapes) {
      User user("DEF R RigidBodyCollection { bodies [ " + ballBody("A", "position 0 1 0", shape) + ballBody("B", "position 0 2 0", shape) + " ] collider CollisionCollection { appliedParameters [ \"FOO\" \"BOUNCE\" \"USER_FRICTION\" \"FRICTION_COEFFICIENT-2\" \"ERROR_REDUCTION\" "
                "\"CONSTANT_FORCE\" \"SPEED-1\" \"SPEED-2\" \"SLIP-1\" \"SLIP-2\" ] frictionCoefficients 1e38 -1 slipFactors 1e38 -3 bounce 7 softnessErrorCorrection 5 softnessConstantForceMix -1 surfaceSpeed 1e38 0 collidables [ USE AShape USE BShape CollidableShape { shape Shape { geometry " + shape +
                " } } " + groundShape + " ] } }\nCollisionSensor { collider CollisionCollection { collidables [ USE AShape USE AShape USE BShape ] } }");
      startParticles();
      runBodies(0.5, 10);
      const SbVec3f place = bodyPlace(user, "B");
      check(std::isfinite(place[0] + place[1] + place[2]), std::string(shape) + ": " + eventText(place));
    }
  }
  {
    // Joints without useful bodies or axes.
    const char * const ends[] = { "", "body1 USE A body2 USE A", "body1 USE A body2 RigidBody { }", "body1 USE B", "body2 USE B body1 USE A", "body1 USE A", "body2 USE A" };
    const char * const joints[] = { "BallJoint {", "SingleAxisHingeJoint { minAngle 3 maxAngle -3", "SingleAxisHingeJoint { axis 1e30 0 0 stopBounce 9", "DoubleAxisHingeJoint {", "DoubleAxisHingeJoint { axis1 1 0 0 axis2 1 0 0 maxTorque1 1e38 desiredAngularVelocity1 1e38 suspensionForce -1", "UniversalJoint {",
                                    "UniversalJoint { axis1 1 1 0 axis2 1 1 0", "SliderJoint { axis 0 0 0 sliderForce 1e38 maxSeparation -1e38 minSeparation -1e38", "MotorJoint { enabledAxes 99 axis1Torque 1e38 motor1Axis 0 1 0", "MotorJoint { autoCalc TRUE motor2Axis 0 0 0 motor3Axis 1e30 0 0 axis3Torque 1" };
    for (const char * joint : joints) {
      for (const char * end : ends) {
        User user("DEF R RigidBodyCollection { bodies [ " + ballBody("A", "position 0 1 0") + ballBody("B", "fixed TRUE") + " ] joints [ " + joint + " forceOutput \"ALL\" " + end + " } ] }");
        startParticles();
        runBodies(0.5, 10);
        const SbVec3f place = bodyPlace(user, "A");
        check(std::isfinite(place[0] + place[1] + place[2]), std::string(joint) + " " + end + ": " + eventText(place));
      }
    }
  }
  {
    // The nodes are removed while they are used, in any order.
    User user("DEF R RigidBodyCollection { bodies [ " + ballBody("A", "position 0 3 0") + ballBody("B", "fixed TRUE") + ballBody("C", "position 0 6 0") + " ] joints [ BallJoint { body1 USE A body2 USE B } BallJoint { body1 USE C body2 USE A } ] collider CollisionCollection { collidables [ USE AShape USE BShape USE CShape ] } }\n"
              "DEF S CollisionSensor { collider CollisionCollection { collidables [ USE AShape USE BShape USE CShape ] } }\nROUTE S.contacts TO R.set_contacts");
    SoX3DRigidBodyCollection * collection = user.get<SoX3DRigidBodyCollection>("R");
    startParticles();
    runBodies(1);
    collection->bodies.deleteValues(0, 1);
    runBodies(1);
    collection->bodies.set1Value(1, new SoX3DRigidBody);
    collection->joints.deleteValues(0, 1);
    runBodies(1);
    collection->collider = NULL;
    runBodies(1);
    collection->bodies.setNum(0);
    runBodies(1);
    collection->joints.setNum(0);
    collection->bodies.set1Value(0, NULL);
    runBodies(1);
    // By a sensor, during the simulation.
    SoX3DRigidBody * body = new SoX3DRigidBody;
    collection->bodies.setValue(body);
    SoFieldSensor sensor([](void * data, SoSensor *) { static_cast<SoX3DRigidBodyCollection *>(data)->bodies.setNum(0); }, collection);
    sensor.setPriority(0);
    sensor.attach(&body->position);
    startParticles();
    runBodies(1);
    check(collection->bodies.getNum() == 0, "removed by a sensor");
  }
  {
    // A field with nodes which gets fewer of them by a route must forget the others.
    User user("DEF A Group { children [ Group { } DEF X Group { } ] } DEF B Transform { }\nROUTE A.children TO B.children");
    SoX3DTransform * other = user.get<SoX3DTransform>("B");
    SoNode * node = user.get<SoX3DGroup>("X");
    node->ref();
    check(other->children.getNum() == 0 || other->children.getNum() == 2, "route");
    user.get<SoX3DGroup>("A")->children.touch();
    check(other->children.getNum() == 2, "two nodes");
    user.get<SoX3DGroup>("A")->children.setNum(1);
    check(other->children.getNum() == 1, "one node");
    const int references = node->getRefCount();
    SoMFNode * two = new SoMFNode, one;
    two->set1Value(0, node);
    two->set1Value(1, node);
    one.set1Value(0, node);
    *two = one;
    check(two->getNum() == 1 && node->getRefCount() == references + 2, "fewer values");
    // Growing again does not use what was removed.
    SoNode * added = new SoX3DGroup;
    added->ref();
    SoMFNode more;
    for (int i = 0; i < 9; i++) more.set1Value(i, added);
    two->setNum(0);
    *two = more;
    *two = one;
    *two = more;
    check(two->getNum() == 9 && (*two)[8] == added && added->getRefCount() == 19 && node->getRefCount() == references + 1, "more values");
    delete two;
    more.setNum(0);
    check(added->getRefCount() == 1, "deleted");
    added->unref();
    one.setNum(0);
    node->touch();
    node->unref();
  }
  check(messages.errors.empty(), messages.errors);
}
#endif // HAVE_X3D_PHYSICS
// ---- end physics

// ---- begin dis
// The fields and drawing do not need the network.
std::string radioText(const char * type, const std::string & fields)
{
  return std::string("DEF R ") + type + " { siteID 1 applicationID 2 entityID 3 radioID 4 " + fields + " }";
}
SbBox3f sceneBox(User & user)
{
  SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
  action.apply(user.scene);
  return action.getBoundingBox();
}
SbVec3f placeOf(User & user, const char * name)
{
  SoSearchAction search;
  search.setNode(user.get<SoNode>(name));
  search.apply(user.root);
  check(search.getPath() != NULL, "path");
  SoGetMatrixAction matrix(SbViewportRegion(100, 100));
  matrix.apply(search.getPath());
  SbVec3f point;
  matrix.getMatrix().multVecMatrix(SbVec3f(0, 0, 0), point);
  return point;
}

void testDISNodes()
{
  Messages messages;
  Events events;
  const auto expect = [&](const std::string & text, const std::string & what) {
    check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
    events.text.clear();
  };
  {
    User user("DEF E EspduTransform { translation 1 2 0 rotation 0 0 1 1.5707963 scale 2 2 2 center 1 0 0 fired1 TRUE collisionType 2 children "
              "Transform { translation 1 1 0 children DEF S Shape { geometry Box { } } } }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    check(near(placeOf(user, "S"), SbVec3f(2 - 2, 2, 0)), "matrix: " + eventText(placeOf(user, "S")));
    Recorder<SoSFBool> r1(events, entity->isStandAlone, "alone"), r2(events, entity->isNetworkReader, "reader"), r3(events, entity->isNetworkWriter, "writer"),
      r4(events, entity->isActive, "active"), r5(events, entity->isCollided, "collided"), r6(events, entity->isDetonated, "detonated");
    Recorder<SoSFTime> r7(events, entity->firedTime, "fired"), r8(events, entity->collideTime, "collide"), r9(events, entity->detonateTime, "detonate");
    Recorder<SoSFInt32> r10(events, entity->eventNumber, "number");
    setTime(2000);
    expect("alone=TRUE reader=FALSE writer=FALSE", "first frame, without events for the values in the file");
    setTime(2001);
    expect("", "second frame");
    entity->fired1 = TRUE;
    entity->detonationResult = 0; // also the same value
    entity->collisionType = 1;
    expect("", "events are done in the next frame");
    setTime(2002);
    expect("number=1 fired=2001", "fired");
    setTime(2003);
    expect("detonated=TRUE number=2 detonate=2001", "detonated");
    setTime(2004);
    expect("detonated=FALSE collided=TRUE number=3 collide=2001", "collided");
    setTime(2005);
    expect("collided=FALSE", "after the events");
    entity->fired2 = FALSE;
    entity->enabled = FALSE;
    entity->fired2 = TRUE;
    setTime(2006);
    entity->enabled = TRUE;
    setTime(2007);
    expect("", "not enabled, or FALSE");
    entity->eventNumber = 65535;
    entity->fired2 = TRUE;
    setTime(2008);
    expect("number=65535 number=1 fired=2007", "the number starts again");
    entity->networkMode = "foo";
    setTime(2009);
    expect("alone=TRUE reader=FALSE writer=FALSE", "unknown mode");
    check(messages.warnings.find("networkMode \"foo\"") != std::string::npos, "warning: " + messages.warnings);
    messages.warnings.clear();
  }
  {
    // Articulation, with more than one input at the same time.
    User user("DEF T TimeSensor { cycleInterval 10 loop TRUE startTime 1 } DEF E EspduTransform { articulationParameterArray [ 5 6 7 ] articulationParameterCount 3 articulationParameterChangeIndicatorArray 255 }"
              "ROUTE T.fraction_changed TO E.set_articulationParameterValue0 ROUTE T.fraction_changed TO E.set_articulationParameterValue4");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    Recorder<SoSFFloat> r1(events, entity->articulationParameterValue0_changed, "0"), r2(events, entity->articulationParameterValue4_changed, "4");
    setTime(2015);
    const SoMFFloat & values = entity->articulationParameterArray;
    check(entity->articulationParameterCount.getValue() == 5 && values.getNum() == 5, "number of values");
    check(std::fabs(values[0] - values[4]) < 1e-6f && values[0] < 1 && values[1] == 6 && values[2] == 7 && values[3] == 0, "values");
    check(entity->articulationParameterChangeIndicatorArray[0] == 0 && entity->articulationParameterChangeIndicatorArray[4] == 1 &&
          entity->articulationParameterChangeIndicatorArray[1] == 0, "change indicators");
    check(events.text.find("0=") != std::string::npos && events.text.find("4=") != std::string::npos, "events: " + events.text);
    events.text.clear();
    // A copy has the values, but gets no events.
    SoX3DEspduTransform * copy = static_cast<SoX3DEspduTransform *>(entity->copy());
    copy->ref();
    check(copy->articulationParameterArray == entity->articulationParameterArray && copy->articulationParameterChangeIndicatorArray[4] == 1, "copy");
    setTime(2016);
    check(copy->articulationParameterChangeIndicatorArray[4] == 1, "copy without routes");
    copy->unref();
    events.text.clear();
  }
  {
    // At latitude 0 and longitude 0, x is up, y the east and z the north.
    User user("DEF E EspduTransform { geoCoords 0 0 100 translation 10 20 30 children DEF S Shape { geometry Box { } } }");
    const SbVec3f place = placeOf(user, "S");
    check((place - SbVec3f(6378137 + 120, 10, -30)).length() < 1, "geographic place: " + eventText(place));
    check(!sceneBox(user).isEmpty(), "bounding box");
  }
  for (const char * type : { "ReceiverPdu", "SignalPdu", "TransmitterPdu" }) {
    const std::string name = std::string(type) + ": ";
    {
      User user(radioText(type, ""));
      const SbBox3f box = sceneBox(user);
      check(!box.isEmpty() && box.getMin()[0] >= -0.501f && box.getMax()[1] <= 0.501f && box.getMax()[0] - box.getMin()[0] > 0.2f, name + "symbol");
      SoX3DRadioPduNode * radio = user.get<SoX3DRadioPduNode>("R");
      radio->whichGeometry = -1;
      check(sceneBox(user).isEmpty(), name + "nothing");
      radio->whichGeometry = 0;
      const SbBox3f text = sceneBox(user);
      check(!text.isEmpty() && text.getMax()[1] - text.getMin()[1] > 2, name + "text");
      radio->radioID = 123456;
      check(sceneBox(user).getMax()[0] >= text.getMax()[0], name + "text with another number");
      radio->whichGeometry = 7;
      check(!sceneBox(user).isEmpty() && !(sceneBox(user).getMax() == text.getMax()), name + "other values");
      // The symbol is not written.
      SoOutput out;
      std::vector<char> buffer(20000);
      out.setBuffer(buffer.data(), buffer.size(), NULL);
      SoWriteAction write(&out);
      write.apply(radio);
      const std::string written(buffer.data());
      check(written.find("Shape") == std::string::npos && written.find("whichGeometry") != std::string::npos, name + "written: " + written.substr(0, 1000));
      SoX3DRadioPduNode * copy = static_cast<SoX3DRadioPduNode *>(radio->copy());
      copy->ref();
      check(copy->getChildren()->getLength() == 1 && (*copy->getChildren())[0] != (*radio->getChildren())[0], name + "copy");
      copy->unref();
    }
    {
      User user(radioText(type, "bboxCenter 5 0 0 bboxSize 2 4 1"));
      const SbBox3f box = sceneBox(user);
      check(box.getMin()[0] >= 3.99f && box.getMax()[0] <= 6.01f && box.getMax()[1] > 1 && box.getMax()[1] <= 2.01f, name + "in the box");
    }
    {
      User user(radioText(type, "geoCoords 0 90 0"));
      check((sceneBox(user).getCenter() - SbVec3f(0, 6378137, 0)).length() < 5, name + "geographic place");
    }
  }
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}

#ifndef HAVE_X3D_DIS
void testNoDIS()
{
  Messages messages;
  {
    User user("DEF E EspduTransform { networkMode \"networkWriter\" port 4000 } SignalPdu { networkMode \"networkReader\" port 4000 } DISEntityManager { port 4000 }");
    setTime(3000);
    setTime(3001);
    check(user.get<SoX3DEspduTransform>("E")->isNetworkWriter.getValue(), "mode");
    check(!user.get<SoX3DEspduTransform>("E")->isActive.getValue(), "active");
  }
  check(messages.warnings.find("HAVE_X3D_DIS") != std::string::npos && messages.warnings.find('\n') == messages.warnings.length() - 1,
        "one warning: " + messages.warnings);
}
#endif // !HAVE_X3D_DIS

#if defined(HAVE_X3D_DIS) && !defined(_WIN32)
// The other side of the network. This does not use anything from Coin, so the messages are compared with the numbers in IEEE 1278.1.
class Udp {
public:
  Udp(const char * host = "127.0.0.1") : handle(socket(AF_INET, SOCK_DGRAM, 0))
  {
    sockaddr_in address = make(host, 0);
    check(this->handle >= 0 && bind(this->handle, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == 0, "socket for the test");
    socklen_t length = sizeof(address);
    getsockname(this->handle, reinterpret_cast<sockaddr *>(&address), &length);
    this->port = ntohs(address.sin_port);
  }
  ~Udp() { close(this->handle); }
  static sockaddr_in make(const char * host, int port)
  {
    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(uint16_t(port));
    inet_pton(AF_INET, host, &address.sin_addr);
    return address;
  }
  void send(const std::vector<unsigned char> & bytes, int to, const char * host = "127.0.0.1")
  {
    const sockaddr_in address = make(host, to);
    check(sendto(this->handle, bytes.data(), bytes.size(), 0, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) == ssize_t(bytes.size()), "sending");
  }
  // Empty if there is none.
  std::vector<unsigned char> receive(int wait = 0)
  {
    std::vector<unsigned char> bytes(65536);
    pollfd ready = { this->handle, POLLIN, 0 };
    if (poll(&ready, 1, wait) != 1) return std::vector<unsigned char>();
    bytes.resize(size_t(recv(this->handle, bytes.data(), bytes.size(), 0)));
    return bytes;
  }
  int handle;
  int port;
};
// A port which is not used.
int freePort() { return Udp().port; }

double number(const std::vector<unsigned char> & bytes, size_t offset, int size, char type = 'u')
{
  check(offset + size <= bytes.size(), "length of a message: " + std::to_string(bytes.size()));
  uint64_t value = 0;
  for (int i = 0; i < size; i++) value = value << 8 | bytes[offset + i];
  if (type == 'u') return double(value);
  if (size == 8) {
    double result;
    memcpy(&result, &value, 8);
    return result;
  }
  const uint32_t half = uint32_t(value);
  float result;
  memcpy(&result, &half, 4);
  return result;
}

struct Bytes {
  std::vector<unsigned char> b;
  Bytes & u(uint64_t value, int size)
  {
    for (int i = size - 1; i >= 0; i--) this->b.push_back(i < 8 ? (unsigned char)(value >> (8 * i) & 0xff) : 0);
    return *this;
  }
  Bytes & many(const std::vector<int> & values, int size)
  {
    for (int value : values) this->u(uint64_t(value), size);
    return *this;
  }
  Bytes & f(const std::vector<double> & values)
  {
    for (double value : values) {
      const float x = float(value);
      uint32_t bits;
      memcpy(&bits, &x, 4);
      this->u(bits, 4);
    }
    return *this;
  }
  Bytes & d(const std::vector<double> & values)
  {
    for (double value : values) {
      uint64_t bits;
      memcpy(&bits, &value, 8);
      this->u(bits, 8);
    }
    return *this;
  }
  // With the header.
  std::vector<unsigned char> pdu(int type, int version = 6) const
  {
    Bytes result;
    result.many({ version, 7, type, 1 }, 1).u(12345, 4).u(12 + this->b.size(), 2).u(0, 2);
    result.b.insert(result.b.end(), this->b.begin(), this->b.end());
    return result.b;
  }
};
struct State {
  State() : id({ 1, 2, 3 }), type({ 1, 2 }), location({ 0, 0, 0 }), angles({ 0, 0, 0 }), velocity({ 0, 0, 0 }), acceleration({ 0, 0, 0 }),
    angular({ 0, 0, 0 }), algorithm(1), appearance(0) { }
  std::vector<int> id, type;
  std::vector<double> location, angles, velocity, acceleration, angular;
  int algorithm;
  unsigned int appearance;
  std::vector<double> parameters;
  std::vector<unsigned char> pdu() const
  {
    Bytes b;
    b.many(this->id, 2).u(2, 1).u(this->parameters.size(), 1).many(this->type, 1).u(225, 2).many({ 3, 4, 5, 6 }, 1).u(0, 8);
    b.f(this->velocity).d(this->location).f(this->angles).u(this->appearance, 4).u(this->algorithm, 1).u(0, 15).f(this->acceleration).f(this->angular);
    b.u(1, 1).many({ 'T', 'a', 'n', 'k', 0, 'x', 0, 0, 0, 0, 0 }, 1).u(0, 4);
    for (size_t i = 0; i < this->parameters.size(); i++) b.u(0, 1).u(9, 1).u(7, 2).u(4096 + i, 4).f({ this->parameters[i], 0 });
    return b.pdu(1);
  }
};
const std::string readerText(int port, const std::string & fields = "")
{
  return "networkMode \"networkReader\" address \"localhost\" port " + std::to_string(port) + " siteID 1 applicationID 2 entityID 3 " + fields;
}
const std::string writerText(int port, const std::string & fields = "")
{
  return "networkMode \"networkWriter\" address \"127.0.0.1\" port " + std::to_string(port) + " siteID 1 applicationID 2 entityID 3 " + fields;
}
double disTime = 5000;
void frame(double seconds = 0.2) { setTime(disTime += seconds); }

void testDISWriter()
{
  Messages messages;
  Udp udp;
  const auto next = [&](int type, size_t length, const std::string & what) {
    const std::vector<unsigned char> b = udp.receive(200);
    check(b.size() == length, what + ": length " + std::to_string(b.size()));
    check(b[0] == 6 && b[1] == 1 && b[2] == type && number(b, 8, 2) == length && number(b, 12, 2) == 1 && number(b, 14, 2) == 2 && number(b, 16, 2) == 3, what + ": header");
    return b;
  };
  const auto value = [&](const std::vector<unsigned char> & b, size_t offset, int size, char type, double wanted, const std::string & what) {
    const double found = number(b, offset, size, type);
    check(std::fabs(found - wanted) < 1e-5 * SbMax(1.0, std::fabs(wanted)), what + " at " + std::to_string(offset) + ": " + std::to_string(found) + " instead of " + std::to_string(wanted));
  };
  {
    User user("DEF E EspduTransform { " + writerText(udp.port, "forceID 2 entityKind 1 entityDomain 3 entityCountry 225 entityCategory 4 entitySubCategory 5 entitySpecific 6 entityExtra 7 "
              "translation 10 20 30 rotation 0 1 0 1 linearVelocity 1 2 3 linearAcceleration 4 5 6 deadReckoning 5 marking \"Long name \u00e4 long\" "
              "articulationParameterCount 2 articulationParameterDesignatorArray [ 0 1 ] articulationParameterChangeIndicatorArray [ 8 ] articulationParameterIdPartAttachedToArray [ 0 300 ] "
              "articulationParameterTypeArray [ 4107 -1 ] articulationParameterArray [ 1.5 2.5 9 ]") + " }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    check(udp.receive().empty(), "nothing before the first frame");
    frame();
    std::vector<unsigned char> b = next(11, 28, "create");
    check(b[3] == 5 && number(b, 18, 2) == 65535 && number(b, 22, 2) == 65535, "create: family and receiver");
    b = next(1, 144 + 32, "state");
    check(b[3] == 1 && b[18] == 2 && b[19] == 2, "state: family, force and number of parameters");
    for (size_t start : { 20, 28 }) {
      const int wanted[] = { 1, 3, 0, 225, 4, 5, 6, 7 };
      for (int i = 0; i < 8; i++) check(b[start + i] == wanted[i], "state: type");
    }
    const double velocity[] = { 1, -3, 2 }, place[] = { 10, -30, 20 }, acceleration[] = { 4, -6, 5 };
    for (int i = 0; i < 3; i++) {
      value(b, 36 + 4 * i, 4, 'f', velocity[i], "velocity");
      value(b, 48 + 8 * i, 8, 'f', place[i], "location");
      value(b, 72 + 4 * i, 4, 'f', i == 0 ? 1 : 0, "orientation"); // y is up in the scene, and z in messages
      value(b, 104 + 4 * i, 4, 'f', acceleration[i], "acceleration");
      value(b, 116 + 4 * i, 4, 'f', 0, "angular velocity");
    }
    check(number(b, 84, 4) == 0 && b[88] == 5 && b[128] == 1, "state: appearance, algorithm and character set");
    check(std::string(b.begin() + 129, b.begin() + 140) == "Long name ?", "state: marking");
    check(b[144] == 0 && b[145] == 8 && number(b, 146, 2) == 0 && number(b, 148, 4) == 4107 && number(b, 152, 4, 'f') == 1.5 && number(b, 156, 4) == 0, "first parameter");
    check(b[160] == 1 && b[161] == 0 && number(b, 162, 2) == 300 && number(b, 164, 4) == 4294967295.0 && number(b, 168, 4, 'f') == 2.5, "second parameter");
    check(udp.receive().empty(), "one message");

    frame(0.5);
    check(udp.receive().empty(), "writeInterval");
    entity->rotation.setValue(SbVec3f(0, 0, 1), 0.5f);
    entity->deadReckoning = 9;
    frame(0.5);
    b = next(1, 176, "second state");
    value(b, 72, 4, 'f', 0, "psi");
    value(b, 76, 4, 'f', -0.5, "theta");
    entity->writeInterval = 0.0;
    entity->eventSiteID = 11;
    entity->eventApplicationID = 12;
    entity->eventEntityID = 13;
    entity->munitionSiteID = 21;
    entity->munitionApplicationID = 22;
    entity->munitionEntityID = 23;
    entity->warhead = 1000;
    entity->fuse = 2000;
    entity->munitionQuantity = 31;
    entity->firingRate = 32;
    entity->fireMissionIndex = 77;
    entity->firingRange = 500.5f;
    entity->munitionStartPoint.setValue(1, 2, 3);
    entity->detonationLocation.setValue(4, 5, 6);
    entity->detonationRelativeLocation.setValue(7, 8, 9);
    frame(5);
    check(udp.receive().empty(), "no state if the interval is 0");
    entity->fired1 = TRUE;
    entity->detonationResult = 5;
    entity->collisionType = 1;
    frame();
    b = next(2, 96, "fire");
    const int ids[] = { 11, 12, 13, 21, 22, 23, 1, 2, 1 };
    for (int i = 0; i < 9; i++) check(number(b, 18 + 2 * i, 2) == ids[i], "fire: numbers");
    check(b[3] == 2 && number(b, 36, 4) == 77 && number(b, 40, 8, 'f') == 1 && number(b, 48, 8, 'f') == -3 && number(b, 56, 8, 'f') == 2, "fire: place");
    check(number(b, 72, 2) == 1000 && number(b, 74, 2) == 2000 && number(b, 76, 2) == 31 && number(b, 78, 2) == 32 && number(b, 92, 4, 'f') == 500.5, "fire: burst");
    check(udp.receive().empty(), "one event in a frame");
    frame();
    b = next(3, 104, "detonation");
    check(b[3] == 2 && number(b, 34, 2) == 2 && number(b, 48, 8, 'f') == 4 && number(b, 56, 8, 'f') == -6 && number(b, 64, 8, 'f') == 5, "detonation: place");
    check(number(b, 80, 2) == 1000 && number(b, 86, 2) == 32 && number(b, 88, 4, 'f') == 7 && number(b, 92, 4, 'f') == -9 && number(b, 96, 4, 'f') == 8 && b[100] == 5 && b[101] == 0, "detonation: result");
    frame();
    b = next(4, 60, "collision");
    check(b[3] == 1 && number(b, 18, 2) == 11 && number(b, 28, 2) == 3 && b[30] == 1, "collision");
    // The velocity is that of the entity, which is rotated.
    value(b, 32, 4, 'f', std::cos(0.5) - 2 * std::sin(0.5), "collision: velocity");
    value(b, 36, 4, 'f', -3, "collision: velocity");
    value(b, 40, 4, 'f', std::sin(0.5) + 2 * std::cos(0.5), "collision: velocity");
    entity->entityID = 4;
    frame();
    b = udp.receive(200);
    check(b.size() == 28 && b[2] == 12 && number(b, 16, 2) == 3, "the old number is removed");
    b = udp.receive(200);
    check(b.size() == 28 && b[2] == 11 && number(b, 16, 2) == 4, "the new number is created");
    entity->entityID = 3;
    frame();
    while (!udp.receive().empty()) { }
  }
  next(12, 28, "remove");
  {
    // At latitude 0 and longitude 0, x of the message is up, y the east and z the north. The front of the entity shows to the east.
    User user("DEF E EspduTransform { " + writerText(udp.port, "geoCoords 0 0 0.001 translation 10 20 30 linearVelocity 1 2 3") + " }");
    frame();
    next(11, 28, "create");
    const std::vector<unsigned char> b = next(1, 144, "geographic state");
    const double place[] = { 6378137 + 20.001, 10, -30 }, velocity[] = { 2, 1, -3 }, angles[] = { M_PI / 2, 0, -M_PI / 2 };
    for (int i = 0; i < 3; i++) {
      check(std::fabs(number(b, 48 + 8 * i, 8, 'f') - place[i]) < 1e-4, "geographic: place");
      value(b, 36 + 4 * i, 4, 'f', velocity[i], "geographic: velocity");
      value(b, 72 + 4 * i, 4, 'f', angles[i], "geographic: orientation");
    }
  }
  next(12, 28, "remove");
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}

void testDISReader()
{
  Messages messages;
  Events events;
  Udp udp;
  {
    const int port = freePort();
    User user("DEF E EspduTransform { " + readerText(port) + " }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    Recorder<SoSFBool> r1(events, entity->isActive, "active"), r2(events, entity->isRtpHeaderHeard, "rtp"), r3(events, entity->fired1, "fired"),
      r4(events, entity->isDetonated, "detonated"), r5(events, entity->isCollided, "collided");
    Recorder<SoSFVec3f> r6(events, entity->translation, "place");
    Recorder<SoSFFloat> r7(events, entity->articulationParameterValue1_changed, "one");
    const auto expect = [&](const std::string & text, const std::string & what) {
      check(events.text == text, what + ": \"" + events.text + "\" instead of \"" + text + "\"");
      events.text.clear();
    };
    frame();
    State state;
    state.location = { 10, -30, 20 };
    state.angles = { 1, 0, 0 };
    state.velocity = { 1, -3, 2 };
    state.acceleration = { 4, -6, 5 };
    state.parameters = { 1.5, 2.5 };
    udp.send(state.pdu(), port);
    expect("", "before the next frame");
    frame();
    expect("one=2.5 active=TRUE place=(10 20 30)", "state");
    check(near(entity->linearVelocity.getValue(), SbVec3f(1, 2, 3)) && near(entity->linearAcceleration.getValue(), SbVec3f(4, 5, 6)), "velocity");
    check(entity->rotation.getValue().equals(SbRotation(SbVec3f(0, 1, 0), 1), 1e-5f), "rotation");
    check(entity->forceID.getValue() == 2 && entity->entityKind.getValue() == 1 && entity->entityDomain.getValue() == 2 && entity->entityCountry.getValue() == 225 &&
          entity->entityCategory.getValue() == 3 && entity->entitySubCategory.getValue() == 4 && entity->entitySpecific.getValue() == 5 && entity->entityExtra.getValue() == 6, "type");
    check(entity->marking.getValue() == "Tank" && entity->deadReckoning.getValue() == 1, "marking");
    check(entity->articulationParameterCount.getValue() == 2 && entity->articulationParameterTypeArray[1] == 4097 && entity->articulationParameterIdPartAttachedToArray[0] == 7 &&
          entity->articulationParameterChangeIndicatorArray[0] == 9, "parameters");
    check(entity->timestamp.getValue().getValue() == disTime, "timestamp");
    // The same again, for another entity, and an update before the interval is over.
    udp.send(state.pdu(), port);
    frame();
    expect("", "the same state");
    state.id = { 1, 2, 4 };
    state.location = { 0, 0, 0 };
    udp.send(state.pdu(), port);
    frame();
    expect("", "other entity");
    state.id = { 1, 2, 3 };
    udp.send(state.pdu(), port);
    state.location = { 1, 0, 0 };
    udp.send(state.pdu(), port);
    entity->readInterval = 1.0;
    frame(0.1);
    expect("", "readInterval");
    frame(1);
    expect("place=(1 0 0)", "the last state is used");
    entity->readInterval = 0.0;
    state.location = { 2, 0, 0 };
    udp.send(state.pdu(), port);
    frame(2);
    expect("", "readInterval is 0");
    entity->readInterval = 0.1;
    frame();
    expect("place=(2 0 0)", "readInterval is set again");

    Bytes burst;
    burst.many({ 1, 2, 3, 11, 12, 13, 21, 22, 23, 1, 2, 5 }, 2);
    const std::vector<unsigned char> fire = Bytes(burst).u(77, 4).d({ 1, -3, 2 }).u(0, 8).many({ 1000, 2000, 31, 32 }, 2).f({ 0, 0, 0, 500.5 }).pdu(2);
    const std::vector<unsigned char> detonation = Bytes(burst).f({ 0, 0, 0 }).d({ 4, -6, 5 }).u(0, 8).many({ 1000, 2000, 31, 32 }, 2).f({ 7, -9, 8 }).many({ 5, 0, 0, 0 }, 1).pdu(3);
    const std::vector<unsigned char> collision = Bytes().many({ 1, 2, 3, 14, 15, 16, 1, 2, 6 }, 2).many({ 1, 0 }, 1).f({ 0, 0, 0, 1, 0, 0, 0 }).pdu(4);
    // Several messages in one packet.
    std::vector<unsigned char> all = collision;
    all.insert(all.end(), detonation.begin(), detonation.end());
    all.insert(all.end(), fire.begin(), fire.end());
    udp.send(all, port);
    frame();
    expect("fired=TRUE", "fire");
    check(entity->eventSiteID.getValue() == 11 && entity->eventApplicationID.getValue() == 12 && entity->eventEntityID.getValue() == 13 && entity->eventNumber.getValue() == 5 &&
          entity->munitionSiteID.getValue() == 21 && entity->munitionApplicationID.getValue() == 22 && entity->munitionEntityID.getValue() == 23, "fire: numbers");
    check(near(entity->munitionStartPoint.getValue(), SbVec3f(1, 2, 3)) && entity->firingRange.getValue() == 500.5f && entity->fireMissionIndex.getValue() == 77 &&
          entity->warhead.getValue() == 1000 && entity->fuse.getValue() == 2000 && entity->munitionQuantity.getValue() == 31 && entity->firingRate.getValue() == 32, "fire: values");
    frame();
    expect("fired=FALSE detonated=TRUE", "detonation");
    check(near(entity->detonationLocation.getValue(), SbVec3f(4, 5, 6)) && near(entity->munitionEndPoint.getValue(), SbVec3f(4, 5, 6)) &&
          near(entity->detonationRelativeLocation.getValue(), SbVec3f(7, 8, 9)) && entity->detonationResult.getValue() == 5, "detonation: values");
    frame();
    expect("detonated=FALSE collided=TRUE", "collision");
    check(entity->eventEntityID.getValue() == 16 && entity->collisionType.getValue() == 1 && entity->eventNumber.getValue() == 6, "collision: values");
    frame();
    expect("collided=FALSE", "after the events");

    // The end: without messages, with one, and with the appearance.
    frame(11);
    expect("", "still active");
    frame(2);
    expect("active=FALSE", "timeout");
    udp.send(state.pdu(), port);
    frame();
    expect("active=TRUE", "active again");
    udp.send(Bytes().many({ 1, 2, 3 }, 2).many({ 65535, 65535, 65535 }, 2).u(0, 4).pdu(12), port);
    frame();
    expect("active=FALSE", "removed by itself");
    udp.send(state.pdu(), port);
    frame();
    udp.send(Bytes().many({ 9, 9, 9 }, 2).many({ 1, 2, 3 }, 2).u(0, 4).pdu(12), port);
    frame();
    expect("active=TRUE active=FALSE", "removed by another one");
    state.appearance = 1u << 23;
    udp.send(state.pdu(), port);
    frame();
    expect("", "deactivated");
    state.appearance = 0;
    udp.send(state.pdu(), port);
    frame();
    entity->enabled = FALSE;
    state.location = { 5, 0, 0 };
    udp.send(state.pdu(), port);
    frame();
    expect("active=TRUE active=FALSE", "not enabled");
    entity->enabled = TRUE;
    frame();
    // The RTP header can have more numbers and an extension.
    std::vector<unsigned char> rtp = Bytes().u(0x92, 1).u(111, 1).u(1, 2).u(2, 4).u(3, 4).u(0, 8).u(1, 2).u(1, 2).u(0, 4).b;
    const std::vector<unsigned char> bytes = state.pdu();
    rtp.insert(rtp.end(), bytes.begin(), bytes.end());
    udp.send(rtp, port);
    frame();
    expect("rtp=TRUE active=TRUE place=(5 0 0)", "RTP header");
    udp.send(bytes, port);
    frame();
    expect("rtp=FALSE", "without RTP header");
  }
  {
    // Movement between messages.
    const int port = freePort();
    User user("DEF E EspduTransform { " + readerText(port) + " }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    frame();
    State state;
    state.angles = { M_PI / 2, 0, 0 }; // x of the entity is y of the world, which is -z in the scene
    state.location = { 1, 0, 0 };
    state.velocity = { 1, 2, 3 };
    state.acceleration = { 2, 0, 0 };
    state.angular = { 0, 0, 1 }; // about z of the message, which is y in the scene
    // After 2 seconds, in the coordinates of the message. For 6 to 9, the values are integrated numerically below.
    for (int algorithm = 0; algorithm <= 10; algorithm++) {
      state.algorithm = algorithm;
      udp.send(state.pdu(), port);
      frame();
      check(near(entity->translation.getValue(), SbVec3f(1, 0, 0)), "place at the start");
      const bool turning = algorithm == 3 || algorithm == 4 || algorithm == 7 || algorithm == 8, accelerating = algorithm == 4 || algorithm == 5 || algorithm == 8 || algorithm == 9;
      double x = 1, y = 0, z = 0;
      if (algorithm >= 2 && algorithm <= 9) {
        const int STEPS = 20000;
        for (int i = 0; i < STEPS; i++) {
          const double t = 2.0 * (i + 0.5) / STEPS, dt = 2.0 / STEPS, vx = 1 + (accelerating ? 2 * t : 0), vy = 2;
          const double angle = algorithm < 6 ? 0 : M_PI / 2 + (turning ? t : 0);
          x += dt * (std::cos(angle) * vx - std::sin(angle) * vy);
          y += dt * (std::sin(angle) * vx + std::cos(angle) * vy);
          z += dt * 3;
        }
      }
      for (int i = 0; i < 4; i++) frame(0.5);
      check((entity->translation.getValue() - SbVec3f(float(x), float(z), float(-y))).length() < 1e-3f,
            "place with algorithm " + std::to_string(algorithm) + ": " + eventText(entity->translation.getValue()) + " instead of " + eventText(SbVec3f(float(x), float(z), float(-y))));
      check(entity->rotation.getValue().equals(SbRotation(SbVec3f(0, 1, 0), float(M_PI / 2 + (turning ? 2 : 0))), 1e-5f), "rotation with algorithm " + std::to_string(algorithm));
      const SbVec3f velocity = entity->linearVelocity.getValue();
      check(near(velocity, SbVec3f(1, 3, -2)), "velocity");
    }
    // It stops at the end.
    state.algorithm = 2;
    udp.send(state.pdu(), port);
    frame();
    frame(1);
    frame(100);
    const SbVec3f last = entity->translation.getValue();
    frame(1);
    check(!entity->isActive.getValue() && entity->translation.getValue() == last && last[0] <= 13.001f, "after the timeout");
  }
  {
    // What a writer sends is what a reader gets, for all rotations and with geographic coordinates.
    for (const char * place : { "", "geoCoords 48.1 11.5 520", "geoCoords -33.9 151.2 10", "geoCoords 5310000 690000 520 geoSystem [ \"UTM\" \"Z32\" ]" }) {
      const int port = freePort();
      User user("DEF W EspduTransform { " + writerText(port, place) + " writeInterval 0.01 } DEF R EspduTransform { " + readerText(port, place) + " readInterval 0.01 }");
      SoX3DEspduTransform * writer = user.get<SoX3DEspduTransform>("W");
      SoX3DEspduTransform * reader = user.get<SoX3DEspduTransform>("R");
      frame();
      const SbRotation rotations[] = { SbRotation(SbVec3f(1, 2, 3), 1), SbRotation(SbVec3f(-1, 0.2f, 0.3f), 3), SbRotation(SbVec3f(0, 0, 1), float(M_PI / 2)), SbRotation(SbVec3f(0, 0, 1), float(-M_PI / 2)),
                                       SbRotation(SbVec3f(1, 1, 1), float(M_PI * 2 / 3)), SbRotation(SbVec3f(0, 1, 0), float(M_PI)), SbRotation::identity() };
      for (const SbRotation & rotation : rotations) {
        writer->rotation = rotation;
        writer->translation.setValue(100, 20, -300);
        writer->linearVelocity.setValue(1, 2, 3);
        frame();
        frame();
        check(reader->rotation.getValue().equals(rotation, 1e-5f) || reader->rotation.getValue().equals(SbRotation(-rotation.getValue()[0], -rotation.getValue()[1], -rotation.getValue()[2], -rotation.getValue()[3]), 1e-5f),
              std::string("rotation is the same: ") + place);
        check((reader->translation.getValue() - SbVec3f(100, 20, -300)).length() < 1e-3f, std::string("place is the same: ") + place + eventText(reader->translation.getValue()));
        check(near(reader->linearVelocity.getValue(), SbVec3f(1, 2, 3)), std::string("velocity is the same: ") + place);
      }
    }
  }
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}

void testDISRadio()
{
  Messages messages;
  Udp udp;
  const auto header = [&](const std::vector<unsigned char> & b, int type, size_t length) {
    check(b.size() == length && b[2] == type && b[3] == 4 && number(b, 8, 2) == length && number(b, 12, 2) == 1 && number(b, 16, 2) == 3 && number(b, 18, 2) == 4,
          "header of " + std::to_string(type) + ": " + std::to_string(b.size()));
  };
  {
    User user("ReceiverPdu { radioID 4 " + writerText(udp.port, "receivedPower 40.25 receiverState 2 transmitterSiteID 11 transmitterApplicationID 12 transmitterEntityID 13 transmitterRadioID 14") + " }");
    frame();
    const std::vector<unsigned char> b = udp.receive(200);
    header(b, 27, 36);
    check(number(b, 20, 2) == 2 && number(b, 24, 4, 'f') == 40.25 && number(b, 28, 2) == 11 && number(b, 30, 2) == 12 && number(b, 32, 2) == 13 && number(b, 34, 2) == 14, "receiver");
  }
  {
    User user("DEF S SignalPdu { radioID 4 " + writerText(udp.port, "data [ 1 2 3 4 255 ] dataLength 37 encodingScheme 16385 sampleRate 44100 samples 5 tdlType 7") + " }");
    frame();
    std::vector<unsigned char> b = udp.receive(200);
    header(b, 26, 40);
    check(number(b, 20, 2) == 16385 && number(b, 22, 2) == 7 && number(b, 24, 4) == 44100 && number(b, 28, 2) == 37 && number(b, 30, 2) == 5 && b[32] == 1 && b[36] == 255 && b[37] == 0, "signal");
    user.get<SoX3DSignalPdu>("S")->data.setNum(4);
    frame(1);
    b = udp.receive(200);
    header(b, 26, 36);
    check(number(b, 28, 2) == 32, "a length which is not possible");
  }
  {
    User user("TransmitterPdu { radioID 4 " + writerText(udp.port, "antennaLocation 1 2 3 relativeAntennaLocation 4 5 6 antennaPatternLength 11 antennaPatternType 1 cryptoKeyID 21 cryptoSystem 22 "
              "frequency 2000000000 inputSource 3 lengthOfModulationParameters 8 modulationTypeDetail 23 modulationTypeMajor 24 modulationTypeSpreadSpectrum 25 modulationTypeSystem 26 power 40.25 "
              "radioEntityTypeCategory 31 radioEntityTypeCountry 225 radioEntityTypeDomain 32 radioEntityTypeKind 7 radioEntityTypeNomenclature 3000 radioEntityTypeNomenclatureVersion 33 "
              "transmitFrequencyBandwidth 25.5 transmitState 2") + " }");
    frame();
    const std::vector<unsigned char> b = udp.receive(200);
    header(b, 25, 104 + 16);
    check(b[20] == 7 && b[21] == 32 && number(b, 22, 2) == 225 && b[24] == 31 && b[25] == 33 && number(b, 26, 2) == 3000 && b[28] == 2 && b[29] == 3, "transmitter: type");
    check(number(b, 32, 8, 'f') == 1 && number(b, 40, 8, 'f') == 2 && number(b, 48, 8, 'f') == 3 && number(b, 56, 4, 'f') == 4 && number(b, 60, 4, 'f') == -6 && number(b, 64, 4, 'f') == 5, "transmitter: antenna");
    check(number(b, 68, 2) == 1 && number(b, 70, 2) == 8 && number(b, 72, 8) == 2000000000 && number(b, 80, 4, 'f') == 25.5 && number(b, 84, 4, 'f') == 40.25, "transmitter: frequency");
    check(number(b, 88, 2) == 25 && number(b, 90, 2) == 24 && number(b, 92, 2) == 23 && number(b, 94, 2) == 26 && number(b, 96, 2) == 22 && number(b, 98, 2) == 21 && b[100] == 8, "transmitter: modulation");
  }
  check(udp.receive().empty(), "radios are not removed");
  {
    // Readers. Those with another number must not get anything.
    const int port = freePort();
    User user("DEF R ReceiverPdu { radioID 4 " + readerText(port) + " } DEF S SignalPdu { radioID 4 whichGeometry 0 " + readerText(port) + " } DEF T TransmitterPdu { radioID 4 " + readerText(port) + " }"
              "DEF O SignalPdu { radioID 5 " + readerText(port) + " }");
    frame();
    udp.send(Bytes().many({ 1, 2, 3, 4, 2, 0 }, 2).f({ 40.25 }).many({ 11, 12, 13, 14 }, 2).pdu(27), port);
    udp.send(Bytes().many({ 1, 2, 3, 4, 16385, 7 }, 2).u(44100, 4).many({ 37, 5 }, 2).many({ 1, 2, 3, 4, 255, 0, 0, 0 }, 1).pdu(26), port);
    // The frequency does not fit into the field.
    udp.send(Bytes().many({ 1, 2, 3, 4 }, 2).many({ 7, 32 }, 1).u(225, 2).many({ 31, 33 }, 1).u(3000, 2).many({ 2, 3, 0, 0 }, 1).d({ 1, 2, 3 }).f({ 4, -6, 5 }).many({ 1, 0 }, 2).u(1ull << 40, 8)
             .f({ 25.5, 40.25 }).many({ 25, 24, 23, 26, 22, 21 }, 2).many({ 8, 0, 0, 0 }, 1).u(0, 8).pdu(25), port);
    frame();
    const SoX3DReceiverPdu * receiver = user.get<SoX3DReceiverPdu>("R");
    check(receiver->isActive.getValue() && receiver->receivedPower.getValue() == 40.25f && receiver->receiverState.getValue() == 2 && receiver->transmitterSiteID.getValue() == 11 &&
          receiver->transmitterApplicationID.getValue() == 12 && receiver->transmitterEntityID.getValue() == 13 && receiver->transmitterRadioID.getValue() == 14, "receiver is read");
    const SoX3DSignalPdu * signal = user.get<SoX3DSignalPdu>("S");
    check(signal->isActive.getValue() && signal->data.getNum() == 5 && signal->data[4] == 255 && signal->dataLength.getValue() == 37 && signal->encodingScheme.getValue() == 16385 &&
          signal->sampleRate.getValue() == 44100 && signal->samples.getValue() == 5 && signal->tdlType.getValue() == 7, "signal is read");
    const SoX3DTransmitterPdu * transmitter = user.get<SoX3DTransmitterPdu>("T");
    check(transmitter->isActive.getValue() && near(transmitter->antennaLocation.getValue(), SbVec3f(1, 2, 3)) && near(transmitter->relativeAntennaLocation.getValue(), SbVec3f(4, 5, 6)) &&
          transmitter->frequency.getValue() == 2147483647 && transmitter->power.getValue() == 40.25f && transmitter->transmitFrequencyBandwidth.getValue() == 25.5f && transmitter->transmitState.getValue() == 2, "transmitter is read");
    check(transmitter->radioEntityTypeNomenclature.getValue() == 3000 && transmitter->radioEntityTypeNomenclatureVersion.getValue() == 33 && transmitter->modulationTypeSpreadSpectrum.getValue() == 25 &&
          transmitter->modulationTypeSystem.getValue() == 26 && transmitter->cryptoSystem.getValue() == 22 && transmitter->cryptoKeyID.getValue() == 21 && transmitter->lengthOfModulationParameters.getValue() == 8, "transmitter is read");
    check(!user.get<SoX3DSignalPdu>("O")->isActive.getValue() && user.get<SoX3DSignalPdu>("O")->data.getNum() == 0, "other radio");
  }
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}

SbBool allowNetwork(const SbString & address, int port, SbBool writing, void * closure)
{
  *static_cast<std::string *>(closure) += std::string(address.getString()) + (writing ? " w " : " r ");
  return port != 7;
}

void testDISNetwork()
{
  Messages messages;
  Udp udp;
  const auto warnings = [&](const std::string & text, const std::string & what) {
    check(messages.warnings.find(text) != std::string::npos && messages.warnings.find('\n') == messages.warnings.length() - 1, what + ": " + messages.warnings);
    messages.warnings.clear();
  };
  {
    // By default, only this computer can be used.
    User user("DEF E EspduTransform { networkMode \"networkWriter\" address \"224.2.181.145\" port 62040 } EspduTransform { networkMode \"networkWriter\" address \"224.2.181.145\" port 62040 }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    frame();
    frame();
    warnings("does not allow it", "one warning");
    for (const char * address : { "127.example.org", "127.0.0.1.example.org", "127.0.0", "localhost.example.org", "0.0.0.0", "", "10.0.0.1", "127.0.0.1 ", "::1", "0127.0.0.1x" }) {
      check(!SoX3DDB::isNetworkAllowed(address, 1, TRUE), std::string("not allowed: ") + address);
      entity->address = address;
      frame();
      warnings("does not allow it", address);
    }
    check(SoX3DDB::isNetworkAllowed("localhost", 1, TRUE) && SoX3DDB::isNetworkAllowed("127.0.0.1", 1, FALSE) && SoX3DDB::isNetworkAllowed("127.1.2.3", 1, FALSE), "allowed");
    entity->address = "localhost";
    entity->port = 0;
    frame();
    warnings("from 1 to 65535", "port 0");
    entity->port = 70000;
    frame();
    warnings("from 1 to 65535", "port 70000");
    std::string asked;
    SoX3DDB::setNetworkCallback(allowNetwork, &asked);
    entity->port = 7;
    entity->address = "192.0.2.1";
    frame();
    frame();
    warnings("does not allow it", "refused by the application");
    check(asked == "192.0.2.1 w ", "asked once: " + asked);
    entity->port = udp.port;
    entity->address = "127.0.0.1";
    frame();
    check(udp.receive(200).size() == 28, "allowed by the application");
    SoX3DDB::setNetworkCallback(NULL, NULL);
  }
  while (!udp.receive().empty()) { }
  {
    // A port which is used.
    User user("DEF E EspduTransform { " + readerText(udp.port) + " }");
    frame();
    frame();
    warnings("Perhaps the port is used", "used port");
  }
  {
    // Damaged messages. All of them have the number of the entity.
    const int port = freePort();
    User user("DEF E EspduTransform { " + readerText(port) + " }");
    SoX3DEspduTransform * entity = user.get<SoX3DEspduTransform>("E");
    frame();
    State state;
    state.parameters = { 1, 2 };
    state.location = { 1, 2, 3 };
    const std::vector<unsigned char> good = state.pdu();
    std::vector<unsigned char> bad = good;
    udp.send(std::vector<unsigned char>(), port);
    for (size_t i = 1; i < good.size(); i++) udp.send(std::vector<unsigned char>(good.begin(), good.begin() + i), port);
    bad[9] = 100; // too short for the type
    udp.send(bad, port);
    bad[9] = 5; // shorter than the header
    udp.send(bad, port);
    bad = good;
    bad[0] = 3; // version
    udp.send(bad, port);
    bad = good;
    bad[19] = 200; // more parameters than there are
    udp.send(bad, port);
    state.location[1] = NAN;
    udp.send(state.pdu(), port);
    state.location[1] = HUGE_VAL;
    udp.send(state.pdu(), port);
    frame();
    check(!entity->isActive.getValue() && entity->translation.getValue() == SbVec3f(0, 0, 0), "damaged messages");
    // Correct ones with extreme values.
    state.location = { 1e300, -1e300, 0 };
    state.velocity = { 3e38, 3e38, 3e38 };
    state.angular = { 3e38, 3e38, 3e38 };
    state.acceleration = { 3e38, -3e38, 3e38 };
    state.angles = { 3e38, 3e38, 3e38 };
    for (state.algorithm = 0; state.algorithm < 12; state.algorithm++) {
      udp.send(state.pdu(), port);
      frame();
      frame(3);
      for (int i = 0; i < 3; i++) check(std::isfinite(entity->translation.getValue()[i]), "large values");
      for (int i = 0; i < 4; i++) check(std::isfinite(entity->rotation.getValue()[i]), "large values");
    }
    // Any bytes, also after a correct header.
    unsigned int random = 1;
    const auto next = [&random]() { return (random = random * 1103515245u + 12345u) >> 16 & 0xff; };
    for (int i = 0; i < 20000; i++) {
      std::vector<unsigned char> bytes = good;
      if (i % 3 == 0) bytes.resize(13 + next() * 2);
      for (int k = next() % 8; k >= 0; k--) bytes[12 + (next() << 8 | next()) % (bytes.size() - 12)] = (unsigned char)next();
      const int types[] = { 1, 2, 3, 4, 11, 12, 25, 26, 27, 30 };
      bytes[2] = (unsigned char)types[next() % 10];
      bytes[8] = (unsigned char)(bytes.size() >> 8);
      bytes[9] = (unsigned char)bytes.size();
      if (next() < 20) bytes[0] = (unsigned char)next();
      udp.send(bytes, port);
      if (i % 50 == 0) frame(0.1);
    }
    frame();
    udp.send(good, port);
    frame();
    check(entity->isActive.getValue() && near(entity->translation.getValue(), SbVec3f(1, 3, -2)), "still works");
  }
  {
    // The RTP header which is written.
    User user("DEF E EspduTransform { rtpHeaderExpected TRUE " + writerText(udp.port) + " } SignalPdu { rtpHeaderExpected TRUE " + writerText(udp.port) + " }");
    frame();
    const std::vector<unsigned char> a = udp.receive(200), b = udp.receive(200), c = udp.receive(200);
    check(a.size() == 40 && a[0] == 0x80 && a[1] == 111 && a[14] == 11 && b.size() == 156 && b[14] == 1 && c.size() == 44 && c[14] == 26, "RTP header");
    check((int(number(a, 2, 2)) + 1) % 65536 == int(number(b, 2, 2)) && number(a, 8, 4) == number(b, 8, 4), "RTP numbers");
  }
  while (!udp.receive().empty()) { }
  {
    // Multicast, which some computers do not have.
    std::string asked;
    SoX3DDB::setNetworkCallback(allowNetwork, &asked);
    const std::string group = "address \"239.255.77.77\" port " + std::to_string(freePort()) + " ";
    User user("DEF W EspduTransform { networkMode \"networkWriter\" siteID 1 entityID 3 translation 1 2 3 " + group + " } DEF R EspduTransform { networkMode \"networkReader\" siteID 1 entityID 3 " + group +
              " } EspduTransform { networkMode \"networkReader\" siteID 1 entityID 4 " + group + "}");
    frame();
    for (int i = 0; i < 10 && !user.get<SoX3DEspduTransform>("R")->isActive.getValue(); i++) {
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
      frame(1);
    }
    if (!user.get<SoX3DEspduTransform>("R")->isActive.getValue()) std::cout << "multicast is not possible here: " << messages.warnings << "\n";
    else check(near(user.get<SoX3DEspduTransform>("R")->translation.getValue(), SbVec3f(1, 2, 3)), "multicast");
    messages.warnings.clear();
    SoX3DDB::setNetworkCallback(NULL, NULL);
  }
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}

void testDISManager()
{
  Messages messages;
  Events events;
  Udp udp;
  check(makeDirectory("x3dprototest"), "directory");
  writeFile("tank.x3dv", std::string(classicHeader) + "Shape { geometry Box { } }");
  writeFile("other.x3dv", std::string(classicHeader) + "Shape { geometry Sphere { } }");
  {
    const int port = freePort();
    const std::string address = "address \"localhost\" port " + std::to_string(port) + " ";
    writeFile("manager.x3dv", std::string(classicHeader) + "DEF M DISEntityManager { " + address + "mapping [ DISEntityTypeMapping { url \"none.x3dv\" kind 1 domain 3 } "
              "DISEntityTypeMapping { url \"other.x3dv\" } DISEntityTypeMapping { url \"tank.x3dv\" kind 1 domain 2 country 225 } DISEntityTypeMapping { url \"other.x3dv\" kind 1 } ] }"
              "DEF G Group { } DEF OWN EspduTransform { " + readerText(port) + " } ROUTE M.addedEntities TO G.addChildren ROUTE M.removedEntities TO G.removeChildren");
    SoInput in;
    check(in.openFile("x3dprototest/manager.x3dv"), "file");
    SoX3DScene * scene = SoX3DDB::readAll(&in);
    in.closeFile();
    check(scene != NULL, "scene");
    scene->ref();
    SoX3DGroup * group = static_cast<SoX3DGroup *>(scene->getNamedNode("G"));
    SoX3DDISEntityManager * manager = static_cast<SoX3DDISEntityManager *>(scene->getNamedNode("M"));
    frame();
    State state;
    udp.send(state.pdu(), port); // has a node in the scene
    state.id = { 1, 2, 10 };
    state.location = { 10, 0, 0 };
    udp.send(state.pdu(), port);
    state.id = { 1, 2, 11 };
    state.location = { 11, 0, 0 };
    state.type = { 2, 2 };
    udp.send(state.pdu(), port);
    frame();
    check(group->children.getNum() == 2, "number of entities: " + std::to_string(group->children.getNum()));
    check(static_cast<SoX3DEspduTransform *>(scene->getNamedNode("OWN"))->isActive.getValue(), "node in the scene");
    SoX3DEspduTransform * first = static_cast<SoX3DEspduTransform *>(group->children[0]);
    SoX3DEspduTransform * second = static_cast<SoX3DEspduTransform *>(group->children[1]);
    first->ref();
    check(first->entityID.getValue() == 10 && near(first->translation.getValue(), SbVec3f(10, 0, 0)) && first->isActive.getValue() && first->marking.getValue() == "Tank" &&
          first->networkMode.getValue() == "networkReader", "first entity");
    check(second->entityID.getValue() == 11 && near(second->translation.getValue(), SbVec3f(11, 0, 0)), "second entity");
    SoGetBoundingBoxAction box(SbViewportRegion(100, 100));
    box.apply(first);
    check(near(box.getBoundingBox().getMax(), SbVec3f(11, 1, 1)), "model of the first entity");
    SoSearchAction search;
    search.setType(SoX3DSphere::getClassTypeId());
    search.setSearchingAll(TRUE);
    search.apply(second);
    check(search.getPath() != NULL, "model of the second entity");
    // Both move, and one is removed.
    state.location = { 20, 0, 0 };
    udp.send(state.pdu(), port);
    udp.send(Bytes().many({ 1, 2, 10 }, 2).many({ 65535, 65535, 65535 }, 2).u(0, 4).pdu(12), port);
    frame();
    check(group->children.getNum() == 1 && group->children[0] == second && near(second->translation.getValue(), SbVec3f(20, 0, 0)), "after one was removed");
    check(!first->enabled.getValue() && manager->removedEntities.getNum() == 1 && manager->removedEntities[0] == first, "removed entity");
    first->unref();
    frame(13);
    check(group->children.getNum() == 0, "timeout");
    udp.send(state.pdu(), port);
    frame();
    check(group->children.getNum() == 1, "comes back");
    manager->port = 0;
    frame();
    check(group->children.getNum() == 0, "port 0");
    // Many entities.
    manager->port = port;
    frame();
    for (int k = 0; k < 2000; k++) {
      state.id = { 2, 2, k };
      udp.send(state.pdu(), port);
      if (k % 100 == 99) frame();
    }
    check(group->children.getNum() == 2000, "many entities: " + std::to_string(group->children.getNum()));
    scene->unref();
  }
  check(messages.warnings.empty() && messages.errors.empty(), "messages: " + messages.warnings + messages.errors);
}
#endif // HAVE_X3D_DIS && !_WIN32
// ---- end dis
} // namespace

int main(int argc, char ** argv)
{
  static const struct { const char * name; void (* func)(); } cases[] = {
    { "typeinfo", testTypeInfo }, { "nodes", testNodes }, { "fields", testFields },
    { "group", testGroup }, { "io", testIO }, { "box", testBox },
    { "material", testMaterial }, { "interpolator", testInterpolator },
    { "render", testRender }, { "shapes", testShapes },
    { "transform", testTransform }, { "properties", testProperties },
    { "interpolators", testInterpolators },
    { "faceset", testFaceSet }, { "trianglesets", testTriangleSets }, { "quadsets", testQuadSets }, { "cad", testCAD }, { "shaders", testShaders }, { "shaderfields", testShaderFields }, { "vertexattributes", testVertexAttributes },
    { "texture3d", testTexture3D }, { "volumefiles", testVolumeFiles }, { "clipplanes", testClipPlanes }, { "fillproperties", testFillProperties }, { "orthoviewpoint", testOrthoViewpoint }, { "viewpointgroups", testViewpointGroups }, { "curves2d", testCurves2D },
    { "volumes", testVolumes }, { "volumestyles", testVolumeStyles }, { "volumesegments", testVolumeSegments },
    { "splines", testSplines }, { "localfog", testLocalFog }, { "twosidedmaterial", testTwoSidedMaterial }, { "ambient", testAmbient },
    { "texturebackground", testTextureBackground }, { "transformsensor", testTransformSensor }, { "cubemap", testCubeMap }, { "generatedcubemap", testGeneratedCubeMap },
    { "chasers", testChasers }, { "dampers", testDampers }, { "linepick", testLinePick }, { "linepicksurfaces", testLinePickSurfaces }, { "pointpick", testPointPick },
    { "primitivepick", testPrimitivePick }, { "volumepick", testVolumePick }, { "pickablegroup", testPickableGroup }, { "picktargets", testPickTargets },
    { "lines", testLines }, { "shapenode", testShapeNode },
    { "rendershapes", testRenderShapes },
    { "textures", testTextures }, { "texcoords", testTexCoords },
    { "rendertextures", testRenderTextures },
    { "lights", testLights }, { "bindable", testBindable },
    { "time", testTime }, { "background", testBackground }, { "events", testEvents }, { "switch", testSwitch },
    { "elevationgrid", testElevationGrid }, { "pointlights", testPointLights },
    { "touch", testTouch }, { "drag", testDrag }, { "anchor", testAnchor }, { "keys", testKeys }, { "environmental", testEnvironmental },
    { "readfields", testReadFields }, { "readscene", testReadScene },
    { "readerrors", testReadErrors }, { "readfiles", testReadFiles },
    { "scene", testScene }, { "prototypes", testPrototypes }, { "externalfiles", testExternalFiles },
    { "extrusion", testExtrusion }, { "geometry2d", testGeometry2D }, { "text", testText },
    { "lod", testLOD }, { "billboard", testBillboard }, { "collision", testCollisions },
    { "fog", testFog }, { "lineproperties", testLineProperties }, { "loadsensor", testLoadSensor },
    { "audio", testAudio }, { "movie", testMovie }, { "script", testScript }, { "browser", testBrowser }, { "services", testServices }, { "inlinebinding", testInlineBinding }, { "largescenes", testLargeScenes }, { "examplescenes", testExampleScenes },
    { "writescene", testWriteScene }, { "binary", testBinary }, { "convert", testConvert },
    { "convertvrml", testConvertVRML }, { "layers", testLayers }, { "layerevents", testLayerEvents }, { "viewport", testViewport },
    { "layout", testLayout }, { "screengroup", testScreenGroup }, { "screentext", testScreenText },
    { "geosystem", testGeoSystem }, { "geolocation", testGeoLocation }, { "geoorigin", testGeoOrigin },
    { "geogeometry", testGeoGeometry }, { "geosensors", testGeoSensors }, { "geolod", testGeoLOD },
    { "nurbscurve", testNurbsCurve }, { "nurbssurface", testNurbsSurface }, { "nurbstexcoords", testNurbsTexCoords },
    { "nurbstrimming", testNurbsTrimming }, { "nurbssweeps", testNurbsSweeps }, { "nurbsset", testNurbsSet },
    { "nurbsinterpolators", testNurbsInterpolators },
    { "hanimskeleton", testHAnimSkeleton }, { "hanimskin", testHAnimSkin }, { "hanimdisplacers", testHAnimDisplacers },
    { "particleemitters", testParticleEmitters }, { "particlephysics", testParticlePhysics }, { "particledrawing", testParticleDrawing },
    { "particleevents", testParticleEvents },
    { "collidables", testCollidables },
    { "disnodes", testDISNodes },
#ifndef HAVE_X3D_DIS
    { "nodis", testNoDIS },
#elif !defined(_WIN32)
    { "diswriter", testDISWriter }, { "disreader", testDISReader }, { "disradio", testDISRadio }, { "disnetwork", testDISNetwork },
    { "dismanager", testDISManager },
#endif // !_WIN32
#ifdef HAVE_X3D_PHYSICS
    { "rigidbodies", testRigidBodies }, { "contacts", testContacts }, { "collisionsensor", testCollisionSensor }, { "joints", testJoints },
    { "physicserrors", testPhysicsErrors },
#else // !HAVE_X3D_PHYSICS
    { "nophysics", testNoPhysics },
#endif // !HAVE_X3D_PHYSICS
#ifdef HAVE_X3D_SCRIPTING
  { "ecmascript", testEcmaScript },
#endif // HAVE_X3D_SCRIPTING
#ifdef HAVE_X3D_JAVA
  { "java", testJava }, { "javaexamples", testJavaExamples }, { "javaevents", testJavaEvents },
#endif // HAVE_X3D_JAVA
};

  SoDB::init();
  SoInteraction::init();
  int result = 2;
  for (size_t i = 0; argc == 2 && i < sizeof(cases) / sizeof(cases[0]); i++) {
    if (strcmp(argv[1], cases[i].name) != 0) continue;
    try {
      cases[i].func();
      result = 0;
    }
    catch (const Skip &) {
      // Where there must be one, this would hide that nothing is tested.
      const bool needed = coin_getenv("COIN_X3D_TEST_NEEDS_OPENGL") != NULL;
      std::cerr << "no OpenGL context, " << (needed ? "but there must be one" : "skipped") << '\n';
      result = needed ? 1 : 77;
    }
    catch (const std::exception & e) {
      std::cerr << "FAILED: " << e.what() << '\n';
      result = 1;
    }
  }
  SoDB::finish();
  return result;
}
