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
  \class SoX3DDB SoX3DDB.h Inventor/X3Dnodes/SoX3DDB.h
  \brief The SoX3DDB class reads X3D files.

  \ingroup coin_X3Dnodes

  Files can be in the Classic VRML encoding (.x3dv, ISO/IEC 19776-2), the XML
  encoding (.x3d, ISO/IEC 19776-1), or the compressed binary encoding (.x3db,
  ISO/IEC 19776-3), and also compressed with gzip if Coin can read that. Files which
  are encrypted or signed are not supported. SoDB::readAll() uses this class for such files, so it is only needed
  to get the SoX3DScene without a cast, or to set limits.

  Syntax errors are reported with SoReadError, and nothing is read then. If the
  file uses something which is not supported, or is not correct otherwise, there
  is a warning from SoDebugError, and that part of the scene is left out. The
  messages have the name of the file, and the line if there are lines.
*/

/*!
  \struct SoX3DDB::Limits
  Limits for files, as protection against those which are made to use too much
  memory or time.

  \var size_t SoX3DDB::Limits::bytes
  The size of the file, after it has been decompressed. The default is 1 GB.

  \var int SoX3DDB::Limits::depth
  How deep nodes, and prototypes, can be nested. The default is 500.

  \var double SoX3DDB::Limits::instances
  The number of nodes in the scene when those which are used several times are
  counted each time. The default is 1e9.

  \var double SoX3DDB::Limits::prototypesize
  How much can be made from prototypes, as a small file can use them for a scene
  which is very large. This is about the number of nodes, and large values count
  too. The default is one million.

  \var double SoX3DDB::Limits::scripttime
  After how many seconds a function of a script is stopped, as the application waits
  for it. The script is not used any more then. The default is 10.

  \var size_t SoX3DDB::Limits::scriptmemory
  How much memory the objects of a script can use. The default is 256 MB.
*/

#include <Inventor/X3Dnodes/SoX3DDB.h>

#include <string>

#include <Inventor/SoInput.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>

#include "x3d/SoX3DFastInfosetP.h"
#include "x3d/SoX3DReadersP.h"
#include "x3d/SoX3DSceneBuilderP.h"

static SoX3DDB::Limits x3d_limits = { size_t(1) << 30, 500, 1e9, 1e6, 10.0, size_t(1) << 28 };

/*!
  Sets the limits for files which are read after this.
*/
void
SoX3DDB::setLimits(const Limits & limits)
{
  x3d_limits = limits;
}

/*!
  Returns the current limits.
*/
const SoX3DDB::Limits &
SoX3DDB::getLimits(void)
{
  return x3d_limits;
}

/*!
  Returns whether \a in is at the start of a file which seems to be X3D. It is
  not changed by this.
*/
SbBool
SoX3DDB::isX3DFile(SoInput * in)
{
  // The version is only known if Coin has read the header of an Inventor or VRML
  // file. It puts other headers back.
  if (in->getIVVersion() > 0.0f || in->getNumBytesRead() > 0) return FALSE;

  static const std::string starts[] = {
    "#X3D ", "<?xml", "<X3D", "<!DOCTYPE X3D", "\xef\xbb\xbf<?xml", "\xef\xbb\xbf<X3D", "\xef\xbb\xbf#X3D ",
    std::string(SoX3DFastInfoset::MAGIC, sizeof(SoX3DFastInfoset::MAGIC))
  };
  std::string text;
  SbBool found = FALSE, possible = TRUE;
  char c;
  while (!found && possible && in->get(c)) {
    text += c;
    possible = FALSE;
    for (size_t i = 0; i < sizeof(starts) / sizeof(starts[0]); i++) {
      if (starts[i].compare(0, text.length(), text) != 0) continue;
      possible = TRUE;
      if (starts[i].length() == text.length()) found = TRUE;
    }
  }
  for (size_t i = text.length(); i > 0; i--) in->putBack(text[i - 1]);
  return found;
}

// Reads all of a file, in any of the encodings.
SbBool
so_x3d_read(SoInput * in, SoX3DSceneBuilder & builder)
{
  // SoInput::read() has the syntax of Inventor files.
  std::string text;
  (void) in->isValidFile(); // reads the header, or puts it back
  char c;
  while (in->get(c)) {
    if (text.length() >= x3d_limits.bytes) {
      builder.error(0, "The file is larger than the limit of %.0f bytes.", double(x3d_limits.bytes));
      return FALSE;
    }
    text += c;
  }
  if (in->hasReadError()) {
    builder.error(0, "The file could not be read.");
    return FALSE;
  }
  const std::string magic(SoX3DFastInfoset::MAGIC, sizeof(SoX3DFastInfoset::MAGIC));
  size_t start = 0;
  // The XML declaration can be there in the binary encoding too.
  if (text.compare(0, 5, "<?xml") == 0) start = text.find("?>") + 2;
  if (start != 1 && text.compare(start, magic.length(), magic) == 0) return so_x3d_read_binary(text, builder);

  if (text.compare(0, 3, "\xef\xbb\xbf") == 0) text.erase(0, 3); // byte order mark

  return !text.empty() && text[0] == '#' ?
    so_x3d_read_classic(text, builder) : so_x3d_read_xml(text, builder);
}

/*!
  Reads all of \a in. Returns \c NULL if there is an error.
*/
SoX3DScene *
SoX3DDB::readAll(SoInput * in)
{
  const char * filename = in->getCurFileName();
  SoX3DSceneBuilder builder(filename ? filename : "", x3d_limits);
  return so_x3d_read(in, builder) ? builder.finish() : NULL;
}

#endif // HAVE_X3D
