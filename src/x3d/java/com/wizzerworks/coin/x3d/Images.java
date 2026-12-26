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

package com.wizzerworks.coin.x3d;

import java.awt.Point;
import java.awt.color.ColorSpace;
import java.awt.image.BufferedImage;
import java.awt.image.ColorModel;
import java.awt.image.ComponentColorModel;
import java.awt.image.DataBuffer;
import java.awt.image.Raster;
import java.awt.image.RenderedImage;
import java.awt.image.WritableRaster;

import org.web3d.x3d.sai.InvalidFieldValueException;

/**
 * Converts the images of fields, which start with the lowest row. They are an int[]
 * with the width, height, number of components, and pixels.
 */
final class Images {
    private Images() {
    }

    /** Returns null if the image is empty. */
    static BufferedImage toImage(int[] value) {
        int width = value[0], height = value[1], components = value[2];
        if (width == 0 || height == 0 || components == 0) return null;
        ColorSpace space = ColorSpace.getInstance(components < 3 ? ColorSpace.CS_GRAY : ColorSpace.CS_sRGB);
        boolean alpha = components % 2 == 0;
        ColorModel model = new ComponentColorModel(space, alpha, false, alpha ? ColorModel.TRANSLUCENT : ColorModel.OPAQUE,
                                                   DataBuffer.TYPE_BYTE);
        WritableRaster raster = Raster.createInterleavedRaster(DataBuffer.TYPE_BYTE, width, height, components, new Point(0, 0));
        int[] samples = new int[width * height * components];
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int pixel = value[3 + (height - 1 - y) * width + x];
                for (int c = components - 1; c >= 0; c--) {
                    samples[(y * width + x) * components + c] = pixel & 0xff;
                    pixel >>= 8;
                }
            }
        }
        raster.setPixels(0, 0, width, height, samples);
        return new BufferedImage(model, raster, false, null);
    }

    static int[] toValue(RenderedImage image) {
        if (image == null) throw new IllegalArgumentException("The image can not be null.");
        int width = image.getWidth(), height = image.getHeight();
        ColorModel model = image.getColorModel();
        if (model == null) throw new InvalidFieldValueException("The image has no color model.");
        boolean gray = model instanceof ComponentColorModel && model.getColorSpace().getType() == ColorSpace.TYPE_GRAY
            && model.getTransferType() == DataBuffer.TYPE_BYTE;
        int components = (gray ? 1 : 3) + (model.hasAlpha() ? 1 : 0);
        int[] result = new int[3 + width * height];
        result[0] = width;
        result[1] = height;
        result[2] = components;
        Raster raster = image.getData();
        int left = raster.getMinX(), top = raster.getMinY();
        Object data = null;
        int[] samples = null;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int pixel;
                if (gray) {
                    samples = raster.getPixel(left + x, top + y, samples);
                    pixel = components == 1 ? samples[0] : samples[0] << 8 | samples[1];
                } else {
                    data = raster.getDataElements(left + x, top + y, data);
                    pixel = model.getRGB(data);
                    pixel = components == 3 ? pixel & 0xffffff : pixel << 8 | pixel >>> 24;
                }
                result[3 + (height - 1 - y) * width + x] = pixel;
            }
        }
        return result;
    }

    /** Copies a part of an image to the value. The offsets are from the upper left corner. */
    static void setPart(int[] value, RenderedImage image, int width, int height, int fromX, int fromY, int toX, int toY) {
        int[] source = toValue(image);
        if (source[2] != value[2]) throw new InvalidFieldValueException("The images do not have the same number of components.");
        for (int y = 0; y < height; y++) {
            int fromRow = fromY + y, toRow = toY + y;
            if (fromRow < 0 || fromRow >= source[1] || toRow < 0 || toRow >= value[1]) continue;
            for (int x = 0; x < width; x++) {
                int fromColumn = fromX + x, toColumn = toX + x;
                if (fromColumn < 0 || fromColumn >= source[0] || toColumn < 0 || toColumn >= value[0]) continue;
                value[3 + (value[1] - 1 - toRow) * value[0] + toColumn] =
                    source[3 + (source[1] - 1 - fromRow) * source[0] + fromColumn];
            }
        }
    }
}
