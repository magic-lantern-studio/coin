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
  \class SoX3DScriptEngine SoX3DScriptEngine.h Inventor/X3Dnodes/SoX3DScriptEngine.h
  \brief The SoX3DScriptEngine class is the interface for what runs the code of an SoX3DScript.

  \ingroup coin_X3Dnodes

  There is one object for each script. The functions are called with what the script
  should do, and what it sets with SoX3DFieldRef is sent after each call. An
  application can add engines for other languages with registerEngine().
*/

#include <Inventor/X3Dnodes/SoX3DScriptEngine.h>

#include <string>
#include <vector>

#include <Inventor/C/tidbits.h>
#include <Inventor/SbString.h>

#include "coindefs.h"
#include "tidbitsp.h"

struct SoX3DEngineEntry {
  std::string protocol, extension;
  SoX3DScriptEngine::CreateCB * callback;
  void * closure;
};
static std::vector<SoX3DEngineEntry> * engines = NULL;

static void
cleanup(void)
{
  delete engines;
  engines = NULL;
}

/*!
  Sets the function which makes engines for a language. It is used for URLs which
  start with the \a protocol, such as "ecmascript:", and for files with the
  \a extension, such as ".js". Both can be \c NULL. The last one which has been
  registered for something is used.
*/
void
SoX3DScriptEngine::registerEngine(const char * protocol, const char * extension, CreateCB * callback, void * closure)
{
  if (!engines) {
    engines = new std::vector<SoX3DEngineEntry>;
    coin_atexit(static_cast<coin_atexit_f *>(cleanup), CC_ATEXIT_NORMAL);
  }
  const SoX3DEngineEntry entry = { protocol ? protocol : "", extension ? extension : "", callback, closure };
  engines->push_back(entry);
}

/*!
  Returns a new engine for the \a url, or \c NULL if there is none for it. This is
  used by SoX3DScript.
*/
SoX3DScriptEngine *
SoX3DScriptEngine::create(SoX3DScript * script, const SbString & url)
{
  const std::string text = url.getString();
  // The file can have a query or fragment after its name.
  const std::string file = text.substr(0, text.find_first_of("?#"));
  for (size_t i = engines ? engines->size() : 0; i > 0; i--) {
    const SoX3DEngineEntry & entry = (*engines)[i - 1];
    const size_t length = entry.extension.length();
    if ((!entry.protocol.empty() && text.compare(0, entry.protocol.length(), entry.protocol) == 0) ||
        (length > 0 && file.length() > length && file.compare(file.length() - length, length, entry.extension) == 0)) {
      if (SoX3DScriptEngine * engine = entry.callback(script, entry.closure)) return engine;
    }
  }
  return NULL;
}

/*!
  Returns whether there is an engine for a \a protocol, such as "ecmascript:".
*/
SbBool
SoX3DScriptEngine::isSupported(const char * protocol)
{
  for (size_t i = 0; engines && i < engines->size(); i++) {
    if ((*engines)[i].protocol == protocol) return TRUE;
  }
  return FALSE;
}

/*!
  Constructor.
*/
SoX3DScriptEngine::SoX3DScriptEngine(void)
{
}

/*!
  Destructor. The script deletes its engine when it has another URL, or is
  destroyed.
*/
SoX3DScriptEngine::~SoX3DScriptEngine()
{
}

/*!
  \fn SbBool SoX3DScriptEngine::load(const SbString & url, const SbString & filename)
  Implemented in subclasses to read the code. The \a filename is empty if the code
  is in the \a url, or there is no such file on this computer. Returns \c FALSE if this is not possible, and the next URL is
  tried then.
*/

/*!
  Called after load(), before any other functions. The default does nothing.
*/
void
SoX3DScriptEngine::initialize(void)
{
}

/*!
  Returns whether prepareEvents() should be called. The default is \c FALSE.
*/
SbBool
SoX3DScriptEngine::hasPrepareEvents(void) const
{
  return FALSE;
}

/*!
  Called each time the global field \c realTime has changed.
*/
void
SoX3DScriptEngine::prepareEvents(const SbTime & COIN_UNUSED_ARG(time))
{
}

/*!
  \fn void SoX3DScriptEngine::processEvent(const char * fieldname, const SoField & value, const SbTime & time)
  Implemented in subclasses. Called for each event the script gets.
*/

/*!
  Called after one or more events which have the same time.
*/
void
SoX3DScriptEngine::eventsProcessed(void)
{
}

/*!
  Called before the engine is deleted.
*/
void
SoX3DScriptEngine::shutdown(void)
{
}

#endif // HAVE_X3D
