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

/** The abstract type X3DPickSensorNode. */
public interface X3DPickSensorNode extends X3DSensorNode {
    String getIntersectionType();

    void setIntersectionType(String value);

    String getMatchCriterion();

    void setMatchCriterion(String value);

    int getNumObjectType();

    void getObjectType(String[] value);

    void setObjectType(String[] value);

    int getNumPickedGeometry();

    void getPickedGeometry(X3DNode[] value);

    X3DNode getPickingGeometry();

    void setPickingGeometry(X3DGeometryNode value);

    void setPickingGeometry(X3DProtoInstance value) throws InvalidFieldValueException;

    int getNumPickTarget();

    void getPickTarget(X3DNode[] value);

    void setPickTarget(X3DNode[] value);

    String getSortOrder();

    void setSortOrder(String value);
}
