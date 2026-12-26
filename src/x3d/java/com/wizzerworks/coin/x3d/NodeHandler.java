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

import java.awt.Font;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import org.web3d.x3d.sai.InvalidFieldException;
import org.web3d.x3d.sai.InvalidFieldValueException;
import org.web3d.x3d.sai.InvalidNodeException;
import org.web3d.x3d.sai.MFNode;
import org.web3d.x3d.sai.X3DField;
import org.web3d.x3d.sai.X3DFontStyleNode;
import org.web3d.x3d.sai.X3DNode;
import org.web3d.x3d.sai.X3DNodeTypes;

/**
 * Implements the interfaces of all nodes. The names of the methods are made from those
 * of the fields, so only those need code which have another name.
 */
final class NodeHandler implements InvocationHandler {
    /** Methods, without get, set or is, whose fields have another name. */
    private static final Map<String, String> NAMES = new HashMap<>();

    static {
        NAMES.put("IsSolid", "solid");
        NAMES.put("IsCCW", "ccw");
        NAMES.put("Duration", "duration_changed");
        NAMES.put("TrackPoint", "trackPoint_changed");
        NAMES.put("UnPauseTime", "resumeTime");
        NAMES.put("Standard", "reference");
        NAMES.put("Text", "string");
        NAMES.put("NumText", "string");
        NAMES.put("NumColors", "color");
        NAMES.put("NumCoordinates", "point");
        NAMES.put("NumNormals", "vector");
        NAMES.put("NumKeys", "key");
        NAMES.put("NumUrls", "url");
    }

    private final Handle handle;
    private final long key;
    private final String name;
    /** Whether it is an instance of a prototype. */
    private final boolean instance;
    private final List<String> types;
    /** The fields for the names of methods which have been used. */
    private final Map<String, FieldHandler> fields = new HashMap<>();

    private NodeHandler(long value, String[] info) {
        this.handle = new Handle(value);
        this.key = Native.nodeKey(value);
        this.name = info[0];
        this.instance = info[1].equals("true");
        this.types = Arrays.asList(info).subList(3, info.length);
    }

    static X3DNode wrap(long value) {
        if (value == 0) return null;
        String[] info = Native.nodeTypes(value);
        NodeHandler handler = new NodeHandler(value, info);
        List<String> interfaces = new ArrayList<>();
        // The first type is the node itself, which is in the package of its component.
        String type = info.length > 3 ? info[3] : "X3DNode";
        if (handler.instance) {
            interfaces.add("X3DProtoInstance");
            type = "";
        } else {
            interfaces.add(info[2] + "." + type);
            interfaces.addAll(handler.types);
            interfaces.add("X3DNode");
        }
        return (X3DNode) Proxies.create("node " + type, interfaces, handler);
    }

    static X3DNode[] wrap(long[] values) {
        X3DNode[] result = new X3DNode[values.length];
        for (int i = 0; i < values.length; i++) result[i] = wrap(values[i]);
        return result;
    }

    private static NodeHandler getHandler(Object node) {
        InvocationHandler handler = node != null && Proxy.isProxyClass(node.getClass()) ? Proxy.getInvocationHandler(node) : null;
        return handler instanceof NodeHandler ? (NodeHandler) handler : null;
    }

    /** Returns 0 for null. */
    static long getHandle(Object node) {
        if (node == null) return 0;
        NodeHandler handler = getHandler(node);
        if (handler == null) throw new InvalidFieldValueException("This is not a node of Coin.");
        if (handler.handle.get() == 0) throw new InvalidNodeException("The node has been disposed.");
        return handler.handle.get();
    }

    @Override
    public Object invoke(Object proxy, Method method, Object[] arguments) throws Throwable {
        if (Application.isForeign()) return Application.call(0, () -> invokeHere(proxy, method, arguments));
        return invokeHere(proxy, method, arguments);
    }

    private Object invokeHere(Object proxy, Method method, Object[] arguments) {
        Object first = arguments == null ? null : arguments[0];
        switch (method.getName()) {
        case "equals": {
            NodeHandler other = getHandler(first);
            return other != null && other.key == key;
        }
        case "hashCode": return Long.hashCode(key);
        case "toString": return name;
        case "getNodeName": check(); return name;
        case "getNodeType": check(); return instance ? new int[] { X3DNodeTypes.X3DProtoInstance } : getNumbers();
        case "getImplementationTypes": check(); return getNumbers();
        case "getFieldDefinitions": {
            Definition[] result = Definition.list(Native.nodeFields(handle.get()));
            return result.length == 0 ? null : result;
        }
        case "getField": return getField((String) first).getField();
        case "realize": check(); return null;
        case "isRealized": check(); return true;
        case "dispose": handle.dispose(); return null;
        case "addChild": changeChild(first, true); return null;
        case "removeChild": changeChild(first, false); return null;
        case "getNumLoops":
        case "setNumLoops": throw new InvalidFieldException("X3D has no field \"numLoops\".");
        case "getNumComponents":
            // Some nodes of shaders have a field with this name.
            if (types.contains("X3DColorNode")) return getField("color").getType().width;
            if (types.contains("X3DTextureCoordinateNode")) return getField("point").getType().width;
            break;
        case "isBound": return getField("isBound").read();
        default: break;
        }
        if (types.contains("X3DFontStyleNode") && method.getDeclaringClass() == X3DFontStyleNode.class) return invokeFont(method);
        return invokeField(method, first);
    }

    /** The fields addChildren and removeChildren would only have the last of several nodes. */
    private void changeChild(Object child, boolean add) {
        if (child == null) throw new InvalidNodeException("A node is needed.");
        MFNode children = (MFNode) getField("children").getField();
        X3DNode[] nodes = new X3DNode[children.size()];
        children.getValue(nodes);
        int index = Arrays.asList(nodes).indexOf(child);
        if (add && index < 0) children.append((X3DNode) child);
        else if (!add && index >= 0) children.remove(index);
    }

    private void check() {
        Native.nodeKey(handle.get());
    }

    private int[] getNumbers() {
        int[] result = new int[types.size()];
        int count = 0;
        for (String type : types) {
            try {
                result[count] = X3DNodeTypes.class.getField(type).getInt(null);
                count++;
            } catch (ReflectiveOperationException unknown) {
                // Such as X3DNode, or the node itself.
                continue;
            }
        }
        return Arrays.copyOf(result, count);
    }

    private FieldHandler getField(String field) {
        FieldHandler result = findField(field);
        if (result == null) throw new InvalidFieldException("The node " + name + " has no field \"" + field + "\".");
        return result;
    }

    /** Returns null if there is no such field. */
    private FieldHandler findField(String field) {
        if (field == null) throw new InvalidFieldException("A name is needed.");
        long value = Native.nodeField(handle.get(), field);
        return value == 0 ? null : FieldHandler.create(value, false);
    }

    private Object invokeField(Method method, Object value) {
        String text = method.getName();
        boolean set = text.startsWith("set");
        // Others are addChildren and removeChildren.
        String property = text.startsWith("get") || set ? text.substring(3) : text;
        boolean number = !set && text.startsWith("getNum") && method.getParameterCount() == 0 && method.getReturnType() == int.class;
        check();
        FieldHandler field = fields.get(text);
        if (field == null) {
            field = findField(property, set);
            if (field == null && number) field = findField(property.substring(3), false);
            if (field != null) fields.put(text, field);
        }
        if (field == null) throw new InvalidFieldException("The node " + name + " has no field for " + text + "().");
        if (number && field.getType().multi) return field.size();
        if (set || text.equals(property)) field.write(value, -1);
        else if (method.getParameterCount() == 0) return field.read();
        else field.read(value);
        return null;
    }

    private FieldHandler findField(String property, boolean set) {
        String plain = Character.toLowerCase(property.charAt(0)) + property.substring(1);
        List<String> names = new ArrayList<>();
        // An event for set_coordIndex would only be processed after the function, unlike coordIndex.
        names.add(plain);
        if (set) names.add("set_" + plain);
        if (property.endsWith("Changed")) names.add(plain.substring(0, plain.length() - 7) + "_changed");
        if (NAMES.containsKey(property)) names.add(NAMES.get(property));
        if (property.equals("Standard")) names.add("standard");
        for (String candidate : names) {
            FieldHandler field = findField(candidate);
            if (field != null) return field;
        }
        return null;
    }

    // *** Fonts

    private List<String> getStrings(String field) {
        FieldHandler handler = getField(field);
        String[] result = new String[handler.size()];
        handler.read(result);
        return Arrays.asList(result);
    }

    private Object invokeFont(Method method) {
        switch (method.getName()) {
        case "getFont": {
            String style = (String) getField("style").read();
            int number = style.equals("BOLD") ? X3DFontStyleNode.BOLD_STYLE : style.equals("ITALIC") ? X3DFontStyleNode.ITALIC_STYLE
                : style.equals("BOLDITALIC") ? X3DFontStyleNode.BOLDITALIC_STYLE : X3DFontStyleNode.PLAIN_STYLE;
            List<String> families = getStrings("family");
            String family = families.isEmpty() ? "SERIF" : families.get(0);
            family = family.equals("SERIF") ? Font.SERIF : family.equals("SANS") ? Font.SANS_SERIF
                : family.equals("TYPEWRITER") ? Font.MONOSPACED : family;
            return new Font(Collections.singletonMap(java.awt.font.TextAttribute.FAMILY, family)).deriveFont(number, getSize());
        }
        case "getHorizontalJustification": return getJustification((Boolean) getField("horizontal").read() ? 0 : 1);
        case "getVerticalJustification": return getJustification((Boolean) getField("horizontal").read() ? 1 : 0);
        case "getSize": return getSize();
        case "isTopToBottom": return getField("topToBottom").read();
        case "isLeftToRight": return getField("leftToRight").read();
        default: return invokeField(method, null);
        }
    }

    private float getSize() {
        FieldHandler field = findField("size");
        return (Float) (field == null ? getField("pointSize") : field).read();
    }

    /** The first value of the field is for the direction in which the text is written. */
    private int getJustification(int index) {
        List<String> values = getStrings("justify");
        String value = values.size() > index ? values.get(index) : "";
        switch (value) {
        case "MIDDLE": return X3DFontStyleNode.MIDDLE_JUSTIFY;
        case "END": return X3DFontStyleNode.END_JUSTIFY;
        case "FIRST": return X3DFontStyleNode.FIRST_JUSTIFY;
        case "BEGIN": return X3DFontStyleNode.BEGIN_JUSTIFY;
        default: return index == 0 ? X3DFontStyleNode.BEGIN_JUSTIFY : X3DFontStyleNode.FIRST_JUSTIFY;
        }
    }
}
