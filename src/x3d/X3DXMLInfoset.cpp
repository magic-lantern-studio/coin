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

#include "x3d/SoX3DFieldValueP.h"

// Writes elements as an XML file.
class SoX3DXMLInfoset : public SoX3DInfoset {
public:
  SoX3DXMLInfoset(SoX3DSink & output) : sink(output), instart(FALSE), hastext(FALSE) { }

  void begin(const std::string & version) override;
  void beginElement(const char * name) override;
  void attribute(const char * name, const std::string & value) override;
  void attribute(const char * name, const SoX3DFieldValue & value) override { this->attribute(name, value.toString()); }
  void text(const std::string & text) override;
  void endElement(void) override;
  void end(void) override { this->sink.write("\n"); }
  // A reader would replace it.
  SbBool canHaveText(const std::string & text) const override { return text.find('\r') == std::string::npos; }

private:
  void newLine(void) { this->sink.write("\n" + std::string(this->open.size() * 2, ' ')); }

  SoX3DSink & sink;
  std::string version;
  std::vector<std::string> open;
  SbBool instart; // the ">" is still missing
  SbBool hastext; // so that no spaces are added to it
};

void
SoX3DXMLInfoset::begin(const std::string & fileversion)
{
  this->version = fileversion;
  this->sink.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                   "<!DOCTYPE X3D PUBLIC \"ISO//Web3D//DTD X3D " + version + "//EN\" "
                   "\"http://www.web3d.org/specifications/x3d-" + version + ".dtd\">");
}

void
SoX3DXMLInfoset::beginElement(const char * name)
{
  if (this->instart) this->sink.write(">");
  this->newLine();
  this->sink.write(std::string("<") + name);
  if (this->open.empty()) {
    this->sink.write(" xmlns:xsd='http://www.w3.org/2001/XMLSchema-instance'"
                     " xsd:noNamespaceSchemaLocation='http://www.web3d.org/specifications/x3d-" + this->version + ".xsd'");
  }
  this->open.push_back(name);
  this->instart = TRUE;
}

void
SoX3DXMLInfoset::attribute(const char * name, const std::string & original)
{
  // Names can have come from a file which is not valid UTF-8.
  const std::string value = SoX3DFieldValue::clean(original, [](const std::string &) { });
  // Values with strings are full of double quotes.
  std::string text = std::string(" ") + name + "='";
  for (size_t i = 0; i < value.length(); i++) {
    switch (value[i]) {
    case '&': text += "&amp;"; break;
    case '<': text += "&lt;"; break;
    case '>': text += "&gt;"; break;
    case '\'': text += "&apos;"; break;
    case '\t': text += "&#9;"; break;
    case '\n': text += "&#10;"; break;
    case '\r': text += "&#13;"; break;
    default: text += value[i];
    }
  }
  this->sink.write(text + "'");
}

void
SoX3DXMLInfoset::text(const std::string & text)
{
  if (this->instart) this->sink.write(">");
  this->instart = FALSE;
  this->hastext = TRUE;
  std::string result = text;
  for (size_t pos = result.find("]]>"); pos != std::string::npos; pos = result.find("]]>", pos + 15)) {
    result.replace(pos, 3, "]]]]><![CDATA[>");
  }
  this->sink.write("<![CDATA[" + result + "]]>");
}

void
SoX3DXMLInfoset::endElement(void)
{
  const std::string name = this->open.back();
  this->open.pop_back();
  if (this->instart) this->sink.write("/>");
  else {
    if (!this->hastext) this->newLine();
    this->sink.write("</" + name + ">");
  }
  this->instart = FALSE;
  this->hastext = FALSE;
}

std::unique_ptr<SoX3DInfoset>
so_x3d_create_xml_infoset(SoX3DSink & sink)
{
  return std::unique_ptr<SoX3DInfoset>(new SoX3DXMLInfoset(sink));
}

#endif // HAVE_X3D
