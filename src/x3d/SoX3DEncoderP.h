#ifndef COIN_SOX3DENCODERP_H
#define COIN_SOX3DENCODERP_H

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

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoOutput;
class SoX3DFieldValue;

// Writes the parts of a scene in one of the encodings. They must come in the order
// of these functions, which is valid in all of them.
class SoX3DEncoder {
public:
  struct Unit {
    std::string category, name;
    double factor;
  };
  struct Header {
    std::string version, profile;
    std::vector<std::pair<std::string, int> > components;
    std::vector<Unit> units;
    std::vector<std::pair<std::string, std::string> > meta;
  };
  struct Node {
    Node(void) : instance(FALSE) { }
    std::string type;      // or the name of the prototype
    SbBool instance;
    std::string name;      // can be empty
    std::string container; // the field it is in, if that is not clear from the type
  };
  struct Declaration {
    SoX3DTypeInfo::AccessType access;
    std::string type, name;
  };
  struct Connection {
    std::string field, prototypefield;
    SbBool declared; // it has been given to declare() already
  };

  virtual ~SoX3DEncoder() { }

  virtual void begin(const Header & header) = 0;
  virtual void end(void) = 0;

  // The interface is made with the functions for declarations.
  virtual void beginPrototype(const std::string & name) = 0;
  virtual void beginBody(void) = 0;
  virtual void endPrototype(void) = 0;
  virtual void beginExternalPrototype(const std::string & name, const std::vector<std::string> & urls) = 0;
  virtual void endExternalPrototype(void) = 0;

  virtual void beginNode(const Node & node) = 0;
  virtual void value(const std::string & field, const SoX3DFieldValue & value) = 0;
  // The value can be NULL, and the field of the prototype empty.
  virtual void declare(const Declaration & field, const SoX3DFieldValue * value, const std::string & prototypefield) = 0;
  // This is ended with endNodes(), after the nodes.
  virtual void beginDeclaredNodes(const Declaration & field) = 0;
  virtual void connect(const std::vector<Connection> & connections) = 0;
  // The nodes for a field, in the same way.
  virtual void beginNodes(const std::string & field, const SbBool multiple) = 0;
  virtual void endNodes(void) = 0;
  virtual void endNode(void) = 0;
  virtual void useNode(const Node & node) = 0;

  virtual void import(const std::string & inlinename, const std::string & exported, const std::string & name) = 0;
  virtual void route(const std::string & fromnode, const std::string & fromfield,
                     const std::string & tonode, const std::string & tofield) = 0;
  virtual void exportNode(const std::string & name, const std::string & exported) = 0;

  // Returns the name without characters which can not be in one, and not as a keyword.
  static std::string getValidName(const std::string & name);
  static const char * getAccess(const SoX3DTypeInfo::AccessType access);
};

// Gets the text or bytes of a file. The SoOutput does not write its own header then.
class SoX3DSink {
public:
  SoX3DSink(SoOutput * output);
  ~SoX3DSink();
  void write(const std::string & bytes);
private:
  SoOutput * output;
  std::string buffer;
};

// Where the elements of the XML encoding go, which can be text or binary.
class SoX3DInfoset {
public:
  virtual ~SoX3DInfoset() { }
  virtual void begin(const std::string & version) = 0;
  virtual void beginElement(const char * name) = 0;
  // After the start of an element.
  virtual void attribute(const char * name, const std::string & value) = 0;
  virtual void attribute(const char * name, const SoX3DFieldValue & value) = 0;
  // The last thing in an element.
  virtual void text(const std::string & text) = 0;
  virtual void endElement(void) = 0;
  virtual void end(void) = 0;
  // Whether text() can have it without a change.
  virtual SbBool canHaveText(const std::string & text) const = 0;
};

std::unique_ptr<SoX3DEncoder> so_x3d_create_classic_encoder(SoX3DSink & sink);
std::unique_ptr<SoX3DEncoder> so_x3d_create_element_encoder(std::unique_ptr<SoX3DInfoset> infoset);
std::unique_ptr<SoX3DInfoset> so_x3d_create_xml_infoset(SoX3DSink & sink);
std::unique_ptr<SoX3DInfoset> so_x3d_create_binary_infoset(SoX3DSink & sink);

#endif // !COIN_SOX3DENCODERP_H
