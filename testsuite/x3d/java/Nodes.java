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

import java.awt.Font;
import java.util.Arrays;
import java.util.HashSet;
import java.util.Set;

import org.web3d.x3d.sai.*;
import org.web3d.x3d.sai.geometry3d.Box;
import org.web3d.x3d.sai.geometry3d.IndexedFaceSet;
import org.web3d.x3d.sai.grouping.Group;
import org.web3d.x3d.sai.grouping.Transform;
import org.web3d.x3d.sai.interpolation.ColorInterpolator;
import org.web3d.x3d.sai.rendering.Coordinate;
import org.web3d.x3d.sai.shape.Appearance;
import org.web3d.x3d.sai.shape.Material;
import org.web3d.x3d.sai.shape.Shape;
import org.web3d.x3d.sai.text.FontStyle;
import org.web3d.x3d.sai.text.Text;

/** The interfaces of nodes. */
public class Nodes extends Check {
    private X3DExecutionContext scene;

    @Override
    protected void test() throws Exception {
        scene = browser.getExecutionContext();
        Material material = (Material) node("MATERIAL");
        float[] color = new float[3];
        material.getDiffuseColor(color);
        near(color, 1, 0, 0);
        material.setDiffuseColor(new float[] { 0, 0, 1 });
        material.setTransparency(0.5f);
        equal(material.getTransparency(), 0.5f, "transparency");
        equal(material.getNodeName(), "Material", "name of the type");
        equal(material.toString(), "Material", "toString");
        check(material.equals(node("MATERIAL")) && material.hashCode() == node("MATERIAL").hashCode(), "equal nodes");
        check(!material.equals(node("SHAPE")) && !material.equals(null), "nodes which are not equal");
        check(material.isRealized(), "realized");
        Set<Integer> types = new HashSet<>();
        for (int type : node("SHAPE").getNodeType()) types.add(type);
        equal(types, new HashSet<>(Arrays.asList(X3DNodeTypes.X3DShapeNode, X3DNodeTypes.X3DChildNode, X3DNodeTypes.X3DBoundedObject)), "types");
        fails(InvalidFieldException.class, () -> material.getField("foo"), "an unknown field");
        fails(InvalidFieldException.class, () -> material.getName(), "getName");
        fails(ClassCastException.class, () -> ((Box) node("MATERIAL")).getSolid(), "a wrong interface");

        X3DFieldDefinition[] definitions = material.getFieldDefinitions();
        int found = 0;
        for (X3DFieldDefinition definition : definitions) {
            if (definition.getName().equals("shininess") && definition.getFieldType() == X3DFieldTypes.SFFLOAT
                && definition.getAccessType() == X3DFieldTypes.INPUT_OUTPUT) found++;
        }
        check(found == 1 && definitions.length == 7, "getFieldDefinitions");

        testShape((Shape) node("SHAPE"), material);
        testGroups();
        testOthers();

        // Setting a value sends events through routes.
        Transform target = (Transform) node("TARGET");
        ((SFVec3f) node("SOURCE").getField("translation")).setValue(new float[] { 1, 2, 3 });
        equal(((SFVec3f) node("SOURCE").getField("translation_changed")).equals(node("SOURCE").getField("set_translation")), true, "names of fields");
        target.getTranslation(color);
        // This is after the function.
        near(color, 0, 0, 0);
    }

    private void testShape(Shape shape, Material material) {
        Appearance appearance = (Appearance) shape.getAppearance();
        check(appearance.getMaterial().equals(material), "getMaterial");
        check(shape.getGeometry() instanceof X3DGeometryNode, "getGeometry");
        appearance.setMaterial((X3DMaterialNode) null);
        check(appearance.getMaterial() == null, "no material");
        appearance.setMaterial(material);
        fails(InvalidFieldValueException.class, () -> ((SFNode) shape.getField("geometry")).setValue(material), "a wrong node");
        X3DProtoInstance instance = scene.createProto("Label");
        shape.setGeometry(instance);
        check(shape.getGeometry() instanceof X3DProtoInstance, "an instance as geometry");
        fails(InvalidFieldValueException.class, () -> shape.setAppearance(instance), "an instance of the wrong type");
        equal(instance.getNodeName(), "Label", "name of the prototype");
        equal(Arrays.toString(instance.getNodeType()), "[" + X3DNodeTypes.X3DProtoInstance + "]", "type of an instance");
        equal(Arrays.toString(instance.getImplementationTypes()), "[" + X3DNodeTypes.X3DGeometryNode + "]", "getImplementationTypes");
        equal(((SFFloat) instance.getField("size")).getValue(), 2f, "field of an instance");
        equal(instance.getFieldDefinitions().length, 1, "fields of an instance");

        IndexedFaceSet faces = (IndexedFaceSet) scene.createNode("IndexedFaceSet");
        Coordinate coordinate = (Coordinate) scene.createNode("Coordinate");
        coordinate.setPoint(new float[] { 0, 0, 0, 1, 0, 0, 0, 1, 0 });
        equal(coordinate.getNumCoordinates(), 3, "getNumCoordinates");
        equal(coordinate.getNumPoint(), 3, "getNumPoint");
        float[] points = new float[9];
        coordinate.getPoint(points);
        near(points, 0, 0, 0, 1, 0, 0, 0, 1, 0);
        faces.setCoord(coordinate);
        faces.setCoordIndex(new int[] { 0, 1, 2, -1 });
        equal(faces.getNumCoordIndex(), 4, "getNumCoordIndex");
        faces.setIsSolid(false);
        faces.setIsCCW(false);
        check(!faces.getSolid() && !faces.getIsSolid() && !faces.getCcw() && !faces.getIsCCW(), "solid and ccw");
        shape.setGeometry(faces);
        X3DColorNode rgba = (X3DColorNode) scene.createNode("ColorRGBA");
        rgba.setColor(new float[8]);
        equal(rgba.getNumColors(), 2, "getNumColors");
        equal(rgba.getNumComponents(), 4, "getNumComponents of a color");
        equal(((X3DTextureCoordinateNode) scene.createNode("TextureCoordinate")).getNumComponents(), 2, "getNumComponents of a coordinate");
    }

    private void testGroups() {
        Group group = (Group) node("GROUP");
        equal(group.getNumChildren(), 1, "getNumChildren");
        X3DNode child = scene.createNode("Group"), other = scene.createNode("Transform");
        group.setChildren(new X3DNode[] { child, other });
        X3DNode[] children = new X3DNode[2];
        group.getChildren(children);
        check(children[0].equals(child) && children[1].equals(other), "getChildren");
        X3DNode added = scene.createNode("Switch");
        group.addChild(added);
        group.addChild(added);
        group.addChild(scene.createNode("Switch"));
        equal(group.getNumChildren(), 4, "addChild");
        group.removeChild(child);
        group.removeChild(child);
        group.getChildren(children);
        check(group.getNumChildren() == 3 && children[1].equals(added), "removeChild");
        fails(InvalidNodeException.class, () -> group.addChild(null), "addChild without a node");
    }

    private void testOthers() {
        ColorInterpolator interpolator = (ColorInterpolator) scene.createNode("ColorInterpolator");
        interpolator.setKey(new float[] { 0, 1 });
        interpolator.setKeyValue(new float[] { 0, 0, 0, 1, 1, 1 });
        equal(interpolator.getNumKeys(), 2, "getNumKeys");
        equal(interpolator.getNumKeyValue(), 2, "getNumKeyValue");
        interpolator.setFraction(0.5f);
        fails(InvalidReadableFieldException.class, () -> ((SFFloat) interpolator.getField("set_fraction")).getValue(), "reading set_fraction");
        fails(InvalidWritableFieldException.class, () -> ((SFColor) interpolator.getField("value_changed")).setValue(new float[3]), "setting value_changed");
        check(!interpolator.getField("set_fraction").isReadable() && interpolator.getField("set_fraction").isWritable(), "access to set_fraction");
        check(interpolator.getField("value_changed").isReadable() && !interpolator.getField("value_changed").isWritable(), "access to value_changed");
        interpolator.getValueChanged(new float[3]);

        FontStyle style = (FontStyle) scene.createNode("FontStyle");
        style.setSize(2);
        style.setStyle("BOLD");
        style.setJustify(new String[] { "MIDDLE", "END" });
        check(style.getFont().getStyle() == Font.BOLD && style.getFont().getSize2D() == 2f, "getFont");
        equal(style.getHorizontalJustification(), X3DFontStyleNode.MIDDLE_JUSTIFY, "getHorizontalJustification");
        equal(style.getVerticalJustification(), X3DFontStyleNode.END_JUSTIFY, "getVerticalJustification");
        check(style.isLeftToRight() && style.isTopToBottom() && style.getSpacing() == 1f, "FontStyle");
        Text text = (Text) scene.createNode("Text");
        text.setText(new String[] { "a", "b" });
        check(text.getNumText() == 2 && text.getNumString() == 2, "Text");

        X3DTimeDependentNode sensor = (X3DTimeDependentNode) scene.createNode("TimeSensor");
        sensor.setUnPauseTime(5);
        equal(sensor.getUnPauseTime(), 5.0, "getUnPauseTime");
        fails(InvalidFieldException.class, () -> sensor.getNumLoops(), "getNumLoops");
        X3DBindableNode viewpoint = (X3DBindableNode) scene.createNode("Viewpoint");
        check(!viewpoint.isBound(), "isBound");
        X3DMetadataObject metadata = (X3DMetadataObject) scene.createNode("MetadataString");
        metadata.setName("n");
        metadata.setStandard("s");
        check(metadata.getName().equals("n") && metadata.getStandard().equals("s"), "metadata");
        viewpoint.setMetadata(metadata);
        check(viewpoint.getMetadata().equals(metadata), "getMetadata");

        // Each node has an interface with methods for all of its fields.
        for (ComponentInfo component : browser.getSupportedComponents()) {
            check(component.toX3DString().equals("COMPONENT " + component.getName() + ":" + component.getLevel()), "component");
        }
    }
}
