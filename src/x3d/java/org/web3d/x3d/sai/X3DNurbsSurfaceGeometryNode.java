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

/** The abstract type X3DNurbsSurfaceGeometryNode. */
public interface X3DNurbsSurfaceGeometryNode extends X3DParametricGeometryNode {
    X3DNode getControlPoint();

    void setControlPoint(X3DCoordinateNode value);

    void setControlPoint(X3DProtoInstance value) throws InvalidFieldValueException;

    boolean getSolid();

    void setSolid(boolean value);

    X3DNode getTexCoord();

    void setTexCoord(X3DNode value);

    boolean getUClosed();

    void setUClosed(boolean value);

    int getUDimension();

    void setUDimension(int value);

    int getNumUKnot();

    void getUKnot(double[] value);

    void setUKnot(double[] value);

    int getUOrder();

    void setUOrder(int value);

    int getUTessellation();

    void setUTessellation(int value);

    boolean getVClosed();

    void setVClosed(boolean value);

    int getVDimension();

    void setVDimension(int value);

    int getNumVKnot();

    void getVKnot(double[] value);

    void setVKnot(double[] value);

    int getVOrder();

    void setVOrder(int value);

    int getVTessellation();

    void setVTessellation(int value);

    int getNumWeight();

    void getWeight(double[] value);

    void setWeight(double[] value);
}
