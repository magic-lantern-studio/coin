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

#include "x3d/SoX3DReadersP.h"

#ifdef HAVE_EXPAT
#include <expat.h>
#else // !HAVE_EXPAT
#define XML_STATIC 1
#include "../xml/expat/expat.h"
#endif // !HAVE_EXPAT

#include "coindefs.h"
#include "x3d/SoX3DElementReaderP.h"
#include "x3d/SoX3DSceneBuilderP.h"

// Reads the XML encoding, see ISO/IEC 19776-1. This uses Expat and not the
// cc_xml_doc functions, as those do not tell the line of an element, and would
// have all of the file in memory once more.
class SoX3DXMLReader {
public:
  SoX3DXMLReader(SoX3DSceneBuilder & scenebuilder);
  ~SoX3DXMLReader() { XML_ParserFree(this->parser); }

  SbBool read(const std::string & text);

private:
  static void XMLCALL startCB(void * closure, const XML_Char * name, const XML_Char ** attributes) {
    SoX3DXMLReader * thisp = static_cast<SoX3DXMLReader *>(closure);
    thisp->elements.start(thisp->getLine(), name, attributes);
    thisp->stopIfFailed();
  }
  static void XMLCALL endCB(void * closure, const XML_Char * COIN_UNUSED_ARG(name)) {
    SoX3DXMLReader * thisp = static_cast<SoX3DXMLReader *>(closure);
    thisp->elements.finish(thisp->getLine());
    thisp->stopIfFailed();
  }
  static void XMLCALL textCB(void * closure, const XML_Char * text, int length) {
    static_cast<SoX3DXMLReader *>(closure)->elements.text(text, length);
  }
  static void XMLCALL sectionCB(void * closure) {
    static_cast<SoX3DXMLReader *>(closure)->elements.startSection();
  }
  static void XMLCALL entityCB(void * closure, const XML_Char * name, int isparameter,
                               const XML_Char * value, int length, const XML_Char * base,
                               const XML_Char * systemid, const XML_Char * publicid,
                               const XML_Char * notation);

  int getLine(void) const { return int(XML_GetCurrentLineNumber(this->parser)); }
  void stopIfFailed(void) {
    if (this->failed || this->elements.hasFailed()) XML_StopParser(this->parser, XML_FALSE);
  }

  XML_Parser parser;
  SoX3DSceneBuilder & builder;
  SoX3DElementReader elements;
  SbBool failed;
};

SoX3DXMLReader::SoX3DXMLReader(SoX3DSceneBuilder & scenebuilder)
  : parser(XML_ParserCreate(NULL)), builder(scenebuilder), elements(scenebuilder), failed(FALSE)
{
  XML_SetUserData(this->parser, this);
  XML_SetElementHandler(this->parser, startCB, endCB);
  XML_SetCharacterDataHandler(this->parser, textCB);
  XML_SetStartCdataSectionHandler(this->parser, sectionCB);
  XML_SetEntityDeclHandler(this->parser, entityCB);
}

SbBool
SoX3DXMLReader::read(const std::string & text)
{
  // Expat starts at the beginning again if a value does not end in a block. The blocks get
  // larger, so that the time for a long value is in proportion to its length.
  const size_t MAXBLOCKSIZE = 1 << 28; // the size is an int in Expat
  size_t blocksize = 1 << 20;
  size_t pos = 0;
  do {
    const size_t length = SbMin(blocksize, text.length() - pos);
    blocksize = SbMin(blocksize * 2, MAXBLOCKSIZE);
    const SbBool last = pos + length == text.length();
    if (XML_Parse(this->parser, text.data() + pos, int(length), last) != XML_STATUS_OK) {
      if (!this->failed && !this->elements.hasFailed()) {
        this->builder.error(this->getLine(), "XML error: %s.",
                            XML_ErrorString(XML_GetErrorCode(this->parser)));
      }
      return FALSE;
    }
    pos += length;
  } while (pos < text.length());
  this->elements.end();
  return TRUE;
}

// Entities can be used to make a small file very large. They are not needed for
// X3D. Those which are only used in the document type are never expanded.
void XMLCALL
SoX3DXMLReader::entityCB(void * closure, const XML_Char * name, int isparameter,
                         const XML_Char * COIN_UNUSED_ARG(value), int COIN_UNUSED_ARG(length),
                         const XML_Char * COIN_UNUSED_ARG(base), const XML_Char * COIN_UNUSED_ARG(systemid),
                         const XML_Char * COIN_UNUSED_ARG(publicid), const XML_Char * COIN_UNUSED_ARG(notation))
{
  SoX3DXMLReader * thisp = static_cast<SoX3DXMLReader *>(closure);
  if (isparameter || thisp->failed) return;
  thisp->builder.error(thisp->getLine(), "The entity \"%s\" is declared, which is not supported.", name);
  thisp->failed = TRUE;
  thisp->stopIfFailed();
}

SbBool
so_x3d_read_xml(const std::string & text, SoX3DSceneBuilder & builder)
{
  builder.setEncoding("XML");
  SoX3DXMLReader reader(builder);
  return reader.read(text);
}

#endif // HAVE_X3D
