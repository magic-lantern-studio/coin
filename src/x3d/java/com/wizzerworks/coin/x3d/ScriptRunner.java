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

import java.io.File;
import java.io.IOException;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.lang.reflect.InvocationTargetException;
import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

import org.web3d.x3d.sai.X3DField;
import org.web3d.x3d.sai.X3DPerFrameObserverScript;
import org.web3d.x3d.sai.X3DScriptImplementation;
import org.web3d.x3d.sai.X3DScriptNode;

/**
 * Runs the class of a Script node. All methods are called by SoX3DJavaScriptEngine, and
 * print the problems of the script.
 */
final class ScriptRunner {
    private final CoinBrowser browser = new CoinBrowser();
    private final Map<String, FieldHandler> handlers = new HashMap<>();
    private final X3DScriptImplementation script;

    private ScriptRunner(X3DScriptImplementation script) {
        this.script = script;
        Map<String, X3DField> fields = new HashMap<>();
        for (Definition field : Definition.list(Native.scriptFields())) {
            long node = Native.scriptNode();
            FieldHandler handler = FieldHandler.create(Native.nodeField(node, field.getName()), true);
            Native.release(node);
            handlers.put(field.getName(), handler);
            fields.put(field.getName(), handler.getField());
        }
        script.setBrowser(browser);
        script.setFields((X3DScriptNode) NodeHandler.wrap(Native.scriptNode()), Collections.unmodifiableMap(fields));
        script.initialize();
    }

    /** Returns null if the class can not be used. */
    static ScriptRunner load(String file) {
        try {
            Class<?> type = ScriptLoader.load(new File(file));
            if (!X3DScriptImplementation.class.isAssignableFrom(type)) {
                Native.postError("The class " + type.getName() + " does not implement " + X3DScriptImplementation.class.getName() + ".");
                return null;
            }
            return new ScriptRunner((X3DScriptImplementation) type.getConstructor().newInstance());
        } catch (InvocationTargetException problem) {
            postError(problem.getCause());
        } catch (NoSuchMethodException | IllegalAccessException | InstantiationException problem) {
            Native.postError("The class must be public, and have a public constructor without arguments.");
        } catch (Throwable problem) {
            postError(problem);
        }
        return null;
    }

    static void postError(Throwable problem) {
        if (problem instanceof IOException || problem instanceof LinkageError) {
            Native.postError(problem.toString());
            return;
        }
        StringWriter text = new StringWriter();
        problem.printStackTrace(new PrintWriter(text, true));
        Native.postError(text.toString().trim());
    }

    private static void run(Runnable function) {
        try {
            function.run();
        } catch (Throwable problem) {
            postError(problem);
        }
        Handle.releaseUnused();
    }

    boolean hasPrepareEvents() {
        return script instanceof X3DPerFrameObserverScript;
    }

    void prepareEvents() {
        run(((X3DPerFrameObserverScript) script)::prepareEvents);
    }

    void processEvent(String field, double time) {
        FieldHandler handler = handlers.get(field);
        if (handler != null) run(() -> handler.changed(time));
    }

    void eventsProcessed() {
        run(script::eventsProcessed);
    }

    void browserEvent(int event) {
        run(() -> browser.send(event));
    }

    void shutdown() {
        run(script::shutdown);
        run(browser::dispose);
        try {
            if (script.getClass().getClassLoader() instanceof ScriptLoader) ((ScriptLoader) script.getClass().getClassLoader()).close();
        } catch (IOException problem) {
            postError(problem);
        }
    }
}
