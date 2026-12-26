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
 * A matrix with 4 rows and columns, which is the identity matrix at first. The
 * translation is in the last row.
 */
public class Matrix4 {
    private double[] values = MatrixMath.identity(4);

    public Matrix4() {
    }

    private Matrix4(double[] values) {
        this.values = values;
    }

    public void setIdentity() {
        values = MatrixMath.identity(4);
    }

    public void set(int row, int column, float value) {
        values[index(row, column)] = value;
    }

    public float get(int row, int column) {
        return (float) values[index(row, column)];
    }

    /** Sets the matrix of a Transform node with these values. Each can be null. */
    public void setTransform(SFVec3f translation, SFRotation rotation, SFVec3f scale, SFRotation scaleOrientation,
                             SFVec3f center) {
        values = MatrixMath.compose(vector(translation, 0.0), turn(rotation), vector(scale, 1.0), turn(scaleOrientation),
                                    vector(center, 0.0));
    }

    /** Copies the parts of the matrix to the fields. Each can be null. */
    public void getTransform(SFVec3f translation, SFRotation rotation, SFVec3f scale) {
        double[] factors = new double[3];
        double[] v = values;
        double[] turn = MatrixMath.decompose(
            new double[] { v[0], v[1], v[2], v[4], v[5], v[6], v[8], v[9], v[10] }, factors);
        if (translation != null) translation.setValue(floats(v[12], v[13], v[14]));
        if (rotation != null) rotation.setValue(floats(MatrixMath.axisAngle(turn)));
        if (scale != null) scale.setValue(floats(factors));
    }

    /** Returns another matrix. Throws an ArithmeticException if this has no inverse. */
    public Matrix4 inverse() {
        return new Matrix4(MatrixMath.invert(values, 4));
    }

    public Matrix4 transpose() {
        return new Matrix4(MatrixMath.transpose(values, 4));
    }

    /** Returns mat multiplied with this matrix. */
    public Matrix4 multiplyLeft(Matrix4 mat) {
        return new Matrix4(MatrixMath.multiply(mat.values, values, 4));
    }

    /** Returns this matrix multiplied with mat. */
    public Matrix4 multiplyRight(Matrix4 mat) {
        return new Matrix4(MatrixMath.multiply(values, mat.values, 4));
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
        return MatrixMath.transform(values, value, 4, row);
    }

    private static float[] floats(double... values) {
        float[] result = new float[values.length];
        for (int i = 0; i < values.length; i++) result[i] = (float) values[i];
        return result;
    }

    private static int index(int row, int column) {
        if (row < 0 || row >= 4 || column < 0 || column >= 4) throw new ArrayIndexOutOfBoundsException();
        return row * 4 + column;
    }

    private static double[] vector(SFVec3f field, double other) {
        double[] result = { other, other, other };
        if (field == null) return result;
        float[] value = new float[3];
        field.getValue(value);
        for (int i = 0; i < value.length; i++) result[i] = value[i];
        return result;
    }

    private static double[] turn(SFRotation field) {
        if (field == null) return MatrixMath.identity(3);
        float[] value = new float[4];
        field.getValue(value);
        return MatrixMath.rotation(value[0], value[1], value[2], value[3]);
    }
}
