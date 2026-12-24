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

#ifndef COIN_SOX3DUPDATESP_H
#define COIN_SOX3DUPDATESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoField;
class SoNode;
class SoX3DScript;

// Stores values for fields until it is destroyed, and then sends them as one
// cascade. This is done for each call of a function in a script, and also when an
// application asks for it.
class SoX3DUpdates {
public:
  SoX3DUpdates(SoX3DScript * caller = NULL);
  ~SoX3DUpdates();

  static SbBool isActive(void);
  // Returns the value, also if it has not been sent yet.
  static const SoField * getValue(const SoField * field);
  // Whether the node is the script whose function is being called.
  static SbBool isCaller(const SoNode * node);
  // Returns a value which can be changed, or NULL if there is no SoX3DUpdates.
  static SoField * change(SoNode * node, SoField * field, const SoX3DTypeInfo::AccessType access);

private:
  SoX3DUpdates(const SoX3DUpdates &); // not implemented
  SoX3DUpdates & operator=(const SoX3DUpdates &);

  struct Change {
    SoNode * node;
    SoField * field;
    SoX3DTypeInfo::AccessType access;
    std::shared_ptr<SoField> value;
  };
  SoX3DScript * script;
  SoX3DUpdates * previous;
  std::vector<Change> changes;
};

#endif // !COIN_SOX3DUPDATESP_H
