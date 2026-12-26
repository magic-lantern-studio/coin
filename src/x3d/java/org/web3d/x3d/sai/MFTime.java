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

/** A field with several times. */
public interface MFTime extends MField {
    void getValue(double[] value);

    double get1Value(int index) throws ArrayIndexOutOfBoundsException;

    /** Returns a time in milliseconds, like System.currentTimeMillis(). */
    long get1JavaValue(int index) throws ArrayIndexOutOfBoundsException;

    void setValue(int size, double[] value);

    /** Sets times in milliseconds. */
    void setValue(int size, long[] value);

    void set1Value(int index, double value) throws ArrayIndexOutOfBoundsException;

    void set1Value(int index, long value) throws ArrayIndexOutOfBoundsException;

    void append(double value);

    void append(long value);

    void insertValue(int index, double value) throws ArrayIndexOutOfBoundsException;

    void insertValue(int index, long value) throws ArrayIndexOutOfBoundsException;
}
