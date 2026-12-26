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

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import javax.xml.transform.OutputKeys;
import javax.xml.transform.Transformer;
import javax.xml.transform.TransformerException;
import javax.xml.transform.TransformerFactory;
import javax.xml.transform.dom.DOMSource;
import javax.xml.transform.stream.StreamResult;

import org.w3c.dom.Node;
import org.web3d.x3d.sai.Browser;
import org.web3d.x3d.sai.BrowserEvent;
import org.web3d.x3d.sai.BrowserListener;
import org.web3d.x3d.sai.ComponentInfo;
import org.web3d.x3d.sai.InvalidBrowserException;
import org.web3d.x3d.sai.InvalidDocumentException;
import org.web3d.x3d.sai.InvalidURLException;
import org.web3d.x3d.sai.InvalidX3DException;
import org.web3d.x3d.sai.NotSupportedException;
import org.web3d.x3d.sai.ProfileInfo;
import org.web3d.x3d.sai.X3DExecutionContext;
import org.web3d.x3d.sai.X3DScene;

class CoinBrowser implements Browser {
    /** The numbers of SoX3DBrowser::Event. */
    private static final int[] EVENTS = {
        BrowserEvent.INITIALIZED, BrowserEvent.SHUTDOWN, BrowserEvent.URL_ERROR, BrowserEvent.CONNECTION_ERROR
    };

    private final List<BrowserListener> listeners = new ArrayList<>();
    private boolean disposed;
    /** What programs have, which can be another object. */
    private Object source = this;

    private void check() {
        if (disposed) throw new InvalidBrowserException("The browser has been disposed.");
    }

    void setSource(Object value) {
        source = value;
    }

    /** Called by Coin. */
    void send(int event) {
        for (BrowserListener listener : new ArrayList<>(listeners)) {
            try {
                listener.browserChanged(new BrowserEvent(source, EVENTS[event]));
            } catch (Throwable problem) {
                ScriptRunner.postError(problem);
            }
        }
    }

    @Override
    public String getName() {
        check();
        return Native.browserInfo(false);
    }

    @Override
    public String getVersion() {
        check();
        return Native.browserInfo(true);
    }

    @Override
    public float getCurrentSpeed() {
        check();
        return Native.browserSpeed(false);
    }

    @Override
    public float getCurrentFrameRate() {
        check();
        return Native.browserSpeed(true);
    }

    @Override
    public ProfileInfo[] getSupportedProfiles() {
        check();
        List<ProfileInfo> result = new ArrayList<>();
        for (String name : Native.browserProfiles()) result.add(new Info.Profile(name));
        return result.toArray(new ProfileInfo[0]);
    }

    @Override
    public ProfileInfo getProfile(String name) {
        for (ProfileInfo profile : getSupportedProfiles()) if (profile.getName().equals(name)) return profile;
        throw new NotSupportedException("The profile \"" + name + "\" is not supported.");
    }

    @Override
    public ComponentInfo[] getSupportedComponents() {
        check();
        return Info.list(Native.browserComponents());
    }

    @Override
    public ComponentInfo getComponent(String name, int level) {
        for (ComponentInfo component : getSupportedComponents()) {
            if (component.getName().equals(name) && component.getLevel() >= level) return new Info.Component(name, level);
        }
        throw new NotSupportedException("The component " + name + ":" + level + " is not supported.");
    }

    @Override
    public X3DExecutionContext getExecutionContext() {
        check();
        return Context.wrap(Native.contextOwn());
    }

    @Override
    public X3DScene createScene(ProfileInfo profile, ComponentInfo[] components) {
        check();
        if (profile == null) throw new IllegalArgumentException("A profile is needed.");
        List<String> texts = new ArrayList<>();
        for (int i = 0; components != null && i < components.length; i++) {
            texts.add(components[i].getName());
            texts.add(String.valueOf(components[i].getLevel()));
        }
        return (X3DScene) Context.wrap(Native.browserCreateScene(profile.getName(), texts.toArray(new String[0])));
    }

    @Override
    public void replaceWorld(X3DScene scene) {
        check();
        Native.browserReplaceWorld(scene == null ? 0 : Context.getHandle(scene));
    }

    @Override
    public X3DScene importDocument(Node document) {
        check();
        if (document == null) throw new InvalidDocumentException("There is no document.");
        ByteArrayOutputStream output = new ByteArrayOutputStream();
        try {
            Transformer transformer = TransformerFactory.newInstance().newTransformer();
            transformer.setOutputProperty(OutputKeys.ENCODING, "UTF-8");
            transformer.transform(new DOMSource(document), new StreamResult(output));
        } catch (TransformerException problem) {
            throw new InvalidDocumentException(problem.toString());
        }
        long scene = Native.browserFromBytes(output.toByteArray());
        if (scene == 0) throw new InvalidDocumentException("The document is not an X3D scene.");
        return (X3DScene) Context.wrap(scene);
    }

    @Override
    public void loadURL(String[] url, Map<String, String> parameters) {
        check();
        if (url == null || url.length == 0) throw new InvalidURLException("A URL is needed.");
        List<String> texts = new ArrayList<>();
        if (parameters != null) {
            for (Map.Entry<String, String> entry : parameters.entrySet()) texts.add(entry.getKey() + "=" + entry.getValue());
        }
        Native.browserLoadURL(url, texts.toArray(new String[0]));
    }

    @Override
    public void setDescription(String description) {
        check();
        Native.browserSetDescription(description);
    }

    private X3DScene create(byte[] data) {
        long scene = Native.browserFromBytes(data);
        if (scene == 0) throw new InvalidX3DException("This is not an X3D scene.");
        return (X3DScene) Context.wrap(scene);
    }

    @Override
    public X3DScene createX3DFromString(String text) {
        check();
        if (text == null) throw new InvalidX3DException("There is no text.");
        return create(text.getBytes(java.nio.charset.StandardCharsets.UTF_8));
    }

    @Override
    public X3DScene createX3DFromStream(InputStream stream) throws IOException {
        check();
        ByteArrayOutputStream data = new ByteArrayOutputStream();
        byte[] buffer = new byte[8192];
        for (int count = stream.read(buffer); count >= 0; count = stream.read(buffer)) data.write(buffer, 0, count);
        return create(data.toByteArray());
    }

    @Override
    public X3DScene createX3DFromURL(String[] url) {
        check();
        if (url == null || url.length == 0) throw new InvalidX3DException("A URL is needed.");
        long scene = Native.browserFromURL(url);
        return scene == 0 ? null : (X3DScene) Context.wrap(scene);
    }

    @Override
    public void addBrowserListener(BrowserListener listener) {
        check();
        if (listener == null) throw new IllegalArgumentException("The listener can not be null.");
        if (listeners.isEmpty()) Native.browserListen(true);
        listeners.add(listener);
    }

    @Override
    public void removeBrowserListener(BrowserListener listener) {
        check();
        if (listeners.remove(listener) && listeners.isEmpty()) Native.browserListen(false);
    }

    @Override
    public Map<String, Object> getRenderingProperties() {
        check();
        // Those which are the same for all OpenGL drivers Coin can be used with.
        Map<String, Object> result = new HashMap<>();
        result.put("Antialiased", false);
        result.put("Shading", "GOURAUD");
        return Collections.unmodifiableMap(result);
    }

    @Override
    public Map<String, Object> getBrowserProperties() {
        check();
        Map<String, Object> result = new HashMap<>();
        String[] supported = {
            "ABSTRACT_NODES", "CONCRETE_NODES", "DOM_IMPORT", "XML_ENCODING", "CLASSIC_VRML_ENCODING", "BINARY_ENCODING"
        };
        for (String name : supported) result.put(name, true);
        result.put("EXTERNAL_INTERACTIONS", false);
        result.put("PROTOTYPE_CREATE", false);
        return Collections.unmodifiableMap(result);
    }

    @Override
    public void nextViewpoint() {
        check();
        Native.browserViewpoint(1);
    }

    @Override
    public void previousViewpoint() {
        check();
        Native.browserViewpoint(-1);
    }

    @Override
    public void firstViewpoint() {
        check();
        Native.browserViewpoint(0);
    }

    @Override
    public void lastViewpoint() {
        check();
        Native.browserViewpoint(2);
    }

    @Override
    public void print(Object text) {
        check();
        Native.browserPrint(String.valueOf(text));
    }

    @Override
    public void println(Object text) {
        check();
        Native.browserPrint(text + "\n");
    }

    @Override
    public void dispose() {
        if (!disposed && !listeners.isEmpty()) Native.browserListen(false);
        listeners.clear();
        disposed = true;
    }
}
