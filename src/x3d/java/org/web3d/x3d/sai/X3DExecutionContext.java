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

/** A scene, or what is in an instance of a prototype. */
public interface X3DExecutionContext {
    int NO_SCENE = 0;
    int SCRIPTED_ENCODING = 1;
    int ASCII_ENCODING = 2;
    int CLASSIC_VRML_ENCODING = 3;
    int XML_ENCODING = 4;
    int BINARY_ENCODING = 5;
    int BIFS_ENCODING = 6;
    int LAST_STD_ENCODING = 100;

    /** Returns a version such as "3.3". */
    String getSpecificationVersion() throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** Returns a value such as XML_ENCODING. */
    int getEncoding() throws InvalidExecutionContextException, InvalidOperationTimingException;

    ProfileInfo getProfile() throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** Returns null if there are none. */
    ComponentInfo[] getComponents() throws InvalidExecutionContextException, InvalidOperationTimingException;

    String getWorldURL() throws InvalidExecutionContextException, InvalidOperationTimingException;

    X3DNode getNamedNode(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, NodeUnavailableException,
               InvalidNodeException;

    X3DNode getImportedNode(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, NodeUnavailableException,
               InvalidNodeException;

    X3DNode createNode(String type)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    X3DProtoInstance createProto(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void updateNamedNode(String name, X3DNode node)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException,
               ImportedNodeException;

    /** Imports what an Inline node exports, like IMPORT inline.exported AS name. */
    void updateImportedNode(String exported, String name, X3DNode inline)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException,
               ImportedNodeException;

    void removeNamedNode(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void removeImportedNode(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    X3DProtoDeclaration getProtoDeclaration(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void updateProtoDeclaration(String name, X3DProtoDeclaration declaration)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    void removeProtoDeclaration(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException;

    X3DExternProtoDeclaration getExternProtoDeclaration(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNameException,
               URLUnavailableException;

    void updateExternProtoDeclaration(String name, X3DExternProtoDeclaration declaration)
        throws InvalidExecutionContextException, InvalidOperationTimingException;

    void removeExternProtoDeclaration(String name)
        throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** Returns null if there are none. */
    X3DNode[] getRootNodes() throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** Returns null if there are none. */
    X3DRoute[] getRoutes() throws InvalidExecutionContextException, InvalidOperationTimingException;

    X3DRoute addRoute(X3DNode from, String fromField, X3DNode to, String toField)
        throws InvalidExecutionContextException, InvalidOperationTimingException, InvalidNodeException,
               InvalidFieldException;

    void deleteRoute(X3DRoute route) throws InvalidExecutionContextException, InvalidOperationTimingException;

    /** The object can not be used any more. */
    void dispose() throws InvalidOperationTimingException;
}
