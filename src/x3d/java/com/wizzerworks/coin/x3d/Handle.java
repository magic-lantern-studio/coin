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

import java.lang.ref.PhantomReference;
import java.lang.ref.Reference;
import java.lang.ref.ReferenceQueue;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

/**
 * Has an object of C++, and releases it when it is not used any more. Coin can only be
 * used by one thread, so this is not done by the garbage collector, but later.
 */
final class Handle {
    private static final class Owner extends PhantomReference<Handle> {
        private final long value;

        private Owner(Handle handle, long value) {
            super(handle, QUEUE);
            this.value = value;
        }
    }

    private static final ReferenceQueue<Handle> QUEUE = new ReferenceQueue<>();
    private static final Set<Owner> OWNERS = new HashSet<>();
    private static final List<Long> DISPOSED = new ArrayList<>();

    private long value;
    private final Owner owner;

    Handle(long value) {
        releaseUnused();
        this.value = value;
        this.owner = new Owner(this, value);
        synchronized (OWNERS) {
            OWNERS.add(owner);
        }
    }

    /** Returns 0 if dispose() has been called. */
    long get() {
        return value;
    }

    void dispose() {
        synchronized (OWNERS) {
            if (OWNERS.remove(owner)) DISPOSED.add(value);
        }
        value = 0;
    }

    /** Must only be called by the thread which uses Coin. */
    static void releaseUnused() {
        synchronized (OWNERS) {
            for (long value : DISPOSED) Native.release(value);
            DISPOSED.clear();
            for (Reference<?> unused = QUEUE.poll(); unused != null; unused = QUEUE.poll()) {
                if (OWNERS.remove(unused)) Native.release(((Owner) unused).value);
            }
        }
    }
}
