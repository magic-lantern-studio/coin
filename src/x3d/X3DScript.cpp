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
  \class SoX3DScript SoX3DScript.h Inventor/X3Dnodes/SoX3DScript.h
  \brief The SoX3DScript class is the X3D Script node.

  \ingroup coin_X3Dnodes

  Runs code when it gets events. See ISO/IEC 19775-1, 29.4.1. In addition to the
  fields here, each node can have others, see addField().

  The code is run by an SoX3DScriptEngine. It is started with the first event, or when
  the sensors with a delay are processed, whichever is earlier.

  A script belongs to the SoX3DScene it has been made for, and stops when that is
  destroyed.

  \var SoSFBool SoX3DScript::directOutput
  Whether the script changes other nodes directly. This is always allowed.

  \var SoSFBool SoX3DScript::mustEvaluate
  Whether events must be sent to the script immediately. This is always done.
*/

#include <Inventor/X3Dnodes/SoX3DScript.h>

#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/SbName.h>
#include <Inventor/SoDB.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScriptEngine.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/misc/SoNotification.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/misc/SoNotRec.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUpdatesP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DScriptP {
public:
  SoX3DScriptP(SoX3DScript * script)
    : master(script), fielddata(NULL), engine(NULL), loaded(FALSE), active(FALSE), left(FALSE), changed(FALSE),
      numcalls(0), sensor(loadCB, this), timesensor(timeCB, this)
  {
    this->sensor.setPriority(1); // before the scene is rendered
    this->timesensor.setPriority(0);
  }

  // A field which is not in all scripts.
  struct UserField {
    UserField(SoX3DScriptP * script) : owner(script), field(NULL), sensor(eventCB, this) { this->sensor.setPriority(0); }
    SoX3DScriptP * owner;
    std::string name, type;
    SoX3DTypeInfo::FieldInfo info; // this uses the strings
    SoField * field;
    SoX3DFieldSensor sensor;
    std::unique_ptr<SoField> event; // its value, if the field has another one already
  };

  static void loadCB(void * closure, SoSensor * sensor);
  static void timeCB(void * closure, SoSensor * sensor);
  static void eventCB(void * closure, SoSensor * sensor);
  static void endCB(void * closure);
  void load(void);
  void unload(void);
  template <class Function> void call(const Function & function);

  SoX3DScript * master;
  SoFieldData * fielddata;
  std::vector<std::unique_ptr<UserField> > fields;
  std::shared_ptr<SoX3DContext> context;
  SoX3DUrl::Directories directories;
  SoX3DScriptEngine * engine;
  SbBool loaded;  // it has been tried
  SbBool active;  // events are processed
  SbBool left;    // the scene does not exist any more
  SbBool changed; // the URL
  int numcalls;   // of the engine, at the moment
  SoOneShotSensor sensor;
  SoFieldSensor timesensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

// Does something with the engine, which must not be deleted before it is over. What
// the script has set is sent after it.
template <class Function> void
SoX3DScriptP::call(const Function & function)
{
  SoX3DScript * script = PUBLIC(this);
  script->ref();
  this->numcalls++;
  {
    const SoX3DUpdates updates(script);
    function(this->engine);
  }
  this->numcalls--;
  if (this->numcalls == 0 && this->left) this->unload();
  script->unref();
}

void
SoX3DScriptP::load(void)
{
  if (this->loaded || this->left) return;
  this->loaded = TRUE;
  SbBool given = FALSE, known = FALSE;
  for (int i = 0; i < PUBLIC(this)->url.getNum() && !this->engine; i++) {
    SbString url = PUBLIC(this)->url[i];
    const std::string text = url.getString();
    const size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) continue;
    given = TRUE;
    if (start > 0) url = text.c_str() + start;
    std::unique_ptr<SoX3DScriptEngine> found(SoX3DScriptEngine::create(PUBLIC(this), url));
    if (!found) continue;
    known = TRUE;
    // Files have the extension after a possible protocol for the network.
    SbString filename = SoX3DUrl::findFile(url, this->directories);
    const size_t end = text.find_first_of("?#", start);
    if (filename.getLength() == 0 && end != std::string::npos) {
      filename = SoX3DUrl::findFile(text.substr(start, end - start).c_str(), this->directories);
    }
    this->engine = found.get();
    SbBool ok = FALSE;
    this->call([&](SoX3DScriptEngine * current) { ok = current->load(url, filename); });
    if (ok) (void) found.release();
    else this->engine = NULL;
  }
  if (!this->engine) {
    if (given) {
      const std::string text = PUBLIC(this)->url[0].getString();
      SoDebugError::postWarning("SoX3DScript", known ? "The script \"%s\" could not be run." :
                                "There is no script engine for \"%s\".",
                                (text.length() > 40 ? text.substr(0, 40) + "..." : text).c_str());
    }
    return;
  }
  this->call([](SoX3DScriptEngine * current) { current->initialize(); });
  if (this->engine && this->engine->hasPrepareEvents()) this->timesensor.attach(SoDB::getGlobalField("realTime"));
}

void
SoX3DScriptP::unload(void)
{
  if (this->numcalls > 0) return; // is done after that
  SoX3DEvents::removeObject(this);
  if (this->timesensor.getAttachedField()) this->timesensor.detach();
  this->loaded = FALSE;
  if (!this->engine) return;
  const SbBool leaving = this->left;
  this->left = FALSE;
  this->call([](SoX3DScriptEngine * current) { current->shutdown(); });
  this->left = leaving;
  delete this->engine;
  this->engine = NULL;
}

void
SoX3DScriptP::loadCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DScriptP * thisp = static_cast<SoX3DScriptP *>(closure);
  if (thisp->left) return;
  const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
  SoX3DEvents::keep(PUBLIC(thisp));
  if (thisp->changed) thisp->unload();
  thisp->changed = FALSE;
  PUBLIC(thisp)->activate();
  thisp->load();
}

void
SoX3DScriptP::timeCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DScriptP * thisp = static_cast<SoX3DScriptP *>(closure);
  const SbTime now = static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"))->getValue();
  SoX3DEvents::start(now);
  SoX3DEvents::keep(PUBLIC(thisp));
  if (thisp->engine) thisp->call([&](SoX3DScriptEngine * current) { current->prepareEvents(now); });
}

void
SoX3DScriptP::eventCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  UserField * field = static_cast<UserField *>(closure);
  SoX3DScriptP * thisp = field->owner;
  const std::unique_ptr<SoField> event = std::move(field->event);
  if (thisp->left) return;
  const SbTime time = SoX3DEvents::getTime();
  SoX3DEvents::start(time);
  SoX3DEvents::keep(PUBLIC(thisp));
  if (!thisp->changed) thisp->load();
  if (thisp->engine) {
    SoX3DEvents::callAtEnd(endCB, thisp);
    thisp->call([&](SoX3DScriptEngine * current) { current->processEvent(field->info.name, event ? *event : *field->field, time); });
  }
}

void
SoX3DScriptP::endCB(void * closure)
{
  SoX3DScriptP * thisp = static_cast<SoX3DScriptP *>(closure);
  if (thisp->engine) thisp->call([](SoX3DScriptEngine * current) { current->eventsProcessed(); });
}

// Coin does not initialize the value of all types.
static void
init_value(SoField * field, const char * type)
{
  static const struct { const char * type, * value; } values[] = {
    { "SFBool", "FALSE" }, { "SFInt32", "0" }, { "SFFloat", "0" }, { "SFDouble", "0" }, { "SFTime", "0" },
    { "SFVec2f", "0 0" }, { "SFVec2d", "0 0" }, { "SFVec3f", "0 0 0" }, { "SFVec3d", "0 0 0" },
    { "SFVec4f", "0 0 0 1" }, { "SFVec4d", "0 0 0 1" }, { "SFColor", "0 0 0" }, { "SFColorRGBA", "0 0 0 0" },
    { "SFRotation", "0 0 1 0" }, { "SFImage", "0 0 0" },
    { "SFMatrix3f", "1 0 0 0 1 0 0 0 1" }, { "SFMatrix3d", "1 0 0 0 1 0 0 0 1" },
    { "SFMatrix4f", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1" }, { "SFMatrix4d", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1" }
  };
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    if (strcmp(type, values[i].type) == 0) (void) field->set(values[i].value);
  }
}

SoType SoX3DScript::classTypeId STATIC_SOTYPE_INIT;

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScript::initClass(void)
{
  classTypeId = SoType::createType(inherited::getClassTypeId(), SbName("X3DScript"), createInstance,
                                   SoNode::nextActionMethodIndex++);
  SoNode::setCompatibilityTypes(classTypeId, SO_FROM_COIN_4_0);
}

/*!
  Returns the type of this class.
*/
SoType
SoX3DScript::getClassTypeId(void)
{
  return classTypeId;
}

// Doc in parent
SoType
SoX3DScript::getTypeId(void) const
{
  return classTypeId;
}

void *
SoX3DScript::createInstance(void)
{
  return new SoX3DScript;
}

/*!
  Constructor.
*/
SoX3DScript::SoX3DScript(void)
{
  PRIVATE(this) = new SoX3DScriptP(this);
  // The fields are not the same for all nodes, so this can not be done with the
  // macros for other nodes.
  this->isBuiltIn = TRUE;
  this->directOutput.setValue(FALSE);
  this->directOutput.setDefault(TRUE);
  this->directOutput.setContainer(this);
  this->mustEvaluate.setValue(FALSE);
  this->mustEvaluate.setDefault(TRUE);
  this->mustEvaluate.setContainer(this);
  SoFieldData * data = new SoFieldData;
  data->addField(this, "metadata", &this->metadata);
  data->addField(this, "url", &this->url);
  data->addField(this, "directOutput", &this->directOutput);
  data->addField(this, "mustEvaluate", &this->mustEvaluate);
  PRIVATE(this)->fielddata = data;
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
}

/*!
  Destructor.
*/
SoX3DScript::~SoX3DScript()
{
  // The script can still use the node in its last function, and that must not
  // delete it again.
  this->ref();
  PRIVATE(this)->unload();
  PRIVATE(this)->active = FALSE;
  this->unrefNoDelete();
  if (PRIVATE(this)->context && PRIVATE(this)->context->getScene()) {
    PRIVATE(this)->context->getScene()->removeScript(this);
  }
  SoX3DScriptP * pimpl = PRIVATE(this);
  for (size_t i = 0; i < pimpl->fields.size(); i++) {
    pimpl->fields[i]->sensor.detach();
    delete pimpl->fields[i]->field;
  }
  // The other fields are destroyed later, and can ask for this.
  delete pimpl->fielddata;
  pimpl->fielddata = NULL;
  PRIVATE(this) = NULL;
  delete pimpl;
}

// Doc in parent
const SoFieldData *
SoX3DScript::getFieldData(void) const
{
  return PRIVATE(this) && PRIVATE(this)->fielddata ? PRIVATE(this)->fielddata : inherited::getFieldData();
}

/*!
  Adds a field with a \a type such as "SFVec3f". Returns \c NULL if there is no such
  type, or there is already a field with the \a name.

  Events for fields which are \c INPUT_ONLY or \c INPUT_OUTPUT are given to the
  script.
*/
SoField *
SoX3DScript::addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name)
{
  const std::string text = type;
  const SoType fieldtype = SoType::fromName(text == "SFMatrix4f" ? "SFMatrix" : text == "MFMatrix4f" ? "MFMatrix" : type);
  if (fieldtype.isBad() || !fieldtype.isDerivedFrom(SoField::getClassTypeId()) || !fieldtype.canCreateInstance() ||
      !*name || this->getField(name)) return NULL;
  std::unique_ptr<SoX3DScriptP::UserField> added(new SoX3DScriptP::UserField(PRIVATE(this)));
  added->name = name;
  added->type = type;
  const SoX3DTypeInfo::FieldInfo info = {
    added->name.c_str(), added->type.c_str(), access, 1, NULL, NULL, NULL, FALSE, NULL, FALSE
  };
  added->info = info;
  SoField * field = static_cast<SoField *>(fieldtype.createInstance());
  added->field = field;
  static const int fieldtypes[] = {
    SoField::NORMAL_FIELD, SoField::EVENTIN_FIELD, SoField::EVENTOUT_FIELD, SoField::EXPOSED_FIELD
  };
  init_value(field, type);
  field->setDefault(TRUE);
  field->setFieldType(fieldtypes[access]);
  field->setContainer(this);
  PRIVATE(this)->fielddata->addField(this, name, field);
  if (PRIVATE(this)->active && (access == SoX3DTypeInfo::INPUT_ONLY || access == SoX3DTypeInfo::INPUT_OUTPUT)) {
    added->sensor.attach(field);
  }
  PRIVATE(this)->fields.push_back(std::move(added));
  return field;
}

/*!
  Returns how many fields have been added to this node.
*/
int
SoX3DScript::getNumUserFields(void) const
{
  return int(PRIVATE(this)->fields.size());
}

/*!
  Returns one of the fields which have been added.
*/
const SoX3DTypeInfo::FieldInfo *
SoX3DScript::getUserField(const int index) const
{
  return &PRIVATE(this)->fields[index]->info;
}

/*!
  Returns the field with the \a name, or \c NULL if none has been added.
*/
const SoX3DTypeInfo::FieldInfo *
SoX3DScript::findUserField(const char * name) const
{
  for (size_t i = 0; i < PRIVATE(this)->fields.size(); i++) {
    if (PRIVATE(this)->fields[i]->name == name) return &PRIVATE(this)->fields[i]->info;
  }
  return NULL;
}

/*!
  Returns the scene or instance of a prototype the script is in. It is not valid if
  the script has not been made for a scene.
*/
SoX3DExecutionContext
SoX3DScript::getExecutionContext(void) const
{
  return SoX3DExecutionContext(PRIVATE(this)->context);
}

/*!
  Returns whether there is an engine which runs the code.
*/
SbBool
SoX3DScript::isRunning(void) const
{
  return PRIVATE(this)->engine != NULL;
}

void
SoX3DScript::setContext(const std::shared_ptr<SoX3DContext> & context)
{
  PRIVATE(this)->context = context;
}

const std::shared_ptr<SoX3DContext> &
SoX3DScript::getContext(void) const
{
  return PRIVATE(this)->context;
}

// Calls a function which can use the fields like those of the engine.
void
SoX3DScript::run(void (*function)(void * closure), void * closure)
{
  if (PRIVATE(this)->left) return;
  const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
  SoX3DEvents::keep(this);
  PRIVATE(this)->call([&](SoX3DScriptEngine *) { function(closure); });
}

// Starts to process events.
void
SoX3DScript::activate(void)
{
  if (PRIVATE(this)->active || PRIVATE(this)->left) return;
  PRIVATE(this)->active = TRUE;
  for (size_t i = 0; i < PRIVATE(this)->fields.size(); i++) {
    SoX3DScriptP::UserField & field = *PRIVATE(this)->fields[i];
    if (field.info.access != SoX3DTypeInfo::INPUT_ONLY && field.info.access != SoX3DTypeInfo::INPUT_OUTPUT) continue;
    field.sensor.attach(field.field);
  }
}

// The scene is being destroyed. The nodes in the fields can contain the script, so
// they are removed.
void
SoX3DScript::leaveScene(void)
{
  if (PRIVATE(this)->left) return;
  this->ref();
  for (size_t i = 0; i < PRIVATE(this)->fields.size(); i++) PRIVATE(this)->fields[i]->sensor.detach();
  if (PRIVATE(this)->numcalls == 0) PRIVATE(this)->unload();
  PRIVATE(this)->left = TRUE;
  PRIVATE(this)->active = FALSE;
  for (size_t i = 0; i < PRIVATE(this)->fields.size(); i++) {
    SoField * field = PRIVATE(this)->fields[i]->field;
    if (field->isOfType(SoSFNode::getClassTypeId())) static_cast<SoSFNode *>(field)->setValue(NULL);
    else if (field->isOfType(SoMFNode::getClassTypeId())) static_cast<SoMFNode *>(field)->setNum(0);
  }
  this->unref();
}

// Sets a field from the script itself, which does not get an event for it.
void
SoX3DScript::setOwnField(SoField * field, const SoField & value)
{
  SoX3DScriptP::UserField * found = NULL;
  for (size_t i = 0; i < PRIVATE(this)->fields.size(); i++) {
    if (PRIVATE(this)->fields[i]->field == field) found = PRIVATE(this)->fields[i].get();
  }
  const SbBool attached = found && found->sensor.getAttachedField() != NULL;
  // An event can be waiting, which must not get lost.
  const SbBool waiting = attached && found->sensor.isScheduled();
  if (waiting && !found->event) {
    found->event.reset(static_cast<SoField *>(field->getTypeId().createInstance()));
    found->event->copyFrom(*field);
  }
  if (attached) found->sensor.detach();
  field->copyFrom(value);
  if (attached) found->sensor.attach(field);
  if (waiting) found->sensor.schedule();
}

// Doc in parent
SbBool
SoX3DScript::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DScript::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  const SoX3DScript * source = static_cast<const SoX3DScript *>(from);
  PRIVATE(this)->directories = PRIVATE(source)->directories;
  for (int i = 0; i < source->getNumUserFields(); i++) {
    const SoX3DTypeInfo::FieldInfo * field = source->getUserField(i);
    (void) this->addField(field->access, field->type, field->name);
  }
  inherited::copyContents(from, copyconnections);
  if (this->url.getNum() > 0) PRIVATE(this)->sensor.schedule();
}

// Doc in parent
void
SoX3DScript::notify(SoNotList * list)
{
  SoX3DScriptP * pimpl = PRIVATE(this);
  if (pimpl && list->getLastField() == &this->url && !pimpl->left) {
    pimpl->changed = pimpl->loaded;
    pimpl->sensor.schedule();
  }
  inherited::notify(list);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
