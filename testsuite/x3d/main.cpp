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
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/actions/SoWriteAction.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoInfo.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoSeparator.h>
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
void countTriangle(void *, SoCallbackAction *, const SoPrimitiveVertex *,
                   const SoPrimitiveVertex *, const SoPrimitiveVertex *) { numtriangles++; }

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
  callback.addTriangleCallback(SoX3DBox::getClassTypeId(), countTriangle, NULL);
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

} // namespace

int main(int argc, char ** argv)
{
  static const struct { const char * name; void (* func)(); } cases[] = {
    { "typeinfo", testTypeInfo }, { "nodes", testNodes }, { "fields", testFields },
    { "group", testGroup }, { "io", testIO }, { "box", testBox },
    { "material", testMaterial }, { "interpolator", testInterpolator },
    { "render", testRender } };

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
