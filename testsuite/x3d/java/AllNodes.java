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

import java.lang.reflect.Array;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

import org.web3d.x3d.sai.*;

/** Calls the methods which the interfaces of all nodes have for their fields. */
public class AllNodes extends Check {
    private int count;

    @Override
    protected void test() throws Exception {
        MFString names = (MFString) fields.get("names");
        for (int i = 0; i < names.size(); i++) {
            String name = names.get1Value(i);
            X3DNode node = browser.getExecutionContext().createNode(name);
            Class<?> type = null;
            for (Class<?> implemented : node.getClass().getInterfaces()) if (implemented.getSimpleName().equals(name)) type = implemented;
            if (type == null) {
                check(false, name + " has no interface");
                continue;
            }
            equal(node.getNodeName(), name, "the name");
            for (Method method : type.getDeclaredMethods()) testMethod(node, type, method);
        }
        check(names.size() > 200 && count > 1500, names.size() + " nodes and " + count + " methods");
    }

    private void testMethod(X3DNode node, Class<?> type, Method method) throws ReflectiveOperationException {
        String name = method.getName();
        if (!name.startsWith("get")) return; // the others are called with the values
        String what = type.getSimpleName() + "." + name;
        Object value;
        try {
            if (method.getParameterCount() == 0) value = method.invoke(node);
            else {
                Class<?> array = method.getParameterTypes()[0];
                int size = 16;
                try {
                    Method number = type.getMethod("getNum" + name.substring(3));
                    size = (Integer) number.invoke(node) * 16;
                } catch (NoSuchMethodException problem) {
                    // This has one value.
                }
                value = array.getComponentType().isArray() ? Array.newInstance(array.getComponentType().getComponentType(), size, 16)
                    : Array.newInstance(array.getComponentType(), size);
                method.invoke(node, value);
                value = null;
            }
            count++;
        } catch (InvocationTargetException problem) {
            check(false, what + ": " + problem.getCause());
            return;
        }
        if (value == null) return;
        try {
            type.getMethod("set" + name.substring(3), method.getReturnType()).invoke(node, value);
            check(value.equals(method.invoke(node)), what + " after setting it");
            count++;
        } catch (NoSuchMethodException problem) {
            // This can only be read.
        } catch (InvocationTargetException problem) {
            check(false, what + ": " + problem.getCause());
        }
    }
}
