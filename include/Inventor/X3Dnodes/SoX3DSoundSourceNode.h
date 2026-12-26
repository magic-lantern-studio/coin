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

#ifndef COIN_SOX3DSOUNDSOURCENODE_H
#define COIN_SOX3DSOUNDSOURCENODE_H

#include <Inventor/X3Dnodes/SoX3DTimeDependentNode.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFTime.h>

class SoInput;
class SoMFString;
class SoX3DAudioData;
class SoX3DSoundSourceNodeP;

class COIN_DLL_API SoX3DSoundSourceNode : public SoX3DTimeDependentNode {
  typedef SoX3DTimeDependentNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DSoundSourceNode);

public:
  static void initClass(void);

  SoSFString description;
  SoSFTime duration_changed;
  SoSFFloat pitch;

  double getDuration(void);
  const SoX3DAudioData & getAudio(void);

  void notify(SoNotList * list) override;

protected:
  SoX3DSoundSourceNode(void);
  virtual ~SoX3DSoundSourceNode();

  void setMediaFields(SoMFString * urlfield, SoSFFloat * ratefield);
  virtual SbBool readMedia(const SbString & filename, SoX3DAudioData & audio, double & duration) = 0;
  virtual void mediaTimeChanged(const double time);

  double getCycleLength(void) const override;
  SbBool isEnabled(void) const override;
  void timeChanged(const double now, const double cyclestart, const float fraction,
                   const SbBool newcycle) override;
  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DSound;
  struct Playback {
    SbBool playing;
    double position; // in the file, in seconds
    float rate;
    int count; // changes when it is started again
  };
  Playback getPlayback(void) const;

  SoX3DSoundSourceNodeP * pimpl;
  friend class SoX3DSoundSourceNodeP;
};

#endif // !COIN_SOX3DSOUNDSOURCENODE_H
