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

#include "x3d/SoX3DJavaP.h"

#ifdef HAVE_X3D_JAVA

/*
  The Java binding, see ISO/IEC 19777-2. The classes scripts use are in java/. They have
  only the functions here for everything they do, which are in the class Native.

  The library of the Java virtual machine is loaded when the first script needs it, so
  that applications do not depend on it.
*/

#include <jni.h>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include <Inventor/C/base/string.h>
#include <Inventor/C/glue/dl.h>
#include <Inventor/C/tidbits.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbTime.h>
#include <Inventor/SbVec2s.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>
#include <Inventor/X3Dnodes/SoX3DBrowser.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/X3Dnodes/SoX3DScriptEngine.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoFields.h>
#include <Inventor/lists/SoAuditorList.h>
#include <Inventor/sensors/SoNodeSensor.h>

#include "coindefs.h"
#include "tidbitsp.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DUpdatesP.h"

class SoX3DJavaScriptEngine;

namespace {

// *************************************************************************
// Texts and exceptions

// The functions of JNI for UTF-8 use another encoding for some characters.
jstring
to_string(JNIEnv * env, const std::string & text)
{
  std::vector<jchar> result;
  size_t pos = 0;
  while (pos < text.length()) {
    uint32_t value = 0;
    const size_t length = cc_string_utf8_decode(text.data() + pos, text.length() - pos, &value);
    pos += length > 0 ? length : 1;
    if (length == 0) value = 0xfffd;
    if (value >= 0x10000) {
      result.push_back(jchar(0xd800 + ((value - 0x10000) >> 10)));
      value = 0xdc00 + ((value - 0x10000) & 0x3ff);
    }
    result.push_back(jchar(value));
  }
  return env->NewString(result.empty() ? NULL : &result[0], jsize(result.size()));
}

std::string
from_string(JNIEnv * env, jstring text)
{
  std::string result;
  if (!text) return result;
  std::vector<jchar> values(env->GetStringLength(text));
  if (!values.empty()) env->GetStringRegion(text, 0, jsize(values.size()), &values[0]);
  for (size_t i = 0; i < values.size(); i++) {
    uint32_t value = values[i];
    if (value >= 0xd800 && value < 0xdc00 && i + 1 < values.size() && values[i + 1] >= 0xdc00 && values[i + 1] < 0xe000) {
      value = 0x10000 + ((value - 0xd800) << 10) + (values[++i] - 0xdc00);
    }
    else if (value >= 0xd800 && value < 0xe000) value = 0xfffd;
    char buffer[8];
    result.append(buffer, cc_string_utf8_encode(buffer, sizeof(buffer), value));
  }
  return result;
}

jobjectArray
to_strings(JNIEnv * env, const std::vector<std::string> & list)
{
  jclass type = env->FindClass("java/lang/String");
  jobjectArray result = type ? env->NewObjectArray(jsize(list.size()), type, NULL) : NULL;
  for (size_t i = 0; i < list.size() && result; i++) {
    jstring text = to_string(env, list[i]);
    if (!text) return NULL;
    env->SetObjectArrayElement(result, jsize(i), text);
    env->DeleteLocalRef(text);
  }
  return result;
}

std::vector<std::string>
from_strings(JNIEnv * env, jobjectArray list)
{
  std::vector<std::string> result(list ? env->GetArrayLength(list) : 0);
  for (size_t i = 0; i < result.size(); i++) {
    jstring text = static_cast<jstring>(env->GetObjectArrayElement(list, jsize(i)));
    result[i] = from_string(env, text);
    env->DeleteLocalRef(text);
  }
  return result;
}

// The names are those of the classes in org.web3d.x3d.sai.
void
throw_exception(JNIEnv * env, const char * name, const std::string & text)
{
  if (env->ExceptionCheck()) return;
  jclass type = env->FindClass((std::string("org/web3d/x3d/sai/") + name).c_str());
  if (!type) return; // has thrown another one
  jstring message = to_string(env, text);
  jmethodID constructor = env->GetMethodID(type, "<init>", "(Ljava/lang/String;)V");
  if (!constructor) return;
  jobject exception = env->NewObject(type, constructor, message);
  if (exception) env->Throw(static_cast<jthrowable>(exception));
}

const char *
get_access_name(const SoX3DTypeInfo::AccessType access)
{
  switch (access) {
  case SoX3DTypeInfo::INITIALIZE_ONLY: return "initializeOnly";
  case SoX3DTypeInfo::INPUT_ONLY: return "inputOnly";
  case SoX3DTypeInfo::OUTPUT_ONLY: return "outputOnly";
  default: return "inputOutput";
  }
}

// *************************************************************************

// Calls the listeners of a field which is not one of the script.
struct Watcher {
  Watcher(SoX3DJavaScriptEngine * watchengine, const SoX3DFieldRef & watched, SoSensorCB * callback)
    : engine(watchengine), field(watched), listener(NULL), sensor(callback, this) { this->sensor.setPriority(0); }
  SoX3DJavaScriptEngine * engine; // NULL if it does not exist any more
  SoX3DFieldRef field;
  jobject listener;
  SoX3DFieldSensor sensor;
};

// What objects of Java have from Coin.
struct Handle {
  enum Type { NODE, FIELD, CONTEXT, ROUTE, PROTOTYPE, WATCHER };
  Handle(const Type handletype); // for the script which is running
  ~Handle();
  // It is not known when Java deletes its objects, so nothing is kept after the script.
  void clear(void);
  Type type;
  SoX3DJavaScriptEngine * engine; // NULL after clear()
  SoNode * node;       // NODE, is NULL if it does not exist any more
  SbBool hasnode;      // whether there is a reference, which there is not for the script itself
  SoX3DScene * scene;  // CONTEXT, only for a new scene, which has a reference
  SoX3DFieldRef field;
  SoX3DExecutionContext context;
  SoX3DRoute route;
  SoX3DProtoDeclaration prototype;
  Watcher * watcher;
};

} // namespace

// *************************************************************************

class SoX3DJavaScriptEngine : public SoX3DScriptEngine {
public:
  SoX3DJavaScriptEngine(SoX3DScript * node);
  // For a Java application, and its nodes and fields if there is no viewer.
  SoX3DJavaScriptEngine(SoX3DJavaViewer * javaviewer, JNIEnv * env, jobject javabrowser);
  ~SoX3DJavaScriptEngine();
  SbBool load(const SbString & url, const SbString & filename) override;
  SbBool hasPrepareEvents(void) const override { return this->hasprepare; }
  void prepareEvents(const SbTime & time) override;
  void processEvent(const char * fieldname, const SoField & value, const SbTime & time) override;
  void eventsProcessed(void) override;
  void shutdown(void) override;

  // Coin can be used by Java while one of these exists.
  class Scope {
  public:
    Scope(SoX3DJavaScriptEngine * engine);
    ~Scope();
  private:
    SoX3DJavaScriptEngine * previous;
    std::thread::id previousthread;
  };
  // Everything which runs code from C++ is between these.
  class Call {
  public:
    Call(SoX3DJavaScriptEngine * engine, JNIEnv * env);
    ~Call();
  private:
    const Scope scope;
    JNIEnv * env;
  };

  jlong addNode(SoNode * node);
  jlong addScene(SoX3DScene * scene);
  void addWatcher(Watcher * watcher) { this->watchers.insert(watcher); }
  void removeWatcher(Watcher * watcher) { this->watchers.erase(watcher); }
  SoX3DExecutionContext getContext(void) const;
  SoX3DBrowser * findBrowser(void) const {
    return this->viewer ? this->viewer->getBrowser() : SoX3DBrowser::find(this->getContext().getScene());
  }
  SoX3DBrowser * getBrowser(void);
  void listen(const SbBool on);
  void postError(const std::string & text);
  // For what is not called by the script node.
  void run(const std::function<void (JNIEnv *)> & function);
  static void watchCB(void * closure, SoSensor * sensor);

  SoX3DScript * script; // NULL in an application
  SoX3DJavaViewer * viewer; // also NULL for all else in an application
  // While an event of a field of the script is processed.
  const SoField * eventfield;
  const SoField * eventvalue;

  // The engine whose code is running, and the thread of it.
  static SoX3DJavaScriptEngine * running;
  static std::atomic<std::thread::id> thread;
  static int depth;
  // These are released when no code is running.
  static std::vector<SoBase *> unused;
  std::set<Handle *> handles;

private:
  void clearHandles(void);
  static void releaseUnused(void);
  static void browserCB(SoX3DBrowser * browser, SoX3DBrowser::Event event, void * closure);

  jobject runner;
  std::set<Watcher *> watchers;
  std::unique_ptr<SoX3DBrowser> ownbrowser;
  std::string filename;
  int numerrors;
  SbBool hasprepare, listening;
};

SoX3DJavaScriptEngine * SoX3DJavaScriptEngine::running = NULL;
std::atomic<std::thread::id> SoX3DJavaScriptEngine::thread;
int SoX3DJavaScriptEngine::depth = 0;
std::vector<SoBase *> SoX3DJavaScriptEngine::unused;

namespace {

Handle::Handle(const Type handletype)
  : type(handletype), engine(SoX3DJavaScriptEngine::running), node(NULL), hasnode(FALSE), scene(NULL), watcher(NULL)
{
  this->engine->handles.insert(this);
}

Handle::~Handle()
{
  if (this->engine) this->engine->handles.erase(this);
  this->clear();
}

void
Handle::clear(void)
{
  if (this->node && this->hasnode) SoX3DJavaScriptEngine::unused.push_back(this->node);
  if (this->scene) SoX3DJavaScriptEngine::unused.push_back(this->scene);
  this->engine = NULL;
  this->node = NULL;
  this->scene = NULL;
  this->field = SoX3DFieldRef();
  this->context = SoX3DExecutionContext();
  this->route = SoX3DRoute();
  this->prototype = SoX3DProtoDeclaration();
}

void
delete_handle(JNIEnv * env, Handle * handle)
{
  if (Watcher * watcher = handle->watcher) {
    if (watcher->engine) watcher->engine->removeWatcher(watcher);
    if (watcher->listener) env->DeleteGlobalRef(watcher->listener);
    delete watcher;
  }
  delete handle;
}

// *************************************************************************
// Values, as arrays of Java

template <class Element> struct JavaArray;
#define JAVA_ARRAY(element, name) \
  template <> struct JavaArray<element> { \
    static const char * getSignature(void); \
    static jarray to(JNIEnv * env, const element * values, const jsize num) { \
      element##Array result = env->New##name##Array(num); \
      if (result && num > 0) env->Set##name##ArrayRegion(result, 0, num, values); \
      return result; \
    } \
    static void from(JNIEnv * env, jobject array, element * values, const jsize num) { \
      if (num > 0) env->Get##name##ArrayRegion(static_cast<element##Array>(array), 0, num, values); \
    } \
  }
JAVA_ARRAY(jboolean, Boolean);
JAVA_ARRAY(jint, Int);
JAVA_ARRAY(jlong, Long);
JAVA_ARRAY(jfloat, Float);
JAVA_ARRAY(jdouble, Double);
#undef JAVA_ARRAY
const char * JavaArray<jboolean>::getSignature(void) { return "[Z"; }
const char * JavaArray<jint>::getSignature(void) { return "[I"; }
const char * JavaArray<jlong>::getSignature(void) { return "[J"; }
const char * JavaArray<jfloat>::getSignature(void) { return "[F"; }
const char * JavaArray<jdouble>::getSignature(void) { return "[D"; }

struct BoolType {
  typedef SbBool Value;
  typedef jboolean Element;
  enum { WIDTH = 1 };
  static void to(const Value & value, Element * result) { *result = value ? JNI_TRUE : JNI_FALSE; }
  static void from(const Element * values, Value & result) { result = *values != JNI_FALSE; }
};
template <class Number, class JavaNumber> struct NumberType {
  typedef Number Value;
  typedef JavaNumber Element;
  enum { WIDTH = 1 };
  static void to(const Value & value, Element * result) { *result = Element(value); }
  static void from(const Element * values, Value & result) { result = Number(*values); }
};
struct TimeType {
  typedef SbTime Value;
  typedef jdouble Element;
  enum { WIDTH = 1 };
  static void to(const Value & value, Element * result) { *result = value.getValue(); }
  static void from(const Element * values, Value & result) { result.setValue(*values); }
};
template <class Vector, class Number, int SIZE> struct VectorType {
  typedef Vector Value;
  typedef Number Element;
  enum { WIDTH = SIZE };
  static void to(const Value & value, Element * result) { for (int i = 0; i < SIZE; i++) result[i] = value[i]; }
  static void from(const Element * values, Value & result) { for (int i = 0; i < SIZE; i++) result[i] = values[i]; }
};
struct RotationType {
  typedef SbRotation Value;
  typedef jfloat Element;
  enum { WIDTH = 4 };
  static void to(const Value & value, Element * result) {
    SbVec3f axis;
    value.getValue(axis, result[3]);
    for (int i = 0; i < 3; i++) result[i] = axis[i];
  }
  static void from(const Element * values, Value & result) {
    const SbVec3f axis(values[0], values[1], values[2]);
    if (axis.length() > 0.0f) result.setValue(axis, values[3]);
    else result = SbRotation::identity();
  }
};
template <class Matrix, class Number, int SIZE> struct MatrixType {
  typedef Matrix Value;
  typedef Number Element;
  enum { WIDTH = SIZE * SIZE };
  static void to(const Value & value, Element * result) { for (int i = 0; i < WIDTH; i++) result[i] = value[i / SIZE][i % SIZE]; }
  static void from(const Element * values, Value & result) { for (int i = 0; i < WIDTH; i++) result[i / SIZE][i % SIZE] = values[i]; }
};

// For fields whose values have a fixed number of elements.
struct Converter {
  int width;
  jarray (*get)(JNIEnv * env, const SoField * field, int start, int num);
  // The array has been checked, and there is enough space in the field.
  void (*set)(JNIEnv * env, jobject array, SoField * field, int start, int num);
  const char * (*getSignature)(void);
};

template <class Field, class Type> jarray
get_single(JNIEnv * env, const SoField * field, int COIN_UNUSED_ARG(start), int COIN_UNUSED_ARG(num))
{
  typename Type::Element elements[Type::WIDTH];
  Type::to(static_cast<const Field *>(field)->getValue(), elements);
  return JavaArray<typename Type::Element>::to(env, elements, Type::WIDTH);
}

template <class Field, class Type> void
set_single(JNIEnv * env, jobject array, SoField * field, int COIN_UNUSED_ARG(start), int COIN_UNUSED_ARG(num))
{
  typename Type::Element elements[Type::WIDTH];
  JavaArray<typename Type::Element>::from(env, array, elements, Type::WIDTH);
  typename Type::Value value;
  Type::from(elements, value);
  static_cast<Field *>(field)->setValue(value);
}

template <class Field, class Type> jarray
get_multi(JNIEnv * env, const SoField * field, int start, int num)
{
  std::vector<typename Type::Element> elements(size_t(num) * Type::WIDTH + 1);
  const typename Type::Value * values = num > 0 ? static_cast<const Field *>(field)->getValues(start) : NULL;
  for (int i = 0; i < num; i++) Type::to(values[i], &elements[size_t(i) * Type::WIDTH]);
  return JavaArray<typename Type::Element>::to(env, &elements[0], num * Type::WIDTH);
}

template <class Field, class Type> void
set_multi(JNIEnv * env, jobject array, SoField * field, int start, int num)
{
  std::vector<typename Type::Element> elements(size_t(num) * Type::WIDTH + 1);
  JavaArray<typename Type::Element>::from(env, array, &elements[0], num * Type::WIDTH);
  typename Type::Value * values = static_cast<Field *>(field)->startEditing();
  for (int i = 0; i < num; i++) Type::from(&elements[size_t(i) * Type::WIDTH], values[start + i]);
  static_cast<Field *>(field)->finishEditing();
}

template <class Single, class Multi, class Type> void
add_converters(std::map<int, Converter> & converters)
{
  const Converter single = { Type::WIDTH, get_single<Single, Type>, set_single<Single, Type>, JavaArray<typename Type::Element>::getSignature };
  const Converter multi = { Type::WIDTH, get_multi<Multi, Type>, set_multi<Multi, Type>, JavaArray<typename Type::Element>::getSignature };
  converters[Single::getClassTypeId().getKey()] = single;
  converters[Multi::getClassTypeId().getKey()] = multi;
}

// Returns NULL for strings, nodes and images.
const Converter *
find_converter(const SoField * field)
{
  static const std::map<int, Converter> all = []() {
    std::map<int, Converter> result;
    add_converters<SoSFBool, SoMFBool, BoolType>(result);
    add_converters<SoSFInt32, SoMFInt32, NumberType<int32_t, jint> >(result);
    add_converters<SoSFFloat, SoMFFloat, NumberType<float, jfloat> >(result);
    add_converters<SoSFDouble, SoMFDouble, NumberType<double, jdouble> >(result);
    add_converters<SoSFTime, SoMFTime, TimeType>(result);
    add_converters<SoSFVec2f, SoMFVec2f, VectorType<SbVec2f, float, 2> >(result);
    add_converters<SoSFVec2d, SoMFVec2d, VectorType<SbVec2d, double, 2> >(result);
    add_converters<SoSFVec3f, SoMFVec3f, VectorType<SbVec3f, float, 3> >(result);
    add_converters<SoSFVec3d, SoMFVec3d, VectorType<SbVec3d, double, 3> >(result);
    add_converters<SoSFVec4f, SoMFVec4f, VectorType<SbVec4f, float, 4> >(result);
    add_converters<SoSFVec4d, SoMFVec4d, VectorType<SbVec4d, double, 4> >(result);
    add_converters<SoSFColor, SoMFColor, VectorType<SbColor, float, 3> >(result);
    add_converters<SoSFColorRGBA, SoMFColorRGBA, VectorType<SbColor4f, float, 4> >(result);
    add_converters<SoSFRotation, SoMFRotation, RotationType>(result);
    add_converters<SoSFMatrix, SoMFMatrix, MatrixType<SbMatrix, float, 4> >(result);
    add_converters<SoSFMatrix4d, SoMFMatrix4d, MatrixType<SbDPMatrix, double, 4> >(result);
    add_converters<SoSFMatrix3f, SoMFMatrix3f, MatrixType<SbMatrix3f, float, 3> >(result);
    add_converters<SoSFMatrix3d, SoMFMatrix3d, MatrixType<SbMatrix3d, double, 3> >(result);
    return result;
  }();
  const std::map<int, Converter>::const_iterator it = all.find(field->getTypeId().getKey());
  return it == all.end() ? NULL : &it->second;
}

SbBool
is_multi(const SoField * field)
{
  return field->isOfType(SoMField::getClassTypeId());
}

SbBool
is_image(const SoField * field)
{
  return field->isOfType(SoSFImage::getClassTypeId()) || field->isOfType(SoMFImage::getClassTypeId());
}

// *** Images are width, height, components, and a number for each pixel.

void
add_image(std::vector<jint> & result, const unsigned char * bytes, SbVec2s size, int components)
{
  if (!bytes) {
    size.setValue(0, 0);
    components = 0;
  }
  result.push_back(size[0]);
  result.push_back(size[1]);
  result.push_back(components);
  const size_t num = size_t(size[0]) * size_t(size[1]);
  for (size_t i = 0; i < num; i++) {
    uint32_t pixel = 0;
    for (int j = 0; j < components; j++) pixel = (pixel << 8) | *bytes++;
    result.push_back(jint(pixel));
  }
}

// Returns FALSE after an exception.
SbBool
get_images(JNIEnv * env, jobject array, std::vector<SbImage> & images)
{
  std::vector<jint> values(env->GetArrayLength(static_cast<jarray>(array)) + 1);
  const size_t num = values.size() - 1;
  JavaArray<jint>::from(env, array, &values[0], jsize(num));
  size_t pos = 0;
  while (pos < num) {
    const jint * header = &values[pos];
    if (num - pos < 3 || header[0] < 0 || header[0] > 32767 || header[1] < 0 || header[1] > 32767 || header[2] < 0 || header[2] > 4 ||
        size_t(header[0]) * size_t(header[1]) > num - pos - 3) {
      throw_exception(env, "InvalidFieldValueException", "The size of the image is not possible.");
      return FALSE;
    }
    const int components = header[2];
    const size_t numpixels = size_t(header[0]) * size_t(header[1]);
    std::vector<unsigned char> bytes(numpixels * components + 1);
    for (size_t i = 0; i < numpixels; i++) {
      for (int j = 0; j < components; j++) {
        bytes[i * components + j] = static_cast<unsigned char>(uint32_t(header[3 + i]) >> (8 * (components - 1 - j)));
      }
    }
    images.push_back(SbImage(&bytes[0], SbVec2s(short(header[0]), short(header[1])), components));
    pos += 3 + numpixels;
  }
  return TRUE;
}

// *************************************************************************
// The functions for the class Native

#define NATIVE(type, name, ...) type JNICALL name(JNIEnv * env, jclass, ##__VA_ARGS__)

// Coin can only be used by the thread which is running a script.
#define CHECK(...) \
  if (SoX3DJavaScriptEngine::thread.load() != std::this_thread::get_id()) { \
    throw_exception(env, "InvalidOperationTimingException", "This is only possible while the browser calls the script, and in the same thread."); \
    return __VA_ARGS__; \
  } \
  SoX3DJavaScriptEngine * engine = SoX3DJavaScriptEngine::running; \
  (void) engine

jlong
get_long(Handle * handle)
{
  return jlong(reinterpret_cast<uintptr_t>(handle));
}

Handle *
get_handle(JNIEnv * env, const jlong value, const Handle::Type type)
{
  static const char * const names[][2] = {
    { "InvalidNodeException", "The node" }, { "InvalidFieldException", "The field" }, { "InvalidExecutionContextException", "The scene" },
    { "InvalidRouteException", "The route" }, { "InvalidProtoException", "The prototype" }, { "InvalidFieldException", "The listener" }
  };
  Handle * handle = reinterpret_cast<Handle *>(uintptr_t(value));
  const SbBool exists = handle && handle->type == type &&
    (type != Handle::NODE || handle->node) && (type != Handle::FIELD || handle->field.isValid()) &&
    (type != Handle::CONTEXT || handle->context.isValid()) && (type != Handle::ROUTE || handle->route.isValid()) &&
    (type != Handle::PROTOTYPE || handle->prototype.isValid());
  if (exists) return handle;
  throw_exception(env, names[type][0], std::string(names[type][1]) + (handle ? " does not exist any more." : " has been disposed."));
  return NULL;
}

// NULL is a possible value for nodes. Returns FALSE after an exception.
SbBool
get_node(JNIEnv * env, const jlong value, SoNode *& node)
{
  node = NULL;
  if (value == 0) return TRUE;
  Handle * handle = get_handle(env, value, Handle::NODE);
  if (handle) node = handle->node;
  return handle != NULL;
}

// Other threads of an application do not know which viewer something is from.
SoX3DJavaScriptEngine *
use_owner(SoX3DJavaScriptEngine * engine, const Handle * handle)
{
  if (!engine->script && !engine->viewer && handle->engine) engine = SoX3DJavaScriptEngine::running = handle->engine;
  return engine;
}

#define HANDLE(name, value, type, result) \
  CHECK(result); \
  Handle * name##handle = get_handle(env, value, Handle::type); \
  if (!name##handle) return result; \
  engine = use_owner(engine, name##handle)
#define NODE(value, result) HANDLE(node, value, NODE, result); SoNode * node = nodehandle->node
#define FIELD(value, result) HANDLE(field, value, FIELD, result); const SoX3DFieldRef & field = fieldhandle->field
#define CONTEXT(value, result) HANDLE(context, value, CONTEXT, result); const SoX3DExecutionContext & context = contexthandle->context
#define ROUTE(value, result) HANDLE(route, value, ROUTE, result); const SoX3DRoute & route = routehandle->route
#define PROTOTYPE(value, result) HANDLE(prototype, value, PROTOTYPE, result); const SoX3DProtoDeclaration & prototype = prototypehandle->prototype

template <class Function> jlongArray
make_longs(JNIEnv * env, const int num, const Function & function)
{
  std::vector<jlong> values(size_t(num) + 1);
  for (int i = 0; i < num; i++) values[i] = function(i);
  return static_cast<jlongArray>(JavaArray<jlong>::to(env, &values[0], num));
}

void
add_field(std::vector<std::string> & list, const char * name, const char * type, const SoX3DTypeInfo::AccessType access)
{
  list.push_back(name);
  list.push_back(type);
  list.push_back(get_access_name(access));
}

NATIVE(void, release, jlong value)
{
  // This is also possible when no script is running.
  if (value != 0) delete_handle(env, reinterpret_cast<Handle *>(uintptr_t(value)));
}

// *** Nodes

SbBool
is_instance(const SoX3DExecutionContext & context, SoNode * node)
{
  const SoX3DTypeInfo::NodeInfo * info = node ? SoX3DTypeInfo::find(node->getTypeId()) : NULL;
  return info && strcmp(info->name, context.getNodeTypeName(node).getString()) != 0;
}

NATIVE(jobjectArray, node_types, jlong value)
{
  NODE(value, NULL);
  const SoX3DExecutionContext context = engine->getContext();
  const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(node->getTypeId());
  std::vector<std::string> result;
  result.push_back(context.getNodeTypeName(node).getString());
  result.push_back(is_instance(context, node) ? "true" : "false");
  std::string component;
  for (const char * c = info ? info->component : ""; *c; c++) {
    if (*c != '-') component += char(*c >= 'A' && *c <= 'Z' ? *c - 'A' + 'a' : *c);
  }
  result.push_back(component);
  if (info) result.push_back(info->name);
  for (const char * const * type = info ? info->abstracttypes : NULL; type && *type; type++) result.push_back(*type);
  return to_strings(env, result);
}

NATIVE(jlong, node_key, jlong value)
{
  NODE(value, 0);
  return jlong(reinterpret_cast<uintptr_t>(node));
}

NATIVE(jlong, node_field, jlong value, jstring name)
{
  NODE(value, 0);
  const SoX3DFieldRef field = engine->getContext().getField(node, from_string(env, name).c_str());
  if (!field.isValid()) return 0;
  Handle * handle = new Handle(Handle::FIELD);
  handle->field = field;
  return get_long(handle);
}

NATIVE(jobjectArray, node_fields, jlong value)
{
  NODE(value, NULL);
  const SoX3DExecutionContext context = engine->getContext();
  std::vector<std::string> result;
  const int num = context.getNumFields(node);
  for (int i = 0; i < num; i++) {
    const SoX3DFieldRef field = context.getField(node, i);
    add_field(result, field.getName().getString(), field.getType().getString(), field.getAccessType());
  }
  return to_strings(env, result);
}

// *** Fields

// Returns NULL if it can not be read. A script can read its own fields which are only for
// events, and has the value of the event while it is processed.
const SoField *
get_value(const SoX3DJavaScriptEngine * engine, const SoX3DFieldRef & field)
{
  const SoField * own = field.getNode() == engine->script ? field.getField() : NULL;
  const SoField * value = own ? SoX3DUpdates::getValue(own) : field.getValue();
  return own && own == engine->eventfield && value == own ? engine->eventvalue : value;
}

NATIVE(jobjectArray, field_info, jlong value)
{
  FIELD(value, NULL);
  std::vector<std::string> result;
  add_field(result, field.getName().getString(), field.getType().getString(), field.getAccessType());
  return to_strings(env, result);
}

NATIVE(jint, field_state, jlong value)
{
  FIELD(value, 0);
  return (get_value(engine, field) ? 1 : 0) + (field.isWritable() ? 2 : 0);
}

NATIVE(jlong, field_node, jlong value)
{
  FIELD(value, 0);
  return jlong(reinterpret_cast<uintptr_t>(field.getNode()));
}

const SoField *
read_value(JNIEnv * env, const SoX3DJavaScriptEngine * engine, const SoX3DFieldRef & field)
{
  const SoField * result = get_value(engine, field);
  if (!result) throw_exception(env, "InvalidReadableFieldException", std::string("The field \"") + field.getName().getString() + "\" can not be read.");
  return result;
}

int
get_size(const SoField * field)
{
  return is_multi(field) ? static_cast<const SoMField *>(field)->getNum() : 1;
}

NATIVE(jint, field_size, jlong value)
{
  FIELD(value, 0);
  const SoField * current = read_value(env, engine, field);
  if (!current) return 0;
  if (current->isOfType(SoSFImage::getClassTypeId())) {
    SbVec2s size;
    int components;
    return static_cast<const SoSFImage *>(current)->getValue(size, components) ? 3 + size[0] * size[1] : 3;
  }
  return get_size(current);
}

NATIVE(jobject, field_get, jlong value, jint start, jint num)
{
  FIELD(value, NULL);
  const SoField * current = read_value(env, engine, field);
  if (!current) return NULL;
  const int size = get_size(current);
  if (num < 0) num = size - start;
  if (start < 0 || num < 0 || start > size - num) {
    throw_exception(env, "InvalidFieldException", "The field does not have so many values.");
    return NULL;
  }
  if (const Converter * converter = find_converter(current)) return converter->get(env, current, start, num);
  if (is_image(current)) {
    std::vector<jint> result;
    if (is_multi(current)) {
      for (int i = start; i < start + num; i++) {
        SbVec2s imagesize;
        int components;
        const unsigned char * bytes = (*static_cast<const SoMFImage *>(current))[i].getValue(imagesize, components);
        add_image(result, bytes, imagesize, components);
      }
    }
    else {
      SbVec2s imagesize;
      int components;
      const unsigned char * bytes = static_cast<const SoSFImage *>(current)->getValue(imagesize, components);
      add_image(result, bytes, imagesize, components);
    }
    result.reserve(1);
    return JavaArray<jint>::to(env, result.data(), jsize(result.size()));
  }
  if (current->isOfType(SoSFNode::getClassTypeId()) || current->isOfType(SoMFNode::getClassTypeId())) {
    return make_longs(env, num, [&](int i) {
      return engine->addNode(is_multi(current) ? (*static_cast<const SoMFNode *>(current))[start + i] : static_cast<const SoSFNode *>(current)->getValue());
    });
  }
  std::vector<std::string> strings;
  for (int i = start; i < start + num; i++) {
    strings.push_back(is_multi(current) ? (*static_cast<const SoMFString *>(current))[i].getString() :
                      static_cast<const SoSFString *>(current)->getValue().getString());
  }
  return to_strings(env, strings);
}

// Whether a node can be the value of a field. Fields of prototypes have no list of types.
SbBool
is_accepted(const SoX3DExecutionContext & context, const SoX3DFieldRef & field, SoNode * node)
{
  if (!node || is_instance(context, field.getNode())) return TRUE;
  const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(field.getNode()->getTypeId());
  const SoX3DTypeInfo::FieldInfo * fieldinfo = info ? info->findField(field.getName().getString()) : NULL;
  if (!fieldinfo || !fieldinfo->nodetypes) return TRUE;
  std::string types = fieldinfo->nodetypes;
  while (!types.empty()) {
    const size_t end = types.find('|');
    if (SoX3DTypeInfo::conformsTo(node->getTypeId(), types.substr(0, end).c_str())) return TRUE;
    types.erase(0, end == std::string::npos ? types.length() : end + 1);
  }
  return FALSE;
}

// Replaces values from start, or all if num is negative. For fields with one value, this
// is always the whole value.
void
change_values(JNIEnv * env, const SoX3DJavaScriptEngine * engine, const SoX3DFieldRef & field, int start, int num, jobject values)
{
  const auto invalid = [&](const std::string & text) { throw_exception(env, "InvalidFieldValueException", text); };
  const SoField * type = field.getField();
  if (!field.isWritable()) {
    throw_exception(env, "InvalidWritableFieldException", std::string("The field \"") + field.getName().getString() + "\" can not be set.");
    return;
  }
  if (!type) return; // is not used in the prototype
  // Everything is checked before something is changed.
  const Converter * converter = find_converter(type);
  std::vector<SbImage> images;
  std::vector<SoNode *> nodes;
  std::vector<std::string> strings;
  const SbBool isnode = type->isOfType(SoSFNode::getClassTypeId()) || type->isOfType(SoMFNode::getClassTypeId());
  int count = 0;
  if (values) {
    const char * signature = converter ? converter->getSignature() : is_image(type) ? "[I" : isnode ? "[J" : "[Ljava/lang/String;";
    jclass expected = env->FindClass(signature);
    if (!expected) return;
    if (!env->IsInstanceOf(values, expected)) return invalid("The value has the wrong type.");
    const int length = env->GetArrayLength(static_cast<jarray>(values));
    if (converter) {
      if (length % converter->width != 0) return invalid("The value has the wrong length.");
      count = length / converter->width;
    }
    else if (is_image(type)) {
      if (!get_images(env, values, images)) return;
      count = int(images.size());
    }
    else if (isnode) {
      std::vector<jlong> handles(size_t(length) + 1);
      JavaArray<jlong>::from(env, values, &handles[0], length);
      for (int i = 0; i < length; i++) {
        SoNode * node;
        if (!get_node(env, handles[i], node)) return;
        if (!is_accepted(engine->getContext(), field, node)) {
          return invalid(std::string("The field \"") + field.getName().getString() + "\" can not have this node.");
        }
        nodes.push_back(node);
      }
      count = length;
    }
    else {
      strings = from_strings(env, static_cast<jobjectArray>(values));
      count = length;
    }
  }
  if (!is_multi(type) && count != 1) return invalid("The field needs one value.");
  const SoField * current = get_value(engine, field);
  const int size = current ? get_size(current) : 0;
  if (num < 0) num = size - start;
  if (is_multi(type) && (start < 0 || start > size || num > size - start)) return invalid("The field does not have so many values.");

  const auto change = [&](SoField * target) {
    if (is_multi(target)) {
      SoMField * multi = static_cast<SoMField *>(target);
      if (num > count) multi->deleteValues(start + count, num - count);
      else if (count > num && start + num == size) multi->setNum(start + count);
      else if (count > num) multi->insertSpace(start + num, count - num);
    }
    if (count == 0) return;
    if (converter) return converter->set(env, values, target, start, count);
    for (int i = 0; i < count; i++) {
      if (target->isOfType(SoMFNode::getClassTypeId())) static_cast<SoMFNode *>(target)->set1Value(start + i, nodes[i]);
      else if (target->isOfType(SoSFNode::getClassTypeId())) static_cast<SoSFNode *>(target)->setValue(nodes[i]);
      else if (target->isOfType(SoMFImage::getClassTypeId())) static_cast<SoMFImage *>(target)->set1Value(start + i, images[i]);
      else if (target->isOfType(SoSFImage::getClassTypeId())) {
        SbVec2s imagesize;
        int components;
        const unsigned char * bytes = images[i].getValue(imagesize, components);
        static_cast<SoSFImage *>(target)->setValue(imagesize, components, bytes);
      }
      else if (is_multi(target)) static_cast<SoMFString *>(target)->set1Value(start + i, strings[i].c_str());
      else static_cast<SoSFString *>(target)->setValue(strings[i].c_str());
    }
  };
  if (SoField * target = field.change()) {
    // This can be the event which is being processed.
    if (current && target != current) target->copyFrom(*current);
    return change(target);
  }
  // It is not only one field.
  const std::unique_ptr<SoField> copy(static_cast<SoField *>(type->getTypeId().createInstance()));
  copy->copyFrom(current ? *current : *type);
  change(copy.get());
  (void) field.setValue(*copy);
}

NATIVE(void, field_set, jlong value, jobject values)
{
  FIELD(value, );
  change_values(env, engine, field, 0, -1, values);
}

NATIVE(void, field_splice, jlong value, jint start, jint num, jobject values)
{
  FIELD(value, );
  change_values(env, engine, field, start, num, values);
}

NATIVE(jlong, field_watch, jlong value, jobject listener)
{
  FIELD(value, 0);
  Handle * handle = new Handle(Handle::WATCHER);
  handle->watcher = new Watcher(engine, field, SoX3DJavaScriptEngine::watchCB);
  handle->watcher->listener = env->NewGlobalRef(listener);
  if (SoField * watched = field.getField()) handle->watcher->sensor.attach(watched);
  engine->addWatcher(handle->watcher);
  return get_long(handle);
}

NATIVE(void, field_unwatch, jlong value)
{
  HANDLE(watcher, value, WATCHER, );
  // It can be the one which is being called, so it is not deleted here.
  Watcher * watcher = watcherhandle->watcher;
  watcher->sensor.detach();
  if (watcher->listener) env->DeleteGlobalRef(watcher->listener);
  watcher->listener = NULL;
}

// *** Finds out when nodes are destroyed.

std::map<SoNode *, std::unique_ptr<SoNodeSensor> > trackers;
std::vector<jlong> trackednodes;

NATIVE(void, node_track, jlong key)
{
  CHECK();
  SoNode * node = reinterpret_cast<SoNode *>(uintptr_t(key));
  std::unique_ptr<SoNodeSensor> & sensor = trackers[node];
  sensor.reset(new SoNodeSensor);
  sensor->setPriority(0);
  sensor->setDeleteCallback([](void * closure, SoSensor *) {
    SoNode * deleted = static_cast<SoNode *>(closure);
    trackednodes.push_back(jlong(reinterpret_cast<uintptr_t>(deleted)));
  }, node);
  sensor->attach(node);
}

NATIVE(jlongArray, nodes_tracked)
{
  CHECK(NULL);
  const std::vector<jlong> nodes = trackednodes;
  trackednodes.clear();
  for (size_t i = 0; i < nodes.size(); i++) trackers.erase(reinterpret_cast<SoNode *>(uintptr_t(nodes[i])));
  return make_longs(env, int(nodes.size()), [&](int i) { return nodes[i]; });
}

// *** Scenes

jlong
add_context(const SoX3DExecutionContext & context)
{
  Handle * handle = new Handle(Handle::CONTEXT);
  handle->context = context;
  return get_long(handle);
}

NATIVE(jlong, context_own)
{
  CHECK(0);
  const SoX3DExecutionContext context = engine->getContext();
  if (context.isValid()) return add_context(context);
  throw_exception(env, "InvalidExecutionContextException", "The script is not in a scene.");
  return 0;
}

NATIVE(jboolean, context_same, jlong value, jlong other)
{
  CONTEXT(value, JNI_FALSE);
  const Handle * otherhandle = get_handle(env, other, Handle::CONTEXT);
  return otherhandle && context == otherhandle->context;
}

NATIVE(jboolean, context_isprototype, jlong value)
{
  CONTEXT(value, JNI_FALSE);
  return context.isPrototype() ? JNI_TRUE : JNI_FALSE;
}

NATIVE(jstring, context_info, jlong value, jstring what)
{
  CONTEXT(value, NULL);
  const std::string name = from_string(env, what);
  if (name == "version") return to_string(env, context.getScene()->getVersion().getString());
  if (name == "encoding") return to_string(env, context.getEncoding().getString());
  if (name == "url") return to_string(env, context.getWorldURL().getString());
  return to_string(env, context.getScene()->getProfile().getString());
}

NATIVE(jobjectArray, context_components, jlong value)
{
  CONTEXT(value, NULL);
  std::vector<std::string> result;
  const SoX3DScene * scene = context.getScene();
  for (int i = 0; i < scene->getNumComponents(); i++) {
    result.push_back(scene->getComponentName(i).getString());
    result.push_back(std::to_string(scene->getComponentLevel(i)));
  }
  return to_strings(env, result);
}

NATIVE(jstring, context_getmeta, jlong value, jstring name)
{
  CONTEXT(value, NULL);
  const std::string text = from_string(env, name);
  const SoX3DScene * scene = context.getScene();
  for (int i = 0; i < scene->getNumMeta(); i++) {
    if (text == scene->getMetaName(i).getString()) return to_string(env, scene->getMetaContent(i).getString());
  }
  return NULL;
}

NATIVE(void, context_setmeta, jlong value, jstring name, jstring text)
{
  CONTEXT(value, );
  if (text) context.getScene()->setMeta(from_string(env, name).c_str(), from_string(env, text).c_str());
  else context.getScene()->removeMeta(from_string(env, name).c_str());
}

NATIVE(jlongArray, context_roots, jlong value)
{
  CONTEXT(value, NULL);
  return make_longs(env, context.getNumRootNodes(), [&](int i) { return engine->addNode(context.getRootNode(i)); });
}

NATIVE(void, context_addroot, jlong value, jlong nodevalue)
{
  CONTEXT(value, );
  const Handle * nodehandle = get_handle(env, nodevalue, Handle::NODE);
  if (!nodehandle) return;
  SoNode * node = nodehandle->node;
  if (context.isPrototype()) return throw_exception(env, "InvalidOperationTimingException", "The nodes of a prototype can not be changed.");
  const SoAuditorList & auditors = node->getAuditors();
  for (int i = 0; i < auditors.getLength(); i++) {
    if (auditors.getType(i) == SoNotRec::PARENT && static_cast<SoNode *>(auditors.getObject(i))->isOfType(SoX3DScene::getClassTypeId())) {
      return throw_exception(env, "NodeInUseException", "The node is in a scene already.");
    }
  }
  context.getScene()->addChild(node);
}

NATIVE(void, context_removeroot, jlong value, jlong nodevalue)
{
  CONTEXT(value, );
  const Handle * nodehandle = get_handle(env, nodevalue, Handle::NODE);
  if (!nodehandle) return;
  SoNode * node = nodehandle->node;
  if (context.isPrototype()) return throw_exception(env, "InvalidOperationTimingException", "The nodes of a prototype can not be changed.");
  const int index = context.getScene()->findChild(node);
  if (index < 0) return throw_exception(env, "InvalidNodeException", "The node is not in the scene.");
  // The script can be a part of it.
  node->ref();
  SoX3DJavaScriptEngine::unused.push_back(node);
  context.getScene()->removeChild(index);
}

NATIVE(jlong, context_create, jlong value, jstring type)
{
  CONTEXT(value, 0);
  return engine->addNode(context.createNode(from_string(env, type).c_str()));
}

NATIVE(jlong, context_createproto, jlong value, jstring name)
{
  CONTEXT(value, 0);
  return engine->addNode(context.createProto(from_string(env, name).c_str()));
}

NATIVE(jlong, context_named, jlong value, jstring name)
{
  CONTEXT(value, 0);
  return engine->addNode(context.getNamedNode(from_string(env, name).c_str()));
}

NATIVE(void, context_setnamed, jlong value, jstring name, jlong nodevalue)
{
  CONTEXT(value, );
  SoNode * node;
  if (!get_node(env, nodevalue, node)) return;
  if (node) context.updateNamedNode(from_string(env, name).c_str(), node);
  else context.removeNamedNode(from_string(env, name).c_str());
}

NATIVE(jlong, context_imported, jlong value, jstring name)
{
  CONTEXT(value, 0);
  return engine->addNode(context.getImportedNode(from_string(env, name).c_str()));
}

NATIVE(void, context_setimported, jlong value, jstring exported, jstring name, jlong nodevalue)
{
  CONTEXT(value, );
  SoNode * node;
  if (!get_node(env, nodevalue, node)) return;
  if (!node) context.removeImportedNode(from_string(env, name).c_str());
  else if (!context.updateImportedNode(node, from_string(env, exported).c_str(), from_string(env, name).c_str())) {
    throw_exception(env, "InvalidNodeException", "Nodes can only be imported from an Inline node of the scene.");
  }
}

NATIVE(jlong, context_exported, jlong value, jstring name)
{
  CONTEXT(value, 0);
  return engine->addNode(context.getScene()->getExportedNode(from_string(env, name).c_str()));
}

NATIVE(void, context_setexported, jlong value, jstring name, jlong nodevalue)
{
  CONTEXT(value, );
  SoNode * node;
  if (!get_node(env, nodevalue, node)) return;
  context.getScene()->updateExportedNode(from_string(env, name).c_str(), node);
}

// *** Routes

jlong
add_route(const SoX3DRoute & route)
{
  Handle * handle = new Handle(Handle::ROUTE);
  handle->route = route;
  return get_long(handle);
}

NATIVE(jlongArray, context_routes, jlong value)
{
  CONTEXT(value, NULL);
  return make_longs(env, context.getNumRoutes(), [&](int i) { return add_route(context.getRoute(i)); });
}

NATIVE(jlong, context_addroute, jlong value, jlong from, jstring fromfield, jlong to, jstring tofield)
{
  CONTEXT(value, 0);
  SoNode * nodes[2];
  if (!get_node(env, from, nodes[0]) || !get_node(env, to, nodes[1])) return 0;
  const std::string names[2] = { from_string(env, fromfield), from_string(env, tofield) };
  SbString problem;
  const SoX3DRoute route = context.addRoute(nodes[0], names[0].c_str(), nodes[1], names[1].c_str(), &problem);
  if (route.isValid()) return add_route(route);
  const char * exception = "InvalidFieldException";
  if (!nodes[0] || !nodes[1]) exception = "InvalidNodeException";
  else {
    const SoX3DFieldRef source = context.getField(nodes[0], names[0].c_str());
    const SoX3DFieldRef destination = context.getField(nodes[1], names[1].c_str());
    if (source.isValid() && destination.isValid()) {
      const SoX3DTypeInfo::AccessType access[2] = { source.getAccessType(), destination.getAccessType() };
      if (access[0] != SoX3DTypeInfo::OUTPUT_ONLY && access[0] != SoX3DTypeInfo::INPUT_OUTPUT) exception = "InvalidReadableFieldException";
      else if (access[1] != SoX3DTypeInfo::INPUT_ONLY && access[1] != SoX3DTypeInfo::INPUT_OUTPUT) exception = "InvalidWritableFieldException";
    }
  }
  throw_exception(env, exception, problem.getString());
  return 0;
}

NATIVE(void, context_deleteroute, jlong value, jlong routevalue)
{
  CONTEXT(value, );
  const Handle * routehandle = get_handle(env, routevalue, Handle::ROUTE);
  if (routehandle && !context.deleteRoute(routehandle->route)) {
    throw_exception(env, "InvalidRouteException", "The route is not in this scene.");
  }
}

NATIVE(jlong, route_node, jlong value, jboolean source)
{
  ROUTE(value, 0);
  return engine->addNode(source ? route.getSourceNode() : route.getDestinationNode());
}

NATIVE(jstring, route_field, jlong value, jboolean source)
{
  ROUTE(value, NULL);
  return to_string(env, (source ? route.getSourceField() : route.getDestinationField()).getString());
}

// *** Prototypes

NATIVE(jlong, context_proto, jlong value, jstring name, jboolean external)
{
  CONTEXT(value, 0);
  const std::string text = from_string(env, name);
  const SoX3DProtoDeclaration prototype = external ? context.getExternProtoDeclaration(text.c_str()) : context.getProtoDeclaration(text.c_str());
  if (!prototype.isValid()) return 0;
  Handle * handle = new Handle(Handle::PROTOTYPE);
  handle->prototype = prototype;
  return get_long(handle);
}

NATIVE(void, context_setproto, jlong value, jstring name, jlong prototypevalue)
{
  CONTEXT(value, );
  const Handle * handle = get_handle(env, prototypevalue, Handle::PROTOTYPE);
  if (handle) context.updateProtoDeclaration(from_string(env, name).c_str(), handle->prototype);
}

NATIVE(void, context_removeproto, jlong value, jstring name, jboolean external)
{
  CONTEXT(value, );
  context.removeProtoDeclaration(from_string(env, name).c_str(), external);
}

NATIVE(jobjectArray, proto_fields, jlong value)
{
  PROTOTYPE(value, NULL);
  std::vector<std::string> result;
  for (int i = 0; i < prototype.getNumFields(); i++) {
    const SoX3DTypeInfo::FieldInfo & field = prototype.getField(i);
    add_field(result, field.name, field.type, field.access);
  }
  return to_strings(env, result);
}

NATIVE(jint, proto_loadstate, jlong value)
{
  PROTOTYPE(value, 0);
  return prototype.getLoadState();
}

NATIVE(void, proto_load, jlong value, jlong prototypevalue)
{
  CONTEXT(value, );
  const Handle * handle = get_handle(env, prototypevalue, Handle::PROTOTYPE);
  if (handle) (void) context.loadProto(handle->prototype);
}

NATIVE(jlong, proto_instance, jlong value, jlong prototypevalue)
{
  CONTEXT(value, 0);
  const Handle * handle = get_handle(env, prototypevalue, Handle::PROTOTYPE);
  if (!handle) return 0;
  const SoX3DProtoDeclaration & prototype = handle->prototype;
  if (prototype.isExternProto() && prototype.getLoadState() != SoX3DProtoDeclaration::COMPLETE) {
    throw_exception(env, "InvalidNodeException", "The external prototype has not been loaded.");
    return 0;
  }
  SoNode * node = context.createProto(prototype);
  if (!node) throw_exception(env, "InvalidProtoException", "There could be no instance of the prototype.");
  return engine->addNode(node);
}

// *** The script and browser

NATIVE(jlong, script_node)
{
  CHECK(0);
  return engine->addNode(engine->script);
}

NATIVE(jobjectArray, script_fields)
{
  CHECK(NULL);
  std::vector<std::string> result;
  for (int i = 0; i < engine->script->getNumUserFields(); i++) {
    const SoX3DTypeInfo::FieldInfo * field = engine->script->getUserField(i);
    add_field(result, field->name, field->type, field->access);
  }
  return to_strings(env, result);
}

NATIVE(jstring, browser_info, jboolean version)
{
  CHECK(NULL);
  return to_string(env, (version ? SoX3DBrowser::getVersion() : SoX3DBrowser::getName()).getString());
}

NATIVE(jfloat, browser_speed, jboolean framerate)
{
  CHECK(0.0f);
  const SoX3DBrowser * browser = engine->getBrowser();
  return framerate ? browser->getCurrentFrameRate() : browser->getCurrentSpeed();
}

NATIVE(jobjectArray, browser_profiles)
{
  CHECK(NULL);
  const char * profiles[] = { "Core", "Interchange", "CADInterchange", "MedicalInterchange", "MPEG4Interactive", "Interactive", "Immersive", "Full" };
  std::vector<std::string> result;
  for (size_t i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (SoX3DBrowser::isProfileSupported(profiles[i])) result.push_back(profiles[i]);
  }
  return to_strings(env, result);
}

NATIVE(jobjectArray, browser_components)
{
  CHECK(NULL);
  std::set<std::string> components;
  components.insert("Core");
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) components.insert(SoX3DTypeInfo::getNode(i)->component);
  std::vector<std::string> result;
  std::set<std::string>::const_iterator it;
  for (it = components.begin(); it != components.end(); ++it) {
    const int level = SoX3DBrowser::getComponentLevel(it->c_str());
    if (level <= 0) continue;
    result.push_back(*it);
    result.push_back(std::to_string(level));
  }
  return to_strings(env, result);
}

NATIVE(void, browser_setdescription, jstring text)
{
  CHECK();
  engine->getBrowser()->setDescription(from_string(env, text).c_str());
}

NATIVE(void, browser_print, jstring text)
{
  CHECK();
  engine->getBrowser()->print(from_string(env, text).c_str());
}

NATIVE(jlong, browser_createscene, jstring profile, jobjectArray components)
{
  CHECK(0);
  SoX3DScene * scene = SoX3DBrowser::createScene(from_string(env, profile).c_str());
  const std::vector<std::string> list = from_strings(env, components);
  for (size_t i = 0; i + 1 < list.size(); i += 2) scene->addComponent(list[i].c_str(), atoi(list[i + 1].c_str()));
  return engine->addScene(scene);
}

NATIVE(jlong, browser_frombytes, jbyteArray data)
{
  CHECK(0);
  const jsize length = env->GetArrayLength(data);
  std::string text(size_t(length), '\0');
  if (length > 0) env->GetByteArrayRegion(data, 0, length, reinterpret_cast<jbyte *>(&text[0]));
  if (text.empty()) return 0;
  {
    SoInput in;
    in.setBuffer(text.data(), text.length());
    if (SoX3DDB::isX3DFile(&in)) return engine->addScene(SoX3DBrowser::createX3DFromStream(&in));
  }
  // This is also possible without a header.
  return engine->addScene(SoX3DBrowser::createX3DFromString(text.c_str()));
}

void
set_strings(SoMFString & field, const std::vector<std::string> & list)
{
  field.setNum(int(list.size()));
  for (size_t i = 0; i < list.size(); i++) field.set1Value(int(i), list[i].c_str());
}

NATIVE(jlong, browser_fromurl, jobjectArray url)
{
  CHECK(0);
  SoMFString urls;
  set_strings(urls, from_strings(env, url));
  return engine->addScene(engine->getBrowser()->createX3DFromURL(urls, engine->getContext()));
}

SoX3DBrowser *
find_browser(JNIEnv * env, const SoX3DJavaScriptEngine * engine)
{
  SoX3DBrowser * browser = engine->findBrowser();
  if (!browser) {
    throw_exception(env, "InvalidOperationTimingException", "This is not possible, as the application does not show the scene with an SoX3DBrowser.");
  }
  return browser;
}

NATIVE(void, browser_loadurl, jobjectArray url, jobjectArray parameters)
{
  CHECK();
  SoX3DBrowser * browser = find_browser(env, engine);
  if (!browser) return;
  SoMFString urls, texts;
  set_strings(urls, from_strings(env, url));
  set_strings(texts, from_strings(env, parameters));
  // Listeners are told if this is not possible.
  (void) browser->loadURL(urls, texts, engine->getContext());
}

NATIVE(void, browser_replaceworld, jlong value)
{
  CHECK();
  SoX3DBrowser * browser = find_browser(env, engine);
  if (!browser) return;
  if (value == 0) return browser->replaceWorld(NULL);
  Handle * handle = get_handle(env, value, Handle::CONTEXT);
  if (!handle) return;
  browser->replaceWorld(handle->context.getScene());
  // The scene is not destroyed by the script any more, which can be a part of it.
  if (handle->scene) SoX3DJavaScriptEngine::unused.push_back(handle->scene);
  handle->scene = NULL;
}

NATIVE(void, browser_viewpoint, jint which)
{
  CHECK();
  SoX3DBrowser * browser = find_browser(env, engine);
  if (!browser) return;
  if (which == 0) browser->firstViewpoint();
  else if (which == 1) browser->nextViewpoint();
  else if (which == 2) browser->lastViewpoint();
  else browser->previousViewpoint();
}

NATIVE(void, browser_listen, jboolean on)
{
  CHECK();
  engine->listen(on != JNI_FALSE);
}

// *** Applications

// The thread which uses Coin is for these, and there is one for each call of enter().
SoX3DJavaScriptEngine * application = NULL;
std::vector<std::unique_ptr<SoX3DJavaScriptEngine::Scope> > scopes;

NATIVE(void, application_enter, jlong viewer)
{
  SoX3DJavaScriptEngine * engine = viewer == 0 ? application : reinterpret_cast<SoX3DJavaScriptEngine *>(uintptr_t(viewer));
  scopes.push_back(std::unique_ptr<SoX3DJavaScriptEngine::Scope>(new SoX3DJavaScriptEngine::Scope(engine)));
}

NATIVE(void, application_leave)
{
  if (!scopes.empty()) scopes.pop_back();
}

NATIVE(void, application_update)
{
  SoDB::getSensorManager()->processTimerQueue();
  SoDB::getSensorManager()->processDelayQueue(TRUE);
}

NATIVE(void, application_allow, jboolean on)
{
  static const auto callback = [](const SbString &, void *) -> SbBool { return TRUE; };
  SoX3DDB::setJavaCallback(on ? static_cast<SoX3DDB::JavaCB *>(callback) : NULL, NULL);
}

NATIVE(jlong, viewer_create, jobject browser)
{
  CHECK(0);
  return jlong(reinterpret_cast<uintptr_t>(new SoX3DJavaScriptEngine(new SoX3DJavaViewer, env, browser)));
}

NATIVE(void, viewer_destroy, jlong viewer)
{
  CHECK();
  SoX3DJavaScriptEngine * destroyed = reinterpret_cast<SoX3DJavaScriptEngine *>(uintptr_t(viewer));
  // It can be the one which is being used, by a listener of its own.
  if (engine == destroyed) SoX3DJavaScriptEngine::running = application;
  const std::unique_ptr<SoX3DJavaViewer> last(destroyed->viewer);
  delete destroyed;
}

#define VIEWER(...) \
  CHECK(__VA_ARGS__); \
  if (!engine->viewer) { \
    throw_exception(env, "InvalidBrowserException", "The browser has been disposed."); \
    return __VA_ARGS__; \
  } \
  SoX3DJavaViewer * viewer = engine->viewer

NATIVE(jboolean, viewer_changed)
{
  VIEWER(JNI_FALSE);
  return viewer->isChanged() ? JNI_TRUE : JNI_FALSE;
}

NATIVE(jboolean, viewer_draw, jint width, jint height, jintArray pixels)
{
  VIEWER(JNI_FALSE);
  if (width < 1 || height < 1 || width > 32767 || height > 32767 || env->GetArrayLength(pixels) < width * height) return JNI_FALSE;
  std::vector<int32_t> values(size_t(width) * size_t(height));
  if (!viewer->draw(SbVec2s(short(width), short(height)), &values[0])) return JNI_FALSE;
  // On Windows, jint can be a long.
  static_assert(sizeof(jint) == sizeof(int32_t), "jint has 32 bits");
  env->SetIntArrayRegion(pixels, 0, width * height, reinterpret_cast<const jint *>(&values[0]));
  return JNI_TRUE;
}

NATIVE(void, viewer_mouse, jint type, jint button, jint x, jint y, jint modifiers, jdouble wheel)
{
  VIEWER();
  viewer->sendMouse(static_cast<SoX3DJavaViewer::MouseType>(type), button, x, y, modifiers, wheel);
}

NATIVE(void, viewer_key, jint code, jint character, jboolean down, jint modifiers)
{
  VIEWER();
  viewer->sendKey(code, character, down != JNI_FALSE, modifiers);
}

NATIVE(void, viewer_update, jboolean begin)
{
  VIEWER();
  viewer->setUpdate(begin != JNI_FALSE);
}

NATIVE(void, script_posterror, jstring text)
{
  CHECK();
  engine->postError(from_string(env, text));
}

#define HANDLER "Lcom/wizzerworks/coin/x3d/FieldHandler;"
#define TEXT "Ljava/lang/String;"
#define TEXTS "[" TEXT
#define OBJECT "Ljava/lang/Object;"
const struct { const char * name; const char * signature; void * function; } natives[] = {
#define ENTRY(name, signature, function) { name, signature, reinterpret_cast<void *>(function) }
  ENTRY("release", "(J)V", release),
  ENTRY("nodeTypes", "(J)" TEXTS, node_types),
  ENTRY("nodeKey", "(J)J", node_key),
  ENTRY("nodeField", "(J" TEXT ")J", node_field),
  ENTRY("nodeFields", "(J)" TEXTS, node_fields),
  ENTRY("fieldInfo", "(J)" TEXTS, field_info),
  ENTRY("fieldState", "(J)I", field_state),
  ENTRY("fieldNodeKey", "(J)J", field_node),
  ENTRY("fieldSize", "(J)I", field_size),
  ENTRY("fieldGet", "(JII)" OBJECT, field_get),
  ENTRY("fieldSet", "(J" OBJECT ")V", field_set),
  ENTRY("fieldSplice", "(JII" OBJECT ")V", field_splice),
  ENTRY("fieldWatch", "(J" HANDLER ")J", field_watch),
  ENTRY("fieldUnwatch", "(J)V", field_unwatch),
  ENTRY("trackNode", "(J)V", node_track),
  ENTRY("trackedNodes", "()[J", nodes_tracked),
  ENTRY("contextOwn", "()J", context_own),
  ENTRY("contextSame", "(JJ)Z", context_same),
  ENTRY("contextIsPrototype", "(J)Z", context_isprototype),
  ENTRY("contextInfo", "(J" TEXT ")" TEXT, context_info),
  ENTRY("contextComponents", "(J)" TEXTS, context_components),
  ENTRY("contextGetMeta", "(J" TEXT ")" TEXT, context_getmeta),
  ENTRY("contextSetMeta", "(J" TEXT TEXT ")V", context_setmeta),
  ENTRY("contextRoots", "(J)[J", context_roots),
  ENTRY("contextAddRoot", "(JJ)V", context_addroot),
  ENTRY("contextRemoveRoot", "(JJ)V", context_removeroot),
  ENTRY("contextCreate", "(J" TEXT ")J", context_create),
  ENTRY("contextCreateProto", "(J" TEXT ")J", context_createproto),
  ENTRY("contextNamed", "(J" TEXT ")J", context_named),
  ENTRY("contextSetNamed", "(J" TEXT "J)V", context_setnamed),
  ENTRY("contextImported", "(J" TEXT ")J", context_imported),
  ENTRY("contextSetImported", "(J" TEXT TEXT "J)V", context_setimported),
  ENTRY("contextExported", "(J" TEXT ")J", context_exported),
  ENTRY("contextSetExported", "(J" TEXT "J)V", context_setexported),
  ENTRY("contextRoutes", "(J)[J", context_routes),
  ENTRY("contextAddRoute", "(JJ" TEXT "J" TEXT ")J", context_addroute),
  ENTRY("contextDeleteRoute", "(JJ)V", context_deleteroute),
  ENTRY("routeNode", "(JZ)J", route_node),
  ENTRY("routeField", "(JZ)" TEXT, route_field),
  ENTRY("contextProto", "(J" TEXT "Z)J", context_proto),
  ENTRY("contextSetProto", "(J" TEXT "J)V", context_setproto),
  ENTRY("contextRemoveProto", "(J" TEXT "Z)V", context_removeproto),
  ENTRY("protoFields", "(J)" TEXTS, proto_fields),
  ENTRY("protoLoadState", "(J)I", proto_loadstate),
  ENTRY("protoLoad", "(JJ)V", proto_load),
  ENTRY("protoInstance", "(JJ)J", proto_instance),
  ENTRY("scriptNode", "()J", script_node),
  ENTRY("scriptFields", "()" TEXTS, script_fields),
  ENTRY("browserInfo", "(Z)" TEXT, browser_info),
  ENTRY("browserSpeed", "(Z)F", browser_speed),
  ENTRY("browserProfiles", "()" TEXTS, browser_profiles),
  ENTRY("browserComponents", "()" TEXTS, browser_components),
  ENTRY("browserSetDescription", "(" TEXT ")V", browser_setdescription),
  ENTRY("browserPrint", "(" TEXT ")V", browser_print),
  ENTRY("browserCreateScene", "(" TEXT TEXTS ")J", browser_createscene),
  ENTRY("browserFromBytes", "([B)J", browser_frombytes),
  ENTRY("browserFromURL", "(" TEXTS ")J", browser_fromurl),
  ENTRY("browserLoadURL", "(" TEXTS TEXTS ")V", browser_loadurl),
  ENTRY("browserReplaceWorld", "(J)V", browser_replaceworld),
  ENTRY("browserViewpoint", "(I)V", browser_viewpoint),
  ENTRY("browserListen", "(Z)V", browser_listen),
  ENTRY("enter", "(J)V", application_enter),
  ENTRY("leave", "()V", application_leave),
  ENTRY("update", "()V", application_update),
  ENTRY("allowJava", "(Z)V", application_allow),
  ENTRY("viewerCreate", "(Lcom/wizzerworks/coin/x3d/CoinBrowser;)J", viewer_create),
  ENTRY("viewerDestroy", "(J)V", viewer_destroy),
  ENTRY("viewerIsChanged", "()Z", viewer_changed),
  ENTRY("viewerDraw", "(II[I)Z", viewer_draw),
  ENTRY("viewerMouse", "(IIIIID)V", viewer_mouse),
  ENTRY("viewerKey", "(IIZI)V", viewer_key),
  ENTRY("viewerUpdate", "(Z)V", viewer_update),
  ENTRY("postError", "(" TEXT ")V", script_posterror)
#undef ENTRY
};

// *************************************************************************
// The Java virtual machine

const char JAVA_PACKAGE[] = "com/wizzerworks/coin/x3d/";

struct Machine {
  Machine(void) : vm(NULL), runner(NULL), load(NULL), hasprepare(NULL), prepare(NULL), process(NULL), processed(NULL),
                  browserevent(NULL), shutdown(NULL), changed(NULL), send(NULL) { }
  JavaVM * vm;
  jclass runner; // ScriptRunner
  jmethodID load, hasprepare, prepare, process, processed, browserevent, shutdown;
  jmethodID changed; // of FieldHandler
  jmethodID send; // of CoinBrowser
};
Machine machine;

void
print_exception(JNIEnv * env)
{
  if (!env->ExceptionCheck()) return;
  env->ExceptionDescribe();
  env->ExceptionClear();
}

// The file with the classes of the binding.
std::string
get_jar(void)
{
  const char * name = coin_getenv("COIN_X3D_JAR");
  return name && *name ? name : COIN_X3D_JAR;
}

JavaVM *
create_machine(void)
{
  typedef jint (JNICALL * GetCreatedJavaVMs)(JavaVM **, jsize, jsize *);
  typedef jint (JNICALL * CreateJavaVM)(JavaVM **, void **, void *);
  JavaVM * vm = NULL;
  jsize num = 0;
  // The application can have one, and there can not be two.
#ifdef _WIN32
  // Without a path, this only finds it if it is loaded.
  cc_libhandle process = cc_dl_open("jvm.dll");
#else // !_WIN32
  cc_libhandle process = cc_dl_open(NULL);
#endif // !_WIN32
  GetCreatedJavaVMs created = process ? reinterpret_cast<GetCreatedJavaVMs>(cc_dl_sym(process, "JNI_GetCreatedJavaVMs")) : NULL;
  if (created && created(&vm, 1, &num) == JNI_OK && num > 0) return vm;

  std::vector<std::string> names;
  const char * home = coin_getenv("JAVA_HOME");
#if defined(_WIN32)
  const char * const files[] = { "/bin/server/jvm.dll", "/jre/bin/server/jvm.dll" };
#elif defined(__APPLE__)
  const char * const files[] = { "/lib/server/libjvm.dylib", "/jre/lib/server/libjvm.dylib" };
#else
  const char * const files[] = { "/lib/server/libjvm.so", "/jre/lib/amd64/server/libjvm.so" };
#endif
  for (size_t i = 0; home && *home && i < sizeof(files) / sizeof(files[0]); i++) names.push_back(std::string(home) + files[i]);
  names.push_back(COIN_X3D_JVM);
  cc_libhandle library = NULL;
  for (size_t i = 0; i < names.size() && !library; i++) {
    if (FILE * file = fopen(names[i].c_str(), "rb")) {
      fclose(file);
#ifdef _WIN32
      std::replace(names[i].begin(), names[i].end(), '/', '\\');
#endif // _WIN32
      library = cc_dl_open(names[i].c_str());
    }
  }
  // It stays loaded, as it can not be stopped and started again.
  created = library ? reinterpret_cast<GetCreatedJavaVMs>(cc_dl_sym(library, "JNI_GetCreatedJavaVMs")) : NULL;
  if (created && created(&vm, 1, &num) == JNI_OK && num > 0) return vm;
  CreateJavaVM create = library ? reinterpret_cast<CreateJavaVM>(cc_dl_sym(library, "JNI_CreateJavaVM")) : NULL;
  if (!create) {
    SoDebugError::postWarning("SoX3DScript", "The library of the Java virtual machine was not found. Set JAVA_HOME to the directory of Java.");
    return NULL;
  }
  std::string path = "-Djava.class.path=" + get_jar(), signals = "-Xrs";
  JavaVMOption options[2];
  memset(options, 0, sizeof(options));
  options[0].optionString = &path[0];
  // Signals such as SIGINT belong to the application.
  options[1].optionString = &signals[0];
  JavaVMInitArgs arguments;
  memset(&arguments, 0, sizeof(arguments));
  arguments.version = JNI_VERSION_1_8;
  arguments.nOptions = 2;
  arguments.options = options;
  arguments.ignoreUnrecognized = JNI_TRUE;
  void * env = NULL;
  if (create(&vm, &env, &arguments) == JNI_OK) return vm;
  SoDebugError::postWarning("SoX3DScript", "The Java virtual machine could not be started.");
  return NULL;
}

// Finds a class of the binding. The classes are not in the path of a machine which the
// application has started, so they are loaded from the file then.
jclass
find_class(JNIEnv * env, const char * name, jobject & loader)
{
  if (!loader) {
    if (jclass found = env->FindClass((std::string(JAVA_PACKAGE) + name).c_str())) return found;
    env->ExceptionClear();
    jclass filetype = env->FindClass("java/io/File"), uritype = env->FindClass("java/net/URI");
    jclass urltype = env->FindClass("java/net/URL"), loadertype = env->FindClass("java/net/URLClassLoader");
    if (!filetype || !uritype || !urltype || !loadertype) return NULL;
    jobject file = env->NewObject(filetype, env->GetMethodID(filetype, "<init>", "(Ljava/lang/String;)V"), to_string(env, get_jar()));
    jobject uri = file ? env->CallObjectMethod(file, env->GetMethodID(filetype, "toURI", "()Ljava/net/URI;")) : NULL;
    jobject url = uri ? env->CallObjectMethod(uri, env->GetMethodID(uritype, "toURL", "()Ljava/net/URL;")) : NULL;
    jobjectArray urls = url ? env->NewObjectArray(1, urltype, url) : NULL;
    if (urls) loader = env->NewObject(loadertype, env->GetMethodID(loadertype, "<init>", "([Ljava/net/URL;)V"), urls);
    if (!loader) return NULL;
  }
  jclass loadertype = env->FindClass("java/lang/ClassLoader");
  std::string binary = std::string(JAVA_PACKAGE) + name;
  std::replace(binary.begin(), binary.end(), '/', '.');
  return static_cast<jclass>(env->CallObjectMethod(loader, env->GetMethodID(loadertype, "loadClass", "(Ljava/lang/String;)Ljava/lang/Class;"),
                                                   to_string(env, binary)));
}

SbBool
load_classes(JNIEnv * env)
{
  jobject loader = NULL;
  jclass native = find_class(env, "Native", loader);
  jclass runner = native ? find_class(env, "ScriptRunner", loader) : NULL;
  jclass handler = runner ? find_class(env, "FieldHandler", loader) : NULL;
  jclass browser = handler ? find_class(env, "CoinBrowser", loader) : NULL;
  if (!browser) {
    env->ExceptionClear();
    SoDebugError::postWarning("SoX3DScript", "The classes for scripts in Java were not found in \"%s\". Set COIN_X3D_JAR to the name of the file.",
                              get_jar().c_str());
    return FALSE;
  }
  std::vector<JNINativeMethod> methods;
  for (size_t i = 0; i < sizeof(natives) / sizeof(natives[0]); i++) {
    const JNINativeMethod method = { const_cast<char *>(natives[i].name), const_cast<char *>(natives[i].signature), natives[i].function };
    methods.push_back(method);
  }
  if (env->RegisterNatives(native, &methods[0], jint(methods.size())) != JNI_OK) return FALSE;
  machine.load = env->GetStaticMethodID(runner, "load", "(" TEXT ")Lcom/wizzerworks/coin/x3d/ScriptRunner;");
  const struct { jmethodID * id; const char * name; const char * signature; } ids[] = {
    { &machine.hasprepare, "hasPrepareEvents", "()Z" }, { &machine.prepare, "prepareEvents", "()V" },
    { &machine.process, "processEvent", "(" TEXT "D)V" }, { &machine.processed, "eventsProcessed", "()V" },
    { &machine.browserevent, "browserEvent", "(I)V" }, { &machine.shutdown, "shutdown", "()V" }
  };
  for (size_t i = 0; i < sizeof(ids) / sizeof(ids[0]) && !env->ExceptionCheck(); i++) {
    *ids[i].id = env->GetMethodID(runner, ids[i].name, ids[i].signature);
  }
  if (!env->ExceptionCheck()) machine.changed = env->GetMethodID(handler, "changed", "(D)V");
  if (!env->ExceptionCheck()) machine.send = env->GetMethodID(browser, "send", "(I)V");
  if (env->ExceptionCheck()) return FALSE;
  machine.runner = static_cast<jclass>(env->NewGlobalRef(runner));
  return machine.runner != NULL;
}

// Returns NULL if Java can not be used.
JNIEnv *
get_env(void)
{
  static SbBool tried = FALSE;
  if (machine.vm) tried = TRUE; // an application
  if (!tried) {
    tried = TRUE;
    machine.vm = create_machine();
  }
  if (!machine.vm) return NULL;
  void * env = NULL;
  if (machine.vm->GetEnv(&env, JNI_VERSION_1_8) == JNI_EDETACHED && machine.vm->AttachCurrentThreadAsDaemon(&env, NULL) != JNI_OK) return NULL;
  return static_cast<JNIEnv *>(env);
}

} // namespace

// *************************************************************************

SoX3DJavaScriptEngine::SoX3DJavaScriptEngine(SoX3DScript * node)
  : script(node), viewer(NULL), eventfield(NULL), eventvalue(NULL), runner(NULL), numerrors(0), hasprepare(FALSE), listening(FALSE)
{
}

SoX3DJavaScriptEngine::SoX3DJavaScriptEngine(SoX3DJavaViewer * javaviewer, JNIEnv * env, jobject javabrowser)
  : script(NULL), viewer(javaviewer), eventfield(NULL), eventvalue(NULL), runner(javabrowser ? env->NewGlobalRef(javabrowser) : NULL),
    filename("Java"), numerrors(0), hasprepare(FALSE), listening(FALSE)
{
}

SoX3DExecutionContext
SoX3DJavaScriptEngine::getContext(void) const
{
  if (this->script) return this->script->getExecutionContext();
  SoX3DScene * scene = this->viewer ? this->viewer->getBrowser()->getCurrentScene() : NULL;
  return scene ? scene->getExecutionContext() : SoX3DExecutionContext();
}

SoX3DJavaScriptEngine::~SoX3DJavaScriptEngine()
{
  this->listen(FALSE);
  JNIEnv * env = machine.vm ? get_env() : NULL;
  std::set<Watcher *>::iterator it;
  for (it = this->watchers.begin(); it != this->watchers.end(); ++it) {
    (*it)->sensor.detach();
    (*it)->engine = NULL;
    if ((*it)->listener) env->DeleteGlobalRef((*it)->listener);
    (*it)->listener = NULL;
  }
  if (this->runner) env->DeleteGlobalRef(this->runner);
  this->clearHandles();
  if (depth == 0) releaseUnused();
}

// Objects of Java can exist longer, but do not work any more.
void
SoX3DJavaScriptEngine::clearHandles(void)
{
  std::set<Handle *>::iterator it;
  for (it = this->handles.begin(); it != this->handles.end(); ++it) (*it)->clear();
  this->handles.clear();
}

void
SoX3DJavaScriptEngine::releaseUnused(void)
{
  while (!unused.empty()) {
    SoBase * base = unused.back();
    unused.pop_back();
    base->unref();
  }
}

SoX3DJavaScriptEngine::Scope::Scope(SoX3DJavaScriptEngine * engine)
  : previous(running), previousthread(thread.load())
{
  running = engine;
  thread.store(std::this_thread::get_id());
  depth++;
}

SoX3DJavaScriptEngine::Scope::~Scope()
{
  running = this->previous;
  thread.store(this->previousthread);
  if (--depth == 0) releaseUnused();
}

SoX3DJavaScriptEngine::Call::Call(SoX3DJavaScriptEngine * callengine, JNIEnv * callenv)
  : scope(callengine), env(callenv)
{
  // The thread is never detached, so references would exist as long.
  if (this->env->PushLocalFrame(16) != 0) this->env->ExceptionClear();
}

SoX3DJavaScriptEngine::Call::~Call()
{
  print_exception(this->env);
  (void) this->env->PopLocalFrame(NULL);
}

SbBool
SoX3DJavaScriptEngine::load(const SbString & url, const SbString & file)
{
  if (file.getLength() == 0) return FALSE;
  if (!SoX3DDB::isJavaAllowed(file)) {
    SoDebugError::postWarning("SoX3DScript", "The class \"%s\" is not used, as the application does not allow scenes to run Java. "
                              "It can do this with SoX3DDB::setJavaCallback().", url.getString());
    return FALSE;
  }
  JNIEnv * env = get_env();
  if (!env) return FALSE;
  const Call call(this, env);
  if (!machine.runner && !load_classes(env)) return FALSE;
  this->filename = file.getString();
  const SbString name = this->getContext().getNodeName(this->script);
  if (name.getLength() > 0) this->filename += std::string(" (") + name.getString() + ")";
  jobject result = env->CallStaticObjectMethod(machine.runner, machine.load, to_string(env, file.getString()));
  if (env->ExceptionCheck() || !result) return FALSE;
  this->runner = env->NewGlobalRef(result);
  this->hasprepare = env->CallBooleanMethod(result, machine.hasprepare) != JNI_FALSE;
  return TRUE;
}

void
SoX3DJavaScriptEngine::prepareEvents(const SbTime & COIN_UNUSED_ARG(time))
{
  JNIEnv * env = get_env();
  if (!env) return;
  const Call call(this, env);
  env->CallVoidMethod(this->runner, machine.prepare);
}

void
SoX3DJavaScriptEngine::processEvent(const char * fieldname, const SoField & value, const SbTime & time)
{
  JNIEnv * env = get_env();
  if (!env) return;
  const Call call(this, env);
  const SoField * previousfield = this->eventfield, * previousvalue = this->eventvalue;
  this->eventfield = this->script->getField(fieldname);
  this->eventvalue = &value;
  env->CallVoidMethod(this->runner, machine.process, to_string(env, fieldname), jdouble(time.getValue()));
  this->eventfield = previousfield;
  this->eventvalue = previousvalue;
}

void
SoX3DJavaScriptEngine::eventsProcessed(void)
{
  JNIEnv * env = get_env();
  if (!env) return;
  const Call call(this, env);
  env->CallVoidMethod(this->runner, machine.processed);
}

void
SoX3DJavaScriptEngine::shutdown(void)
{
  JNIEnv * env = get_env();
  if (!env) return;
  const Call call(this, env);
  env->CallVoidMethod(this->runner, machine.shutdown);
  // One can be for a node which has the script inside.
  this->clearHandles();
}

void
SoX3DJavaScriptEngine::run(const std::function<void (JNIEnv *)> & function)
{
  JNIEnv * env = this->runner ? get_env() : NULL;
  if (!env) return;
  std::function<void ()> all = [&]() {
    const Call call(this, env);
    function(env);
  };
  if (this->script) this->script->run([](void * closure) { (*static_cast<std::function<void ()> *>(closure))(); }, &all);
  else all();
}

void
SoX3DJavaScriptEngine::watchCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  const Watcher * watcher = static_cast<Watcher *>(closure);
  SoX3DJavaScriptEngine * thisp = watcher->engine;
  const double time = SoX3DEvents::getTime().getValue();
  if (!thisp || !watcher->listener) return;
  thisp->run([&](JNIEnv * env) {
    // The listener can remove itself.
    env->CallVoidMethod(env->NewLocalRef(watcher->listener), machine.changed, jdouble(time));
  });
}

void
SoX3DJavaScriptEngine::browserCB(SoX3DBrowser * browser, SoX3DBrowser::Event event, void * closure)
{
  SoX3DJavaScriptEngine * thisp = static_cast<SoX3DJavaScriptEngine *>(closure);
  if (browser != thisp->ownbrowser.get() && browser != thisp->findBrowser()) return;
  thisp->run([&](JNIEnv * env) {
    env->CallVoidMethod(thisp->runner, thisp->script ? machine.browserevent : machine.send, jint(event));
  });
}

void
SoX3DJavaScriptEngine::listen(const SbBool on)
{
  if (this->listening == on) return;
  this->listening = on;
  if (on) SoX3DBrowser::addGlobalListener(browserCB, this);
  else SoX3DBrowser::removeGlobalListener(browserCB, this);
}

// There can be no browser which shows the scene.
SoX3DBrowser *
SoX3DJavaScriptEngine::getBrowser(void)
{
  if (SoX3DBrowser * browser = this->findBrowser()) return browser;
  if (!this->ownbrowser) this->ownbrowser.reset(new SoX3DBrowser);
  return this->ownbrowser.get();
}

jlong
SoX3DJavaScriptEngine::addNode(SoNode * node)
{
  if (!node) return 0;
  Handle * handle = new Handle(Handle::NODE);
  handle->node = node;
  // A reference to the script itself would keep it forever.
  handle->hasnode = node != this->script;
  if (handle->hasnode) node->ref();
  return get_long(handle);
}

// For a new scene, which has no references.
jlong
SoX3DJavaScriptEngine::addScene(SoX3DScene * scene)
{
  if (!scene) return 0;
  Handle * handle = new Handle(Handle::CONTEXT);
  handle->scene = scene;
  handle->context = scene->getExecutionContext();
  scene->ref();
  return get_long(handle);
}

void
SoX3DJavaScriptEngine::postError(const std::string & text)
{
  if (++this->numerrors > 20) return;
  SoDebugError::postWarning("SoX3DScript", "%s: %s%s", this->filename.c_str(), text.c_str(),
                            this->numerrors == 20 ? "\nMore errors of this script are not shown." : "");
}

// *************************************************************************

static SoX3DScriptEngine *
create_engine(SoX3DScript * script, void * COIN_UNUSED_ARG(closure))
{
  return new SoX3DJavaScriptEngine(script);
}

static void
cleanup(void)
{
  // The nodes do not exist any more, but their sensors do.
  trackers.clear();
  trackednodes.clear();
}

/*
  Called by an application in Java, which does not have to be linked with Coin. This is
  the only function which Java finds by its name. The thread is the only one which uses Coin.
*/
extern "C" JNIEXPORT jboolean JNICALL
Java_com_wizzerworks_coin_x3d_Native_register(JNIEnv * env, jclass)
{
  // The program would use Coin in another thread.
  if (SoDB::isInitialized() || env->GetJavaVM(&machine.vm) != JNI_OK) return JNI_FALSE;
  SoDB::init();
  SoInteraction::init();
  SoX3DJavaViewer::init();
  if (!load_classes(env)) return JNI_FALSE;
  application = new SoX3DJavaScriptEngine(NULL, env, NULL);
  return JNI_TRUE;
}

void
SoX3DJava::init(void)
{
  SoX3DScriptEngine::registerEngine(NULL, ".class", create_engine, NULL);
  coin_atexit(static_cast<coin_atexit_f *>(cleanup), CC_ATEXIT_NORMAL);
}

#endif // HAVE_X3D_JAVA
