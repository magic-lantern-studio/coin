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

/**
 * A field with an image. It has 1 to 4 components, which are bytes in each pixel, such
 * as 0xRRGGBB for 3.
 */
public interface SFImage extends X3DField {
    int getWidth();

    int getHeight();

    int getComponents();

    /** Copies the pixels, which start at the lower left corner. */
    void getPixels(int[] pixels);

    /** Returns a copy of the image. Drawing to it does not change the field. */
    WritableRenderedImage getImage();

    void setValue(int width, int height, int components, int[] pixels);

    void setImage(RenderedImage image);

    /**
     * Replaces a part of the image. The offsets are from the upper left corner, and
     * the size does not change.
     */
    void setSubImage(RenderedImage image, int srcWidth, int srcHeight, int srcXOffset, int srcYOffset,
                     int destXOffset, int destYOffset);
}
