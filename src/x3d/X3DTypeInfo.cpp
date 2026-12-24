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
  \class SoX3DTypeInfo SoX3DTypeInfo.h Inventor/X3Dnodes/SoX3DTypeInfo.h
  \brief The SoX3DTypeInfo class answers questions about the X3D 3.3 types.

  \ingroup coin_X3Dnodes

  X3D node types can inherit several abstract types, which Coin's type system
  can not express. This class holds that information for all X3D 3.3 nodes,
  also those Coin has no class for, together with the component, support
  level and fields of each node:

  \code
  if (SoX3DTypeInfo::conformsTo(node->getTypeId(), "X3DUrlObject")) { ... }
  \endcode

  The names are those used in X3D: "Box" is the node implemented by SoX3DBox.
*/

/*!
  \var int SoX3DTypeInfo::FieldInfo::level
  The support level needed for full use of the field, if that is stated for
  the field itself. Otherwise 0.
*/

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

#include <cassert>
#include <cstring>

#include <Inventor/SbName.h>
#include <Inventor/SoType.h>

#include "x3d/generated/X3DTypeInfoData.icc"

/*!
  Returns the field called \a name, or \c NULL if the node has no such field.
*/
const SoX3DTypeInfo::FieldInfo *
SoX3DTypeInfo::NodeInfo::findField(const char * name) const
{
  for (int i = 0; i < this->numfields; i++) {
    if (strcmp(this->fields[i].name, name) == 0) return &this->fields[i];
  }
  return NULL;
}

/*!
  Returns \c TRUE if \a x3dtype is the name of this node type, or of an
  abstract type it is derived from.
*/
SbBool
SoX3DTypeInfo::NodeInfo::conformsTo(const char * x3dtype) const
{
  if (strcmp(this->name, x3dtype) == 0) return TRUE;
  for (const char * const * type = this->abstracttypes; *type; type++) {
    if (strcmp(*type, x3dtype) == 0) return TRUE;
  }
  return FALSE;
}

/*!
  Returns the number of X3D node types.
*/
int
SoX3DTypeInfo::getNumNodes(void)
{
  return x3d_num_nodes;
}

/*!
  Returns node type number \a index, in alphabetical order.
*/
const SoX3DTypeInfo::NodeInfo *
SoX3DTypeInfo::getNode(int index)
{
  assert(index >= 0 && index < x3d_num_nodes);
  return &x3d_nodes[index];
}

/*!
  Returns the X3D node type called \a x3dname, or \c NULL if there is none.
*/
const SoX3DTypeInfo::NodeInfo *
SoX3DTypeInfo::find(const char * x3dname)
{
  int low = 0, high = x3d_num_nodes - 1;
  while (low <= high) {
    const int mid = (low + high) / 2;
    const int order = strcmp(x3dname, x3d_nodes[mid].name);
    if (order == 0) return &x3d_nodes[mid];
    if (order < 0) high = mid - 1;
    else low = mid + 1;
  }
  return NULL;
}

/*!
  Returns the X3D node type implemented by \a type, or by the closest of its
  parent types. Returns \c NULL if \a type is not an X3D node.
*/
const SoX3DTypeInfo::NodeInfo *
SoX3DTypeInfo::find(const SoType & type)
{
  for (SoType t = type; t != SoType::badType(); t = t.getParent()) {
    const SbName name = t.getName();
    if (strncmp(name.getString(), "X3D", 3) == 0) {
      const NodeInfo * info = SoX3DTypeInfo::find(name.getString() + 3);
      if (info) return info;
    }
  }
  return NULL;
}

/*!
  Returns \c TRUE if \a type is an X3D node which is, or is derived from, the
  X3D type called \a x3dtype.
*/
SbBool
SoX3DTypeInfo::conformsTo(const SoType & type, const char * x3dtype)
{
  const NodeInfo * info = SoX3DTypeInfo::find(type);
  return info && info->conformsTo(x3dtype);
}

#endif // HAVE_X3D
