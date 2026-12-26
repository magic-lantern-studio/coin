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

import org.web3d.x3d.sai.*;
import org.web3d.x3d.sai.grouping.Transform;

/** The events of fields, and the functions which are called. */
public class Events extends Check implements X3DPerFrameObserverScript, X3DFieldEventListener, BrowserListener {
    private static Events old;
    private int frames;
    private SFInt32 input, both, output;
    private X3DField other;

    @Override
    protected void test() {
        failed = true; // prints nothing
        browser.print("initialize ");
        input = (SFInt32) fields.get("input");
        both = (SFInt32) fields.get("both");
        output = (SFInt32) fields.get("output");
        input.addX3DEventListener(this);
        both.addFieldEventListener(this);
        output.setValue(1);
        equal(output.getValue(), 1, "own output");
        other = node("OTHER").getField("translation");
        other.setUserData("extra");
        other.addX3DEventListener(this);
        browser.addBrowserListener(this);
        check(other.equals(((Transform) node("OTHER")).getField("translation")), "field");
        fails(InvalidFieldException.class, () -> self.getField("fixed").addX3DEventListener(this), "a listener for initializeOnly");
        // Coin must not be used by another thread.
        String[] result = new String[1];
        Thread thread = new Thread(() -> {
            try {
                input.isReadable();
                result[0] = "nothing";
            } catch (RuntimeException problem) {
                result[0] = problem.getClass().getSimpleName();
            }
        });
        thread.start();
        try {
            thread.join();
        } catch (InterruptedException problem) {
            check(false, "join");
        }
        equal(result[0], "InvalidOperationTimingException", "another thread");
        old = this;
    }

    @Override
    public void prepareEvents() {
        if (frames++ == 0) browser.print("prepareEvents ");
    }

    @Override
    public void readableFieldChanged(X3DFieldEvent event) {
        if (event.getSource() == input) {
            browser.print("input=" + input.getValue() + " ");
            check(event.getTime() > 0, "time of the event");
            output.setValue(input.getValue() * 2);
            if (input.getValue() == 3) other.removeX3DEventListener(this);
            if (input.getValue() == 4) throw new IllegalStateException("on purpose");
        } else if (event.getSource() == both) {
            browser.print("both=" + both.getValue() + " ");
            // The script gets no event for what it sets itself.
            both.setValue(both.getValue() + 100);
            equal(both.getValue() > 100, true, "own value");
        } else if (event.getSource() == other) {
            float[] value = new float[3];
            ((SFVec3f) other).getValue(value);
            browser.print("other=" + value[0] + event.getData() + " ");
        }
    }

    @Override
    public void browserChanged(BrowserEvent event) {
        browser.print("browser=" + event.getID() + (event.getSource() == browser ? "" : "?") + " ");
    }

    @Override
    public void eventsProcessed() {
        browser.print("processed ");
    }

    @Override
    public void shutdown() {
        browser.println("shutdown");
    }
}
