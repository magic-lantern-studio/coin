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

#ifndef COIN_SOX3DBINDABLENODE_H
#define COIN_SOX3DBINDABLENODE_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFTime.h>

class SbTime;
class SoFieldSensor;
class SoSensor;
class SoX3DBindingStack;

class COIN_DLL_API SoX3DBindableNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DBindableNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFTime bindTime;
  SoSFBool isBound;
  SoSFBool set_bind;

  SbBool isInScene(void) const;

protected:
  SoX3DBindableNode(void);
  virtual ~SoX3DBindableNode();

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static void setBindCB(void * closure, SoSensor * sensor);
  void setBound(const SbBool on, const SbTime & now);

  SoFieldSensor * bindsensor;
  SoX3DBindingStack * stack;
  SbBool created; // with a service of the browser
  friend class SoX3DBindingStack;
  friend class SoX3DSceneP;
};

#endif // !COIN_SOX3DBINDABLENODE_H
