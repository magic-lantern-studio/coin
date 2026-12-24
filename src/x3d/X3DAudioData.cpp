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
  \class SoX3DAudioData SoX3DAudioData.h Inventor/X3Dnodes/SoX3DAudioData.h
  \brief The SoX3DAudioData class holds the samples of a sound.

  \ingroup coin_X3Dnodes

  Samples have 16 bits, and those of all channels are next to each other.
*/

#include <Inventor/X3Dnodes/SoX3DAudioData.h>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>

class SoX3DAudioDataP {
public:
  SoX3DAudioDataP(void) : channels(0), rate(0) { }
  int channels;
  int rate;
  std::vector<int16_t> samples;
};

#define PRIVATE(obj) ((obj)->pimpl)

static uint32_t
get_int(const unsigned char * data, const int numbytes)
{
  uint32_t value = 0;
  for (int i = 0; i < numbytes; i++) value |= uint32_t(data[i]) << (8 * i);
  return value;
}

static int16_t
get_sample(const unsigned char * data, const int bits, const SbBool isfloat)
{
  if (isfloat) {
    double value;
    if (bits == 32) {
      const uint32_t i = get_int(data, 4);
      float f;
      memcpy(&f, &i, 4);
      value = f;
    }
    else {
      const uint64_t i = get_int(data, 4) | (uint64_t(get_int(data + 4, 4)) << 32);
      memcpy(&value, &i, 8);
    }
    if (!(value > -1.0)) return value == value ? -32767 : 0;
    return int16_t(SbMin(value, 1.0) * 32767.0);
  }
  if (bits == 8) return int16_t((int(data[0]) - 128) * 256);
  return int16_t(uint16_t(get_int(data + bits / 8 - 2, 2)));
}

/*!
  Constructor. There are no samples.
*/
SoX3DAudioData::SoX3DAudioData(void)
{
  PRIVATE(this) = new SoX3DAudioDataP;
}

/*!
  Destructor.
*/
SoX3DAudioData::~SoX3DAudioData()
{
  delete PRIVATE(this);
}

/*!
  Copies the samples. There are \a numchannels, which must be 1 or 2, for each
  of the \a numframes.
*/
void
SoX3DAudioData::setValue(const int numchannels, const int samplerate, const size_t numframes,
                         const int16_t * samples)
{
  const SbBool valid = (numchannels == 1 || numchannels == 2) && samplerate > 0 && numframes > 0;
  std::vector<int16_t> copy;
  if (valid) copy.assign(samples, samples + numframes * numchannels);
  PRIVATE(this)->samples.swap(copy);
  PRIVATE(this)->channels = valid ? numchannels : 0;
  PRIVATE(this)->rate = valid ? samplerate : 0;
}

/*!
  Reads a WAV file with samples which are not compressed. If there are more
  than two channels, they are mixed to one. Returns \c FALSE if this is not
  possible, and leaves the samples as they were.
*/
SbBool
SoX3DAudioData::readFile(const SbString & filename)
{
  FILE * file = fopen(filename.getString(), "rb");
  if (!file) return FALSE;
  std::vector<unsigned char> data;
  unsigned char header[12];
  if (fread(header, 1, 12, file) == 12 && memcmp(header, "RIFF", 4) == 0 && memcmp(header + 8, "WAVE", 4) == 0) {
    const size_t limit = SoX3DDB::getLimits().bytes;
    unsigned char buffer[65536];
    size_t num;
    while ((num = fread(buffer, 1, sizeof(buffer), file)) > 0 && data.size() + num <= limit) {
      data.insert(data.end(), buffer, buffer + num);
    }
    if (num > 0) data.clear(); // too large
  }
  fclose(file);

  int format = 0, channels = 0, bits = 0;
  uint32_t rate = 0;
  size_t pos = 0;
  while (data.size() - pos >= 8) {
    const unsigned char * chunk = &data[pos];
    pos += 8;
    // The length is not right in files which were written while recording.
    const size_t left = data.size() - pos;
    const size_t length = SbMin(size_t(get_int(chunk + 4, 4)), left);
    if (memcmp(chunk, "fmt ", 4) == 0 && length >= 16) {
      const unsigned char * p = &data[pos];
      format = int(get_int(p, 2));
      channels = int(get_int(p + 2, 2));
      rate = get_int(p + 4, 4);
      bits = int(get_int(p + 14, 2));
      if (format == 0xfffe && length >= 26) format = int(get_int(p + 24, 2));
    }
    else if (memcmp(chunk, "data", 4) == 0) {
      const SbBool isfloat = format == 3;
      if (isfloat ? bits != 32 && bits != 64 :
          format != 1 || (bits != 8 && bits != 16 && bits != 24 && bits != 32)) return FALSE;
      if (channels < 1 || rate < 1 || rate > 1000000) return FALSE;
      const size_t framesize = size_t(channels) * (bits / 8);
      const size_t numframes = length / framesize;
      if (numframes == 0) return FALSE;
      const int used = channels > 2 ? 1 : channels;
      std::vector<int16_t> samples(numframes * used);
      for (size_t i = 0; i < numframes; i++) {
        const unsigned char * p = &data[pos + i * framesize];
        if (channels <= 2) {
          for (int j = 0; j < channels; j++) samples[i * used + j] = get_sample(p + j * (bits / 8), bits, isfloat);
        }
        else {
          int64_t sum = 0;
          for (int j = 0; j < channels; j++) sum += get_sample(p + j * (bits / 8), bits, isfloat);
          samples[i] = int16_t(sum / channels);
        }
      }
      PRIVATE(this)->samples.swap(samples);
      PRIVATE(this)->channels = used;
      PRIVATE(this)->rate = int(rate);
      return TRUE;
    }
    pos += length;
    if ((length & 1) && pos < data.size()) pos++; // chunks have an even length
  }
  return FALSE;
}

/*!
  Returns 1 or 2, or 0 if there are no samples.
*/
int
SoX3DAudioData::getNumChannels(void) const
{
  return PRIVATE(this)->channels;
}

/*!
  Returns the number of frames for each second.
*/
int
SoX3DAudioData::getSampleRate(void) const
{
  return PRIVATE(this)->rate;
}

/*!
  Returns the number of samples for each channel.
*/
size_t
SoX3DAudioData::getNumFrames(void) const
{
  return PRIVATE(this)->channels ? PRIVATE(this)->samples.size() / PRIVATE(this)->channels : 0;
}

/*!
  Returns the samples, or \c NULL if there are none.
*/
const int16_t *
SoX3DAudioData::getSamples(void) const
{
  return PRIVATE(this)->samples.empty() ? NULL : &PRIVATE(this)->samples[0];
}

/*!
  Returns the length in seconds.
*/
double
SoX3DAudioData::getDuration(void) const
{
  return PRIVATE(this)->rate ? double(this->getNumFrames()) / PRIVATE(this)->rate : 0.0;
}

#undef PRIVATE

#endif // HAVE_X3D
