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

/*!
  \class SoX3DWriteAction SoX3DWriteAction.h Inventor/X3Dnodes/SoX3DWriteAction.h
  \brief The SoX3DWriteAction class writes X3D files.

  \ingroup coin_X3Dnodes

  The nodes must be X3D nodes. Others, such as those of Open Inventor or VRML97, are
  left out with a warning, but SoToX3DAction can convert them.

  \code
  SoOutput out;
  if (out.openFile("scene.x3d")) {
    SoX3DWriteAction action(&out);
    action.setEncoding(SoX3DWriteAction::XML);
    action.apply(scene);
    out.closeFile();
  }
  \endcode

  If it is applied to an SoX3DScene, the file has all of it: also the information in
  its header, the names of nodes, routes, prototypes, and what is imported and
  exported. If it is applied to another node, the file has that as its only root node,
  with the names it has in the scene it is in. For a path this is the last node.

  Fields are only written if they do not have their default values. Fields which are
  connected with SoField::connectFrom() get a route, if both of them are written and
  can have one.

  Instances of prototypes are written as such, with the current values of their fields.
  Other changes to the nodes an instance is made of are not written. Files which are
  used by the scene are not changed, so relative URLs are only right if the file is
  written to the same directory as the original.

  The output is always one of the encodings of X3D, so SoOutput::setBinary() and
  SoOutput::setHeaderString() have no effect. It can be compressed with
  SoOutput::setCompression().
*/

/*!
  \enum SoX3DWriteAction::Encoding
  The encodings of X3D.

  \var SoX3DWriteAction::Encoding SoX3DWriteAction::CLASSIC
  The Classic VRML encoding, ISO/IEC 19776-2, for files with the suffix .x3dv.

  \var SoX3DWriteAction::Encoding SoX3DWriteAction::XML
  The XML encoding, ISO/IEC 19776-1, for files with the suffix .x3d. This is the default.

  \var SoX3DWriteAction::Encoding SoX3DWriteAction::BINARY
  The compressed binary encoding, ISO/IEC 19776-3, for files with the suffix .x3db.
  Numbers are not rounded.
*/

#include <Inventor/X3Dnodes/SoX3DWriteAction.h>

#include <vector>

#include <Inventor/SoOutput.h>
#include <Inventor/SoPath.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/lists/SoPathList.h>

#include "actions/SoSubActionP.h"
#include "tidbitsp.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DEncoderP.h"
#include "x3d/SoX3DSceneWriterP.h"

class SoX3DWriteActionP {
public:
  void write(const std::vector<SoNode *> & nodes);

  SoOutput * output;
  SbBool ownoutput;
  SoX3DWriteAction::Encoding encoding;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_ACTION_SOURCE(SoX3DWriteAction);

/*!
  \copydetails SoAction::initClass(void)
*/
void
SoX3DWriteAction::initClass(void)
{
  SO_ACTION_INTERNAL_INIT_CLASS(SoX3DWriteAction, SoAction);
}

/*!
  Constructor. The output is a new SoOutput, which writes to the standard output.
*/
SoX3DWriteAction::SoX3DWriteAction(void)
{
  SO_ACTION_CONSTRUCTOR(SoX3DWriteAction);
  PRIVATE(this) = new SoX3DWriteActionP;
  PRIVATE(this)->output = new SoOutput;
  PRIVATE(this)->ownoutput = TRUE;
  PRIVATE(this)->encoding = XML;
}

/*!
  Constructor. The \a output must exist as long as the action.
*/
SoX3DWriteAction::SoX3DWriteAction(SoOutput * output)
{
  SO_ACTION_CONSTRUCTOR(SoX3DWriteAction);
  PRIVATE(this) = new SoX3DWriteActionP;
  PRIVATE(this)->output = output;
  PRIVATE(this)->ownoutput = FALSE;
  PRIVATE(this)->encoding = XML;
}

/*!
  Destructor.
*/
SoX3DWriteAction::~SoX3DWriteAction()
{
  if (PRIVATE(this)->ownoutput) delete PRIVATE(this)->output;
  delete PRIVATE(this);
}

/*!
  Returns the object the file is written with.
*/
SoOutput *
SoX3DWriteAction::getOutput(void) const
{
  return PRIVATE(this)->output;
}

/*!
  Sets the encoding of the file.
*/
void
SoX3DWriteAction::setEncoding(const Encoding encoding)
{
  PRIVATE(this)->encoding = encoding;
}

/*!
  Returns the encoding of the file.
*/
SoX3DWriteAction::Encoding
SoX3DWriteAction::getEncoding(void) const
{
  return PRIVATE(this)->encoding;
}

// Doc in parent
void
SoX3DWriteAction::apply(SoNode * node)
{
  inherited::apply(node);
}

// Doc in parent
void
SoX3DWriteAction::apply(SoPath * path)
{
  inherited::apply(path);
}

/*!
  Writes the last nodes of all \a paths to one file, as its root nodes.
*/
void
SoX3DWriteAction::apply(const SoPathList & paths, SbBool)
{
  std::vector<SoNode *> nodes;
  for (int i = 0; i < paths.getLength(); i++) nodes.push_back(paths[i]->fullPath().getTail());
  if (!nodes.empty()) PRIVATE(this)->write(nodes);
}

// Doc in parent
void
SoX3DWriteAction::beginTraversal(SoNode * node)
{
  // The nodes are not traversed, as that is not the order they have in a file.
  if (this->getWhatAppliedTo() == PATH) node = this->getPathAppliedTo()->fullPath().getTail();
  PRIVATE(this)->write(std::vector<SoNode *>(1, node));
}

void
SoX3DWriteActionP::write(const std::vector<SoNode *> & nodes)
{
  SoX3DScene * scene = NULL;
  for (size_t i = 0; i < nodes.size() && !scene; i++) {
    (void) SoX3DContext::findAbove(nodes[i], [&](const SoBase * base) -> SbBool {
        if (!base->isOfType(SoX3DScene::getClassTypeId())) return FALSE;
        scene = const_cast<SoX3DScene *>(static_cast<const SoX3DScene *>(base));
        return TRUE;
      });
  }

  cc_string locale;
  const SbBool changed = coin_locale_set_portable(&locale);
  {
    SoX3DSink sink(this->output);
    std::unique_ptr<SoX3DEncoder> encoder;
    if (this->encoding == SoX3DWriteAction::CLASSIC) encoder = so_x3d_create_classic_encoder(sink);
    else if (this->encoding == SoX3DWriteAction::XML) encoder = so_x3d_create_element_encoder(so_x3d_create_xml_infoset(sink));
    else encoder = so_x3d_create_element_encoder(so_x3d_create_binary_infoset(sink));
    SoX3DSceneWriter(*encoder).write(nodes, scene);
  }
  if (changed) coin_locale_reset(&locale);
}

#undef PRIVATE

#endif // HAVE_X3D
