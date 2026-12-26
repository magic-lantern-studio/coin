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

import java.util.Map;

import org.web3d.x3d.sai.*;

/** Does the same as the example in D.5 of ISO/IEC 19777-2: adds a route to the script. */
@SuppressWarnings("rawtypes")
public class Routed implements X3DScriptImplementation, X3DFieldEventListener {
    private Browser browser;
    private X3DScriptNode self;
    private Map fields;

    public void setBrowser(Browser browser) {
        this.browser = browser;
    }

    public void setFields(X3DScriptNode externalView, Map fields) {
        self = externalView;
        this.fields = fields;
    }

    public void eventsProcessed() {
    }

    public void shutdown() {
    }

    public void initialize() {
        ((X3DField) fields.get("touchTime")).addX3DEventListener(this);
        X3DScene scene = (X3DScene) browser.getExecutionContext();
        X3DShapeNode shape = (X3DShapeNode) scene.createNode("Shape");
        shape.setGeometry((X3DGeometryNode) scene.createNode("Box"));
        X3DNode sensor = scene.createNode("TouchSensor");
        X3DGroupingNode group = (X3DGroupingNode) scene.createNode("Group");
        group.addChild(shape);
        group.addChild(sensor);
        scene.addRootNode(group);
        scene.updateNamedNode("GROUP", group);
        scene.addRoute(sensor, "touchTime", self, "touchTime");
    }

    public void readableFieldChanged(X3DFieldEvent event) {
        browser.print("touched");
    }
}
