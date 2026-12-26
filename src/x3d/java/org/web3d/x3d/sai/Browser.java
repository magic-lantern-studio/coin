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

package org.web3d.x3d.sai;

import java.io.IOException;
import java.io.InputStream;
import java.util.Map;
import org.w3c.dom.Node;

/** The services of the browser. */
public interface Browser {
    String getName() throws InvalidBrowserException;

    String getVersion() throws InvalidBrowserException;

    float getCurrentSpeed() throws InvalidBrowserException;

    float getCurrentFrameRate() throws InvalidBrowserException;

    ProfileInfo[] getSupportedProfiles() throws InvalidBrowserException;

    ProfileInfo getProfile(String name) throws InvalidBrowserException, NotSupportedException;

    ComponentInfo[] getSupportedComponents() throws InvalidBrowserException;

    ComponentInfo getComponent(String name, int level) throws InvalidBrowserException, NotSupportedException;

    /** Returns an X3DScene if this is not in an instance of a prototype. */
    X3DExecutionContext getExecutionContext() throws InvalidBrowserException, InvalidOperationTimingException;

    /** The components can be null. */
    X3DScene createScene(ProfileInfo profile, ComponentInfo[] components)
        throws InvalidBrowserException, InvalidOperationTimingException;

    /** Shows another scene, or nothing if it is null. */
    void replaceWorld(X3DScene scene) throws InvalidBrowserException, InvalidOperationTimingException;

    X3DScene importDocument(Node document)
        throws InvalidBrowserException, InvalidOperationTimingException, InvalidDocumentException;

    /** The parameters can be null. */
    void loadURL(String[] url, Map<String, String> parameters)
        throws InvalidBrowserException, InvalidOperationTimingException, InvalidURLException;

    void setDescription(String description) throws InvalidBrowserException, InvalidOperationTimingException;

    X3DScene createX3DFromString(String text)
        throws InvalidBrowserException, InvalidX3DException, InvalidOperationTimingException, NotSupportedException;

    X3DScene createX3DFromStream(InputStream stream)
        throws InvalidBrowserException, InvalidX3DException, InvalidOperationTimingException, NotSupportedException,
               IOException;

    /** Returns null if none of the files can be read. */
    X3DScene createX3DFromURL(String[] url)
        throws InvalidBrowserException, InvalidX3DException, InvalidOperationTimingException, NotSupportedException,
               IOException;

    void addBrowserListener(BrowserListener listener) throws InvalidBrowserException;

    void removeBrowserListener(BrowserListener listener) throws InvalidBrowserException;

    Map<String, Object> getRenderingProperties() throws InvalidBrowserException, InvalidOperationTimingException;

    Map<String, Object> getBrowserProperties() throws InvalidBrowserException, InvalidOperationTimingException;

    void nextViewpoint() throws InvalidBrowserException;

    void previousViewpoint() throws InvalidBrowserException;

    void firstViewpoint() throws InvalidBrowserException;

    void lastViewpoint() throws InvalidBrowserException;

    void print(Object text) throws InvalidBrowserException;

    void println(Object text) throws InvalidBrowserException;

    /** The object can not be used any more. */
    void dispose() throws InvalidOperationTimingException;
}
