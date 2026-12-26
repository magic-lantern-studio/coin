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

/** A scene. */
public interface X3DScene extends X3DExecutionContext {
    /** Returns null if there is no such value. */
    String getMetaData(String name) throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** Removes the value if it is null. */
    void setMetaData(String name, String value)
        throws InvalidExecutionContextException, InvalidOperationTimingException;

    X3DNode getExportedNode(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, NodeUnavailableException,
               InvalidNodeException;

    /** Exports a node with a DEF name, like EXPORT name AS exported. */
    void updateExportedNode(String name, String exported)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void removeExportedNode(String exported)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void addRootNode(X3DNode node)
        throws InvalidExecutionContextException, InvalidOperationTimingException, NodeInUseException,
               InsufficientCapabilitiesException;

    void removeRootNode(X3DNode node) throws InvalidExecutionContextException, InvalidOperationTimingException;
}
