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
  \class SoX3DShaderNode SoX3DShaderNode.h Inventor/X3Dnodes/SoX3DShaderNode.h
  \brief The SoX3DShaderNode class is the base class for X3D nodes with shaders.

  \ingroup coin_X3Dnodes

  Appearances can have several shaders, as they can be in languages which are not all
  supported. The first one which works is used. If there is none, the shape is drawn as
  if it had no shaders. Coin uses OpenGL, so the only language is GLSL.

  Shaders do not change bounding boxes and picking, also if they move the vertices. See
  ISO/IEC 19775-1, 31.3.2 and annex I.

  The shader is compiled and linked when it is first used for rendering. After that,
  changes of the source code only have an effect after an event for \a activate. The
  values of fields always have.
*/

/*!
  \var SoSFNode SoX3DShaderNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DShaderNode::activate
  Event which has the shader compiled and linked again if it is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DShaderNode::isSelected
  Event which tells whether this is the shader which is used.
*/

/*!
  \var SoSFBool SoX3DShaderNode::isValid
  Event which tells whether the shader has been compiled and linked without errors.
*/

/*!
  \var SoSFString SoX3DShaderNode::language
  The language, which is "GLSL" also if this is empty. Others are not supported.
*/

#include <Inventor/X3Dnodes/SoX3DShaderNode.h>

#include <atomic>
#include <cstring>

#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoGLMultiTextureEnabledElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoNotification.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGLSLProgramP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DShaderNodeP {
public:
  SoX3DShaderNodeP(SoX3DShaderNode * node)
    : status(NOT_LINKED), selected(FALSE), valid(FALSE), reported(FALSE), master(node),
      sensor(sendCB, this), activatesensor(activateCB, this)
  {
    this->activatesensor.setPriority(0);
  }

  // Events can not be sent while the scene is being rendered.
  void set(std::atomic<int> & flag, const SbBool value) {
    if (flag.exchange(value) != value) this->sensor.schedule();
  }
  void attach(void) { this->activatesensor.attach(&this->master->activate); }
  void detach(void) { this->activatesensor.detach(); }

  enum Status { NOT_LINKED, LINKED, FAILED };
  Status status;
  SoX3DGLSLProgram program;
  std::atomic<int> selected, valid;
  SbBool reported;

private:
  static void sendCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    SoX3DShaderNodeP * thisp = static_cast<SoX3DShaderNodeP *>(closure);
    const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
    const SbBool selected = thisp->selected, valid = thisp->valid;
    if (thisp->master->isSelected.getValue() != selected) thisp->master->isSelected = selected;
    if (thisp->master->isValid.getValue() != valid) thisp->master->isValid = valid;
  }
  // The event also has the scene rendered again.
  static void activateCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    SoX3DShaderNodeP * thisp = static_cast<SoX3DShaderNodeP *>(closure);
    if (thisp->master->activate.getValue()) thisp->status = NOT_LINKED;
  }

  SoX3DShaderNode * master;
  SoOneShotSensor sensor;
  SoFieldSensor activatesensor;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DShaderNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DShaderNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DShaderNode);
}

/*!
  Constructor.
*/
SoX3DShaderNode::SoX3DShaderNode(void)
{
  PRIVATE(this) = new SoX3DShaderNodeP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DShaderNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DShaderNode();
  PRIVATE(this)->attach();
}

/*!
  Destructor.
*/
SoX3DShaderNode::~SoX3DShaderNode()
{
  SoX3DShaderNodeP * pimpl = PRIVATE(this);
  PRIVATE(this) = NULL;
  delete pimpl;
}

/*!
  Returns whether shaders in this \a language can be used.
*/
SbBool
SoX3DShaderNode::isLanguageSupported(const char * language)
{
  return !*language || strcmp(language, "GLSL") == 0;
}

/*!
  Adds the source code. Returns \c FALSE if a part is missing.
*/
SbBool
SoX3DShaderNode::getSources(SoX3DShaderSources & COIN_UNUSED_ARG(sources))
{
  return FALSE;
}

/*!
  Adds the fields with values for the variables of the shader.
*/
void
SoX3DShaderNode::getUniforms(std::vector<const SoX3DUserFields *> & COIN_UNUSED_ARG(fields)) const
{
}

// Uses the shader for what is rendered next. Returns FALSE if it does not work.
SbBool
SoX3DShaderNode::use(SoGLRenderAction * action)
{
  SoX3DShaderNodeP * thisp = PRIVATE(this);
  if (thisp->status == SoX3DShaderNodeP::NOT_LINKED) {
    thisp->set(thisp->valid, FALSE);
    if (!SoX3DShaderNode::isLanguageSupported(this->language.getValue().getString())) return FALSE;
    SoX3DShaderSources sources;
    const SbBool complete = this->getSources(sources);
    if (complete && sources.parts.empty()) return FALSE; // there is nothing yet
    thisp->status = SoX3DShaderNodeP::FAILED;
    if (!complete) return FALSE;
    thisp->program.setSources(sources);
    thisp->status = SoX3DShaderNodeP::LINKED;
  }
  if (thisp->status == SoX3DShaderNodeP::FAILED) return FALSE;
  if (!thisp->program.enable(action, this)) {
    thisp->status = SoX3DShaderNodeP::FAILED;
    thisp->set(thisp->valid, FALSE);
    return FALSE;
  }
  thisp->set(thisp->valid, TRUE);

  SoX3DShaderFields fields;
  this->getUniforms(fields);
  thisp->program.setUniforms(action, this, fields);

  // Normals and texture coordinates are only sent if they seem to be needed.
  if (thisp->program.hasVertexPart()) {
    SoState * state = action->getState();
    if (!(SoOverrideElement::getFlags(state) & SoOverrideElement::LIGHT_MODEL)) {
      SoLazyElement::setLightModel(state, SoLazyElement::PHONG);
    }
    if (thisp->program.hasFragmentPart() && !SoGLMultiTextureEnabledElement::get(state, 0)) {
      SoGLMultiTextureEnabledElement::set(state, this, 0, TRUE);
    }
  }
  return TRUE;
}

void
SoX3DShaderNode::setSelected(const SbBool selected)
{
  PRIVATE(this)->set(PRIVATE(this)->selected, selected);
}

// Only once, for shapes which are drawn without any of their shaders.
void
SoX3DShaderNode::reportLanguage(void)
{
  const char * name = this->language.getValue().getString();
  if (PRIVATE(this)->reported || SoX3DShaderNode::isLanguageSupported(name)) return;
  PRIVATE(this)->reported = TRUE;
  SoDebugError::postWarning("SoX3DShaderNode", "Shaders in the language \"%s\" are not supported, only those in GLSL.", name);
}

// Doc in parent
void
SoX3DShaderNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  this->activate.setValue(FALSE);
  this->isSelected.setValue(FALSE);
  this->isValid.setValue(FALSE);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DShaderNode::notify(SoNotList * list)
{
  if (PRIVATE(this) && list->getLastField() == &this->language) PRIVATE(this)->status = SoX3DShaderNodeP::NOT_LINKED;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
