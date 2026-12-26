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

#include "x3d/SoX3DEcmaScriptP.h"

#ifdef HAVE_X3D_SCRIPTING

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <quickjs.h>

#include <Inventor/SbColor4f.h>
#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbDPRotation.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbTime.h>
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
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEcmaScriptLibraryP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DUpdatesP.h"

// *************************************************************************
// Values

namespace {

JSValue
to_array(JSContext * ctx, const double * values, const int num)
{
  JSValue result = JS_NewArray(ctx);
  for (int i = 0; i < num; i++) JS_SetPropertyUint32(ctx, result, i, JS_NewFloat64(ctx, values[i]));
  return result;
}

SbBool
from_array(JSContext * ctx, JSValueConst value, double * values, const int num)
{
  for (int i = 0; i < num; i++) {
    JSValue element = JS_GetPropertyUint32(ctx, value, i);
    const SbBool ok = JS_ToFloat64(ctx, &values[i], element) == 0;
    JS_FreeValue(ctx, element);
    if (!ok) return FALSE;
  }
  return TRUE;
}

JSValue
to_string(JSContext * ctx, const char * text)
{
  return JS_NewStringLen(ctx, text, strlen(text));
}

// The library is the same for all scripts, so it is only compiled once.
std::vector<uint8_t>
compile_library(void)
{
  std::vector<uint8_t> result;
  std::string source;
  for (size_t i = 0; i < sizeof(so_x3d_ecmascript_library) / sizeof(so_x3d_ecmascript_library[0]); i++) {
    source += so_x3d_ecmascript_library[i];
  }
  JSRuntime * runtime = JS_NewRuntime();
  JSContext * ctx = runtime ? JS_NewContext(runtime) : NULL;
  if (ctx) {
    JSValue code = JS_Eval(ctx, source.c_str(), source.length(), "SoX3DEcmaScript", JS_EVAL_TYPE_GLOBAL | JS_EVAL_FLAG_COMPILE_ONLY);
    size_t length = 0;
    uint8_t * data = JS_IsException(code) ? NULL : JS_WriteObject(ctx, &length, code, JS_WRITE_OBJ_BYTECODE | JS_WRITE_OBJ_STRIP_SOURCE);
    if (data) result.assign(data, data + length);
    js_free(ctx, data);
    JS_FreeValue(ctx, code);
    JS_FreeContext(ctx);
  }
  if (runtime) JS_FreeRuntime(runtime);
  return result;
}

std::string
from_string(JSContext * ctx, JSValueConst value)
{
  size_t length;
  const char * text = JS_ToCStringLen(ctx, &length, value);
  if (!text) return "";
  // Coin has no strings with null bytes.
  const std::string result(text, strnlen(text, length));
  JS_FreeCString(ctx, text);
  return result;
}

// How values of the types are converted. These return FALSE after an exception.
struct BoolType {
  typedef SbBool Value;
  static JSValue to(JSContext * ctx, const SbBool & value) { return JS_NewBool(ctx, value != FALSE); }
  static SbBool from(JSContext * ctx, JSValueConst value, SbBool & result) { result = JS_ToBool(ctx, value) > 0; return TRUE; }
};
struct IntType {
  typedef int32_t Value;
  static JSValue to(JSContext * ctx, const int32_t & value) { return JS_NewInt32(ctx, value); }
  static SbBool from(JSContext * ctx, JSValueConst value, int32_t & result) { return JS_ToInt32(ctx, &result, value) == 0; }
};
template <class Number> struct NumberType {
  typedef Number Value;
  static JSValue to(JSContext * ctx, const Number & value) { return JS_NewFloat64(ctx, value); }
  static SbBool from(JSContext * ctx, JSValueConst value, Number & result) {
    double number;
    if (JS_ToFloat64(ctx, &number, value) != 0) return FALSE;
    result = Number(number);
    return TRUE;
  }
};
struct TimeType {
  typedef SbTime Value;
  static JSValue to(JSContext * ctx, const SbTime & value) { return JS_NewFloat64(ctx, value.getValue()); }
  static SbBool from(JSContext * ctx, JSValueConst value, SbTime & result) {
    double number;
    if (JS_ToFloat64(ctx, &number, value) != 0) return FALSE;
    result.setValue(number);
    return TRUE;
  }
};
struct StringType {
  typedef SbString Value;
  static JSValue to(JSContext * ctx, const SbString & value) { return to_string(ctx, value.getString()); }
  static SbBool from(JSContext * ctx, JSValueConst value, SbString & result) {
    result = from_string(ctx, value).c_str();
    return TRUE;
  }
};
template <class Vector, class Number, int SIZE> struct VectorType {
  typedef Vector Value;
  static JSValue to(JSContext * ctx, const Vector & value) {
    double values[SIZE];
    for (int i = 0; i < SIZE; i++) values[i] = value[i];
    return to_array(ctx, values, SIZE);
  }
  static SbBool from(JSContext * ctx, JSValueConst value, Vector & result) {
    double values[SIZE];
    if (!from_array(ctx, value, values, SIZE)) return FALSE;
    for (int i = 0; i < SIZE; i++) result[i] = Number(values[i]);
    return TRUE;
  }
};
struct RotationType {
  typedef SbRotation Value;
  static JSValue to(JSContext * ctx, const SbRotation & value) {
    SbVec3f axis;
    float angle;
    value.getValue(axis, angle);
    const double values[4] = { axis[0], axis[1], axis[2], angle };
    return to_array(ctx, values, 4);
  }
  static SbBool from(JSContext * ctx, JSValueConst value, SbRotation & result) {
    double values[4];
    if (!from_array(ctx, value, values, 4)) return FALSE;
    const SbVec3f axis = SbVec3f(float(values[0]), float(values[1]), float(values[2]));
    if (axis.length() > 0.0f) result.setValue(axis, float(values[3]));
    else result = SbRotation::identity();
    return TRUE;
  }
};
template <class Matrix, class Number, int SIZE> struct MatrixType {
  typedef Matrix Value;
  static JSValue to(JSContext * ctx, const Matrix & value) {
    double values[SIZE * SIZE];
    for (int i = 0; i < SIZE * SIZE; i++) values[i] = value[i / SIZE][i % SIZE];
    return to_array(ctx, values, SIZE * SIZE);
  }
  static SbBool from(JSContext * ctx, JSValueConst value, Matrix & result) {
    double values[SIZE * SIZE];
    if (!from_array(ctx, value, values, SIZE * SIZE)) return FALSE;
    for (int i = 0; i < SIZE * SIZE; i++) result[i / SIZE][i % SIZE] = Number(values[i]);
    return TRUE;
  }
};
// This is width, height, components, and a list with a number for each pixel.
struct ImageType {
  typedef SbImage Value;
  static JSValue to(JSContext * ctx, const SbImage & value) {
    SbVec2s size;
    int components;
    const unsigned char * bytes = value.getValue(size, components);
    if (!bytes) {
      size.setValue(0, 0);
      components = 0;
    }
    const double header[3] = { double(size[0]), double(size[1]), double(components) };
    JSValue result = to_array(ctx, header, 3);
    JSValue pixels = JS_NewArray(ctx);
    const int num = int(size[0]) * int(size[1]);
    for (int i = 0; i < num; i++) {
      uint32_t pixel = 0;
      for (int j = 0; j < components; j++) pixel = (pixel << 8) | *bytes++;
      JS_SetPropertyUint32(ctx, pixels, i, JS_NewInt32(ctx, int32_t(pixel)));
    }
    JS_SetPropertyUint32(ctx, result, 3, pixels);
    return result;
  }
  static SbBool from(JSContext * ctx, JSValueConst value, SbImage & result) {
    double header[3];
    if (!from_array(ctx, value, header, 3)) return FALSE;
    if (!(header[0] >= 0 && header[0] <= 32767 && header[1] >= 0 && header[1] <= 32767 &&
          header[2] >= 0 && header[2] <= 4 && header[0] * header[1] <= (1 << 26))) {
      JS_ThrowRangeError(ctx, "The size of the image is not possible.");
      return FALSE;
    }
    const SbVec2s size = SbVec2s(short(header[0]), short(header[1]));
    const int components = int(header[2]);
    JSValue pixels = JS_GetPropertyUint32(ctx, value, 3);
    // Missing pixels are 0.
    std::vector<unsigned char> bytes(size_t(size[0]) * size_t(size[1]) * components + 1, 0);
    int64_t num = 0;
    SbBool ok = JS_GetLength(ctx, pixels, &num) == 0;
    num = std::min(num, int64_t(size[0]) * int64_t(size[1]));
    for (int64_t i = 0; i < num && ok; i++) {
      JSValue element = JS_GetPropertyUint32(ctx, pixels, uint32_t(i));
      int32_t pixel = 0;
      ok = JS_ToInt32(ctx, &pixel, element) == 0;
      JS_FreeValue(ctx, element);
      for (int j = 0; j < components; j++) {
        bytes[size_t(i) * components + j] = static_cast<unsigned char>(uint32_t(pixel) >> (8 * (components - 1 - j)));
      }
    }
    JS_FreeValue(ctx, pixels);
    if (ok) result.setValue(size, components, &bytes[0]);
    return ok;
  }
};

struct Converter {
  SbBool ismulti;
  // The index is only for fields with several values.
  JSValue (*get)(JSContext * ctx, const SoField * field, int index);
  SbBool (*set)(JSContext * ctx, JSValueConst value, SoField * field, int index);
};

template <class Field, class Type> JSValue
get_single(JSContext * ctx, const SoField * field, int COIN_UNUSED_ARG(index))
{
  return Type::to(ctx, static_cast<const Field *>(field)->getValue());
}

template <class Field, class Type> SbBool
set_single(JSContext * ctx, JSValueConst value, SoField * field, int COIN_UNUSED_ARG(index))
{
  typename Type::Value result;
  if (!Type::from(ctx, value, result)) return FALSE;
  static_cast<Field *>(field)->setValue(result);
  return TRUE;
}

template <class Field, class Type> JSValue
get_multi(JSContext * ctx, const SoField * field, int index)
{
  return Type::to(ctx, (*static_cast<const Field *>(field))[index]);
}

template <class Field, class Type> SbBool
set_multi(JSContext * ctx, JSValueConst value, SoField * field, int index)
{
  typename Type::Value result;
  if (!Type::from(ctx, value, result)) return FALSE;
  static_cast<Field *>(field)->set1Value(index, result);
  return TRUE;
}

template <class Single, class Multi, class Type> void
add_converters(std::map<int, Converter> & converters)
{
  const Converter single = { FALSE, get_single<Single, Type>, set_single<Single, Type> };
  const Converter multi = { TRUE, get_multi<Multi, Type>, set_multi<Multi, Type> };
  converters[Single::getClassTypeId().getKey()] = single;
  converters[Multi::getClassTypeId().getKey()] = multi;
}

// Returns NULL for nodes and single images.
const Converter *
find_converter(const SoField * field)
{
  static const std::map<int, Converter> all = []() {
    std::map<int, Converter> result;
    add_converters<SoSFBool, SoMFBool, BoolType>(result);
    add_converters<SoSFInt32, SoMFInt32, IntType>(result);
    add_converters<SoSFFloat, SoMFFloat, NumberType<float> >(result);
    add_converters<SoSFDouble, SoMFDouble, NumberType<double> >(result);
    add_converters<SoSFTime, SoMFTime, TimeType>(result);
    add_converters<SoSFString, SoMFString, StringType>(result);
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
    const Converter images = { TRUE, get_multi<SoMFImage, ImageType>, set_multi<SoMFImage, ImageType> };
    result[SoMFImage::getClassTypeId().getKey()] = images;
    return result;
  }();
  const std::map<int, Converter>::const_iterator it = all.find(field->getTypeId().getKey());
  return it == all.end() ? NULL : &it->second;
}

// *************************************************************************

// What objects in scripts have from Coin.
struct Handle {
  enum Type { NODE, FIELD, CONTEXT, ROUTE, PROTOTYPE };
  Handle(const Type handletype) : type(handletype), node(NULL), scene(NULL) { }
  Type type;
  SoNode * node;       // NODE, has a reference except for the script itself
  SoX3DScene * scene;  // CONTEXT, only for a new scene, which has a reference
  SoX3DFieldRef field;
  SoX3DExecutionContext context;
  SoX3DRoute route;
  SoX3DProtoDeclaration prototype;
};

} // namespace

class SoX3DEcmaScriptEngine : public SoX3DScriptEngine {
public:
  SoX3DEcmaScriptEngine(SoX3DScript * node);
  ~SoX3DEcmaScriptEngine();
  SbBool load(const SbString & url, const SbString & filename) override;
  void initialize(void) override { this->callFunction("initialize", -1.0); }
  SbBool hasPrepareEvents(void) const override { return this->hasprepare && !this->stopped; }
  void prepareEvents(const SbTime & time) override { this->callFunction("prepareEvents", time.getValue()); }
  void processEvent(const char * fieldname, const SoField & value, const SbTime & time) override;
  void eventsProcessed(void) override { this->callFunction("eventsProcessed", -1.0); }
  void shutdown(void) override { this->callFunction("shutdown", -1.0); }

  struct Watcher {
    Watcher(SoX3DEcmaScriptEngine * watchengine, const SoX3DFieldRef & watched)
      : engine(watchengine), id(0), field(watched), function(JS_UNDEFINED), sensor(watchCB, this) { this->sensor.setPriority(0); }
    SoX3DEcmaScriptEngine * engine;
    int id;
    SoX3DFieldRef field;
    JSValue function;
    SoX3DFieldSensor sensor;
  };

  JSValue addHandle(Handle * handle);
  Handle * getHandle(JSValueConst value, const Handle::Type type);
  JSValue addNode(SoNode * node);
  SoNode * getNode(JSValueConst value);
  JSValue addScene(SoX3DScene * scene);
  JSValue toValue(const SoField * field);
  JSValue toElement(const SoField * field, const int index);
  SbBool fromValue(JSValueConst value, SoField * field);
  SbBool fromElement(JSValueConst value, SoField * field, const int index);
  SbBool modify(const SoX3DFieldRef & field, const std::function<SbBool (SoField *)> & function);
  SoX3DBrowser * findBrowser(void) const { return SoX3DBrowser::find(this->script->getExecutionContext().getScene()); }
  SoX3DBrowser * getBrowser(void);
  void listen(const SbBool on);

  static SoX3DEcmaScriptEngine * get(JSContext * ctx) { return static_cast<SoX3DEcmaScriptEngine *>(JS_GetContextOpaque(ctx)); }

  SoX3DScript * script;
  JSContext * ctx;
  std::vector<JSValue> later;
  SoOneShotSensor latersensor;
  std::map<int, std::unique_ptr<Watcher> > watchers;
  int numwatchers;

private:
  // Everything which runs code is between these.
  class Call {
  public:
    Call(SoX3DEcmaScriptEngine * engine);
    ~Call();
  private:
    SoX3DEcmaScriptEngine * engine;
  };
  void callFunction(const char * name, const double time);
  void callLibrary(const char * name, const int num, JSValue * arguments);
  // Uses up the result.
  void finish(JSValue result);
  void postError(void);
  void run(const std::function<void ()> & function);
  static int interruptCB(JSContext * context, void * closure);
  static void finalizeCB(JSRuntime * runtime, JSValue value);
  static void watchCB(void * closure, SoSensor * sensor);
  static void laterCB(void * closure, SoSensor * sensor);
  static void browserCB(SoX3DBrowser * browser, SoX3DBrowser::Event event, void * closure);

  JSRuntime * runtime;
  JSClassID classid;
  JSValue library;
  std::map<std::string, JSValue> functions; // for events and the engine
  std::unique_ptr<SoX3DBrowser> ownbrowser;
  std::vector<SoBase *> unused; // are released when no code is running
  std::string filename;
  int depth;
  int numerrors;
  double deadline;
  SbBool hasprepare, stopped, listening;
};

SoX3DEcmaScriptEngine::SoX3DEcmaScriptEngine(SoX3DScript * node)
  : script(node), ctx(NULL), latersensor(laterCB, this), numwatchers(0), runtime(NULL), classid(0), library(JS_UNDEFINED),
    depth(0), numerrors(0), deadline(0.0), hasprepare(FALSE), stopped(FALSE), listening(FALSE)
{
}

SoX3DEcmaScriptEngine::~SoX3DEcmaScriptEngine()
{
  this->listen(FALSE);
  if (!this->ctx) return;
  {
    const Call call(this);
    for (size_t i = 0; i < this->later.size(); i++) JS_FreeValue(this->ctx, this->later[i]);
    std::map<int, std::unique_ptr<Watcher> >::iterator watcher;
    for (watcher = this->watchers.begin(); watcher != this->watchers.end(); ++watcher) {
      JS_FreeValue(this->ctx, watcher->second->function);
    }
    this->watchers.clear();
    std::map<std::string, JSValue>::iterator it;
    for (it = this->functions.begin(); it != this->functions.end(); ++it) JS_FreeValue(this->ctx, it->second);
    JS_FreeValue(this->ctx, this->library);
    JS_FreeContext(this->ctx);
    JS_FreeRuntime(this->runtime);
  }
}

SoX3DEcmaScriptEngine::Call::Call(SoX3DEcmaScriptEngine * callengine)
  : engine(callengine)
{
  if (this->engine->depth++ > 0) return;
  // Another thread can call it than the last time.
  JS_UpdateStackTop(this->engine->runtime);
  this->engine->deadline = SbTime::getTimeOfDay().getValue() + SoX3DDB::getLimits().scripttime;
}

SoX3DEcmaScriptEngine::Call::~Call()
{
  if (--this->engine->depth > 0) return;
  while (!this->engine->unused.empty()) {
    SoBase * base = this->engine->unused.back();
    this->engine->unused.pop_back();
    base->unref();
  }
}

int
SoX3DEcmaScriptEngine::interruptCB(JSContext * COIN_UNUSED_ARG(context), void * closure)
{
  SoX3DEcmaScriptEngine * thisp = static_cast<SoX3DEcmaScriptEngine *>(closure);
  if (SbTime::getTimeOfDay().getValue() < thisp->deadline) return 0;
  thisp->stopped = TRUE;
  return 1;
}

void
SoX3DEcmaScriptEngine::finalizeCB(JSRuntime * runtime, JSValue value)
{
  SoX3DEcmaScriptEngine * thisp = static_cast<SoX3DEcmaScriptEngine *>(JS_GetRuntimeOpaque(runtime));
  Handle * handle = static_cast<Handle *>(JS_GetOpaque(value, thisp->classid));
  if (!handle) return;
  if (handle->node && handle->node != thisp->script) thisp->unused.push_back(handle->node);
  if (handle->scene) thisp->unused.push_back(handle->scene);
  delete handle;
}

// Prints the exception.
void
SoX3DEcmaScriptEngine::postError(void)
{
  JSValue exception = JS_GetException(this->ctx);
  if (this->stopped) {
    SoDebugError::postWarning("SoX3DScript", "%s: The script has been stopped, as it did not end after %g seconds.",
                              this->filename.c_str(), SoX3DDB::getLimits().scripttime);
  }
  else if (++this->numerrors <= 20) {
    std::string text = from_string(this->ctx, exception);
    if (JS_IsError(exception)) {
      JSValue stack = JS_GetPropertyStr(this->ctx, exception, "stack");
      if (!JS_IsUndefined(stack)) text += "\n" + from_string(this->ctx, stack);
      JS_FreeValue(this->ctx, stack);
    }
    while (!text.empty() && text[text.length() - 1] == '\n') text.erase(text.length() - 1);
    if (this->numerrors == 20) text += "\nMore errors of this script are not shown.";
    SoDebugError::postWarning("SoX3DScript", "%s: %s", this->filename.c_str(), text.c_str());
  }
  JS_FreeValue(this->ctx, exception);
  // Printing it can cause another one.
  JS_FreeValue(this->ctx, JS_GetException(this->ctx));
}

void
SoX3DEcmaScriptEngine::finish(JSValue result)
{
  if (JS_IsException(result)) this->postError();
  JS_FreeValue(this->ctx, result);
  // What is done after promises is a part of the call.
  JSContext * context;
  int status = 0;
  while (this->depth == 1 && !this->stopped && (status = JS_ExecutePendingJob(this->runtime, &context)) != 0) {
    if (status < 0) this->postError();
  }
}

void
SoX3DEcmaScriptEngine::callFunction(const char * name, const double time)
{
  const std::map<std::string, JSValue>::const_iterator it = this->functions.find(name);
  if (it == this->functions.end() || this->stopped) return;
  const Call call(this);
  JSValue object = JS_GetPropertyStr(this->ctx, this->library, "script");
  JSValue argument = JS_NewFloat64(this->ctx, time);
  this->finish(JS_Call(this->ctx, it->second, object, time >= 0.0 ? 1 : 0, &argument));
  JS_FreeValue(this->ctx, object);
}

// Calls a function of the library, and uses up the arguments.
void
SoX3DEcmaScriptEngine::callLibrary(const char * name, const int num, JSValue * arguments)
{
  JSValue function = JS_GetPropertyStr(this->ctx, this->library, name);
  this->finish(JS_Call(this->ctx, function, this->library, num, arguments));
  JS_FreeValue(this->ctx, function);
  for (int i = 0; i < num; i++) JS_FreeValue(this->ctx, arguments[i]);
}

void
SoX3DEcmaScriptEngine::processEvent(const char * fieldname, const SoField & value, const SbTime & time)
{
  const std::map<std::string, JSValue>::const_iterator it = this->functions.find(std::string("field ") + fieldname);
  if (it == this->functions.end() || this->stopped) return;
  const Call call(this);
  JSValue arguments[] = {
    JS_DupValue(this->ctx, it->second), to_string(this->ctx, this->script->findUserField(fieldname)->type),
    this->toValue(&value), JS_NewFloat64(this->ctx, time.getValue())
  };
  this->callLibrary("event", 4, arguments);
}

// For what is not called by the script node.
void
SoX3DEcmaScriptEngine::run(const std::function<void ()> & function)
{
  if (this->stopped) return;
  std::function<void ()> all = [&]() {
    const Call call(this);
    function();
  };
  this->script->run([](void * closure) { (*static_cast<std::function<void ()> *>(closure))(); }, &all);
}

void
SoX3DEcmaScriptEngine::watchCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  Watcher * watcher = static_cast<Watcher *>(closure);
  SoX3DEcmaScriptEngine * thisp = watcher->engine;
  const double time = SoX3DEvents::getTime().getValue();
  thisp->run([&]() {
    const SoField * value = watcher->field.getField();
    if (!value) return;
    // The function can remove itself.
    JSValue function = JS_DupValue(thisp->ctx, watcher->function);
    JSValue arguments[] = { thisp->toValue(value), JS_NewFloat64(thisp->ctx, time) };
    thisp->finish(JS_Call(thisp->ctx, function, JS_UNDEFINED, 2, arguments));
    for (int i = 0; i < 2; i++) JS_FreeValue(thisp->ctx, arguments[i]);
    JS_FreeValue(thisp->ctx, function);
  });
}

void
SoX3DEcmaScriptEngine::laterCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DEcmaScriptEngine * thisp = static_cast<SoX3DEcmaScriptEngine *>(closure);
  thisp->run([&]() {
    std::vector<JSValue> functions;
    functions.swap(thisp->later);
    for (size_t i = 0; i < functions.size(); i++) {
      if (!thisp->stopped) thisp->finish(JS_Call(thisp->ctx, functions[i], JS_UNDEFINED, 0, NULL));
      JS_FreeValue(thisp->ctx, functions[i]);
    }
  });
}

void
SoX3DEcmaScriptEngine::browserCB(SoX3DBrowser * browser, SoX3DBrowser::Event event, void * closure)
{
  SoX3DEcmaScriptEngine * thisp = static_cast<SoX3DEcmaScriptEngine *>(closure);
  if (browser != thisp->ownbrowser.get() && browser != thisp->findBrowser()) return;
  thisp->run([&]() {
    JSValue argument = JS_NewInt32(thisp->ctx, event);
    thisp->callLibrary("browserEvent", 1, &argument);
  });
}

void
SoX3DEcmaScriptEngine::listen(const SbBool on)
{
  if (this->listening == on) return;
  this->listening = on;
  if (on) SoX3DBrowser::addGlobalListener(browserCB, this);
  else SoX3DBrowser::removeGlobalListener(browserCB, this);
}

// There can be no browser which shows the scene.
SoX3DBrowser *
SoX3DEcmaScriptEngine::getBrowser(void)
{
  if (SoX3DBrowser * browser = this->findBrowser()) return browser;
  if (!this->ownbrowser) this->ownbrowser.reset(new SoX3DBrowser);
  return this->ownbrowser.get();
}

JSValue
SoX3DEcmaScriptEngine::addHandle(Handle * handle)
{
  JSValue result = JS_NewObjectClass(this->ctx, this->classid);
  if (JS_IsException(result)) {
    if (handle->node && handle->node != this->script) this->unused.push_back(handle->node);
    if (handle->scene) this->unused.push_back(handle->scene);
    delete handle;
  }
  else JS_SetOpaque(result, handle);
  return result;
}

Handle *
SoX3DEcmaScriptEngine::getHandle(JSValueConst value, const Handle::Type type)
{
  Handle * handle = static_cast<Handle *>(JS_GetOpaque(value, this->classid));
  return handle && handle->type == type ? handle : NULL;
}

JSValue
SoX3DEcmaScriptEngine::addNode(SoNode * node)
{
  if (!node) return JS_NULL;
  Handle * handle = new Handle(Handle::NODE);
  handle->node = node;
  if (node != this->script) node->ref();
  return this->addHandle(handle);
}

SoNode *
SoX3DEcmaScriptEngine::getNode(JSValueConst value)
{
  const Handle * handle = this->getHandle(value, Handle::NODE);
  return handle ? handle->node : NULL;
}

// For a new scene, which has no references.
JSValue
SoX3DEcmaScriptEngine::addScene(SoX3DScene * scene)
{
  if (!scene) return JS_NULL;
  Handle * handle = new Handle(Handle::CONTEXT);
  handle->scene = scene;
  handle->context = scene->getExecutionContext();
  scene->ref();
  return this->addHandle(handle);
}

JSValue
SoX3DEcmaScriptEngine::toElement(const SoField * field, const int index)
{
  if (field->isOfType(SoMFNode::getClassTypeId())) return this->addNode((*static_cast<const SoMFNode *>(field))[index]);
  const Converter * converter = find_converter(field);
  return converter ? converter->get(this->ctx, field, index) : JS_UNDEFINED;
}

JSValue
SoX3DEcmaScriptEngine::toValue(const SoField * field)
{
  if (field->isOfType(SoMField::getClassTypeId())) {
    JSValue result = JS_NewArray(this->ctx);
    const int num = static_cast<const SoMField *>(field)->getNum();
    for (int i = 0; i < num; i++) JS_SetPropertyUint32(this->ctx, result, i, this->toElement(field, i));
    return result;
  }
  if (field->isOfType(SoSFNode::getClassTypeId())) return this->addNode(static_cast<const SoSFNode *>(field)->getValue());
  if (field->isOfType(SoSFImage::getClassTypeId())) {
    SbVec2s size;
    int components;
    const unsigned char * bytes = static_cast<const SoSFImage *>(field)->getValue(size, components);
    return ImageType::to(this->ctx, SbImage(bytes, size, components));
  }
  const Converter * converter = find_converter(field);
  return converter ? converter->get(this->ctx, field, 0) : JS_UNDEFINED;
}

SbBool
SoX3DEcmaScriptEngine::fromElement(JSValueConst value, SoField * field, const int index)
{
  if (field->isOfType(SoMFNode::getClassTypeId())) {
    static_cast<SoMFNode *>(field)->set1Value(index, this->getNode(value));
    return TRUE;
  }
  const Converter * converter = find_converter(field);
  return converter && converter->set(this->ctx, value, field, index);
}

// Returns FALSE after an exception.
SbBool
SoX3DEcmaScriptEngine::fromValue(JSValueConst value, SoField * field)
{
  if (field->isOfType(SoMField::getClassTypeId())) {
    int64_t num;
    if (JS_GetLength(this->ctx, value, &num) != 0) return FALSE;
    static_cast<SoMField *>(field)->setNum(int(num));
    for (int i = 0; i < int(num); i++) {
      JSValue element = JS_GetPropertyUint32(this->ctx, value, i);
      const SbBool ok = this->fromElement(element, field, i);
      JS_FreeValue(this->ctx, element);
      if (!ok) return FALSE;
    }
    return TRUE;
  }
  if (field->isOfType(SoSFNode::getClassTypeId())) {
    static_cast<SoSFNode *>(field)->setValue(this->getNode(value));
    return TRUE;
  }
  if (field->isOfType(SoSFImage::getClassTypeId())) {
    SbImage image;
    if (!ImageType::from(this->ctx, value, image)) return FALSE;
    SbVec2s size;
    int components;
    const unsigned char * bytes = image.getValue(size, components);
    static_cast<SoSFImage *>(field)->setValue(size, components, bytes);
    return TRUE;
  }
  const Converter * converter = find_converter(field);
  return converter && converter->set(this->ctx, value, field, 0);
}

// Changes a part of a value. Returns FALSE after an exception.
SbBool
SoX3DEcmaScriptEngine::modify(const SoX3DFieldRef & field, const std::function<SbBool (SoField *)> & function)
{
  if (!field.isWritable()) {
    JS_ThrowTypeError(this->ctx, "The field \"%s\" can not be set.", field.getName().getString());
    return FALSE;
  }
  if (SoField * value = field.change()) return function(value);
  // It is not only one field.
  const SoField * current = field.getValue();
  if (!current) current = field.getField();
  if (!current) return TRUE;
  const std::unique_ptr<SoField> copy(static_cast<SoField *>(current->getTypeId().createInstance()));
  copy->copyFrom(*current);
  return function(copy.get()) && field.setValue(*copy);
}

// *************************************************************************
// The functions for the library

namespace {

#define NATIVE(name) JSValue name(JSContext * ctx, JSValueConst COIN_UNUSED_ARG(object), int COIN_UNUSED_ARG(argc), JSValueConst * argv)

const SoX3DExecutionContext &
get_context(JSContext * ctx, JSValueConst value)
{
  static const SoX3DExecutionContext none;
  const Handle * handle = SoX3DEcmaScriptEngine::get(ctx)->getHandle(value, Handle::CONTEXT);
  return handle ? handle->context : none;
}

SoNode *
get_node(JSContext * ctx, JSValueConst value)
{
  return SoX3DEcmaScriptEngine::get(ctx)->getNode(value);
}

template <class Function> JSValue
make_list(JSContext * ctx, const int num, const Function & function)
{
  JSValue result = JS_NewArray(ctx);
  for (int i = 0; i < num; i++) JS_SetPropertyUint32(ctx, result, i, function(i));
  return result;
}

JSValue
make_strings(JSContext * ctx, const std::vector<std::string> & list)
{
  return make_list(ctx, int(list.size()), [&](int i) { return to_string(ctx, list[i].c_str()); });
}

JSValue
make_field(JSContext * ctx, const char * name, const char * type, const SoX3DTypeInfo::AccessType access)
{
  JSValue result = JS_NewArray(ctx);
  JS_SetPropertyUint32(ctx, result, 0, to_string(ctx, name));
  JS_SetPropertyUint32(ctx, result, 1, to_string(ctx, type));
  JS_SetPropertyUint32(ctx, result, 2, JS_NewInt32(ctx, access));
  return result;
}

void
get_strings(JSContext * ctx, JSValueConst value, SoMFString & result)
{
  int64_t num = 0;
  if (JS_GetLength(ctx, value, &num) != 0) num = 0;
  result.setNum(int(num));
  for (int i = 0; i < int(num); i++) {
    JSValue element = JS_GetPropertyUint32(ctx, value, i);
    result.set1Value(i, from_string(ctx, element).c_str());
    JS_FreeValue(ctx, element);
  }
}

#define FIELD(value) \
  const Handle * handle = SoX3DEcmaScriptEngine::get(ctx)->getHandle(value, Handle::FIELD); \
  if (!handle || !handle->field.isValid()) return JS_ThrowTypeError(ctx, "The node of this field does not exist any more."); \
  const SoX3DFieldRef & field = handle->field

NATIVE(field_find)
{
  const SoX3DFieldRef field = get_context(ctx, argv[0]).getField(get_node(ctx, argv[1]), from_string(ctx, argv[2]).c_str());
  if (!field.isValid()) return JS_UNDEFINED;
  Handle * handle = new Handle(Handle::FIELD);
  handle->field = field;
  return SoX3DEcmaScriptEngine::get(ctx)->addHandle(handle);
}

NATIVE(field_info)
{
  FIELD(argv[0]);
  JSValue result = make_field(ctx, field.getName().getString(), field.getType().getString(), field.getAccessType());
  JS_SetPropertyUint32(ctx, result, 3, JS_NewBool(ctx, field.isReadable()));
  JS_SetPropertyUint32(ctx, result, 4, JS_NewBool(ctx, field.isWritable()));
  return result;
}

NATIVE(field_get)
{
  FIELD(argv[0]);
  const SoField * value = field.getValue();
  return value ? SoX3DEcmaScriptEngine::get(ctx)->toValue(value) : JS_UNDEFINED;
}

NATIVE(field_set)
{
  FIELD(argv[0]);
  const SoField * current = field.getField();
  // An event which is not used in a prototype has no field.
  if (field.isWritable() && !current) return JS_UNDEFINED;
  if (!current || !field.isWritable()) {
    return JS_ThrowTypeError(ctx, "The field \"%s\" can not be set.", field.getName().getString());
  }
  const std::unique_ptr<SoField> value(static_cast<SoField *>(current->getTypeId().createInstance()));
  if (!SoX3DEcmaScriptEngine::get(ctx)->fromValue(argv[1], value.get())) return JS_EXCEPTION;
  (void) field.setValue(*value);
  return JS_UNDEFINED;
}

NATIVE(field_length)
{
  FIELD(argv[0]);
  const SoField * value = field.getValue();
  return JS_NewInt32(ctx, value && value->isOfType(SoMField::getClassTypeId()) ? static_cast<const SoMField *>(value)->getNum() : 0);
}

NATIVE(field_at)
{
  FIELD(argv[0]);
  int32_t index;
  if (JS_ToInt32(ctx, &index, argv[1]) != 0) return JS_EXCEPTION;
  const SoField * value = field.getValue();
  if (!value || !value->isOfType(SoMField::getClassTypeId()) || index < 0 ||
      index >= static_cast<const SoMField *>(value)->getNum()) return JS_UNDEFINED;
  return SoX3DEcmaScriptEngine::get(ctx)->toElement(value, index);
}

NATIVE(field_put)
{
  FIELD(argv[0]);
  int32_t index;
  if (JS_ToInt32(ctx, &index, argv[1]) != 0) return JS_EXCEPTION;
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  return engine->modify(field, [&](SoField * value) { return engine->fromElement(argv[2], value, index); }) ? JS_UNDEFINED : JS_EXCEPTION;
}

NATIVE(field_resize)
{
  FIELD(argv[0]);
  int32_t num;
  if (JS_ToInt32(ctx, &num, argv[1]) != 0) return JS_EXCEPTION;
  return SoX3DEcmaScriptEngine::get(ctx)->modify(field, [&](SoField * value) {
    static_cast<SoMField *>(value)->setNum(num);
    return TRUE;
  }) ? JS_UNDEFINED : JS_EXCEPTION;
}

NATIVE(field_watch)
{
  FIELD(argv[0]);
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  std::unique_ptr<SoX3DEcmaScriptEngine::Watcher> watcher(new SoX3DEcmaScriptEngine::Watcher(engine, field));
  watcher->id = ++engine->numwatchers;
  watcher->function = JS_DupValue(ctx, argv[1]);
  watcher->sensor.attach(field.getField());
  const int id = watcher->id;
  engine->watchers[id] = std::move(watcher);
  return JS_NewInt32(ctx, id);
}

NATIVE(field_unwatch)
{
  int32_t id;
  if (JS_ToInt32(ctx, &id, argv[0]) != 0) return JS_EXCEPTION;
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  const std::map<int, std::unique_ptr<SoX3DEcmaScriptEngine::Watcher> >::iterator it = engine->watchers.find(id);
  if (it == engine->watchers.end()) return JS_UNDEFINED;
  JS_FreeValue(ctx, it->second->function);
  engine->watchers.erase(it);
  return JS_UNDEFINED;
}

NATIVE(node_script)
{
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  return engine->addNode(engine->script);
}

NATIVE(node_key)
{
  return JS_NewFloat64(ctx, double(reinterpret_cast<uintptr_t>(get_node(ctx, argv[0]))));
}

NATIVE(node_type)
{
  return to_string(ctx, get_context(ctx, argv[0]).getNodeTypeName(get_node(ctx, argv[1])).getString());
}

NATIVE(node_name)
{
  return to_string(ctx, get_context(ctx, argv[0]).getNodeName(get_node(ctx, argv[1])).getString());
}

NATIVE(node_fields)
{
  const SoX3DExecutionContext & context = get_context(ctx, argv[0]);
  SoNode * node = get_node(ctx, argv[1]);
  return make_list(ctx, context.getNumFields(node), [&](int i) {
    const SoX3DFieldRef field = context.getField(node, i);
    return make_field(ctx, field.getName().getString(), field.getType().getString(), field.getAccessType());
  });
}

SbBool
is_instance(const SoX3DExecutionContext & context, SoNode * node)
{
  const SoX3DTypeInfo::NodeInfo * info = node ? SoX3DTypeInfo::find(node->getTypeId()) : NULL;
  return info && strcmp(info->name, context.getNodeTypeName(node).getString()) != 0;
}

NATIVE(node_isinstance)
{
  return JS_NewBool(ctx, is_instance(get_context(ctx, argv[0]), get_node(ctx, argv[1])) != FALSE);
}

NATIVE(node_types)
{
  SoNode * node = get_node(ctx, argv[1]);
  const SoX3DTypeInfo::NodeInfo * info = node ? SoX3DTypeInfo::find(node->getTypeId()) : NULL;
  std::vector<std::string> types;
  if (is_instance(get_context(ctx, argv[0]), node)) types.push_back("X3DProtoInstance");
  for (const char * const * type = info ? info->abstracttypes : NULL; type && *type; type++) types.push_back(*type);
  if (info) types.push_back(info->name);
  return make_strings(ctx, types);
}

NATIVE(type_names)
{
  std::set<std::string> names;
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) {
    const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::getNode(i);
    names.insert(info->name);
    for (const char * const * type = info->abstracttypes; type && *type; type++) names.insert(*type);
  }
  return make_strings(ctx, std::vector<std::string>(names.begin(), names.end()));
}

NATIVE(type_isbuiltin)
{
  const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::find(from_string(ctx, argv[0]).c_str());
  return JS_NewBool(ctx, info && info->findField(from_string(ctx, argv[1]).c_str()) != NULL);
}

NATIVE(user_fields)
{
  const SoX3DScript * script = SoX3DEcmaScriptEngine::get(ctx)->script;
  return make_list(ctx, script->getNumUserFields(), [&](int i) {
    const SoX3DTypeInfo::FieldInfo * field = script->getUserField(i);
    return make_field(ctx, field->name, field->type, field->access);
  });
}

// *** Contexts

JSValue
add_context(JSContext * ctx, const SoX3DExecutionContext & context)
{
  Handle * handle = new Handle(Handle::CONTEXT);
  handle->context = context;
  return SoX3DEcmaScriptEngine::get(ctx)->addHandle(handle);
}

#define CONTEXT(value) \
  const SoX3DExecutionContext & context = get_context(ctx, value); \
  if (!context.isValid()) return JS_ThrowTypeError(ctx, "The scene does not exist any more.")

NATIVE(context_own)
{
  return add_context(ctx, SoX3DEcmaScriptEngine::get(ctx)->script->getExecutionContext());
}

NATIVE(context_same)
{
  return JS_NewBool(ctx, get_context(ctx, argv[0]) == get_context(ctx, argv[1]));
}

NATIVE(context_get)
{
  const std::string what = from_string(ctx, argv[1]);
  // This is needed for objects which are only made at the start, also without a scene.
  if (what == "isproto") return JS_NewBool(ctx, get_context(ctx, argv[0]).isPrototype());
  CONTEXT(argv[0]);
  const SoX3DScene * scene = context.getScene();
  const auto pair = [&](const char * first, JSValue second) {
    JSValue result = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, result, 0, to_string(ctx, first));
    JS_SetPropertyUint32(ctx, result, 1, second);
    return result;
  };
  if (what == "version") return to_string(ctx, scene->getVersion().getString());
  if (what == "encoding") return to_string(ctx, context.getEncoding().getString());
  if (what == "url") return to_string(ctx, context.getWorldURL().getString());
  if (what == "profile") return to_string(ctx, scene->getProfile().getString());
  if (what == "components") {
    return make_list(ctx, scene->getNumComponents(), [&](int i) {
      return pair(scene->getComponentName(i).getString(), JS_NewInt32(ctx, scene->getComponentLevel(i)));
    });
  }
  if (what == "meta") {
    return make_list(ctx, scene->getNumMeta(), [&](int i) {
      return pair(scene->getMetaName(i).getString(), to_string(ctx, scene->getMetaContent(i).getString()));
    });
  }
  return make_list(ctx, scene->getNumUnits(), [&](int i) {
    JSValue result = pair(scene->getUnitCategory(i).getString(), to_string(ctx, scene->getUnitName(i).getString()));
    JS_SetPropertyUint32(ctx, result, 2, JS_NewFloat64(ctx, scene->getUnitFactor(i)));
    return result;
  });
}

NATIVE(context_setmeta)
{
  CONTEXT(argv[0]);
  context.getScene()->setMeta(from_string(ctx, argv[1]).c_str(), from_string(ctx, argv[2]).c_str());
  return JS_UNDEFINED;
}

NATIVE(context_removemeta)
{
  CONTEXT(argv[0]);
  context.getScene()->removeMeta(from_string(ctx, argv[1]).c_str());
  return JS_UNDEFINED;
}

NATIVE(context_roots)
{
  CONTEXT(argv[0]);
  return make_list(ctx, context.getNumRootNodes(), [&](int i) { return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.getRootNode(i)); });
}

NATIVE(context_setroots)
{
  CONTEXT(argv[0]);
  if (context.isPrototype()) return JS_ThrowTypeError(ctx, "The nodes of a prototype can not be changed.");
  std::vector<SoNode *> nodes;
  int64_t num;
  if (JS_GetLength(ctx, argv[1], &num) != 0) return JS_EXCEPTION;
  for (int64_t i = 0; i < num; i++) {
    JSValue element = JS_GetPropertyUint32(ctx, argv[1], uint32_t(i));
    SoNode * node = get_node(ctx, element);
    JS_FreeValue(ctx, element);
    if (node) nodes.push_back(node);
  }
  for (size_t i = 0; i < nodes.size(); i++) nodes[i]->ref();
  SoX3DScene * scene = context.getScene();
  // Nodes which stay are not removed, as those would lose their state.
  for (int i = scene->getNumChildren() - 1; i >= 0; i--) {
    if (std::find(nodes.begin(), nodes.end(), scene->getChild(i)) == nodes.end()) scene->removeChild(i);
  }
  for (size_t i = 0; i < nodes.size(); i++) {
    const int position = int(i);
    if (position < scene->getNumChildren() && scene->getChild(position) == nodes[i]) continue;
    if (position < scene->getNumChildren()) scene->insertChild(nodes[i], position);
    else scene->addChild(nodes[i]);
  }
  while (scene->getNumChildren() > int(nodes.size())) scene->removeChild(scene->getNumChildren() - 1);
  for (size_t i = 0; i < nodes.size(); i++) nodes[i]->unref();
  return JS_UNDEFINED;
}

NATIVE(context_create)
{
  CONTEXT(argv[0]);
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.createNode(from_string(ctx, argv[1]).c_str()));
}

NATIVE(context_createproto)
{
  CONTEXT(argv[0]);
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.createProto(from_string(ctx, argv[1]).c_str()));
}

NATIVE(context_named)
{
  CONTEXT(argv[0]);
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.getNamedNode(from_string(ctx, argv[1]).c_str()));
}

NATIVE(context_setnamed)
{
  CONTEXT(argv[0]);
  context.updateNamedNode(from_string(ctx, argv[1]).c_str(), get_node(ctx, argv[2]));
  return JS_UNDEFINED;
}

NATIVE(context_imported)
{
  CONTEXT(argv[0]);
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.getImportedNode(from_string(ctx, argv[1]).c_str()));
}

NATIVE(context_setimported)
{
  CONTEXT(argv[0]);
  const std::string name = from_string(ctx, argv[3]);
  SoNode * node = get_node(ctx, argv[1]);
  if (node) return JS_NewBool(ctx, context.updateImportedNode(node, from_string(ctx, argv[2]).c_str(), name.c_str()) != FALSE);
  context.removeImportedNode(name.c_str());
  return JS_FALSE;
}

NATIVE(context_exported)
{
  CONTEXT(argv[0]);
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(context.getScene()->getExportedNode(from_string(ctx, argv[1]).c_str()));
}

NATIVE(context_setexported)
{
  CONTEXT(argv[0]);
  context.getScene()->updateExportedNode(from_string(ctx, argv[1]).c_str(), get_node(ctx, argv[2]));
  return JS_UNDEFINED;
}

JSValue
add_route(JSContext * ctx, const SoX3DRoute & route)
{
  Handle * handle = new Handle(Handle::ROUTE);
  handle->route = route;
  return SoX3DEcmaScriptEngine::get(ctx)->addHandle(handle);
}

NATIVE(context_routes)
{
  CONTEXT(argv[0]);
  return make_list(ctx, context.getNumRoutes(), [&](int i) { return add_route(ctx, context.getRoute(i)); });
}

NATIVE(context_addroute)
{
  CONTEXT(argv[0]);
  SbString problem;
  const SoX3DRoute route = context.addRoute(get_node(ctx, argv[1]), from_string(ctx, argv[2]).c_str(),
                                            get_node(ctx, argv[3]), from_string(ctx, argv[4]).c_str(), &problem);
  if (!route.isValid()) return JS_ThrowTypeError(ctx, "%s", problem.getString());
  return add_route(ctx, route);
}

NATIVE(context_deleteroute)
{
  CONTEXT(argv[0]);
  const Handle * handle = SoX3DEcmaScriptEngine::get(ctx)->getHandle(argv[1], Handle::ROUTE);
  return JS_NewBool(ctx, handle && context.deleteRoute(handle->route));
}

NATIVE(route_info)
{
  const Handle * handle = SoX3DEcmaScriptEngine::get(ctx)->getHandle(argv[0], Handle::ROUTE);
  if (!handle) return JS_ThrowTypeError(ctx, "A route is expected.");
  JSValue result = JS_NewArray(ctx);
  JS_SetPropertyUint32(ctx, result, 0, SoX3DEcmaScriptEngine::get(ctx)->addNode(handle->route.getSourceNode()));
  JS_SetPropertyUint32(ctx, result, 1, to_string(ctx, handle->route.getSourceField().getString()));
  JS_SetPropertyUint32(ctx, result, 2, SoX3DEcmaScriptEngine::get(ctx)->addNode(handle->route.getDestinationNode()));
  JS_SetPropertyUint32(ctx, result, 3, to_string(ctx, handle->route.getDestinationField().getString()));
  return result;
}

JSValue
add_prototype(JSContext * ctx, const SoX3DProtoDeclaration & prototype)
{
  if (!prototype.isValid()) return JS_NULL;
  Handle * handle = new Handle(Handle::PROTOTYPE);
  handle->prototype = prototype;
  return SoX3DEcmaScriptEngine::get(ctx)->addHandle(handle);
}

NATIVE(context_protos)
{
  CONTEXT(argv[0]);
  const SbBool external = JS_ToBool(ctx, argv[1]) > 0;
  return make_list(ctx, context.getNumProtoDeclarations(external), [&](int i) {
    return add_prototype(ctx, context.getProtoDeclaration(i, external));
  });
}

NATIVE(context_proto)
{
  CONTEXT(argv[0]);
  const std::string name = from_string(ctx, argv[1]);
  return add_prototype(ctx, JS_ToBool(ctx, argv[2]) > 0 ? context.getExternProtoDeclaration(name.c_str()) :
                       context.getProtoDeclaration(name.c_str()));
}

#define PROTOTYPE(value) \
  const Handle * prototypehandle = SoX3DEcmaScriptEngine::get(ctx)->getHandle(value, Handle::PROTOTYPE); \
  if (!prototypehandle) return JS_ThrowTypeError(ctx, "A prototype is expected."); \
  const SoX3DProtoDeclaration & prototype = prototypehandle->prototype

NATIVE(context_setproto)
{
  CONTEXT(argv[0]);
  PROTOTYPE(argv[2]);
  context.updateProtoDeclaration(from_string(ctx, argv[1]).c_str(), prototype);
  return JS_UNDEFINED;
}

NATIVE(context_removeproto)
{
  CONTEXT(argv[0]);
  context.removeProtoDeclaration(from_string(ctx, argv[1]).c_str(), JS_ToBool(ctx, argv[2]) > 0);
  return JS_UNDEFINED;
}

NATIVE(proto_info)
{
  PROTOTYPE(argv[0]);
  JSValue result = JS_NewArray(ctx);
  JS_SetPropertyUint32(ctx, result, 0, to_string(ctx, prototype.getName().getString()));
  JS_SetPropertyUint32(ctx, result, 1, JS_NewBool(ctx, prototype.isExternProto()));
  JS_SetPropertyUint32(ctx, result, 2, make_list(ctx, prototype.getNumURLs(), [&](int i) {
    return to_string(ctx, prototype.getURL(i).getString());
  }));
  JS_SetPropertyUint32(ctx, result, 3, JS_NewInt32(ctx, prototype.getLoadState()));
  JS_SetPropertyUint32(ctx, result, 4, make_list(ctx, prototype.getNumFields(), [&](int i) {
    const SoX3DTypeInfo::FieldInfo & field = prototype.getField(i);
    return make_field(ctx, field.name, field.type, field.access);
  }));
  return result;
}

NATIVE(proto_load)
{
  CONTEXT(argv[0]);
  PROTOTYPE(argv[1]);
  return JS_NewBool(ctx, context.loadProto(prototype) != FALSE);
}

NATIVE(proto_instance)
{
  CONTEXT(argv[0]);
  PROTOTYPE(argv[1]);
  SoNode * node = context.createProto(prototype);
  if (!node) return JS_ThrowTypeError(ctx, "There could be no instance of the prototype.");
  return SoX3DEcmaScriptEngine::get(ctx)->addNode(node);
}

// *** Browser

NATIVE(browser_get)
{
  SoX3DBrowser * browser = SoX3DEcmaScriptEngine::get(ctx)->getBrowser();
  const std::string what = from_string(ctx, argv[0]);
  if (what == "name") return to_string(ctx, SoX3DBrowser::getName().getString());
  if (what == "version") return to_string(ctx, SoX3DBrowser::getVersion().getString());
  if (what == "speed") return JS_NewFloat64(ctx, browser->getCurrentSpeed());
  if (what == "framerate") return JS_NewFloat64(ctx, browser->getCurrentFrameRate());
  if (what == "description") return to_string(ctx, browser->getDescription().getString());
  std::vector<std::string> names;
  if (what == "profiles") {
    const char * profiles[] = { "Core", "Interchange", "CADInterchange", "MedicalInterchange", "MPEG4Interactive", "Interactive", "Immersive", "Full" };
    for (size_t i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
      if (SoX3DBrowser::isProfileSupported(profiles[i])) names.push_back(profiles[i]);
    }
    return make_strings(ctx, names);
  }
  std::set<std::string> components;
  components.insert("Core");
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) components.insert(SoX3DTypeInfo::getNode(i)->component);
  std::set<std::string>::const_iterator it;
  for (it = components.begin(); it != components.end(); ++it) {
    if (SoX3DBrowser::getComponentLevel(it->c_str()) > 0) names.push_back(*it);
  }
  return make_list(ctx, int(names.size()), [&](int i) {
    JSValue result = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, result, 0, to_string(ctx, names[i].c_str()));
    JS_SetPropertyUint32(ctx, result, 1, JS_NewInt32(ctx, SoX3DBrowser::getComponentLevel(names[i].c_str())));
    return result;
  });
}

NATIVE(browser_description)
{
  SoX3DEcmaScriptEngine::get(ctx)->getBrowser()->setDescription(from_string(ctx, argv[0]).c_str());
  return JS_UNDEFINED;
}

NATIVE(browser_print)
{
  SoX3DEcmaScriptEngine::get(ctx)->getBrowser()->print(from_string(ctx, argv[0]).c_str());
  return JS_UNDEFINED;
}

NATIVE(browser_createscene)
{
  SoX3DScene * scene = SoX3DBrowser::createScene(from_string(ctx, argv[0]).c_str());
  JSValue result = SoX3DEcmaScriptEngine::get(ctx)->addScene(scene);
  int64_t num = 0;
  if (JS_GetLength(ctx, argv[1], &num) != 0) num = 0;
  for (int64_t i = 0; i < num; i++) {
    JSValue component = JS_GetPropertyUint32(ctx, argv[1], uint32_t(i));
    JSValue name = JS_GetPropertyUint32(ctx, component, 0), level = JS_GetPropertyUint32(ctx, component, 1);
    int32_t number = 1;
    (void) JS_ToInt32(ctx, &number, level);
    scene->addComponent(from_string(ctx, name).c_str(), number);
    JS_FreeValue(ctx, name);
    JS_FreeValue(ctx, level);
    JS_FreeValue(ctx, component);
  }
  return result;
}

NATIVE(browser_fromstring)
{
  return SoX3DEcmaScriptEngine::get(ctx)->addScene(SoX3DBrowser::createX3DFromString(from_string(ctx, argv[0]).c_str()));
}

NATIVE(browser_fromurl)
{
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  SoMFString urls;
  get_strings(ctx, argv[0], urls);
  return engine->addScene(engine->getBrowser()->createX3DFromURL(urls, engine->script->getExecutionContext()));
}

NATIVE(browser_later)
{
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  engine->later.push_back(JS_DupValue(ctx, argv[0]));
  engine->latersensor.schedule();
  return JS_UNDEFINED;
}

const char NOBROWSER[] = "This is not possible, as the application does not show the scene with an SoX3DBrowser.";

NATIVE(browser_loadurl)
{
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  SoX3DBrowser * browser = engine->findBrowser();
  if (!browser) return JS_ThrowTypeError(ctx, "%s", NOBROWSER);
  SoMFString urls, parameters;
  get_strings(ctx, argv[0], urls);
  get_strings(ctx, argv[1], parameters);
  return JS_NewBool(ctx, browser->loadURL(urls, parameters, engine->script->getExecutionContext()) != FALSE);
}

NATIVE(browser_replace)
{
  SoX3DEcmaScriptEngine * engine = SoX3DEcmaScriptEngine::get(ctx);
  SoX3DBrowser * browser = engine->findBrowser();
  if (!browser) return JS_ThrowTypeError(ctx, "%s", NOBROWSER);
  if (JS_IsNull(argv[0])) browser->replaceWorld(NULL);
  else {
    CONTEXT(argv[0]);
    browser->replaceWorld(context.getScene());
    // The scene is not destroyed by the script any more, which can be a part of it.
    Handle * handle = engine->getHandle(argv[0], Handle::CONTEXT);
    if (handle->scene) handle->scene->unref();
    handle->scene = NULL;
  }
  return JS_UNDEFINED;
}

NATIVE(browser_rendering)
{
  // Those which are the same for all OpenGL drivers Coin can be used with.
  const std::string name = from_string(ctx, argv[0]);
  if (name == "Shading") return to_string(ctx, "GOURAUD");
  if (name == "Antialiased") return to_string(ctx, "FALSE");
  if (name == "TextureMemory" || name == "MaxTextureSize" || name == "TextureUnits" || name == "ColorDepth") return to_string(ctx, "");
  return JS_NULL;
}

NATIVE(browser_listen)
{
  SoX3DEcmaScriptEngine::get(ctx)->listen(JS_ToBool(ctx, argv[0]) > 0);
  return JS_UNDEFINED;
}

NATIVE(browser_viewpoint)
{
  SoX3DBrowser * browser = SoX3DEcmaScriptEngine::get(ctx)->findBrowser();
  if (!browser) return JS_ThrowTypeError(ctx, "%s", NOBROWSER);
  const std::string which = from_string(ctx, argv[0]);
  if (which == "first") browser->firstViewpoint();
  else if (which == "last") browser->lastViewpoint();
  else if (which == "next") browser->nextViewpoint();
  else browser->previousViewpoint();
  return JS_UNDEFINED;
}

NATIVE(browser_changeviewpoint)
{
  SoX3DBrowser * browser = SoX3DEcmaScriptEngine::get(ctx)->findBrowser();
  return JS_NewBool(ctx, browser && browser->changeViewpoint(from_string(ctx, argv[0]).c_str()));
}

// *** Matrices, where parts which are NULL have the default

NATIVE(matrix_set)
{
  double values[5][4] = { { 0, 0, 0, 0 }, { 0, 0, 1, 0 }, { 1, 1, 1, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 0 } };
  for (int i = 0; i < 5; i++) {
    if (JS_IsObject(argv[i]) && !from_array(ctx, argv[i], values[i], i % 2 ? 4 : 3)) return JS_EXCEPTION;
  }
  const auto vector = [&](const int i) { return SbVec3d(values[i][0], values[i][1], values[i][2]); };
  const auto rotation = [&](const int i) {
    const SbVec3d axis = vector(i);
    return axis.length() > 0.0 ? SbDPRotation(axis, values[i][3]) : SbDPRotation::identity();
  };
  SbDPMatrix matrix;
  matrix.setTransform(vector(0), rotation(1), vector(2), rotation(3), vector(4));
  double result[16];
  for (int i = 0; i < 16; i++) result[i] = matrix[i / 4][i % 4];
  return to_array(ctx, result, 16);
}

NATIVE(matrix_get)
{
  double values[16];
  if (!from_array(ctx, argv[0], values, 16)) return JS_EXCEPTION;
  SbDPMatrix matrix;
  for (int i = 0; i < 16; i++) matrix[i / 4][i % 4] = values[i];
  SbVec3d translation, scale, axis;
  SbDPRotation rotation, orientation;
  matrix.getTransform(translation, rotation, scale, orientation);
  double angle;
  rotation.getValue(axis, angle);
  const double parts[3][4] = {
    { translation[0], translation[1], translation[2], 0 }, { axis[0], axis[1], axis[2], angle }, { scale[0], scale[1], scale[2], 0 }
  };
  return make_list(ctx, 3, [&](int i) { return to_array(ctx, parts[i], 4); });
}

const struct { const char * name; JSCFunction * function; int numarguments; } natives[] = {
  { "field", field_find, 3 }, { "info", field_info, 1 }, { "get", field_get, 1 }, { "set", field_set, 2 },
  { "length", field_length, 1 }, { "at", field_at, 2 }, { "put", field_put, 3 }, { "resize", field_resize, 2 },
  { "watch", field_watch, 2 }, { "unwatch", field_unwatch, 1 },
  { "script", node_script, 0 }, { "key", node_key, 1 }, { "typeName", node_type, 2 }, { "nodeName", node_name, 2 },
  { "fields", node_fields, 2 }, { "isInstance", node_isinstance, 2 }, { "nodeTypes", node_types, 2 },
  { "typeNames", type_names, 0 }, { "isBuiltin", type_isbuiltin, 2 }, { "userFields", user_fields, 0 },
  { "context", context_own, 0 }, { "sameContext", context_same, 2 }, { "get2", context_get, 2 },
  { "setMeta", context_setmeta, 3 }, { "removeMeta", context_removemeta, 2 },
  { "roots", context_roots, 1 }, { "setRoots", context_setroots, 2 }, { "create", context_create, 2 },
  { "createProto", context_createproto, 2 }, { "named", context_named, 2 }, { "setNamed", context_setnamed, 3 },
  { "imported", context_imported, 2 }, { "setImported", context_setimported, 4 },
  { "exported", context_exported, 2 }, { "setExported", context_setexported, 3 },
  { "routes", context_routes, 1 }, { "addRoute", context_addroute, 5 }, { "deleteRoute", context_deleteroute, 2 },
  { "routeInfo", route_info, 1 }, { "protos", context_protos, 2 }, { "proto", context_proto, 3 },
  { "setProto", context_setproto, 3 }, { "removeProto", context_removeproto, 3 }, { "protoInfo", proto_info, 1 },
  { "loadProto", proto_load, 2 }, { "newInstance", proto_instance, 2 },
  { "browser", browser_get, 1 }, { "setDescription", browser_description, 1 }, { "print", browser_print, 1 },
  { "createScene", browser_createscene, 2 }, { "fromString", browser_fromstring, 1 }, { "fromURL", browser_fromurl, 1 },
  { "later", browser_later, 1 }, { "loadURL", browser_loadurl, 2 }, { "replaceWorld", browser_replace, 1 },
  { "rendering", browser_rendering, 1 }, { "listen", browser_listen, 1 }, { "viewpoint", browser_viewpoint, 1 },
  { "changeViewpoint", browser_changeviewpoint, 1 }, { "setTransform", matrix_set, 5 }, { "getTransform", matrix_get, 1 }
};

// *************************************************************************

} // namespace

static const char * const protocols[] = { "ecmascript:", "javascript:" };

SbBool
SoX3DEcmaScriptEngine::load(const SbString & url, const SbString & file)
{
  std::string code = url.getString();
  this->filename = this->script->getExecutionContext().getWorldURL().getString();
  if (file.getLength() > 0) {
    FILE * stream = fopen(file.getString(), "rb");
    if (!stream) return FALSE;
    code.clear();
    char buffer[4096];
    size_t num;
    const size_t limit = SoX3DDB::getLimits().bytes;
    while ((num = fread(buffer, 1, sizeof(buffer), stream)) > 0 && code.length() <= limit) code.append(buffer, num);
    fclose(stream);
    if (code.length() > limit) return FALSE;
    if (code.compare(0, 3, "\xef\xbb\xbf") == 0) code.erase(0, 3);
    this->filename = file.getString();
  }
  else {
    SbBool found = FALSE;
    for (size_t i = 0; i < sizeof(protocols) / sizeof(protocols[0]) && !found; i++) {
      const size_t length = strlen(protocols[i]);
      if (code.compare(0, length, protocols[i]) != 0) continue;
      code.erase(0, length);
      found = TRUE;
    }
    if (!found) return FALSE;
  }
  const SbString name = this->script->getExecutionContext().getNodeName(this->script);
  if (this->filename.empty()) this->filename = "script";
  if (name.getLength() > 0) this->filename += std::string(" (") + name.getString() + ")";

  this->runtime = JS_NewRuntime();
  if (!this->runtime) return FALSE;
  JS_SetRuntimeOpaque(this->runtime, this);
  JS_SetMemoryLimit(this->runtime, SoX3DDB::getLimits().scriptmemory);
  JS_SetInterruptHandler(this->runtime, interruptCB, this);
  (void) JS_NewClassID(this->runtime, &this->classid);
  const JSClassDef definition = { "SoX3DHandle", finalizeCB, NULL, NULL, NULL };
  (void) JS_NewClass(this->runtime, this->classid, &definition);
  this->ctx = JS_NewContext(this->runtime);
  if (!this->ctx) {
    JS_FreeRuntime(this->runtime);
    this->runtime = NULL;
    return FALSE;
  }
  JS_SetContextOpaque(this->ctx, this);

  const Call call(this);
  static const std::vector<uint8_t> library = compile_library();
  JSValue make = JS_ReadObject(this->ctx, library.data(), library.size(), JS_READ_OBJ_BYTECODE);
  if (!JS_IsException(make)) make = JS_EvalFunction(this->ctx, make);
  JSValue arguments[] = { JS_NewObject(this->ctx), JS_GetGlobalObject(this->ctx) };
  for (size_t i = 0; i < sizeof(natives) / sizeof(natives[0]); i++) {
    JS_SetPropertyStr(this->ctx, arguments[0], natives[i].name,
                      JS_NewCFunction(this->ctx, natives[i].function, natives[i].name, natives[i].numarguments));
  }
  if (!JS_IsException(make)) this->library = JS_Call(this->ctx, make, JS_UNDEFINED, 2, arguments);
  JS_FreeValue(this->ctx, make);
  for (int i = 0; i < 2; i++) JS_FreeValue(this->ctx, arguments[i]);
  if (JS_IsException(this->library)) {
    // This is only possible if there is not enough memory.
    this->postError();
    this->library = JS_UNDEFINED;
    return FALSE;
  }
  this->callLibrary("start", 0, NULL);

  JSValue result = JS_Eval(this->ctx, code.c_str(), code.length(), this->filename.c_str(), JS_EVAL_TYPE_GLOBAL);
  const SbBool ok = !JS_IsException(result);
  this->finish(result);
  if (!ok) return FALSE;

  const auto find = [&](const std::string & key, const char * function, const int num, JSValue * values) {
    JSValue finder = JS_GetPropertyStr(this->ctx, this->library, function);
    JSValue found = JS_Call(this->ctx, finder, this->library, num, values);
    JS_FreeValue(this->ctx, finder);
    for (int i = 0; i < num; i++) JS_FreeValue(this->ctx, values[i]);
    if (JS_IsFunction(this->ctx, found)) this->functions[key] = found;
    else if (JS_IsException(found)) this->postError();
    else JS_FreeValue(this->ctx, found);
  };
  const char * names[] = { "initialize", "prepareEvents", "eventsProcessed", "shutdown" };
  for (int i = 0; i < 4; i++) {
    JSValue value = to_string(this->ctx, names[i]);
    find(names[i], "find", 1, &value);
  }
  this->hasprepare = this->functions.count("prepareEvents") > 0;
  for (int i = 0; i < this->script->getNumUserFields(); i++) {
    const SoX3DTypeInfo::FieldInfo * field = this->script->getUserField(i);
    if (field->access != SoX3DTypeInfo::INPUT_ONLY && field->access != SoX3DTypeInfo::INPUT_OUTPUT) continue;
    JSValue values[] = { to_string(this->ctx, field->name), JS_NewInt32(this->ctx, field->access) };
    find(std::string("field ") + field->name, "handler", 2, values);
  }
  return TRUE;
}

static SoX3DScriptEngine *
create_engine(SoX3DScript * script, void * COIN_UNUSED_ARG(closure))
{
  return new SoX3DEcmaScriptEngine(script);
}

void
SoX3DEcmaScript::init(void)
{
  SoX3DScriptEngine::registerEngine(protocols[0], ".js", create_engine, NULL);
  SoX3DScriptEngine::registerEngine(protocols[1], "", create_engine, NULL);
}

#endif // HAVE_X3D_SCRIPTING
