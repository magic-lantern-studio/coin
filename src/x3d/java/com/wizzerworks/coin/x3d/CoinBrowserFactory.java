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

import java.applet.Applet;
import java.net.InetAddress;
import java.util.Collections;
import java.util.Map;

import org.web3d.x3d.sai.BrowserFactoryImpl;
import org.web3d.x3d.sai.ExternalBrowser;
import org.web3d.x3d.sai.NotSupportedException;
import org.web3d.x3d.sai.X3DComponent;

/** Is used by org.web3d.x3d.sai.BrowserFactory. */
public class CoinBrowserFactory implements BrowserFactoryImpl {
    /** If this parameter is true, all scenes can use scripts in Java, which can do everything the application can. */
    public static final String ALLOW_JAVA = "com.wizzerworks.coin.allowJava";

    @Override
    public X3DComponent createX3DComponent(Map<String, Object> parameters) {
        Map<String, Object> values = parameters == null ? Collections.emptyMap() : parameters;
        Object allow = values.get(ALLOW_JAVA);
        return new CoinComponent(allow != null && Boolean.parseBoolean(allow.toString()));
    }

    @Override
    public ExternalBrowser getBrowser(Applet applet) {
        throw new NotSupportedException("Coin is not a plug-in for web browsers.");
    }

    @Override
    public ExternalBrowser getBrowser(Applet applet, String frameName, int index) {
        return getBrowser(applet);
    }

    @Override
    public ExternalBrowser getBrowser(InetAddress address, int port) {
        throw new NotSupportedException("Coin has no connections to browsers on other computers.");
    }
}
