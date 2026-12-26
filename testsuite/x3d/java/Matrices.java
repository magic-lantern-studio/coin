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

import org.web3d.x3d.sai.*;

/** Matrix3 and Matrix4. The scene has the same transformation in nodes. */
public class Matrices extends Check {
    private SFVec3f vector(String name) {
        return (SFVec3f) fields.get(name);
    }

    @Override
    protected void test() {
        Matrix4 matrix = new Matrix4();
        near(new float[] { matrix.get(0, 0), matrix.get(0, 1), matrix.get(3, 3) }, 1, 0, 1);
        SFRotation rotation = (SFRotation) fields.get("rotation"), orientation = (SFRotation) fields.get("orientation");
        matrix.setTransform(vector("translation"), rotation, vector("scale"), orientation, vector("center"));
        // Calculated with SbMatrix::setTransform().
        float[] expected = new float[16];
        ((SFMatrix4f) fields.get("expected")).getValue(expected);
        for (int i = 0; i < 16; i++) check(Math.abs(matrix.get(i / 4, i % 4) - expected[i]) < 1e-5, "element " + i + " is " + matrix.get(i / 4, i % 4));
        matrix.getTransform(vector("t"), (SFRotation) fields.get("r"), vector("s"));
        float[] value = new float[3], turn = new float[4];
        vector("s").getValue(value);
        near(value, 1, 2, 3);
        ((SFRotation) fields.get("r")).getValue(turn);
        near(turn, 0, 0.6, 0.8, 1.2);
        Matrix4 one = matrix.multiplyLeft(matrix.inverse());
        for (int i = 0; i < 16; i++) check(Math.abs(one.get(i / 4, i % 4) - (i % 5 == 0 ? 1 : 0)) < 1e-5, "inverse");
        equal(matrix.transpose().get(0, 3), matrix.get(3, 0), "transpose");
        matrix.setIdentity();
        matrix.set(3, 0, 5);
        near(matrix.multiplyRowVector(vector("scale")), 6, 2, 3);
        near(matrix.transpose().multiplyColVector(vector("scale")), 6, 2, 3);
        fails(ArrayIndexOutOfBoundsException.class, () -> matrix.get(4, 0), "an index");
        fails(ArithmeticException.class, () -> { matrix.set(0, 0, 0); matrix.inverse(); }, "no inverse");

        Matrix3 flat = new Matrix3();
        flat.setTransform((SFVec2f) fields.get("translation2"), vector("angle"), (SFVec2f) fields.get("scale2"), null, null);
        near(new float[] { flat.get(0, 0), flat.get(0, 1), flat.get(1, 0), flat.get(1, 1), flat.get(2, 0), flat.get(2, 1) },
             2 * Math.cos(0.5), 2 * Math.sin(0.5), -3 * Math.sin(0.5), 3 * Math.cos(0.5), 7, 8);
        flat.getTransform((SFVec2f) fields.get("t2"), vector("r2"), (SFVec2f) fields.get("s2"));
        float[] two = new float[2];
        ((SFVec2f) fields.get("s2")).getValue(two);
        near(two, 2, 3);
        vector("r2").getValue(value);
        near(value, 0, 0, 0.5);
    }
}
