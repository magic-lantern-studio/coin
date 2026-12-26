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

#include <cstdio>
#include <cstring>
#include <string>

#include <Inventor/SbString.h>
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

static SoX3DDB::NetworkCB * x3d_network_callback = NULL;
static void * x3d_network_closure = NULL;

/*!
  \typedef SbBool SoX3DDB::NetworkCB(const SbString & address, int port, SbBool writing, void * closure)
  Returns whether a scene can send messages to the address if \a writing is \c TRUE, or receive messages from it.
*/

/*!
  Sets the function which decides about the addresses that nodes like SoX3DEspduTransform use, or \c NULL.

  Without a function, messages can only be exchanged with programs on the same computer. Other addresses are not used, as
  scenes can be from someone who is not trusted. Connections which are open already are not changed. Nothing is sent
  or received if Coin was compiled without \c HAVE_X3D_DIS.
*/
void
SoX3DDB::setNetworkCallback(NetworkCB * callback, void * closure)
{
  x3d_network_callback = callback;
  x3d_network_closure = closure;
}

/*!
  Returns whether a scene can use the address. See setNetworkCallback().
*/
SbBool
SoX3DDB::isNetworkAllowed(const SbString & address, int port, SbBool writing)
{
  if (x3d_network_callback) return x3d_network_callback(address, port, writing, x3d_network_closure);
  if (address == "localhost") return TRUE;
  // Something like "127.example.org" is another computer.
  int numbers[4], length = 0;
  const char * text = address.getString();
  if (sscanf(text, "%3d.%3d.%3d.%3d%n", &numbers[0], &numbers[1], &numbers[2], &numbers[3], &length) != 4) return FALSE;
  return numbers[0] == 127 && text[length] == '\0' && strspn(text, "0123456789.") == size_t(length);
}

static SoX3DDB::JavaCB * x3d_java_callback = NULL;
static void * x3d_java_closure = NULL;

/*!
  \typedef SbBool SoX3DDB::JavaCB(const SbString & filename, void * closure)
  Returns whether a Script node can use the class in the file.
*/

/*!
  Sets the function which decides about the classes of Java that Script nodes use, or \c NULL.

  Without a function, none are used. Unlike scripts in ECMAScript, a class can do everything the user of the application
  can do, such as delete files, and the limits of setLimits() are not for it. So this should only be allowed for files
  from someone who is trusted. Classes which are used already are not changed. Nothing is run if Coin was compiled
  without \c HAVE_X3D_JAVA.
*/
void
SoX3DDB::setJavaCallback(JavaCB * callback, void * closure)
{
  x3d_java_callback = callback;
  x3d_java_closure = closure;
}

/*!
  Returns whether a Script node can use the class in the file. See setJavaCallback().
*/
SbBool
SoX3DDB::isJavaAllowed(const SbString & filename)
{
  return x3d_java_callback && x3d_java_callback(filename, x3d_java_closure);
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
