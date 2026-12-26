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

import java.awt.image.BufferedImage;
import java.util.Arrays;

import org.web3d.x3d.sai.*;

/** All types of fields. */
public class Values extends Check {
    @Override
    protected void test() {
        SFBool bool = (SFBool) fields.get("SFBool");
        bool.setValue(true);
        equal(bool.getValue(), true, "SFBool");
        SFInt32 integer = (SFInt32) fields.get("SFInt32");
        integer.setValue(-7);
        equal(integer.getValue(), -7, "SFInt32");
        SFFloat number = (SFFloat) fields.get("SFFloat");
        number.setValue(1.5f);
        equal(number.getValue(), 1.5f, "SFFloat");
        SFDouble large = (SFDouble) fields.get("SFDouble");
        large.setValue(0.1);
        equal(large.getValue(), 0.1, "SFDouble");
        SFTime time = (SFTime) fields.get("SFTime");
        time.setValue(2.25);
        equal(time.getValue(), 2.25, "SFTime");
        time.setValue(1234L);
        equal(time.getValue(), 1.234, "SFTime in milliseconds");
        equal(time.getJavaValue(), 1234L, "getJavaValue");
        SFString text = (SFString) fields.get("SFString");
        String unusual = "a \"b\" \\ \u00e9 \u20ac \ud83d\ude00";
        text.setValue(unusual);
        equal(text.getValue(), unusual, "SFString");

        testMulti();
        testVectors();
        testNodes();
        testImages();

        equal(bool.getDefinition().getName(), "SFBool", "name");
        equal(bool.getDefinition().getFieldType(), X3DFieldTypes.SFBOOL, "type");
        equal(fields.get("MFMatrix4d").getDefinition().getFieldType(), X3DFieldTypes.MFMATRIX4D, "type of MFMatrix4d");
        equal(bool.getDefinition().getFieldTypeString(), "SFBool", "name of the type");
        equal(bool.getDefinition().getAccessType(), X3DFieldTypes.INITIALIZE_ONLY, "access type");
        check(bool.equals(self.getField("SFBool")) && bool.hashCode() == self.getField("SFBool").hashCode(), "equal fields");
        check(!bool.equals(text) && !bool.equals(null) && !bool.equals("x"), "fields which are not equal");
        bool.setUserData("data");
        equal(self.getField("SFBool").getUserData(), "data", "user data");
        bool.setUserData(null);
        check(self.getField("SFBool").getUserData() == null, "no user data");
        X3DField other = self.getField("SFBool");
        other.dispose();
        fails(InvalidFieldException.class, () -> other.isReadable(), "a field after dispose");
        fails(IllegalArgumentException.class, () -> text.setValue(null), "null");
        fails(UnsupportedOperationException.class, () -> fields.put("x", bool), "the map of the fields");
    }

    private void testMulti() {
        MFInt32 list = (MFInt32) fields.get("MFInt32");
        equal(list.size(), 0, "size");
        list.setValue(3, new int[] { 1, 2, 3, 4 });
        list.append(5);
        list.append(new int[] { 6, 7 });
        list.insertValue(0, 0);
        list.insertValue(2, new int[] { 10, 11 });
        list.set1Value(1, 9);
        list.remove(3);
        int[] all = new int[list.getSize()];
        list.getValue(all);
        equal(Arrays.toString(all), "[0, 9, 10, 2, 3, 5, 6, 7]", "MFInt32");
        equal(list.get1Value(7), 7, "get1Value");
        int[] few = new int[2];
        list.getValue(few);
        equal(Arrays.toString(few), "[0, 9]", "a short array");
        fails(ArrayIndexOutOfBoundsException.class, () -> list.get1Value(8), "get1Value");
        fails(ArrayIndexOutOfBoundsException.class, () -> list.set1Value(8, 1), "set1Value");
        fails(ArrayIndexOutOfBoundsException.class, () -> list.insertValue(9, 1), "insertValue");
        fails(ArrayIndexOutOfBoundsException.class, () -> list.remove(-1), "remove");
        fails(InvalidFieldValueException.class, () -> list.setValue(3, new int[2]), "a short array");
        fails(IllegalArgumentException.class, () -> list.setValue(1, null), "null for several values");
        list.clear();
        equal(list.size(), 0, "size after clear");
        list.setValue(0, new int[0]);
        equal(list.size(), 0, "no values");

        MFBool bools = (MFBool) fields.get("MFBool");
        bools.setValue(2, new boolean[] { true, false });
        bools.append(true);
        check(bools.size() == 3 && bools.get1Value(0) && !bools.get1Value(1) && bools.get1Value(2), "MFBool");
        MFFloat floats = (MFFloat) fields.get("MFFloat");
        floats.setValue(2, new float[] { 1, 2 });
        floats.append(new float[] { 3 });
        equal(floats.get1Value(2), 3f, "MFFloat");
        MFDouble doubles = (MFDouble) fields.get("MFDouble");
        doubles.append(0.1);
        equal(doubles.get1Value(0), 0.1, "MFDouble");
        MFTime times = (MFTime) fields.get("MFTime");
        times.setValue(2, new long[] { 1000, 2500 });
        times.append(3.0);
        times.insertValue(0, 500L);
        double[] seconds = new double[4];
        times.getValue(seconds);
        equal(Arrays.toString(seconds), "[0.5, 1.0, 2.5, 3.0]", "MFTime");
        equal(times.get1JavaValue(2), 2500L, "get1JavaValue");
        MFString strings = (MFString) fields.get("MFString");
        strings.setValue(2, new String[] { "a", "" });
        strings.append("\ud83d\ude00");
        strings.insertValue(1, new String[] { "b", "c" });
        String[] texts = new String[5];
        strings.getValue(texts);
        equal(Arrays.toString(texts), "[a, b, c, , \ud83d\ude00]", "MFString");

        // Large fields must not need much time.
        float[] many = new float[300000];
        for (int i = 0; i < many.length; i++) many[i] = i;
        MFVec3f points = (MFVec3f) fields.get("MFVec3f");
        points.setValue(100000, many);
        float[] back = new float[many.length];
        points.getValue(back);
        check(points.size() == 100000 && Arrays.equals(many, back), "a large field");
        points.clear();
    }

    private void testVectors() {
        for (String name : "Vec2f 2 Vec3f 3 Vec4f 4 Matrix3f 9 Matrix4f 16 Vec2d 2 Vec3d 3 Vec4d 4 Matrix3d 9 Matrix4d 16".split(" (?=[VM])")) {
            String type = name.split(" ")[0];
            int width = Integer.parseInt(name.split(" ")[1]);
            // The interfaces of all these types have the same methods.
            try {
                Class<?> element = type.endsWith("d") ? double[].class : float[].class;
                Object value = java.lang.reflect.Array.newInstance(element.getComponentType(), width);
                for (int i = 0; i < width; i++) {
                    if (element == double[].class) ((double[]) value)[i] = i + 0.1;
                    else ((float[]) value)[i] = i + 0.5f;
                }
                Object back = java.lang.reflect.Array.newInstance(element.getComponentType(), width);
                Class<?> single = Class.forName("org.web3d.x3d.sai.SF" + type), multi = Class.forName("org.web3d.x3d.sai.MF" + type);
                single.getMethod("setValue", element).invoke(fields.get("SF" + type), value);
                single.getMethod("getValue", element).invoke(fields.get("SF" + type), back);
                check(Arrays.deepEquals(new Object[] { value }, new Object[] { back }), "SF" + type);
                Object list = fields.get("MF" + type);
                multi.getMethod("append", element).invoke(list, value);
                multi.getMethod("append", element).invoke(list, back);
                equal(((MField) list).size(), 2, "MF" + type);
                multi.getMethod("get1Value", int.class, element).invoke(list, 1, back);
                check(Arrays.deepEquals(new Object[] { value }, new Object[] { back }), "MF" + type);
            } catch (ReflectiveOperationException problem) {
                check(false, type + ": " + problem + " " + problem.getCause());
            }
        }
        float[] value = new float[4];
        SFRotation rotation = (SFRotation) fields.get("SFRotation");
        rotation.setValue(new float[] { 0, 2, 0, 1 });
        rotation.getValue(value);
        near(value, 0, 1, 0, 1);
        SFColorRGBA color = (SFColorRGBA) fields.get("SFColorRGBA");
        color.setValue(new float[] { 0.1f, 0.2f, 0.3f, 0.4f });
        color.getValue(value);
        near(value, 0.1, 0.2, 0.3, 0.4);
        MFColor colors = (MFColor) fields.get("MFColor");
        colors.setValue(2, new float[][] { { 1, 0, 0 }, { 0, 1, 0 } });
        colors.insertValue(1, new float[] { 0, 0, 1 });
        float[][] rows = new float[3][3];
        colors.getValue(rows);
        equal(Arrays.deepToString(rows), "[[1.0, 0.0, 0.0], [0.0, 0.0, 1.0], [0.0, 1.0, 0.0]]", "MFColor");
        fails(InvalidFieldValueException.class, () -> colors.append(new float[2]), "a color with two values");
        fails(InvalidFieldValueException.class, () -> color.setValue(new float[3]), "a color without alpha");
    }

    private void testNodes() {
        X3DExecutionContext scene = browser.getExecutionContext();
        SFNode single = (SFNode) fields.get("SFNode");
        MFNode multi = (MFNode) fields.get("MFNode");
        check(single.getValue() == null, "no node");
        X3DNode box = scene.createNode("Box"), sphere = scene.createNode("Sphere");
        single.setValue(box);
        check(single.getValue().equals(box) && !single.getValue().equals(sphere), "SFNode");
        single.setValue(null);
        check(single.getValue() == null, "SFNode with null");
        multi.setValue(2, new X3DNode[] { box, null });
        multi.append(sphere);
        multi.insertValue(0, sphere);
        X3DNode[] nodes = new X3DNode[multi.size()];
        multi.getValue(nodes);
        check(nodes.length == 4 && nodes[0].equals(sphere) && nodes[1].equals(box) && nodes[2] == null && nodes[3].equals(sphere), "MFNode");
        box.dispose();
        fails(InvalidNodeException.class, () -> single.setValue(box), "a node after dispose");
        fails(InvalidNodeException.class, () -> box.getNodeName(), "the name after dispose");
        equal(multi.get1Value(1).getNodeName(), "Box", "the node is still there");
        multi.clear();
    }

    private void testImages() {
        SFImage single = (SFImage) fields.get("SFImage");
        equal(single.getWidth(), 0, "width of no image");
        check(single.getImage() == null, "no image");
        single.setValue(2, 1, 3, new int[] { 0xff0000, 0x00ff80 });
        int[] pixels = new int[2];
        single.getPixels(pixels);
        check(single.getWidth() == 2 && single.getHeight() == 1 && single.getComponents() == 3 && pixels[1] == 0x00ff80, "SFImage");
        BufferedImage image = (BufferedImage) single.getImage();
        equal(image.getRGB(0, 0), 0xffff0000, "color of the image");
        equal(image.getRGB(1, 0), 0xff00ff80, "second color of the image");

        // The first row of an image in Java is the last here.
        BufferedImage drawn = new BufferedImage(2, 2, BufferedImage.TYPE_INT_ARGB);
        drawn.setRGB(0, 0, 0x80112233);
        drawn.setRGB(1, 1, 0xff445566);
        single.setImage(drawn);
        pixels = new int[4];
        single.getPixels(pixels);
        check(single.getComponents() == 4 && pixels[2] == 0x11223380 && pixels[1] == 0x445566ff, "setImage " + Arrays.toString(pixels));
        BufferedImage part = new BufferedImage(3, 3, BufferedImage.TYPE_INT_ARGB);
        part.setRGB(1, 1, 0xff010203);
        single.setSubImage(part, 5, 5, 1, 1, 1, 0);
        single.getPixels(pixels);
        check(pixels[3] == 0x010203ff && pixels[2] == 0x11223380, "setSubImage " + Arrays.toString(pixels));
        equal(((BufferedImage) single.getImage()).getRGB(0, 0), 0x80112233, "image with alpha");
        BufferedImage gray = new BufferedImage(1, 1, BufferedImage.TYPE_BYTE_GRAY);
        gray.getRaster().setSample(0, 0, 0, 77);
        single.setImage(gray);
        pixels = new int[1];
        single.getPixels(pixels);
        check(single.getComponents() == 1 && pixels[0] == 77, "gray image");
        fails(InvalidFieldValueException.class, () -> single.setValue(2, 2, 3, new int[3]), "an image without all pixels");
        fails(InvalidFieldValueException.class, () -> single.setValue(1, 1, 5, new int[1]), "an image with 5 components");

        MFImage multi = (MFImage) fields.get("MFImage");
        multi.append(drawn);
        multi.insertValue(0, gray);
        multi.append(gray);
        multi.set1Value(2, 1, 2, 1, new int[] { 5, 6 });
        check(multi.size() == 3 && multi.getWidth(1) == 2 && multi.getHeight(2) == 2 && multi.getComponents(0) == 1, "MFImage");
        multi.set1Value(3, 78);
        pixels = new int[1];
        multi.getPixels(0, pixels);
        equal(pixels[0], 78, "set1Value of an image");
        multi.remove(0);
        multi.setValue(new int[] { 1, 1, 1, 9, 0, 0, 0 });
        check(multi.size() == 2 && multi.getWidth(1) == 0, "setValue of images");
        multi.setImage(new BufferedImage[] { gray });
        equal(multi.size(), 1, "setImage of images");
    }
}
