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

import org.web3d.x3d.sai.InvalidRouteException;
import org.web3d.x3d.sai.X3DNode;
import org.web3d.x3d.sai.X3DRoute;

final class Route implements X3DRoute {
    private final Handle handle;

    private Route(long value) {
        this.handle = new Handle(value);
    }

    static X3DRoute wrap(long value) {
        return (X3DRoute) Application.guard(new Route(value));
    }

    static long getHandle(X3DRoute route) {
        Object object = Application.unwrap(route);
        if (!(object instanceof Route)) throw new InvalidRouteException("This is not a route of Coin.");
        return ((Route) object).handle.get();
    }

    @Override
    public X3DNode getSourceNode() {
        return NodeHandler.wrap(Native.routeNode(handle.get(), true));
    }

    @Override
    public String getSourceField() {
        return Native.routeField(handle.get(), true);
    }

    @Override
    public X3DNode getDestinationNode() {
        return NodeHandler.wrap(Native.routeNode(handle.get(), false));
    }

    @Override
    public String getDestinationField() {
        return Native.routeField(handle.get(), false);
    }

    @Override
    public void dispose() {
        handle.dispose();
    }
}
