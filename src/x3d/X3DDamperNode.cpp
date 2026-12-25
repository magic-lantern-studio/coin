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
  \class SoX3DDamperNode SoX3DDamperNode.h Inventor/X3Dnodes/SoX3DDamperNode.h
  \brief The SoX3DDamperNode class is the base class for the X3D damper nodes.

  \ingroup coin_X3Dnodes

  The value gets nearer to the destination more and more slowly. See ISO/IEC 19775-1, 39.3.2.
*/

/*!
  \var SoSFInt32 SoX3DDamperNode::order
  The number of filters, from 0 to 5. More make the movement smoother, but also later. With 0,
  there is no transition.
*/

/*!
  \var SoSFTime SoX3DDamperNode::tau
  The time in which a filter comes 63% nearer to its destination. With 0, there is no
  transition.
*/

/*!
  \var SoSFFloat SoX3DDamperNode::tolerance
  The transition ends when all filters are this near to their destination. The default value,
  -1, means a thousandth of the size of the transition.
*/

#include <Inventor/X3Dnodes/SoX3DDamperNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DDamperNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDamperNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DDamperNode);
}

/*!
  Constructor.
*/
SoX3DDamperNode::SoX3DDamperNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDamperNode);
  SO_X3D_ADD_FIELDS_X3DDamperNode();
}

/*!
  Destructor.
*/
SoX3DDamperNode::~SoX3DDamperNode()
{
}

#endif // HAVE_X3D
