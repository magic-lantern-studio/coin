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

#ifndef COIN_SOX3DMACROSP_H
#define COIN_SOX3DMACROSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/fields/SoSFVec2f.h>
#include <Inventor/fields/SoSFVec3d.h>
#include <Inventor/fields/SoSFVec3f.h>
#include <Inventor/nodes/SoSubNode.h>
#include "nodes/SoSubNodeP.h"

// X3D nodes keep the default node type. There is deliberately no X3D value
// in SoNode::NodeType, as that enum is part of the existing public API.
#define SO_X3D_NODE_INIT_CLASS(_class_) \
  SO_NODE_INTERNAL_INIT_CLASS(_class_, SO_FROM_COIN_4_0)

#define SO_X3D_NODE_INIT_ABSTRACT_CLASS(_class_) \
  SO_NODE_INTERNAL_INIT_ABSTRACT_CLASS(_class_, SO_FROM_COIN_4_0)

#define SO_X3DNODE_INTERNAL_CONSTRUCTOR(_class_) \
  SO_NODE_INTERNAL_CONSTRUCTOR(_class_)

// The macros below are used by the generated SO_X3D_ADD_FIELDS_*() macros.
// The X3D access types map to Coin field types like this:
//
//   initializeOnly  SoField::NORMAL_FIELD
//   inputOnly       SoField::EVENTIN_FIELD
//   outputOnly      SoField::EVENTOUT_FIELD
//   inputOutput     SoField::EXPOSED_FIELD

// Event fields have no default value in the standard, and Coin does not
// initialize the value of these single value fields.
inline void so_x3d_init_event(SoField &) { }
#define PRIVATE_X3D_INIT_EVENT(_type_, _value_) \
  inline void so_x3d_init_event(_type_ & field) { \
    field.setValue _value_; \
    field.setDefault(TRUE); \
  }
PRIVATE_X3D_INIT_EVENT(SoSFBool, (FALSE))
PRIVATE_X3D_INIT_EVENT(SoSFColor, (0.0f, 0.0f, 0.0f))
PRIVATE_X3D_INIT_EVENT(SoSFFloat, (0.0f))
PRIVATE_X3D_INIT_EVENT(SoSFInt32, (0))
PRIVATE_X3D_INIT_EVENT(SoSFRotation, (SbVec3f(0.0f, 0.0f, 1.0f), 0.0f))
PRIVATE_X3D_INIT_EVENT(SoSFTime, (SbTime::zero()))
PRIVATE_X3D_INIT_EVENT(SoSFVec2f, (0.0f, 0.0f))
PRIVATE_X3D_INIT_EVENT(SoSFVec3d, (0.0, 0.0, 0.0))
PRIVATE_X3D_INIT_EVENT(SoSFVec3f, (0.0f, 0.0f, 0.0f))
#undef PRIVATE_X3D_INIT_EVENT

#define PRIVATE_X3DNODE_ADD_TYPED_FIELD(_field_, _fieldtype_) \
  do { \
    this->_field_.setFieldType(_fieldtype_); \
    SO_NODE_ADD_EMPTY_MFIELD(_field_); \
  } while (0)

#define SO_X3DNODE_ADD_EVENT_IN(_field_) \
  do { \
    PRIVATE_X3DNODE_ADD_TYPED_FIELD(_field_, SoField::EVENTIN_FIELD); \
    so_x3d_init_event(this->_field_); \
  } while (0)

#define SO_X3DNODE_ADD_EVENT_OUT(_field_) \
  do { \
    PRIVATE_X3DNODE_ADD_TYPED_FIELD(_field_, SoField::EVENTOUT_FIELD); \
    so_x3d_init_event(this->_field_); \
  } while (0)

#define SO_X3DNODE_ADD_EMPTY_MFIELD(_field_) \
  PRIVATE_X3DNODE_ADD_TYPED_FIELD(_field_, SoField::NORMAL_FIELD)

#define SO_X3DNODE_ADD_EMPTY_EXPOSED_MFIELD(_field_) \
  PRIVATE_X3DNODE_ADD_TYPED_FIELD(_field_, SoField::EXPOSED_FIELD)

#define SO_X3DNODE_ADD_FIELD(_field_, _defaultval_) \
  SO_NODE_ADD_FIELD(_field_, _defaultval_)

#define SO_X3DNODE_ADD_EXPOSED_FIELD(_field_, _defaultval_) \
  do { \
    this->_field_.setFieldType(SoField::EXPOSED_FIELD); \
    SO_NODE_ADD_FIELD(_field_, _defaultval_); \
  } while (0)

#define SO_X3DNODE_SET_MFIELD_DEFAULT(_field_, _num_, _values_) \
  do { \
    this->_field_.setValues(0, _num_, _values_); \
    this->_field_.setDefault(TRUE); \
  } while (0)

#include "x3d/generated/SoX3DNodeFieldsP.h"

#endif // !COIN_SOX3DMACROSP_H
