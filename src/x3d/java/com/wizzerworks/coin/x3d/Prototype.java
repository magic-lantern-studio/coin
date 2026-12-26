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

import org.web3d.x3d.sai.InvalidProtoException;
import org.web3d.x3d.sai.X3DExternProtoDeclaration;
import org.web3d.x3d.sai.X3DFieldDefinition;
import org.web3d.x3d.sai.X3DProtoDeclaration;
import org.web3d.x3d.sai.X3DProtoInstance;

/** The declarations of prototypes. */
class Prototype implements X3DProtoDeclaration {
    final Handle handle;
    final Context context;

    Prototype(long value, Context context) {
        this.handle = new Handle(value);
        this.context = context;
    }

    @Override
    public X3DProtoInstance createInstance() {
        return (X3DProtoInstance) NodeHandler.wrap(Native.protoInstance(context.getHandle(), handle.get()));
    }

    @Override
    public X3DFieldDefinition[] getFieldDefinitions() {
        Definition[] result = Definition.list(Native.protoFields(handle.get()));
        return result.length == 0 ? null : result;
    }

    @Override
    public void dispose() {
        handle.dispose();
    }

    static final class External extends Prototype implements X3DExternProtoDeclaration {
        External(long value, Context context) {
            super(value, context);
        }

        @Override
        public int getLoadState() {
            return Native.protoLoadState(handle.get()) + LOAD_NOT_STARTED;
        }

        @Override
        public void loadNow() {
            Native.protoLoad(context.getHandle(), handle.get());
        }

        // The values are in another interface.
        private static final int LOAD_NOT_STARTED = org.web3d.x3d.sai.X3DLoadStateTypes.LOAD_NOT_STARTED;
    }

    static long getHandle(Object declaration) {
        Object object = Application.unwrap(declaration);
        if (!(object instanceof Prototype)) throw new InvalidProtoException("This is not a prototype of Coin.");
        return ((Prototype) object).handle.get();
    }
}
