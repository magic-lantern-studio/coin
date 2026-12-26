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

import java.lang.reflect.Array;
import java.util.HashMap;
import java.util.Map;

import org.web3d.x3d.sai.InvalidFieldValueException;
import org.web3d.x3d.sai.X3DFieldTypes;

/**
 * Converts between what the methods of the fields use, and the arrays the functions
 * of Coin use. Those are boolean[], int[], float[], double[], String[], or long[] with
 * the handles of nodes. An image is an int[] with its width, height, number of
 * components, and pixels.
 */
final class Values {
    private static final Map<String, Values> TYPES = new HashMap<>();

    static {
        add("Bool", boolean.class, 1);
        add("Int32", int.class, 1);
        add("Float", float.class, 1);
        add("Double", double.class, 1);
        add("Time", double.class, 1);
        add("String", String.class, 1);
        add("Node", long.class, 1);
        add("Image", int.class, 0);
        add("Color", float.class, 3);
        add("ColorRGBA", float.class, 4);
        add("Rotation", float.class, 4);
        add("Vec2f", float.class, 2);
        add("Vec3f", float.class, 3);
        add("Vec4f", float.class, 4);
        add("Vec2d", double.class, 2);
        add("Vec3d", double.class, 3);
        add("Vec4d", double.class, 4);
        add("Matrix3f", float.class, 9);
        add("Matrix3d", double.class, 9);
        add("Matrix4f", float.class, 16);
        add("Matrix4d", double.class, 16);
    }

    /** Such as "MFVec3f". */
    final String name;
    /** The value in X3DFieldTypes. */
    final int number;
    final boolean multi;
    final boolean time;
    final boolean image;
    final Class<?> element;
    /** How many elements a value has. */
    final int width;

    private Values(String name, boolean multi, Class<?> element, int width) {
        this.name = name;
        this.multi = multi;
        this.time = name.endsWith("Time");
        this.image = name.endsWith("Image");
        this.element = element;
        this.width = width;
        try {
            this.number = X3DFieldTypes.class.getField(name.toUpperCase(java.util.Locale.ROOT)).getInt(null);
        } catch (ReflectiveOperationException problem) {
            throw new IllegalStateException(problem);
        }
    }

    private static void add(String name, Class<?> element, int width) {
        TYPES.put("SF" + name, new Values("SF" + name, false, element, width));
        TYPES.put("MF" + name, new Values("MF" + name, true, element, width));
    }

    static Values get(String name) {
        Values result = TYPES.get(name);
        if (result == null) throw new IllegalStateException(name);
        return result;
    }

    /** Returns one value, or several if num is not negative or the parameter is an array for several. */
    Object flatten(Object value, int num) {
        if (element == long.class) return flattenNodes(value, num);
        if (value == null) throw new IllegalArgumentException("The value of a field can not be null.");
        if (!value.getClass().isArray()) {
            Object result = Array.newInstance(element, 1);
            Array.set(result, 0, time && value instanceof Long ? (Long) value / 1000.0 : value);
            return result;
        }
        if (image) return checkImages((int[]) value);
        int length = Array.getLength(value);
        if (value.getClass().getComponentType().isArray()) {
            int count = num < 0 ? length : num;
            check(length >= count);
            Object result = Array.newInstance(element, count * width);
            for (int i = 0; i < count; i++) {
                Object row = Array.get(value, i);
                check(row != null && Array.getLength(row) >= width);
                System.arraycopy(row, 0, result, i * width, width);
            }
            return result;
        }
        int count = num >= 0 ? num * width : multi ? length : width;
        check(length >= count && count % width == 0);
        if (value instanceof long[]) {
            double[] result = new double[count];
            for (int i = 0; i < count; i++) result[i] = ((long[]) value)[i] / 1000.0;
            return result;
        }
        Object result = Array.newInstance(element, count);
        System.arraycopy(value, 0, result, 0, count);
        return result;
    }

    private static long[] flattenNodes(Object value, int num) {
        if (!(value instanceof Object[])) return new long[] { NodeHandler.getHandle(value) };
        Object[] nodes = (Object[]) value;
        int count = num < 0 ? nodes.length : num;
        check(nodes.length >= count);
        long[] result = new long[count];
        for (int i = 0; i < count; i++) result[i] = NodeHandler.getHandle(nodes[i]);
        return result;
    }

    private int[] checkImages(int[] value) {
        int images = 0;
        long next = 0;
        while (next < value.length) {
            int start = (int) next;
            check(value.length >= start + 3 && value[start] >= 0 && value[start + 1] >= 0 && value[start + 2] >= 0
                  && value[start + 2] <= 4);
            next = start + 3L + (long) value[start] * value[start + 1];
            images++;
        }
        check(next == value.length && (multi || images == 1));
        return value.clone();
    }

    private static void check(boolean ok) {
        if (!ok) throw new InvalidFieldValueException("The array does not have the length which is needed for the field.");
    }

    /** Returns a single value which is not an array. */
    Object getSingle(Object values) {
        Object result = Array.get(values, 0);
        return element == long.class ? NodeHandler.wrap((Long) result) : result;
    }

    /** Copies as many values as there are in both arrays. */
    void copy(Object values, Object target) {
        int length = Array.getLength(values);
        int size = Array.getLength(target);
        if (element == long.class) {
            for (int i = 0; i < length; i++) {
                Object node = NodeHandler.wrap(((long[]) values)[i]);
                if (i < size) Array.set(target, i, node);
            }
        } else if (target.getClass().getComponentType().isArray()) {
            for (int i = 0; i < size && i < length / width; i++) {
                Object row = Array.get(target, i);
                System.arraycopy(values, i * width, row, 0, Math.min(width, Array.getLength(row)));
            }
        } else {
            System.arraycopy(values, 0, target, 0, Math.min(length, size));
        }
    }
}
