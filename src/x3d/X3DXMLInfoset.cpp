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
