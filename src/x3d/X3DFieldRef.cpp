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
  \class SoX3DFieldRef SoX3DFieldRef.h Inventor/X3Dnodes/SoX3DFieldRef.h
  \brief The SoX3DFieldRef class is a field of a node, as scripts and applications see it.

  \ingroup coin_X3Dnodes

  It is found with SoX3DExecutionContext::getField(), and also works for instances of
  prototypes. What is set is sent like the events of a script: each field gets one
  event, and those between SoX3DBrowser::beginUpdate() and SoX3DBrowser::endUpdate()
  have the same time.

  To be informed about changes, attach an SoFieldSensor to getField(). The object can
  exist longer than the node, but is not valid then.
*/

#include <Inventor/X3Dnodes/SoX3DFieldRef.h>

#include <memory>
#include <string>
#include <vector>

#include <Inventor/SbName.h>
#include <Inventor/fields/SoField.h>
#include <Inventor/nodes/SoNode.h>

#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DFieldRefP.h"
#include "x3d/SoX3DUpdatesP.h"

#define PRIVATE(obj) ((obj)->pimpl)

// All fields of nodes which are this one. There can be several in an instance of a
// prototype, or none.
std::vector<SoX3DInterface::Target>
SoX3DFieldRefP::getTargets(void) const
{
  std::vector<SoX3DInterface::Target> targets;
  SoNode * owner = this->node ? this->node->get() : NULL;
  if (!owner) return targets;
  if (this->links) {
    const std::map<std::string, SoX3DInterface::Field>::const_iterator it = this->links->fields.find(this->name);
    if (it != this->links->fields.end()) targets = it->second.targets;
  }
  else {
    const SoX3DInterface::Target target = { owner, this->name };
    targets.push_back(target);
  }
  return targets;
}

SoField *
SoX3DFieldRefP::getUnused(void) const
{
  if (!this->links || !this->node || !this->node->get()) return NULL;
  const std::map<std::string, SoX3DInterface::Field>::const_iterator it = this->links->fields.find(this->name);
  return it == this->links->fields.end() ? NULL : it->second.value.get();
}

/*!
  Constructor. The object is not valid.
*/
SoX3DFieldRef::SoX3DFieldRef(void)
{
  PRIVATE(this) = new SoX3DFieldRefP;
}

/*!
  Copy constructor.
*/
SoX3DFieldRef::SoX3DFieldRef(const SoX3DFieldRef & other)
{
  PRIVATE(this) = new SoX3DFieldRefP(*PRIVATE(&other));
}

/*!
  Destructor.
*/
SoX3DFieldRef::~SoX3DFieldRef()
{
  delete PRIVATE(this);
}

/*!
  Assignment operator.
*/
SoX3DFieldRef &
SoX3DFieldRef::operator=(const SoX3DFieldRef & other)
{
  *PRIVATE(this) = *PRIVATE(&other);
  return *this;
}

/*!
  Returns whether this is a field of a node which exists.
*/
SbBool
SoX3DFieldRef::isValid(void) const
{
  return this->getNode() != NULL;
}

/*!
  Returns the node, or \c NULL if this is not valid.
*/
SoNode *
SoX3DFieldRef::getNode(void) const
{
  return PRIVATE(this)->node ? PRIVATE(this)->node->get() : NULL;
}

/*!
  Returns the name, such as "translation".
*/
SbString
SoX3DFieldRef::getName(void) const
{
  return PRIVATE(this)->name.c_str();
}

/*!
  Returns the name of the type, such as "SFVec3f".
*/
SbString
SoX3DFieldRef::getType(void) const
{
  return PRIVATE(this)->type.c_str();
}

/*!
  Returns the access type.
*/
SoX3DTypeInfo::AccessType
SoX3DFieldRef::getAccessType(void) const
{
  return PRIVATE(this)->access;
}

/*!
  Returns whether there is a value.
*/
SbBool
SoX3DFieldRef::isReadable(void) const
{
  return this->getValue() != NULL;
}

/*!
  Returns whether the value can be set. This is also possible for fields which are
  \c INITIALIZE_ONLY, as Coin does not need to know when a node is complete. Those
  which are \c OUTPUT_ONLY can only be set by the script they are in.
*/
SbBool
SoX3DFieldRef::isWritable(void) const
{
  if (!this->isValid()) return FALSE;
  return PRIVATE(this)->access != SoX3DTypeInfo::OUTPUT_ONLY || SoX3DUpdates::isCaller(this->getNode());
}

/*!
  Returns the field, or \c NULL if there is none. If there are several in an
  instance of a prototype, this is the first.
*/
SoField *
SoX3DFieldRef::getField(void) const
{
  const std::vector<SoX3DInterface::Target> targets = PRIVATE(this)->getTargets();
  return targets.empty() ? PRIVATE(this)->getUnused() : targets[0].node->getField(targets[0].field.c_str());
}

/*!
  Returns the current value, or \c NULL if there is none because the field is only
  for events the node gets. It includes what has not been sent yet, and is only
  valid until something changes.
*/
const SoField *
SoX3DFieldRef::getValue(void) const
{
  if (PRIVATE(this)->access == SoX3DTypeInfo::INPUT_ONLY) return NULL;
  const SoField * field = this->getField();
  return field ? SoX3DUpdates::getValue(field) : NULL;
}

/*!
  Sets the value. Returns \c FALSE if this is not possible, or \a value does not have
  the type of the field.
*/
SbBool
SoX3DFieldRef::setValue(const SoField & value) const
{
  if (!this->isWritable()) return FALSE;
  return PRIVATE(this)->setValue(value);
}

SbBool
SoX3DFieldRefP::setValue(const SoField & value) const
{
  if (!SoX3DUpdates::isActive()) {
    const SoX3DUpdates updates;
    return this->setValue(value);
  }
  const std::vector<SoX3DInterface::Target> targets = this->getTargets();
  SoField * unused = this->getUnused();
  if (unused) {
    if (unused->getTypeId() != value.getTypeId()) return FALSE;
    SoX3DUpdates::change(this->node->get(), unused, this->access)->copyFrom(value);
  }
  for (size_t i = 0; i < targets.size(); i++) {
    SoField * field = targets[i].node->getField(targets[i].field.c_str());
    if (!field || field->getTypeId() != value.getTypeId()) return FALSE;
    SoX3DUpdates::change(targets[i].node, field, this->access)->copyFrom(value);
  }
  return TRUE;
}

/*!
  Returns the value for changing parts of it, or \c NULL if this is not possible. It
  is only possible in a function of an SoX3DScriptEngine, or between
  SoX3DBrowser::beginUpdate() and SoX3DBrowser::endUpdate(), and is sent after that.
*/
SoField *
SoX3DFieldRef::change(void) const
{
  const std::vector<SoX3DInterface::Target> targets = PRIVATE(this)->getTargets();
  // The others would need a copy each time.
  SoField * unused = PRIVATE(this)->getUnused();
  if (targets.size() + (unused ? 1 : 0) != 1) return NULL;
  if (!this->isWritable()) return NULL;
  SoField * field = this->getField();
  return field ? SoX3DUpdates::change(this->getNode(), field, PRIVATE(this)->access) : NULL;
}

#undef PRIVATE

#endif // HAVE_X3D
