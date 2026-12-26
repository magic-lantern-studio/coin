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

import java.awt.image.RenderedImage;
import java.lang.reflect.Array;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

import org.web3d.x3d.sai.InvalidFieldException;
import org.web3d.x3d.sai.X3DField;
import org.web3d.x3d.sai.X3DFieldEvent;
import org.web3d.x3d.sai.X3DFieldEventListener;
import org.web3d.x3d.sai.X3DFieldTypes;

/** Implements the interfaces of all types of fields. */
final class FieldHandler implements InvocationHandler {
    private final Handle handle;
    private final Definition definition;
    private final Values type;
    private final long nodeKey;
    /** It is one of the fields a script has, whose events are given to it by the engine. */
    private final boolean own;
    private final List<X3DFieldEventListener> listeners = new ArrayList<>();
    private X3DField field;
    private Handle watcher;

    private FieldHandler(long value, boolean own) {
        this.handle = new Handle(value);
        this.definition = Definition.list(Native.fieldInfo(value))[0];
        this.type = Values.get(definition.getFieldTypeString());
        this.nodeKey = Native.fieldNodeKey(value);
        this.own = own;
    }

    static FieldHandler create(long value, boolean ofScript) {
        FieldHandler handler = new FieldHandler(value, ofScript);
        handler.field = (X3DField) Proxies.create(handler.type.name, Collections.singletonList(handler.type.name), handler);
        return handler;
    }

    X3DField getField() {
        return field;
    }

    Values getType() {
        return type;
    }

    // *** What the methods for nodes use, too

    int size() {
        return Native.fieldSize(handle.get());
    }

    /** Returns a single value which is not an array. */
    Object read() {
        return type.getSingle(Native.fieldGet(handle.get(), 0, -1));
    }

    void read(Object target) {
        type.copy(Native.fieldGet(handle.get(), 0, -1), target);
    }

    void write(Object value, int num) {
        Native.fieldSet(handle.get(), type.flatten(value, num));
    }

    // *** Events

    /** Called by Coin. */
    void changed(double time) {
        X3DFieldEvent event = new X3DFieldEvent(field, time, UserData.get(nodeKey, definition.getName()));
        for (X3DFieldEventListener listener : new ArrayList<>(listeners)) {
            try {
                listener.readableFieldChanged(event);
            } catch (Throwable problem) {
                ScriptRunner.postError(problem);
            }
        }
    }

    private void addListener(X3DFieldEventListener listener) {
        if (listener == null) throw new IllegalArgumentException("The listener can not be null.");
        // This finds out whether the field can still be used.
        Native.fieldState(handle.get());
        int access = definition.getAccessType();
        if (access == X3DFieldTypes.INITIALIZE_ONLY) {
            throw new InvalidFieldException("The field \"" + definition.getName() + "\" has no events.");
        }
        listeners.add(listener);
        if (watcher != null || (own && access != X3DFieldTypes.OUTPUT_ONLY)) return;
        watcher = new Handle(Native.fieldWatch(handle.get(), this));
    }

    private void removeListener(X3DFieldEventListener listener) {
        listeners.remove(listener);
        if (listeners.isEmpty()) stop();
    }

    private void stop() {
        if (watcher != null) Native.fieldUnwatch(watcher.get());
        if (watcher != null) watcher.dispose();
        watcher = null;
    }

    // *** Methods

    @Override
    public Object invoke(Object proxy, Method method, Object[] arguments) throws Throwable {
        if (Application.isForeign()) return Application.call(0, () -> invokeHere(proxy, method, arguments));
        return invokeHere(proxy, method, arguments);
    }

    private Object invokeHere(Object proxy, Method method, Object[] arguments) {
        Object first = arguments == null ? null : arguments[0];
        Object second = arguments == null || arguments.length < 2 ? null : arguments[1];
        switch (method.getName()) {
        case "equals": return isSame(first);
        case "hashCode": return Long.hashCode(nodeKey) * 31 + definition.getName().hashCode();
        case "toString": return definition.toString();
        case "getDefinition": return definition;
        case "isReadable": return (Native.fieldState(handle.get()) & 1) != 0;
        case "isWritable": return (Native.fieldState(handle.get()) & 2) != 0;
        case "addX3DEventListener":
        case "addFieldEventListener": addListener((X3DFieldEventListener) first); return null;
        case "removeX3DEventListener":
        case "removeFieldEventListener": removeListener((X3DFieldEventListener) first); return null;
        case "getUserData": return UserData.get(nodeKey, definition.getName());
        case "setUserData": UserData.set(nodeKey, definition.getName(), first); return null;
        case "dispose": listeners.clear(); stop(); handle.dispose(); return null;
        case "size":
        case "getSize": return size();
        case "clear": Native.fieldSplice(handle.get(), 0, -1, null); return null;
        case "remove": Native.fieldSplice(handle.get(), check((Integer) first, false), 1, null); return null;
        default: return type.image ? invokeImage(method, arguments, first, second) : invokeValue(method, first, second);
        }
    }

    private boolean isSame(Object other) {
        if (other == null || !Proxy.isProxyClass(other.getClass())) return false;
        InvocationHandler handler = Proxy.getInvocationHandler(other);
        return handler instanceof FieldHandler && ((FieldHandler) handler).nodeKey == nodeKey
            && ((FieldHandler) handler).definition.getName().equals(definition.getName());
    }

    private int check(int index, boolean atEnd) {
        int size = size();
        if (index < 0 || index > size || (index == size && !atEnd)) {
            throw new ArrayIndexOutOfBoundsException("The field " + definition.getName() + " has " + size + " values, but the index is " + index + ".");
        }
        return index;
    }

    private Object invokeValue(Method method, Object first, Object second) {
        switch (method.getName()) {
        case "getValue":
            if (method.getParameterCount() == 0) return read();
            read(first);
            return null;
        case "getJavaValue":
            return Math.round((Double) read() * 1000.0);
        case "setValue":
            // For several values, the first parameter is their number.
            if (method.getParameterCount() == 1) write(first, -1);
            else write(checkArray(second), checkSize((Integer) first));
            return null;
        case "get1Value":
        case "get1JavaValue": {
            Object value = Native.fieldGet(handle.get(), check((Integer) first, false), 1);
            if (method.getName().equals("get1JavaValue")) return Math.round(((double[]) value)[0] * 1000.0);
            if (method.getParameterCount() == 1) return type.getSingle(value);
            type.copy(value, second);
            return null;
        }
        case "set1Value":
            Native.fieldSplice(handle.get(), check((Integer) first, false), 1, type.flatten(second, 1));
            return null;
        case "append":
            Native.fieldSplice(handle.get(), size(), 0, type.flatten(first, -1));
            return null;
        case "insertValue":
            Native.fieldSplice(handle.get(), check((Integer) first, true), 0, type.flatten(second, -1));
            return null;
        default:
            throw new UnsupportedOperationException(method.toString());
        }
    }

    private static Object checkArray(Object value) {
        if (value == null) throw new IllegalArgumentException("The value of a field can not be null.");
        return value;
    }

    private static int checkSize(int size) {
        if (size < 0) throw new IllegalArgumentException("The size can not be negative.");
        return size;
    }

    // *** Images

    private int[] getImage(int index) {
        return (int[]) Native.fieldGet(handle.get(), type.multi ? check(index, false) : 0, 1);
    }

    private void setImage(int index, int[] value) {
        type.flatten(value, -1);
        if (type.multi) Native.fieldSplice(handle.get(), check(index, false), 1, value);
        else Native.fieldSet(handle.get(), value);
    }

    /** The first parameter of the methods of MFImage is the index. */
    private Object invokeImage(Method method, Object[] arguments, Object first, Object second) {
        int offset = type.multi ? 1 : 0;
        int index = first instanceof Integer && type.multi ? (Integer) first : 0;
        Object value = offset == 0 ? first : second;
        switch (method.getName()) {
        case "getWidth": return getImage(index)[0];
        case "getHeight": return getImage(index)[1];
        case "getComponents": return getImage(index)[2];
        case "getPixels": {
            int[] image = getImage(index);
            System.arraycopy(image, 3, value, 0, Math.min(image.length - 3, Array.getLength(value)));
            return null;
        }
        case "getImage": return Images.toImage(getImage(index));
        case "setImage":
            if (first instanceof RenderedImage[]) write(join((RenderedImage[]) first), -1);
            else setImage(index, Images.toValue((RenderedImage) value));
            return null;
        case "setSubImage": {
            int[] image = getImage(index);
            int[] n = new int[6];
            for (int i = 0; i < 6; i++) n[i] = (Integer) arguments[offset + 1 + i];
            Images.setPart(image, (RenderedImage) value, n[0], n[1], n[2], n[3], n[4], n[5]);
            setImage(index, image);
            return null;
        }
        case "setValue":
            if (arguments.length == 1) write(first, -1);
            else setImage(0, join(arguments, 0));
            return null;
        case "set1Value":
            if (arguments.length == 2) {
                int[] all = (int[]) Native.fieldGet(handle.get(), 0, -1);
                all[index] = (Integer) second;
                write(all, -1);
            } else {
                setImage(index, join(arguments, 1));
            }
            return null;
        case "append":
            Native.fieldSplice(handle.get(), size(), 0, Images.toValue((RenderedImage) first));
            return null;
        case "insertValue":
            Native.fieldSplice(handle.get(), check(index, true), 0, Images.toValue((RenderedImage) second));
            return null;
        default:
            throw new UnsupportedOperationException(method.toString());
        }
    }

    /** Makes one array of the width, height, number of components, and pixels. */
    private static int[] join(Object[] arguments, int start) {
        int[] pixels = (int[]) checkArray(arguments[start + 3]);
        int[] result = new int[3 + pixels.length];
        for (int i = 0; i < 3; i++) result[i] = (Integer) arguments[start + i];
        System.arraycopy(pixels, 0, result, 3, pixels.length);
        return result;
    }

    private static int[] join(RenderedImage[] images) {
        List<int[]> values = new ArrayList<>();
        int length = 0;
        for (RenderedImage image : images) {
            values.add(Images.toValue(image));
            length += values.get(values.size() - 1).length;
        }
        int[] result = new int[length];
        int next = 0;
        for (int[] value : values) {
            System.arraycopy(value, 0, result, next, value.length);
            next += value.length;
        }
        return result;
    }
}
