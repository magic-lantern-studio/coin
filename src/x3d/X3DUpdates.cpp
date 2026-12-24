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

#include "x3d/SoX3DUpdatesP.h"

#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoField.h>

#include "x3d/SoX3DEventsP.h"

static SoX3DUpdates * current = NULL;

SoX3DUpdates::SoX3DUpdates(SoX3DScript * caller)
  : script(caller), previous(current)
{
  current = this;
}

SoX3DUpdates::~SoX3DUpdates()
{
  current = this->previous;
  if (this->changes.empty()) return;
  {
    const SoX3DEvents::Scope scope(SoX3DEvents::getTime());
    for (size_t i = 0; i < this->changes.size(); i++) {
      const Change & change = this->changes[i];
      const SbBool own = this->script && change.node == this->script;
      if (own) {
        // An output can only send one event in a cascade.
        if (change.access != SoX3DTypeInfo::INITIALIZE_ONLY && !SoX3DEvents::canSend(change.field)) continue;
        this->script->setOwnField(change.field, *change.value);
        continue;
      }
      if (!SoX3DEvents::canSet(change.field)) {
        SoDebugError::postWarning("SoX3DScript", "A field of an %s is set again and again by the event this causes.",
                                  change.node->getTypeId().getName().getString());
        continue;
      }
      change.field->copyFrom(*change.value);
    }
  }
  for (size_t i = 0; i < this->changes.size(); i++) this->changes[i].node->unref();
}

SbBool
SoX3DUpdates::isActive(void)
{
  return current != NULL;
}

const SoField *
SoX3DUpdates::getValue(const SoField * field)
{
  for (const SoX3DUpdates * updates = current; updates; updates = updates->previous) {
    for (size_t i = updates->changes.size(); i > 0; i--) {
      if (updates->changes[i - 1].field == field) return updates->changes[i - 1].value.get();
    }
  }
  return field;
}

SbBool
SoX3DUpdates::isCaller(const SoNode * node)
{
  return current && current->script && current->script == node;
}

SoField *
SoX3DUpdates::change(SoNode * node, SoField * field, const SoX3DTypeInfo::AccessType access)
{
  if (!current) return NULL;
  for (size_t i = current->changes.size(); i > 0; i--) {
    if (current->changes[i - 1].field == field) return current->changes[i - 1].value.get();
  }
  const SoField * old = SoX3DUpdates::getValue(field);
  Change change;
  change.node = node;
  change.field = field;
  change.access = access;
  change.value.reset(static_cast<SoField *>(field->getTypeId().createInstance()));
  change.value->copyFrom(*old);
  node->ref();
  current->changes.push_back(change);
  return change.value.get();
}

#endif // HAVE_X3D
