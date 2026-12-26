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

import java.applet.Applet;
import java.io.IOException;
import java.io.InputStream;
import java.net.InetAddress;
import java.net.UnknownHostException;
import java.util.Map;
import java.util.Properties;

/**
 * Makes the browsers for applications. The class which does this is in the property
 * org.web3d.x3d.sai.factory.class of the file x3d.properties.
 */
public class BrowserFactory {
    private static final String FILE = "x3d.properties";
    private static final String PROPERTY = "org.web3d.x3d.sai.factory.class";
    private static BrowserFactoryImpl factory;

    private BrowserFactory() {
    }

    /** This is only possible before all other methods. */
    public static synchronized void setBrowserFactoryImpl(BrowserFactoryImpl fac) throws IllegalArgumentException, X3DException {
        if (fac == null) throw new IllegalArgumentException("The factory can not be null.");
        if (factory != null) throw new X3DException("There is a factory already.");
        factory = fac;
    }

    private static InputStream open(ClassLoader loader) {
        return loader == null ? null : loader.getResourceAsStream(FILE);
    }

    private static synchronized BrowserFactoryImpl getFactory() {
        if (factory != null) return factory;
        InputStream first = open(Thread.currentThread().getContextClassLoader());
        try (InputStream input = first != null ? first : open(BrowserFactory.class.getClassLoader())) {
            if (input == null) throw new NotSupportedException("There is no file " + FILE + ".");
            Properties properties = new Properties();
            properties.load(input);
            String name = properties.getProperty(PROPERTY);
            if (name == null) throw new NotSupportedException("The file " + FILE + " has no property " + PROPERTY + ".");
            factory = (BrowserFactoryImpl) Class.forName(name.trim()).getConstructor().newInstance();
        } catch (IOException | ReflectiveOperationException | ClassCastException problem) {
            throw new NotSupportedException("The factory for browsers can not be used: " + problem);
        }
        return factory;
    }

    /** The result is also a java.awt.Component. The parameters can be null. */
    public static X3DComponent createX3DComponent(Map<String, Object> params) throws NotSupportedException {
        return getFactory().createX3DComponent(params);
    }

    public static ExternalBrowser getBrowser(Applet applet)
        throws NotSupportedException, NoSuchBrowserException, ConnectionException {
        return getFactory().getBrowser(applet);
    }

    public static ExternalBrowser getBrowser(Applet applet, String frameName, int index)
        throws NotSupportedException, NoSuchBrowserException, ConnectionException {
        return getFactory().getBrowser(applet, frameName, index);
    }

    public static ExternalBrowser getBrowser(InetAddress address, int port)
        throws NotSupportedException, NoSuchBrowserException, UnknownHostException, ConnectionException {
        return getFactory().getBrowser(address, port);
    }
}
