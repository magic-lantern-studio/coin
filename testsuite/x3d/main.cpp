// Tests for the X3D nodes, fields and type information. Usage: CoinX3DTest <case>

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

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
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/actions/SoWriteAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/nodes/SoCone.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoCylinder.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoInfo.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSphere.h>
#include <Inventor/nodes/SoTexture2.h>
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
      if (!spec.defaultvalue) continue;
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
  set->color = makeColors(4);
  t = getTriangles(shape);
  check(near(t.colors[5], SbVec3f(1, 1, 0.99f)) || t.colors[5][0] > 0.99f, "line color for each vertex");
  material->emissiveColor.setValue(0, 0, 0);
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
    { "rendershapes", testRenderShapes } };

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
