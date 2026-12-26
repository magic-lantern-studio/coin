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

import java.lang.reflect.Constructor;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Proxy;
import java.util.HashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

/** Makes objects with the interfaces in org.web3d.x3d.sai. */
final class Proxies {
    private static final String PACKAGE = "org.web3d.x3d.sai.";
    private static final Map<String, Constructor<?>> CONSTRUCTORS = new HashMap<>();

    private Proxies() {
    }

    /** The key must be different for other interfaces. Those which do not exist are left out. */
    static synchronized Object create(String key, List<String> interfaces, InvocationHandler handler) {
        try {
            Constructor<?> constructor = CONSTRUCTORS.get(key);
            if (constructor == null) {
                ClassLoader loader = Proxies.class.getClassLoader();
                Set<Class<?>> types = new LinkedHashSet<>();
                for (String name : interfaces) {
                    try {
                        types.add(Class.forName(PACKAGE + name, false, loader));
                    } catch (ClassNotFoundException unknown) {
                        continue;
                    }
                }
                InvocationHandler none = (proxy, method, arguments) -> null;
                Object example = Proxy.newProxyInstance(loader, types.toArray(new Class<?>[0]), none);
                constructor = example.getClass().getConstructor(InvocationHandler.class);
                constructor.setAccessible(true);
                CONSTRUCTORS.put(key, constructor);
            }
            return constructor.newInstance(handler);
        } catch (ReflectiveOperationException problem) {
            throw new IllegalStateException(problem);
        }
    }
}
