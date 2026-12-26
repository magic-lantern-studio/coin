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

import org.web3d.x3d.sai.ComponentInfo;
import org.web3d.x3d.sai.InvalidExecutionContextException;
import org.web3d.x3d.sai.InvalidNameException;
import org.web3d.x3d.sai.InvalidNodeException;
import org.web3d.x3d.sai.ProfileInfo;
import org.web3d.x3d.sai.X3DExecutionContext;
import org.web3d.x3d.sai.X3DExternProtoDeclaration;
import org.web3d.x3d.sai.X3DNode;
import org.web3d.x3d.sai.X3DProtoDeclaration;
import org.web3d.x3d.sai.X3DProtoInstance;
import org.web3d.x3d.sai.X3DRoute;
import org.web3d.x3d.sai.X3DScene;

/** What is in a scene, or an instance of a prototype. */
class Context implements X3DExecutionContext {
    private final Handle handle;

    private Context(long value) {
        this.handle = new Handle(value);
    }

    static X3DExecutionContext wrap(long value) {
        return (X3DExecutionContext) Application.guard(Native.contextIsPrototype(value) ? new Context(value) : new Scene(value));
    }

    long getHandle() {
        return handle.get();
    }

    static long getHandle(X3DExecutionContext context) {
        Object object = Application.unwrap(context);
        if (!(object instanceof Context)) throw new InvalidExecutionContextException("This is not a scene of Coin.");
        return ((Context) object).getHandle();
    }

    static String check(String name) {
        if (name == null || name.isEmpty()) throw new InvalidNameException("A name is needed.");
        return name;
    }

    /** Returns null for an empty list, as the standard wants. */
    private static <T> T[] get(T[] list) {
        return list.length == 0 ? null : list;
    }

    private static X3DNode getNode(long value, String name) {
        if (value == 0) throw new InvalidNodeException("There is no node \"" + name + "\".");
        return NodeHandler.wrap(value);
    }

    @Override
    public boolean equals(Object other) {
        return other instanceof Context && Native.contextSame(getHandle(), ((Context) other).getHandle());
    }

    /** The scene can be moved to another object, so there is nothing better. */
    @Override
    public int hashCode() {
        return 1;
    }

    @Override
    public String getSpecificationVersion() {
        return Native.contextInfo(getHandle(), "version");
    }

    @Override
    public int getEncoding() {
        switch (Native.contextInfo(getHandle(), "encoding")) {
        case "VRML": return CLASSIC_VRML_ENCODING;
        case "XML": return XML_ENCODING;
        case "BINARY": return BINARY_ENCODING;
        default: return SCRIPTED_ENCODING;
        }
    }

    @Override
    public ProfileInfo getProfile() {
        return new Info.Profile(Native.contextInfo(getHandle(), "profile"));
    }

    @Override
    public ComponentInfo[] getComponents() {
        return get(Info.list(Native.contextComponents(getHandle())));
    }

    @Override
    public String getWorldURL() {
        return Native.contextInfo(getHandle(), "url");
    }

    @Override
    public X3DNode getNamedNode(String name) {
        return getNode(Native.contextNamed(getHandle(), check(name)), name);
    }

    @Override
    public X3DNode getImportedNode(String name) {
        return getNode(Native.contextImported(getHandle(), check(name)), name);
    }

    @Override
    public X3DNode createNode(String type) {
        long node = Native.contextCreate(getHandle(), check(type));
        if (node == 0) throw new InvalidNameException("There is no node type \"" + type + "\".");
        return NodeHandler.wrap(node);
    }

    @Override
    public X3DProtoInstance createProto(String name) {
        long node = Native.contextCreateProto(getHandle(), check(name));
        if (node == 0) throw new InvalidNameException("There could be no instance of the prototype \"" + name + "\".");
        return (X3DProtoInstance) NodeHandler.wrap(node);
    }

    @Override
    public void updateNamedNode(String name, X3DNode node) {
        long value = NodeHandler.getHandle(node);
        if (value == 0) throw new InvalidNodeException("There is no node.");
        Native.contextSetNamed(getHandle(), check(name), value);
    }

    @Override
    public void updateImportedNode(String exported, String name, X3DNode inline) {
        long value = NodeHandler.getHandle(inline);
        if (value == 0) throw new InvalidNodeException("There is no Inline node.");
        Native.contextSetImported(getHandle(), check(exported), check(name), value);
    }

    @Override
    public void removeNamedNode(String name) {
        long node = Native.contextNamed(getHandle(), check(name));
        if (node == 0) throw new InvalidNameException("There is no node \"" + name + "\".");
        Native.release(node);
        Native.contextSetNamed(getHandle(), name, 0);
    }

    @Override
    public void removeImportedNode(String name) {
        Native.contextSetImported(getHandle(), "", check(name), 0);
    }

    @Override
    public X3DProtoDeclaration getProtoDeclaration(String name) {
        long value = Native.contextProto(getHandle(), check(name), false);
        if (value == 0) throw new InvalidNameException("There is no prototype \"" + name + "\".");
        return (X3DProtoDeclaration) Application.guard(new Prototype(value, this));
    }

    @Override
    public void updateProtoDeclaration(String name, X3DProtoDeclaration declaration) {
        Native.contextSetProto(getHandle(), check(name), Prototype.getHandle(declaration));
    }

    @Override
    public void removeProtoDeclaration(String name) {
        Native.contextRemoveProto(getHandle(), check(name), false);
    }

    @Override
    public X3DExternProtoDeclaration getExternProtoDeclaration(String name) {
        long value = Native.contextProto(getHandle(), check(name), true);
        if (value == 0) throw new InvalidNameException("There is no external prototype \"" + name + "\".");
        return (X3DExternProtoDeclaration) Application.guard(new Prototype.External(value, this));
    }

    @Override
    public void updateExternProtoDeclaration(String name, X3DExternProtoDeclaration declaration) {
        Native.contextSetProto(getHandle(), check(name), Prototype.getHandle(declaration));
    }

    @Override
    public void removeExternProtoDeclaration(String name) {
        Native.contextRemoveProto(getHandle(), check(name), true);
    }

    @Override
    public X3DNode[] getRootNodes() {
        return get(NodeHandler.wrap(Native.contextRoots(getHandle())));
    }

    @Override
    public X3DRoute[] getRoutes() {
        long[] values = Native.contextRoutes(getHandle());
        X3DRoute[] result = new X3DRoute[values.length];
        for (int i = 0; i < values.length; i++) result[i] = Route.wrap(values[i]);
        return get(result);
    }

    @Override
    public X3DRoute addRoute(X3DNode from, String fromField, X3DNode to, String toField) {
        return Route.wrap(Native.contextAddRoute(getHandle(), NodeHandler.getHandle(from), check(fromField),
                                                 NodeHandler.getHandle(to), check(toField)));
    }

    @Override
    public void deleteRoute(X3DRoute route) {
        Native.contextDeleteRoute(getHandle(), Route.getHandle(route));
    }

    @Override
    public void dispose() {
        handle.dispose();
    }

    static final class Scene extends Context implements X3DScene {
        private Scene(long value) {
            super(value);
        }

        @Override
        public String getMetaData(String name) {
            return Native.contextGetMeta(getHandle(), name);
        }

        @Override
        public void setMetaData(String name, String value) {
            Native.contextSetMeta(getHandle(), check(name), value);
        }

        @Override
        public X3DNode getExportedNode(String name) {
            return getNode(Native.contextExported(getHandle(), check(name)), name);
        }

        @Override
        public void updateExportedNode(String name, String exported) {
            long node = Native.contextNamed(getHandle(), check(name));
            if (node == 0) throw new InvalidNameException("There is no node \"" + name + "\".");
            try {
                Native.contextSetExported(getHandle(), check(exported), node);
            } finally {
                Native.release(node);
            }
        }

        @Override
        public void removeExportedNode(String exported) {
            Native.contextSetExported(getHandle(), check(exported), 0);
        }

        @Override
        public void addRootNode(X3DNode node) {
            if (node == null) throw new InvalidNodeException("There is no node.");
            Native.contextAddRoot(getHandle(), NodeHandler.getHandle(node));
        }

        @Override
        public void removeRootNode(X3DNode node) {
            if (node == null) throw new InvalidNodeException("There is no node.");
            Native.contextRemoveRoot(getHandle(), NodeHandler.getHandle(node));
        }
    }
}
