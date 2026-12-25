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

#include "x3d/SoX3DEncoderP.h"

#include <cstring>

#include "x3d/SoX3DFieldValueP.h"
#include "x3d/SoX3DShaderSourceP.h"

// Writes the elements of the XML encoding, see ISO/IEC 19776-1. The binary encoding
// has the same ones.
class SoX3DElementEncoder : public SoX3DEncoder {
public:
  SoX3DElementEncoder(std::unique_ptr<SoX3DInfoset> destination) : infoset(std::move(destination)) { }

  void begin(const Header & header) override;
  void end(void) override;
  void beginPrototype(const std::string & name) override;
  void beginBody(void) override;
  void endPrototype(void) override;
  void beginExternalPrototype(const std::string & name, const std::vector<std::string> & urls) override;
  void endExternalPrototype(void) override { this->infoset->endElement(); }
  void beginNode(const Node & node) override;
  void value(const std::string & field, const SoX3DFieldValue & value) override;
  void declare(const Declaration & field, const SoX3DFieldValue * value, const std::string & prototypefield) override;
  void beginDeclaredNodes(const Declaration & field) override;
  void connect(const std::vector<Connection> & connections) override;
  void beginNodes(const std::string & field, const SbBool multiple) override;
  void endNodes(void) override;
  void endNode(void) override;
  void useNode(const Node & node) override;
  void import(const std::string & inlinename, const std::string & exported, const std::string & name) override;
  void route(const std::string & fromnode, const std::string & fromfield,
             const std::string & tonode, const std::string & tofield) override;
  void exportNode(const std::string & name, const std::string & exported) override;

private:
  struct Open {
    SbBool instance, script, shader;
    std::string code;
  };
  void startNode(const Node & node);
  void startField(const Declaration & field);

  std::unique_ptr<SoX3DInfoset> infoset;
  std::vector<Open> nodes;
  std::vector<SbBool> elements; // whether the nodes for a field are in an element
};

void
SoX3DElementEncoder::begin(const Header & header)
{
  SoX3DInfoset & out = *this->infoset;
  out.begin(header.version);
  out.beginElement("X3D");
  out.attribute("profile", header.profile);
  out.attribute("version", header.version);
  if (!header.components.empty() || !header.units.empty() || !header.meta.empty()) {
    out.beginElement("head");
    for (size_t i = 0; i < header.components.size(); i++) {
      out.beginElement("component");
      out.attribute("name", header.components[i].first);
      out.attribute("level", std::to_string(header.components[i].second));
      out.endElement();
    }
    for (size_t i = 0; i < header.units.size(); i++) {
      out.beginElement("unit");
      out.attribute("category", header.units[i].category);
      out.attribute("name", header.units[i].name);
      out.attribute("conversionFactor", SoX3DFieldValue::toText(header.units[i].factor, FALSE));
      out.endElement();
    }
    for (size_t i = 0; i < header.meta.size(); i++) {
      out.beginElement("meta");
      out.attribute("name", header.meta[i].first);
      out.attribute("content", header.meta[i].second);
      out.endElement();
    }
    out.endElement();
  }
  out.beginElement("Scene");
}

void
SoX3DElementEncoder::end(void)
{
  this->infoset->endElement();
  this->infoset->endElement();
  this->infoset->end();
}

void
SoX3DElementEncoder::beginPrototype(const std::string & name)
{
  this->infoset->beginElement("ProtoDeclare");
  this->infoset->attribute("name", name);
  this->infoset->beginElement("ProtoInterface");
}

void
SoX3DElementEncoder::beginBody(void)
{
  this->infoset->endElement();
  this->infoset->beginElement("ProtoBody");
}

void
SoX3DElementEncoder::endPrototype(void)
{
  this->infoset->endElement();
  this->infoset->endElement();
}

void
SoX3DElementEncoder::beginExternalPrototype(const std::string & name, const std::vector<std::string> & urls)
{
  this->infoset->beginElement("ExternProtoDeclare");
  this->infoset->attribute("name", name);
  this->infoset->attribute("url", SoX3DFieldValue(urls));
}

void
SoX3DElementEncoder::startNode(const Node & node)
{
  this->infoset->beginElement(node.instance ? "ProtoInstance" : node.type.c_str());
  if (node.instance) this->infoset->attribute("name", node.type);
}

void
SoX3DElementEncoder::beginNode(const Node & node)
{
  this->startNode(node);
  if (!node.name.empty()) this->infoset->attribute("DEF", node.name);
  if (!node.container.empty()) this->infoset->attribute("containerField", node.container);
  const Open open = { node.instance, !node.instance && node.type == "Script",
    !node.instance && (node.type == "ShaderPart" || node.type == "ShaderProgram"), std::string() };
  this->nodes.push_back(open);
}

void
SoX3DElementEncoder::endNode(void)
{
  if (!this->nodes.back().code.empty()) this->infoset->text(this->nodes.back().code);
  this->nodes.pop_back();
  this->infoset->endElement();
}

void
SoX3DElementEncoder::useNode(const Node & node)
{
  this->startNode(node);
  this->infoset->attribute("USE", node.name);
  if (!node.container.empty()) this->infoset->attribute("containerField", node.container);
  this->infoset->endElement();
}

void
SoX3DElementEncoder::value(const std::string & field, const SoX3DFieldValue & value)
{
  Open & node = this->nodes.back();
  if (node.instance) {
    this->infoset->beginElement("fieldValue");
    this->infoset->attribute("name", field);
    this->infoset->attribute("value", value);
    this->infoset->endElement();
    return;
  }
  // The code of a script is easier to read as text.
  if (node.script && field == "url" && !value.strings.empty()) {
    static const char * const schemes[] = { "ecmascript:", "javascript:", "vrmlscript:" };
    const std::string & last = value.strings.back();
    for (int i = 0; i < 3; i++) {
      if (last.compare(0, strlen(schemes[i]), schemes[i]) != 0 || !this->infoset->canHaveText(last)) continue;
      node.code = last;
      const std::vector<std::string> others(value.strings.begin(), value.strings.end() - 1);
      if (!others.empty()) this->infoset->attribute("url", SoX3DFieldValue(others));
      return;
    }
  }
  // So are shaders.
  if (node.shader && field == "url" && !value.strings.empty()) {
    const std::string & last = value.strings.back();
    if (SoX3DShaderSource::isCode(last.c_str()) && this->infoset->canHaveText(last)) {
      node.code = last;
      const std::vector<std::string> others(value.strings.begin(), value.strings.end() - 1);
      if (!others.empty()) this->infoset->attribute("url", SoX3DFieldValue(others));
      return;
    }
  }
  this->infoset->attribute(field.c_str(), value);
}

void
SoX3DElementEncoder::startField(const Declaration & field)
{
  this->infoset->beginElement("field");
  this->infoset->attribute("name", field.name);
  this->infoset->attribute("type", field.type);
  this->infoset->attribute("accessType", getAccess(field.access));
}

void
SoX3DElementEncoder::declare(const Declaration & field, const SoX3DFieldValue * value, const std::string &)
{
  this->startField(field);
  if (value) this->infoset->attribute("value", *value);
  this->infoset->endElement();
}

void
SoX3DElementEncoder::beginDeclaredNodes(const Declaration & field)
{
  this->startField(field);
  this->elements.push_back(TRUE);
}

void
SoX3DElementEncoder::beginNodes(const std::string & field, const SbBool)
{
  const SbBool instance = this->nodes.back().instance;
  this->elements.push_back(instance);
  if (!instance) return;
  this->infoset->beginElement("fieldValue");
  this->infoset->attribute("name", field);
}

void
SoX3DElementEncoder::endNodes(void)
{
  if (this->elements.back()) this->infoset->endElement();
  this->elements.pop_back();
}

void
SoX3DElementEncoder::connect(const std::vector<Connection> & connections)
{
  if (connections.empty()) return;
  this->infoset->beginElement("IS");
  for (size_t i = 0; i < connections.size(); i++) {
    this->infoset->beginElement("connect");
    this->infoset->attribute("nodeField", connections[i].field);
    this->infoset->attribute("protoField", connections[i].prototypefield);
    this->infoset->endElement();
  }
  this->infoset->endElement();
}

void
SoX3DElementEncoder::import(const std::string & inlinename, const std::string & exported, const std::string & name)
{
  this->infoset->beginElement("IMPORT");
  this->infoset->attribute("inlineDEF", inlinename);
  this->infoset->attribute("importedDEF", exported);
  this->infoset->attribute("AS", name);
  this->infoset->endElement();
}

void
SoX3DElementEncoder::route(const std::string & fromnode, const std::string & fromfield,
                           const std::string & tonode, const std::string & tofield)
{
  this->infoset->beginElement("ROUTE");
  this->infoset->attribute("fromNode", fromnode);
  this->infoset->attribute("fromField", fromfield);
  this->infoset->attribute("toNode", tonode);
  this->infoset->attribute("toField", tofield);
  this->infoset->endElement();
}

void
SoX3DElementEncoder::exportNode(const std::string & name, const std::string & exported)
{
  this->infoset->beginElement("EXPORT");
  this->infoset->attribute("localDEF", name);
  this->infoset->attribute("AS", exported);
  this->infoset->endElement();
}

std::unique_ptr<SoX3DEncoder>
so_x3d_create_element_encoder(std::unique_ptr<SoX3DInfoset> infoset)
{
  return std::unique_ptr<SoX3DEncoder>(new SoX3DElementEncoder(std::move(infoset)));
}

#endif // HAVE_X3D
