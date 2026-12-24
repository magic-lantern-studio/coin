// Tests for the X3D nodes, fields and type information. Usage: CoinX3DTest <case>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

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
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoMultiTextureImageElement.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/errors/SoReadError.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/nodes/SoCone.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoCylinder.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoEnvironment.h>
#include <Inventor/nodes/SoInfo.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSphere.h>
#include <Inventor/nodes/SoTexture2.h>
#include <Inventor/nodes/SoTextureCoordinate2.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoTranslation.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoNodeSensor.h>

#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DNodes.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

namespace {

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
    if (name == "X3DScene") continue; // not one of the standard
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
  check(renderer.render(root) && near(pixel(renderer, 50, 50), red), "open box from inside");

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
  int lines, numpoints;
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
  t.lines = t.numpoints = 0;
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
SoCallbackAction::Response countLights(void *, SoCallbackAction * action, const SoNode *)
{
  maxlights = SoLightElement::getLights(action->getState()).getLength();
  return SoCallbackAction::CONTINUE;
}

int getNumLights(SoNode * root, SoNode * shape)
{
  maxlights = -1;
  SoCallbackAction action;
  action.addPreCallback(shape->getTypeId(), countLights, NULL);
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
  for (int i = 0; i < info->numfields; i++) {
    SoField * fa = a->getField(info->fields[i].name), * fb = b->getField(info->fields[i].name);
    const std::string label = where + "/" + info->name + "." + info->fields[i].name;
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
    else check(fa->isSame(*fb), label + ": different values");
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
    { "SFVec3d", "1 2 3" }, { "MFVec3d", "[1 2 3, 4 5 6]" },
    { "SFColor", "0.25 0.5 1" }, { "MFColor", "[0 0.5 1, 1 0 0]" }, { "SFColorRGBA", "1 0.5 0 0.25" }, { "MFColorRGBA", "[0 0.5 1 0.25, 1 0 0 1]" },
    { "SFRotation", "0 0 1 0.5" }, { "MFRotation", "[0 0 1 0.5, 1 0 0 -2]" },
    { "SFImage", "2 2 3 0xff0000 0x00ff00 0x0000FF 0x102030" }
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
    // Those which are not root nodes can be in a node which is not supported.
    const bool root = info->conformsTo("X3DChildNode");
    Messages messages;
    std::string classicnode = std::string("DEF N ") + info->name + " {\n" + classic + "}";
    std::string xmlnode = std::string("<") + info->name + " DEF='N'" + xml + "/>";
    if (!root) {
      classicnode = "Script { inputOutput SFNode n " + classicnode + " }";
      xmlnode = "<Script>" + replaceAll(xmlnode, " DEF", " containerField='n' DEF") + "</Script>";
    }
    SoX3DScene * a = readClassic(classicnode), * b = readXml(xmlnode);
    check(a && b && messages.errors.empty(), std::string(info->name) + " is not read: " + messages.errors);
    check(!root || messages.warnings.empty(), messages.warnings);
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
  check(tested == 50, "number of node types: " + std::to_string(tested));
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

  expectWarning(c + "Group { } Extrusion { spine [ 0 0 0 ] } Extrusion { }", "Extrusion (component Geometry3D, level 4) is not supported yet", 1);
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
  expectWarning(c + "PROTO P [ inputOutput SFFloat a 1 ] { Group { } } P { a 2 } Group { }", "PROTO is not supported yet");
  expectWarning(c + "EXTERNPROTO P [ inputOutput SFFloat a ] \"p.x3dv\" P { } Group { }", "EXTERNPROTO is not");
  expectWarning(c + "Group { children [ EXTERNPROTO P [ ] [ \"p.x3dv\" ] P { } Group { } ] }", "EXTERNPROTO is not");
  expectWarning(c + "IMPORT I.a AS b EXPORT c AS d EXPORT e Group { }", "IMPORT is not supported yet");
  expectWarning(c + "Script { inputOnly SFTime t outputOnly MFNode n inputOutput SFNode m DEF G Group { }\n"
                "initializeOnly MFVec3f v [ 1 2 3 ] url \"javascript: { }\" } USE G", "Script (component Scripting, level 1)");
  {
    Messages script;
    readClassic("DEF S Script { inputOnly SFTime t initializeOnly SFNode s USE S } DEF T TimeSensor { } ROUTE T.time TO S.t")->unref();
    check(script.warnings.find("Script (component") != std::string::npos &&
          script.warnings.find('\n') == script.warnings.length() - 1, "only one message: " + script.warnings);
  }
  expectWarning("#X3D V4.0 utf8\nPROFILE Core Group { }", "only 3.0 to 3.3");
  expectWarning("#X3D V3.3 utf8\nPROFILE Foo Group { }", "no profile \"Foo\"");
  expectWarning("#X3D V3.3 utf8\nGroup { }", "no PROFILE statement");
  expectWarning("#X3D V3.3 utf8\nPROFILE Core COMPONENT NURBS:4 Group { }", "component NURBS is not supported yet");
  expectWarning("#X3D V3.3 utf8\nPROFILE Core COMPONENT Geometry3D:4 Group { }", "only supported at level");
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
  expectWarning(x + "<ProtoDeclare name='P'><ProtoBody><Group/></ProtoBody></ProtoDeclare><ProtoInstance name='P'/><Group/>" + end, "ProtoDeclare is not supported yet");
  expectWarning(x + "<Foo><Bar/></Foo><Group/>" + end, "no node type \"Foo\"");
  expectWarning(x + "<Script><![CDATA[ if (a < b) { } ]]></Script><Group/>" + end, "Script (component");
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

void testReadFiles()
{
  // Through SoDB, with a texture next to the file.
  check(system("mkdir -p x3dreadtest") == 0, "directory");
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
  root->unref();
  scene->unref();
}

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
    { "faceset", testFaceSet }, { "trianglesets", testTriangleSets },
    { "lines", testLines }, { "shapenode", testShapeNode },
    { "rendershapes", testRenderShapes },
    { "textures", testTextures }, { "texcoords", testTexCoords },
    { "rendertextures", testRenderTextures },
    { "lights", testLights }, { "bindable", testBindable },
    { "time", testTime }, { "background", testBackground },
    { "readfields", testReadFields }, { "readscene", testReadScene },
    { "readerrors", testReadErrors }, { "readfiles", testReadFiles },
    { "scene", testScene } };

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
      std::cerr << "no OpenGL context, skipped\n";
      result = 77;
    }
    catch (const std::exception & e) {
      std::cerr << "FAILED: " << e.what() << '\n';
      result = 1;
    }
  }
  SoDB::finish();
  return result;
}
