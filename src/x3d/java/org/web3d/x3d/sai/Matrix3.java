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

/**
 * A matrix with 3 rows and columns, which is the identity matrix at first. The
 * translation is in the last row. It is for two dimensions, so that the rotations
 * are given by the angle in radians, which is the last value of the SFVec3f.
 */
public class Matrix3 {
    private double[] values = MatrixMath.identity(3);

    public Matrix3() {
    }

    private Matrix3(double[] values) {
        this.values = values;
    }

    public void setIdentity() {
        values = MatrixMath.identity(3);
    }

    public void set(int row, int column, float value) {
        values[index(row, column)] = value;
    }

    public float get(int row, int column) {
        return (float) values[index(row, column)];
    }

    /** Sets the matrix of a Transform node with these values. Each can be null. */
    public void setTransform(SFVec2f translation, SFVec3f rotation, SFVec2f scale, SFVec3f scaleOrientation,
                             SFVec2f center) {
        double[] m = MatrixMath.compose(vector(translation, 0.0), turn(rotation), vector(scale, 1.0), turn(scaleOrientation),
                                        vector(center, 0.0));
        values = new double[] { m[0], m[1], 0.0, m[4], m[5], 0.0, m[12], m[13], 1.0 };
    }

    /** Copies the parts of the matrix to the fields. Each can be null. */
    public void getTransform(SFVec2f translation, SFVec3f rotation, SFVec2f scale) {
        double[] factors = new double[3];
        double[] turn = MatrixMath.decompose(
            new double[] { values[0], values[1], 0.0, values[3], values[4], 0.0, 0.0, 0.0, 1.0 }, factors);
        if (translation != null) translation.setValue(new float[] { (float) values[6], (float) values[7] });
        if (rotation != null) rotation.setValue(new float[] { 0.0f, 0.0f, (float) Math.atan2(turn[1], turn[0]) });
        if (scale != null) scale.setValue(new float[] { (float) factors[0], (float) factors[1] });
    }

    /** Returns another matrix. Throws an ArithmeticException if this has no inverse. */
    public Matrix3 inverse() {
        return new Matrix3(MatrixMath.invert(values, 3));
    }

    public Matrix3 transpose() {
        return new Matrix3(MatrixMath.transpose(values, 3));
    }

    /** Returns mat multiplied with this matrix. */
    public Matrix3 multiplyLeft(Matrix3 mat) {
        return new Matrix3(MatrixMath.multiply(mat.values, values, 3));
    }

    /** Returns this matrix multiplied with mat. */
    public Matrix3 multiplyRight(Matrix3 mat) {
        return new Matrix3(MatrixMath.multiply(values, mat.values, 3));
    }

    /** Returns the vector, as a row, multiplied with this matrix. */
    public float[] multiplyRowVector(SFVec3f vec) {
        return multiply(vec, true);
    }

    /** Returns this matrix multiplied with the vector, as a column. */
    public float[] multiplyColVector(SFVec3f vec) {
        return multiply(vec, false);
    }

    private float[] multiply(SFVec3f vec, boolean row) {
        float[] value = new float[3];
        vec.getValue(value);
        float[] result = new float[3];
        for (int i = 0; i < 3; i++) {
            double sum = 0.0;
            for (int k = 0; k < 3; k++) sum += value[k] * (row ? values[k * 3 + i] : values[i * 3 + k]);
            result[i] = (float) sum;
        }
        return result;
    }

    private static int index(int row, int column) {
        if (row < 0 || row >= 3 || column < 0 || column >= 3) throw new ArrayIndexOutOfBoundsException();
        return row * 3 + column;
    }

    private static double[] vector(SFVec2f field, double other) {
        double[] result = { other, other, other };
        if (field == null) return result;
        float[] value = new float[2];
        field.getValue(value);
        for (int i = 0; i < value.length; i++) result[i] = value[i];
        return result;
    }

    private static double[] turn(SFVec3f field) {
        if (field == null) return MatrixMath.identity(3);
        float[] value = new float[3];
        field.getValue(value);
        return MatrixMath.rotation(0.0, 0.0, 1.0, value[2]);
    }
}
