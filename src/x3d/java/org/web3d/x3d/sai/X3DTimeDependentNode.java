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

package org.web3d.x3d.sai;

/** The abstract type X3DTimeDependentNode. */
public interface X3DTimeDependentNode extends X3DChildNode {
    boolean getIsActive();

    boolean getIsPaused();

    double getElapsedTime();

    /** X3D has no such field, so this throws an InvalidFieldException. */
    void setNumLoops(float count);

    /** X3D has no such field, so this throws an InvalidFieldException. */
    float getNumLoops();

    void setLoop(boolean loop);

    boolean getLoop();

    void setStartTime(double time);

    double getStartTime();

    void setStopTime(double time);

    double getStopTime();

    void setPauseTime(double time);

    double getPauseTime();

    /** Sets the field "resumeTime". */
    void setUnPauseTime(double time);

    double getUnPauseTime();
}
