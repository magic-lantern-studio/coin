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

import java.util.HashMap;
import java.util.Map;

/** What programs have set with X3DField.setUserData(), until the node is destroyed. */
final class UserData {
    private static final Map<Long, Map<String, Object>> VALUES = new HashMap<>();

    private UserData() {
    }

    static Object get(long node, String field) {
        removeOld();
        Map<String, Object> values = VALUES.get(node);
        return values == null ? null : values.get(field);
    }

    static void set(long node, String field, Object value) {
        removeOld();
        if (value == null) {
            Map<String, Object> values = VALUES.get(node);
            if (values != null) values.remove(field);
            return;
        }
        if (!VALUES.containsKey(node)) {
            Native.trackNode(node);
            VALUES.put(node, new HashMap<>());
        }
        VALUES.get(node).put(field, value);
    }

    private static void removeOld() {
        if (VALUES.isEmpty()) return;
        for (long node : Native.trackedNodes()) VALUES.remove(node);
    }
}
