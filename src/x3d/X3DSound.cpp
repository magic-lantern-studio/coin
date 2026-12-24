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
  \class SoX3DSound SoX3DSound.h Inventor/X3Dnodes/SoX3DSound.h
  \brief The SoX3DSound class is the X3D Sound node.

  \ingroup coin_X3Dnodes

  A sound at a place in the scene. See ISO/IEC 19775-1, 16.4.2.

  It uses OpenAL when an SoAudioRenderAction is applied, which SoSceneManager does if
  SoAudioDevice has sound. On other systems than Windows, this must be enabled with
  the environment variable COIN_SOUND_ENABLE=1.
  If the OpenAL library is not found, COIN_OPENAL_LIBNAME can have its name, such as
  libopenal.so.1. If the device can not be opened, the application can use the default
  one with SoAudioDevice::instance()->init("OpenAL", "").

  If the node is in several places, it is only heard at the last one.
*/

/*!
  \var SoSFNode SoX3DSound::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DSound::direction
  The direction the sound is louder in.
*/

/*!
  \var SoSFFloat SoX3DSound::intensity
  The loudness, from 0 to 1.
*/

/*!
  \var SoSFVec3f SoX3DSound::location
  The place the sound comes from.
*/

/*!
  \var SoSFFloat SoX3DSound::maxBack
  The distance behind it where nothing is heard any more.
*/

/*!
  \var SoSFFloat SoX3DSound::maxFront
  The distance in front of it where nothing is heard any more.
*/

/*!
  \var SoSFFloat SoX3DSound::minBack
  The distance behind it where the sound starts to be less loud.
*/

/*!
  \var SoSFFloat SoX3DSound::minFront
  The distance in front of it where the sound starts to be less loud.
*/

/*!
  \var SoSFFloat SoX3DSound::priority
  How important the sound is. Not used, all sounds are played which OpenAL can.
*/

/*!
  \var SoSFNode SoX3DSound::source
  The sound, as an SoX3DAudioClip or SoX3DMovieTexture.
*/

/*!
  \var SoSFBool SoX3DSound::spatialize
  Whether the sound is heard from its direction. Default value is \c TRUE.
*/

#include <Inventor/X3Dnodes/SoX3DSound.h>

#include <cmath>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbRotation.h>
#include <Inventor/X3Dnodes/SoX3DAudioData.h>
#include <Inventor/X3Dnodes/SoX3DSoundSourceNode.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/elements/SoListenerGainElement.h>
#include <Inventor/elements/SoListenerOrientationElement.h>
#include <Inventor/elements/SoListenerPositionElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoSoundElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoAudioDevice.h>
#include <Inventor/misc/SoState.h>

#include "coindefs.h"
#include "glue/openal_wrapper.h"
#include "misc/AudioTools.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DSoundP {
public:
  SoX3DSoundP(void) : source(0), buffer(0), playing(FALSE), mono(FALSE), loop(FALSE), count(0), clip(NULL) { }

  SbBool start(SoX3DSoundSourceNode * node, const double position, const SbBool mono, const SbBool loop);
  void stop(void);

  unsigned int source; // 0 if there is none
  unsigned int buffer;
  SbBool playing;
  // What is being played.
  SbBool mono;
  SbBool loop;
  int count;
  const SoX3DSoundSourceNode * clip; // only for comparing
};

#define PRIVATE(obj) ((obj)->pimpl)

#ifdef HAVE_SOUND

// This is in OpenAL 1.1, but not in the wrapper.
static const int SEC_OFFSET = 0x1024;

static SbBool
is_ok(const char * what)
{
  const int error = openal_wrapper()->alGetError();
  if (error == AL_NO_ERROR) return TRUE;
  SoDebugError::postWarning("SoX3DSound", "%s failed: %s", what, coin_get_openal_error(error));
  return FALSE;
}

SbBool
SoX3DSoundP::start(SoX3DSoundSourceNode * node, const double position, const SbBool newmono, const SbBool newloop)
{
  this->stop();
  const SoX3DAudioData & audio = node->getAudio();
  if (audio.getNumFrames() == 0) return FALSE;
  const openal_wrapper_t * al = openal_wrapper();
  (void) al->alGetError();

  // OpenAL only takes the direction into account for one channel.
  const int16_t * samples = audio.getSamples();
  int channels = audio.getNumChannels();
  std::vector<int16_t> mixed;
  if (newmono && channels == 2) {
    mixed.resize(audio.getNumFrames());
    for (size_t i = 0; i < mixed.size(); i++) mixed[i] = int16_t((int(samples[2 * i]) + samples[2 * i + 1]) / 2);
    samples = &mixed[0];
    channels = 1;
  }
  const size_t size = audio.getNumFrames() * channels * sizeof(int16_t);
  if (size > 0x7fffffff) return FALSE;

  al->alGenSources(1, &this->source);
  if (!is_ok("Making a source")) {
    this->source = 0;
    return FALSE;
  }
  al->alGenBuffers(1, &this->buffer);
  if (!is_ok("Making a buffer")) {
    this->buffer = 0;
    this->stop();
    return FALSE;
  }
  al->alBufferData(this->buffer, channels == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16,
                   const_cast<int16_t *>(samples), static_cast<unsigned int>(size), audio.getSampleRate());
  al->alSourcei(this->source, AL_BUFFER, int(this->buffer));
  al->alSourcei(this->source, AL_LOOPING, newloop ? 1 : 0);
  al->alSourcef(this->source, AL_ROLLOFF_FACTOR, 0.0f); // getGain() is used instead
  if (!is_ok("Preparing a sound")) {
    this->stop();
    return FALSE;
  }
  al->alSourcef(this->source, SEC_OFFSET, float(position));
  (void) al->alGetError(); // it starts at the beginning if this is not possible
  this->playing = TRUE;
  this->mono = newmono;
  this->loop = newloop;
  this->clip = node;
  return TRUE;
}

void
SoX3DSoundP::stop(void)
{
  // OpenAL has deleted everything if the device does not exist any more.
  if (this->source && SoAudioDevice::instance()->haveSound()) {
    const openal_wrapper_t * al = openal_wrapper();
    al->alSourceStop(this->source);
    al->alDeleteSources(1, &this->source);
    if (this->buffer) al->alDeleteBuffers(1, &this->buffer);
    (void) al->alGetError();
  }
  this->source = this->buffer = 0;
  this->playing = FALSE;
  this->clip = NULL;
}

#else // !HAVE_SOUND

void
SoX3DSoundP::stop(void)
{
}

#endif // !HAVE_SOUND

// The distance from a focus of an ellipse to its edge. The cosine is that of the
// angle to the front.
static float
get_radius(float front, float back, const float cosine)
{
  front = SbMax(front, 0.0f);
  back = SbMax(back, 0.0f);
  const float divisor = front + back - (front - back) * cosine;
  return divisor > 0.0f ? 2.0f * front * back / divisor : 0.0f;
}

SO_NODE_SOURCE(SoX3DSound);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSound::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSound);
  SoAudioRenderAction::addMethod(SoX3DSound::getClassTypeId(), SoNode::audioRenderS);
}

/*!
  Constructor.
*/
SoX3DSound::SoX3DSound(void)
{
  (void) SoAudioDevice::instance(); // so that the audio action is used
  PRIVATE(this) = new SoX3DSoundP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSound);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Sound();
}

/*!
  Destructor.
*/
SoX3DSound::~SoX3DSound()
{
  PRIVATE(this)->stop();
  delete PRIVATE(this);
}

/*!
  Returns how loud the sound is for a \a viewer in the local coordinate system, from
  0 to 1.
*/
float
SoX3DSound::getGain(const SbVec3f & viewer) const
{
  const float value = this->intensity.getValue();
  if (!(value > 0.0f)) return 0.0f;
  // From -20 dB to 0 dB.
  const float loudness = std::pow(10.0f, SbMin(value, 1.0f) - 1.0f);

  const SbVec3f offset = viewer - this->location.getValue();
  const float distance = offset.length();
  const float length = distance * this->direction.getValue().length();
  const float cosine = length > 0.0f ?
    SbClamp(offset.dot(this->direction.getValue()) / length, -1.0f, 1.0f) : 1.0f;
  const float inner = get_radius(this->minFront.getValue(), this->minBack.getValue(), cosine);
  const float outer = get_radius(this->maxFront.getValue(), this->maxBack.getValue(), cosine);
  if (distance > outer) return 0.0f;
  if (distance <= inner) return loudness;
  return loudness * std::pow(10.0f, -(distance - inner) / (outer - inner));
}

void
SoX3DSound::stopPlaying(void)
{
  PRIVATE(this)->stop();
}

// Doc in parent
void
SoX3DSound::audioRender(SoAudioRenderAction * action)
{
  SoState * state = action->getState();
  // Otherwise groups do not traverse this node the next time.
  SoSoundElement::setSceneGraphHasSoundNode(state, this, TRUE);
#ifdef HAVE_SOUND
  if (!SoAudioDevice::instance()->haveSound()) return;
  SoNode * node = this->source.getValue();
  SoX3DSoundSourceNode * clip = node && node->isOfType(SoX3DSoundSourceNode::getClassTypeId()) ?
    static_cast<SoX3DSoundSourceNode *>(node) : NULL;
  const SbMatrix & model = SoModelMatrixElement::get(state);
  if (!clip || !SoSoundElement::isPartOfActiveSceneGraph(state) || model.det4() == 0.0f) {
    PRIVATE(this)->stop();
    return;
  }
  const SoX3DSoundSourceNode::Playback playback = clip->getPlayback();
  if (!playback.playing) {
    PRIVATE(this)->stop();
    return;
  }
  const SbBool mono = this->spatialize.getValue();
  const SbBool loop = clip->loop.getValue();
  const SbBool starting = !PRIVATE(this)->playing || PRIVATE(this)->clip != clip || PRIVATE(this)->count != playback.count ||
    PRIVATE(this)->mono != mono || PRIVATE(this)->loop != loop;
  if (starting) {
    if (!PRIVATE(this)->start(clip, playback.position, mono, loop)) return;
    PRIVATE(this)->count = playback.count;
  }

  const SbVec3f & listener = SoListenerPositionElement::get(state);
  SbVec3f viewer, direction;
  model.inverse().multVecMatrix(listener, viewer);
  model.multVecMatrix(this->location.getValue(), direction);
  direction -= listener;
  SoListenerOrientationElement::get(state).inverse().multVec(direction, direction);
  const float distance = direction.length();
  if (mono && distance > 0.0f) direction /= distance;
  else direction.setValue(0.0f, 0.0f, 0.0f);

  const openal_wrapper_t * al = openal_wrapper();
  float position[3];
  direction.getValue(position[0], position[1], position[2]);
  al->alSourcefv(PRIVATE(this)->source, AL_POSITION, position);
  al->alSourcef(PRIVATE(this)->source, AL_GAIN,
                SbClamp(this->getGain(viewer) * SoListenerGainElement::get(state), 0.0f, 1.0f));
  al->alSourcef(PRIVATE(this)->source, AL_PITCH, SbMax(playback.rate, 0.01f)); // some drivers crash with 0
  if (starting) al->alSourcePlay(PRIVATE(this)->source);
  if (!is_ok("Playing a sound")) {
    PRIVATE(this)->stop();
    return;
  }
  SoSoundElement::setSoundNodeIsPlaying(state, this, TRUE);
#endif // HAVE_SOUND
}

#undef PRIVATE

#endif // HAVE_X3D
