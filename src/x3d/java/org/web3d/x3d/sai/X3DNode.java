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
 * The base interface of all nodes. The methods of X3DMetadataObject are for nodes which
 * have such fields; others throw an InvalidFieldException.
 */
public interface X3DNode extends X3DMetadataObject {
    /** Returns the type of the node, or the name of the prototype. */
    String getNodeName() throws InvalidNodeException;

    /** Returns null if there are none. */
    X3DFieldDefinition[] getFieldDefinitions() throws InvalidNodeException;

    /** The node is complete. Nodes in Coin can be used without this. */
    void realize() throws InvalidNodeException;

    boolean isRealized() throws InvalidNodeException;

    /** Returns values such as X3DNodeTypes.X3DGroupingNode. */
    int[] getNodeType() throws InvalidNodeException;

    X3DField getField(String name) throws InvalidFieldException, InvalidNodeException;

    /** The object can not be used any more. This does not change the scene. */
    void dispose() throws InvalidNodeException;
}
