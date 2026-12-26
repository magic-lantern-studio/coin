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

import org.web3d.x3d.sai.ComponentInfo;
import org.web3d.x3d.sai.ProfileInfo;

/** The profiles and components. */
final class Info {
    private Info() {
    }

    static final class Component implements ComponentInfo {
        private final String name;
        private final int level;

        Component(String name, int level) {
            this.name = name;
            this.level = level;
        }

        @Override
        public String getName() {
            return name;
        }

        @Override
        public int getLevel() {
            return level;
        }

        @Override
        public String getTitle() {
            return name;
        }

        @Override
        public String getProviderURL() {
            return "";
        }

        @Override
        public String toX3DString() {
            return "COMPONENT " + name + ":" + level;
        }

        @Override
        public String toString() {
            return toX3DString();
        }
    }

    static final class Profile implements ProfileInfo {
        private final String name;

        Profile(String name) {
            this.name = name;
        }

        @Override
        public String getName() {
            return name;
        }

        @Override
        public String getTitle() {
            return name;
        }

        /** Coin does not have the list for each profile. */
        @Override
        public ComponentInfo[] getComponents() {
            return new ComponentInfo[0];
        }

        @Override
        public String toX3DString() {
            return "PROFILE " + name;
        }

        @Override
        public String toString() {
            return toX3DString();
        }
    }

    /** The texts are names and levels. */
    static ComponentInfo[] list(String[] texts) {
        ComponentInfo[] result = new ComponentInfo[texts.length / 2];
        for (int i = 0; i < result.length; i++) result[i] = new Component(texts[i * 2], Integer.parseInt(texts[i * 2 + 1]));
        return result;
    }
}
