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
