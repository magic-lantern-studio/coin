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

/** What Matrix3 and Matrix4 have in common. The values are row by row, for vectors which are rows. */
final class MatrixMath {
    private MatrixMath() {
    }

    static double[] identity(int size) {
        double[] result = new double[size * size];
        for (int i = 0; i < size; i++) result[i * size + i] = 1.0;
        return result;
    }

    static double[] multiply(double[] a, double[] b, int size) {
        double[] result = new double[size * size];
        for (int r = 0; r < size; r++) {
            for (int c = 0; c < size; c++) {
                for (int k = 0; k < size; k++) result[r * size + c] += a[r * size + k] * b[k * size + c];
            }
        }
        return result;
    }

    static double[] transpose(double[] m, int size) {
        double[] result = new double[size * size];
        for (int i = 0; i < result.length; i++) result[i] = m[i % size * size + i / size];
        return result;
    }

    /** Uses Gauss-Jordan elimination. */
    static double[] invert(double[] m, int size) {
        double[] a = m.clone();
        double[] result = identity(size);
        for (int c = 0; c < size; c++) {
            int pivot = c;
            for (int r = c + 1; r < size; r++) {
                if (Math.abs(a[r * size + c]) > Math.abs(a[pivot * size + c])) pivot = r;
            }
            double value = a[pivot * size + c];
            if (value == 0.0 || Double.isNaN(value)) throw new ArithmeticException("The matrix has no inverse.");
            for (double[] list : new double[][] { a, result }) {
                for (int k = 0; k < size; k++) {
                    double other = list[c * size + k];
                    list[c * size + k] = list[pivot * size + k] / value;
                    if (pivot != c) list[pivot * size + k] = other;
                }
            }
            for (int r = 0; r < size; r++) {
                double factor = a[r * size + c];
                if (r == c || factor == 0.0) continue;
                for (double[] list : new double[][] { a, result }) {
                    for (int k = 0; k < size; k++) list[r * size + k] -= factor * list[c * size + k];
                }
            }
        }
        return result;
    }

    /** Multiplies a point with the matrix, or the matrix with the point. */
    static float[] transform(double[] m, float[] point, int size, boolean row) {
        double[] result = new double[size];
        for (int i = 0; i < size; i++) {
            for (int k = 0; k < size; k++) {
                result[i] += (k < size - 1 ? point[k] : 1.0) * (row ? m[k * size + i] : m[i * size + k]);
            }
        }
        double w = result[size - 1];
        float[] values = new float[point.length];
        for (int i = 0; i < size - 1; i++) values[i] = (float) (w != 0.0 ? result[i] / w : result[i]);
        return values;
    }

    /** Returns a matrix of 3 x 3 elements for an axis and angle. */
    static double[] rotation(double x, double y, double z, double angle) {
        double length = Math.sqrt(x * x + y * y + z * z);
        if (length == 0.0) return identity(3);
        x /= length;
        y /= length;
        z /= length;
        double s = Math.sin(angle), c = Math.cos(angle), t = 1.0 - c;
        return new double[] {
            t * x * x + c, t * x * y + s * z, t * x * z - s * y,
            t * x * y - s * z, t * y * y + c, t * y * z + s * x,
            t * x * z + s * y, t * y * z - s * x, t * z * z + c
        };
    }

    /** Returns the axis and angle. */
    static double[] axisAngle(double[] m) {
        double x = m[5] - m[7], y = m[6] - m[2], z = m[1] - m[3];
        double sine = Math.sqrt(x * x + y * y + z * z);
        double angle = Math.atan2(sine, m[0] + m[4] + m[8] - 1.0);
        if (sine > 1e-6) return new double[] { x / sine, y / sine, z / sine, angle };
        if (angle < 1.0) return new double[] { 0.0, 0.0, 1.0, 0.0 };
        // For half a turn, the matrix is 2 * axis * axis - 1.
        int i = m[0] >= m[4] && m[0] >= m[8] ? 0 : m[4] >= m[8] ? 1 : 2;
        double[] axis = new double[4];
        axis[i] = Math.sqrt(Math.max(0.0, (m[i * 4] + 1.0) / 2.0));
        for (int k = 0; k < 3; k++) if (k != i) axis[k] = (m[i * 3 + k] + m[k * 3 + i]) / (4.0 * axis[i]);
        axis[3] = angle;
        return axis;
    }

    /**
     * Returns the rotation of a matrix of 3 x 3 elements, and sets the scale factors.
     * The matrix is a symmetric one, which scales, multiplied with the rotation.
     */
    static double[] decompose(double[] m, double[] scale) {
        double[] rotation = m.clone();
        double determinant = m[0] * (m[4] * m[8] - m[5] * m[7]) - m[1] * (m[3] * m[8] - m[5] * m[6])
            + m[2] * (m[3] * m[7] - m[4] * m[6]);
        if (determinant == 0.0 || Double.isNaN(determinant)) {
            for (int r = 0; r < 3; r++) scale[r] = Math.sqrt(m[r * 3] * m[r * 3] + m[r * 3 + 1] * m[r * 3 + 1] + m[r * 3 + 2] * m[r * 3 + 2]);
            return identity(3);
        }
        for (int step = 0; step < 100; step++) {
            double[] other = transpose(invert(rotation, 3), 3);
            double change = 0.0;
            for (int i = 0; i < 9; i++) {
                double value = (rotation[i] + other[i]) / 2.0;
                change = Math.max(change, Math.abs(value - rotation[i]));
                rotation[i] = value;
            }
            if (change < 1e-14) break;
        }
        if (determinant < 0.0) for (int i = 0; i < 9; i++) rotation[i] = -rotation[i];
        // The scale factors are the eigenvalues of the other part.
        double[] s = multiply(m, transpose(rotation, 3), 3);
        for (int sweep = 0; sweep < 50; sweep++) {
            double rest = Math.abs(s[1]) + Math.abs(s[2]) + Math.abs(s[5]);
            if (rest < 1e-12 * (Math.abs(s[0]) + Math.abs(s[4]) + Math.abs(s[8]))) break;
            for (int p = 0; p < 2; p++) {
                for (int q = p + 1; q < 3; q++) {
                    if (s[p * 3 + q] == 0.0) continue;
                    double theta = (s[q * 4] - s[p * 4]) / (2.0 * s[p * 3 + q]);
                    double t = (theta >= 0.0 ? 1.0 : -1.0) / (Math.abs(theta) + Math.sqrt(theta * theta + 1.0));
                    double c = 1.0 / Math.sqrt(t * t + 1.0);
                    double[] turn = identity(3);
                    turn[p * 4] = c;
                    turn[q * 4] = c;
                    turn[p * 3 + q] = t * c;
                    turn[q * 3 + p] = -t * c;
                    s = multiply(multiply(transpose(turn, 3), s, 3), turn, 3);
                }
            }
        }
        for (int i = 0; i < 3; i++) scale[i] = s[i * 4];
        return rotation;
    }

    /** Combines the parts as the Transform node does. The rotations are matrices of 3 x 3 elements. */
    static double[] compose(double[] translation, double[] rotation, double[] scale, double[] orientation,
                            double[] center) {
        double[] m = identity(3);
        for (int i = 0; i < 3; i++) m[i * 4] = scale[i];
        m = multiply(multiply(multiply(transpose(orientation, 3), m, 3), orientation, 3), rotation, 3);
        double[] result = identity(4);
        for (int c = 0; c < 3; c++) {
            result[12 + c] = translation[c] + center[c];
            for (int r = 0; r < 3; r++) {
                result[r * 4 + c] = m[r * 3 + c];
                result[12 + c] -= center[r] * m[r * 3 + c];
            }
        }
        return result;
    }
}
