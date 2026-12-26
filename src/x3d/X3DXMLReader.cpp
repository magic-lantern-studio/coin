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
