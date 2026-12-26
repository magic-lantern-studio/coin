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

/**
 * The functions in Coin, which are in X3DJava.cpp. The values of type long are for
 * objects of C++, and are released by Handle. All of them throw an
 * InvalidOperationTimingException if they are used while Coin does not call Java, or
 * from another thread, as Coin can only be used by one thread.
 */
final class Native {
    private Native() {
    }

    /** Can also be used at other times. */
    static native void release(long handle);

    // *** Nodes. Returns [name, whether it is an instance, component, types...].
    static native String[] nodeTypes(long node);

    static native long nodeKey(long node);

    /** Returns 0 if there is no such field. */
    static native long nodeField(long node, String name);

    /** Returns a name, type and access type for each field. */
    static native String[] nodeFields(long node);

    // *** Fields
    static native String[] fieldInfo(long field);

    /** Returns 1 if it is readable, plus 2 if it is writable. */
    static native int fieldState(long field);

    /** Returns 0 if the node does not exist any more. */
    static native long fieldNodeKey(long field);

    /** Returns the number of values. */
    static native int fieldSize(long field);

    /** Returns an array of the values. All are returned if num is negative. */
    static native Object fieldGet(long field, int start, int num);

    static native void fieldSet(long field, Object values);

    /** Removes some values, and inserts others there. The values can be null. */
    static native void fieldSplice(long field, int start, int num, Object values);

    /** Calls listener.changed(). */
    static native long fieldWatch(long field, FieldHandler listener);

    static native void fieldUnwatch(long watcher);

    /** The keys are returned by trackedNodes() when these nodes have been destroyed. */
    static native void trackNode(long key);

    static native long[] trackedNodes();

    // *** Scenes and prototypes
    static native long contextOwn();

    static native boolean contextSame(long context, long other);

    static native boolean contextIsPrototype(long context);

    /** Returns the "version", "encoding", "url" or "profile". */
    static native String contextInfo(long context, String what);

    /** Returns names and levels. */
    static native String[] contextComponents(long context);

    static native String contextGetMeta(long context, String name);

    static native void contextSetMeta(long context, String name, String value);

    static native long[] contextRoots(long context);

    static native void contextAddRoot(long context, long node);

    static native void contextRemoveRoot(long context, long node);

    static native long contextCreate(long context, String type);

    static native long contextCreateProto(long context, String name);

    static native long contextNamed(long context, String name);

    static native void contextSetNamed(long context, String name, long node);

    static native long contextImported(long context, String name);

    static native void contextSetImported(long context, String exported, String name, long inline);

    static native long contextExported(long context, String name);

    static native void contextSetExported(long context, String name, long node);

    static native long[] contextRoutes(long context);

    static native long contextAddRoute(long context, long from, String fromField, long to, String toField);

    static native void contextDeleteRoute(long context, long route);

    static native long routeNode(long route, boolean source);

    static native String routeField(long route, boolean source);

    static native long contextProto(long context, String name, boolean external);

    static native void contextSetProto(long context, String name, long prototype);

    static native void contextRemoveProto(long context, String name, boolean external);

    /** Returns a name, type and access type for each field. */
    static native String[] protoFields(long prototype);

    static native int protoLoadState(long prototype);

    static native void protoLoad(long context, long prototype);

    static native long protoInstance(long context, long prototype);

    // *** Browser
    static native long scriptNode();

    /** Returns names, types and access types of the fields which have been added. */
    static native String[] scriptFields();

    static native String browserInfo(boolean version);

    static native float browserSpeed(boolean frameRate);

    static native String[] browserProfiles();

    /** Returns names and levels. */
    static native String[] browserComponents();

    static native void browserSetDescription(String description);

    static native void browserPrint(String text);

    static native long browserCreateScene(String profile, String[] components);

    static native long browserFromBytes(byte[] data);

    static native long browserFromURL(String[] url);

    static native void browserLoadURL(String[] url, String[] parameters);

    static native void browserReplaceWorld(long context);

    /** Shows the next viewpoint, or the previous (-1), first (0) or last (2) one. */
    static native void browserViewpoint(int which);

    static native void browserListen(boolean on);

    // *** Applications, see Application and CoinComponent
    /** The only one which is found by its name. Returns false if a program in C++ uses Coin already. */
    static native boolean register();

    /** The other functions are for this viewer until leave(). It can be 0. */
    static native void enter(long viewer);

    static native void leave();

    /** Does what the scenes want at this time. */
    static native void update();

    static native void allowJava(boolean on);

    static native long viewerCreate(CoinBrowser browser);

    static native void viewerDestroy(long viewer);

    static native boolean viewerIsChanged();

    /** The pixels are red, green and blue in one number, from the top. Returns false if OpenGL can not be used. */
    static native boolean viewerDraw(int width, int height, int[] pixels);

    static native void viewerMouse(int type, int button, int x, int y, int modifiers, double wheel);

    static native void viewerKey(int code, int character, boolean down, int modifiers);

    static native void viewerUpdate(boolean begin);

    /** Prints a problem of the script. */
    static native void postError(String text);
}
