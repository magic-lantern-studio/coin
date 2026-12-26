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

#ifndef COIN_SOX3DAUDIODATA_H
#define COIN_SOX3DAUDIODATA_H

#include <cstddef>
#include <cstdint>

#include <Inventor/SbBasic.h>

class SbString;
class SoX3DAudioDataP;

class COIN_DLL_API SoX3DAudioData {
public:
  SoX3DAudioData(void);
  ~SoX3DAudioData();

  void setValue(const int numchannels, const int samplerate, const size_t numframes, const int16_t * samples);
  SbBool readFile(const SbString & filename);

  int getNumChannels(void) const;
  int getSampleRate(void) const;
  size_t getNumFrames(void) const;
  const int16_t * getSamples(void) const;
  double getDuration(void) const;

private:
  SoX3DAudioData(const SoX3DAudioData &); // not implemented
  SoX3DAudioData & operator=(const SoX3DAudioData &);

  SoX3DAudioDataP * pimpl;
};

#endif // !COIN_SOX3DAUDIODATA_H
