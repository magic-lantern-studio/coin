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

#ifndef COIN_SOX3DMOVIEDECODER_H
#define COIN_SOX3DMOVIEDECODER_H

#include <Inventor/SbBasic.h>

class SbImage;
class SoX3DAudioData;

class COIN_DLL_API SoX3DMovieDecoder {
public:
  virtual ~SoX3DMovieDecoder();

  virtual double getDuration(void) = 0;
  virtual SbBool getFrame(const double time, SbImage & image) = 0;
  virtual SbBool getAudio(SoX3DAudioData & audio);

protected:
  SoX3DMovieDecoder(void);

private:
  SoX3DMovieDecoder(const SoX3DMovieDecoder &); // not implemented
  SoX3DMovieDecoder & operator=(const SoX3DMovieDecoder &);
};

#endif // !COIN_SOX3DMOVIEDECODER_H
