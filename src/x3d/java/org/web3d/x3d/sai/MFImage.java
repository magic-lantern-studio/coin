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

import java.awt.image.RenderedImage;
import java.awt.image.WritableRenderedImage;

/** A field with several images. */
public interface MFImage extends MField {
    int getWidth(int imgIndex);

    int getHeight(int imgIndex);

    int getComponents(int imgIndex);

    void getPixels(int imgIndex, int[] pixels);

    WritableRenderedImage getImage(int imgIndex);

    void setImage(int imgIndex, RenderedImage img);

    /** Replaces a part of an image. The offsets are from the upper left corner. */
    void setSubImage(int imgIndex, RenderedImage img, int srcWidth, int srcHeight, int srcXOffset, int srcYOffset,
                     int destXOffset, int destYOffset);

    /** Sets one of the integers which getValue() of all images would return. */
    void set1Value(int index, int value);

    void set1Value(int imgIndex, int width, int height, int components, int[] pixels);

    /** Sets all images. Each is its width, height, number of components and pixels. */
    void setValue(int[] value);

    void setImage(RenderedImage[] img);

    void append(RenderedImage value);

    void insertValue(int index, RenderedImage value);
}
