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

import org.web3d.x3d.sai.X3DFieldDefinition;
import org.web3d.x3d.sai.X3DFieldTypes;

final class Definition implements X3DFieldDefinition {
    private final String name;
    private final String type;
    private final int access;

    private Definition(String name, String type, String access) {
        this.name = name;
        this.type = type;
        switch (access) {
        case "inputOnly": this.access = X3DFieldTypes.INPUT_ONLY; break;
        case "initializeOnly": this.access = X3DFieldTypes.INITIALIZE_ONLY; break;
        case "outputOnly": this.access = X3DFieldTypes.OUTPUT_ONLY; break;
        default: this.access = X3DFieldTypes.INPUT_OUTPUT; break;
        }
    }

    static Definition[] list(String[] texts) {
        Definition[] result = new Definition[texts.length / 3];
        for (int i = 0; i < result.length; i++) result[i] = new Definition(texts[i * 3], texts[i * 3 + 1], texts[i * 3 + 2]);
        return result;
    }

    @Override
    public String getName() {
        return name;
    }

    @Override
    public int getAccessType() {
        return access;
    }

    @Override
    public int getFieldType() {
        return Values.get(type).number;
    }

    @Override
    public String getFieldTypeString() {
        return type;
    }

    @Override
    public String toString() {
        return type + " " + name;
    }
}
