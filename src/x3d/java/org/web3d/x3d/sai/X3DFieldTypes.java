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

/** The values for the access types and types of fields. */
public interface X3DFieldTypes {
    int INPUT_ONLY = 1;
    int INITIALIZE_ONLY = 2;
    int INPUT_OUTPUT = 3;
    int OUTPUT_ONLY = 4;

    int SFBOOL = 1;
    int MFBOOL = 2;
    int SFINT32 = 3;
    int MFINT32 = 4;
    int SFFLOAT = 5;
    int MFFLOAT = 6;
    int SFDOUBLE = 7;
    int MFDOUBLE = 8;
    int SFTIME = 9;
    int MFTIME = 10;
    int SFNODE = 11;
    int MFNODE = 12;
    int SFVEC2F = 13;
    int MFVEC2F = 14;
    int SFVEC3F = 15;
    int MFVEC3F = 16;
    int SFVEC3D = 17;
    int MFVEC3D = 18;
    int SFROTATION = 19;
    int MFROTATION = 20;
    int SFCOLOR = 21;
    int MFCOLOR = 22;
    int SFCOLORRGBA = 23;
    int MFCOLORRGBA = 24;
    int SFIMAGE = 25;
    int MFIMAGE = 26;
    int SFSTRING = 27;
    int MFSTRING = 28;

    // ISO/IEC 19777-2 has no values for these.
    int SFVEC2D = 29;
    int MFVEC2D = 30;
    int SFVEC4F = 31;
    int MFVEC4F = 32;
    int SFVEC4D = 33;
    int MFVEC4D = 34;
    int SFMATRIX3F = 35;
    int MFMATRIX3F = 36;
    int SFMATRIX3D = 37;
    int MFMATRIX3D = 38;
    int SFMATRIX4F = 39;
    int MFMATRIX4F = 40;
    int SFMATRIX4D = 41;
    int MFMATRIX4D = 42;
}
