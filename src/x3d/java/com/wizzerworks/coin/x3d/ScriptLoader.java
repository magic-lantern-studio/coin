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

import java.io.ByteArrayInputStream;
import java.io.DataInputStream;
import java.io.File;
import java.io.IOException;
import java.net.URL;
import java.net.URLClassLoader;
import java.nio.file.Files;

/**
 * Loads the class of a script from its file, and others which it uses from the same
 * directory. If it is in a package, they are from the directory that is in.
 */
final class ScriptLoader extends URLClassLoader {
    private ScriptLoader() {
        super(new URL[0], ScriptLoader.class.getClassLoader());
    }

    static Class<?> load(File file) throws IOException {
        byte[] data = Files.readAllBytes(file.toPath());
        String name = getClassName(data);
        ScriptLoader loader = new ScriptLoader();
        File directory = file.getAbsoluteFile().getParentFile();
        for (int i = name.indexOf('.'); i >= 0 && directory.getParentFile() != null; i = name.indexOf('.', i + 1)) {
            directory = directory.getParentFile();
        }
        loader.addURL(directory.toURI().toURL());
        return loader.defineClass(name, data, 0, data.length);
    }

    /** Reads the constants of the class file, see chapter 4 of the Java Virtual Machine Specification. */
    private static String getClassName(byte[] data) throws IOException {
        DataInputStream input = new DataInputStream(new ByteArrayInputStream(data));
        if (input.readInt() != 0xcafebabe) throw new IOException("This is not a class file.");
        input.readInt();
        Object[] constants = new Object[input.readUnsignedShort()];
        for (int i = 1; i < constants.length; i++) {
            int tag = input.readUnsignedByte();
            switch (tag) {
            case 1: constants[i] = input.readUTF(); break;
            case 7: constants[i] = input.readUnsignedShort(); break;
            case 8: case 16: case 19: case 20: input.readUnsignedShort(); break;
            case 15: input.readUnsignedByte(); input.readUnsignedShort(); break;
            case 5: case 6: input.readLong(); i++; break;
            case 3: case 4: case 9: case 10: case 11: case 12: case 17: case 18: input.readInt(); break;
            default: throw new IOException("The class file has an unknown constant.");
            }
        }
        input.readUnsignedShort();
        int index = input.readUnsignedShort();
        Object name = index < constants.length && constants[index] instanceof Integer ? (Integer) constants[index] : 0;
        name = (Integer) name < constants.length ? constants[(Integer) name] : null;
        if (!(name instanceof String)) throw new IOException("The class file has no name.");
        return ((String) name).replace('/', '.');
    }
}
