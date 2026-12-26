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

import java.util.Arrays;
import java.util.Map;

import org.web3d.x3d.sai.*;

/** The base class of the tests. They print "ok" or what failed. */
public abstract class Check implements X3DScriptImplementation {
    protected Browser browser;
    protected X3DScriptNode self;
    protected Map<String, X3DField> fields;
    protected boolean failed;

    protected abstract void test() throws Exception;

    protected void check(boolean ok, String what) {
        if (ok) return;
        failed = true;
        browser.print("failed: " + what + "; ");
    }

    protected void equal(Object value, Object expected, String what) {
        check(expected.equals(value), what + " is " + value + " instead of " + expected);
    }

    protected void near(float[] values, double... expected) {
        boolean ok = values.length == expected.length;
        for (int i = 0; ok && i < expected.length; i++) ok = Math.abs(values[i] - expected[i]) < 1e-5;
        check(ok, Arrays.toString(values) + " instead of " + Arrays.toString(expected));
    }

    protected void fails(Class<? extends RuntimeException> type, Runnable code, String what) {
        try {
            code.run();
        } catch (RuntimeException problem) {
            check(type == problem.getClass(), what + " throws " + problem);
            return;
        }
        check(false, what + " throws nothing");
    }

    protected X3DNode node(String name) {
        return browser.getExecutionContext().getNamedNode(name);
    }

    @Override
    public void setBrowser(Browser browser) {
        this.browser = browser;
    }

    @Override
    public void setFields(X3DScriptNode externalView, Map<String, X3DField> fields) {
        this.self = externalView;
        this.fields = fields;
    }

    @Override
    public void initialize() {
        try {
            test();
        } catch (Exception problem) {
            check(false, problem + " at " + problem.getStackTrace()[0]);
            problem.printStackTrace();
        }
        if (!failed) browser.print("ok");
    }

    @Override
    public void eventsProcessed() {
    }

    @Override
    public void shutdown() {
    }
}
