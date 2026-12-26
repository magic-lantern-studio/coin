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

import java.awt.Font;

/** The abstract type X3DFontStyleNode. */
public interface X3DFontStyleNode extends X3DNode {
    int PLAIN_STYLE = Font.PLAIN;
    int ITALIC_STYLE = Font.ITALIC;
    int BOLD_STYLE = Font.BOLD;
    int BOLDITALIC_STYLE = Font.BOLD + Font.ITALIC;

    int BEGIN_JUSTIFY = 1;
    int END_JUSTIFY = 2;
    int MIDDLE_JUSTIFY = 3;
    int FIRST_JUSTIFY = 4;

    /** Returns a font of Java which is similar. */
    Font getFont();

    int getHorizontalJustification();

    int getVerticalJustification();

    float getSpacing();

    float getSize();

    boolean isTopToBottom();

    boolean isLeftToRight();
}
