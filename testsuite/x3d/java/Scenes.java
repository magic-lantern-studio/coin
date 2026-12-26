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

import java.io.ByteArrayInputStream;
import java.io.StringReader;
import java.nio.charset.StandardCharsets;

import javax.xml.parsers.DocumentBuilderFactory;

import org.web3d.x3d.sai.*;
import org.xml.sax.InputSource;

/** The services of the browser, scenes, routes and prototypes. */
public class Scenes extends Check {
    @Override
    protected void test() throws Exception {
        X3DScene scene = (X3DScene) browser.getExecutionContext();
        check(scene.equals(browser.getExecutionContext()), "equal scenes");
        equal(browser.getName(), "Coin", "name");
        check(!browser.getVersion().isEmpty() && browser.getCurrentSpeed() >= 0 && browser.getCurrentFrameRate() >= 0, "browser");
        equal(browser.getProfile("Interchange").toX3DString(), "PROFILE Interchange", "profile");
        equal(browser.getComponent("Grouping", 1).getLevel(), 1, "component");
        fails(NotSupportedException.class, () -> browser.getProfile("Foo"), "a profile");
        fails(NotSupportedException.class, () -> browser.getComponent("Grouping", 99), "a component");
        equal(browser.getBrowserProperties().get("CONCRETE_NODES"), true, "properties");
        fails(UnsupportedOperationException.class, () -> browser.getBrowserProperties().clear(), "changing properties");
        check(browser.getRenderingProperties().containsKey("Shading"), "rendering properties");
        browser.setDescription("from Java");

        equal(scene.getSpecificationVersion(), "3.3", "version");
        equal(scene.getEncoding(), X3DExecutionContext.CLASSIC_VRML_ENCODING, "encoding");
        equal(scene.getProfile().getName(), "Immersive", "profile of the scene");
        equal(scene.getComponents()[0].toX3DString(), "COMPONENT Scripting:1", "component of the scene");
        equal(scene.getMetaData("title"), "test", "meta");
        scene.setMetaData("title", "other");
        equal(scene.getMetaData("title"), "other", "changed meta");
        scene.setMetaData("title", null);
        check(scene.getMetaData("title") == null, "removed meta");
        check(scene.getWorldURL() != null, "getWorldURL");

        testNames(scene);
        testRoutes(scene);
        testPrototypes(scene);
        testCreate(scene);
    }

    private void testNames(X3DScene scene) {
        X3DNode node = scene.getNamedNode("A");
        scene.updateNamedNode("NEW", node);
        check(scene.getNamedNode("NEW").equals(node), "updateNamedNode");
        scene.removeNamedNode("NEW");
        fails(InvalidNodeException.class, () -> scene.getNamedNode("NEW"), "a name which was removed");
        fails(InvalidNameException.class, () -> scene.removeNamedNode("NEW"), "removing it again");
        fails(InvalidNameException.class, () -> scene.createNode("Foo"), "an unknown type");
        fails(InvalidNodeException.class, () -> scene.updateNamedNode("X", null), "no node");
        scene.updateExportedNode("A", "OUT");
        check(scene.getExportedNode("OUT").equals(node), "getExportedNode");
        scene.removeExportedNode("OUT");
        fails(InvalidNodeException.class, () -> scene.getExportedNode("OUT"), "an export which was removed");
        fails(InvalidNodeException.class, () -> scene.getImportedNode("X"), "an unknown import");
        fails(InvalidNodeException.class, () -> scene.updateImportedNode("X", "Y", node), "importing from a Transform");

        int count = scene.getRootNodes().length;
        X3DNode root = scene.createNode("Group");
        scene.addRootNode(root);
        equal(scene.getRootNodes().length, count + 1, "addRootNode");
        fails(NodeInUseException.class, () -> scene.addRootNode(root), "adding it again");
        scene.removeRootNode(root);
        equal(scene.getRootNodes().length, count, "removeRootNode");
        fails(InvalidNodeException.class, () -> scene.removeRootNode(root), "removing it again");
        equal(root.getNodeName(), "Group", "the removed node");
    }

    /** There is no array if there are none. */
    private int countRoutes(X3DScene scene) {
        return scene.getRoutes() == null ? 0 : scene.getRoutes().length;
    }

    private void testRoutes(X3DScene scene) {
        X3DNode a = scene.getNamedNode("A"), b = scene.getNamedNode("B");
        int count = countRoutes(scene);
        X3DRoute route = scene.addRoute(a, "scale_changed", b, "set_scale");
        equal(countRoutes(scene), count + 1, "addRoute");
        check(route.getSourceNode().equals(a) && route.getDestinationNode().equals(b), "nodes of a route");
        equal(route.getSourceField() + " " + route.getDestinationField(), "scale_changed set_scale", "fields of a route");
        scene.deleteRoute(route);
        equal(countRoutes(scene), count, "deleteRoute");
        fails(InvalidRouteException.class, () -> scene.deleteRoute(route), "deleting it again");
        fails(InvalidNodeException.class, () -> scene.addRoute(null, "scale", b, "scale"), "a route from no node");
        fails(InvalidFieldException.class, () -> scene.addRoute(a, "foo", b, "scale"), "a route from no field");
        fails(InvalidReadableFieldException.class, () -> scene.addRoute(a, "addChildren", b, "children"), "a route from an input");
        fails(InvalidWritableFieldException.class, () -> scene.addRoute(a, "translation", b, "bboxSize"), "a route to no input");
    }

    private void testPrototypes(X3DScene scene) {
        X3DProtoDeclaration declaration = scene.getProtoDeclaration("Label");
        X3DFieldDefinition[] definitions = declaration.getFieldDefinitions();
        check(definitions.length == 1 && definitions[0].getName().equals("size"), "fields of the prototype");
        X3DProtoInstance instance = declaration.createInstance();
        ((SFFloat) instance.getField("size")).setValue(3);
        equal(((SFFloat) instance.getField("size")).getValue(), 3f, "field of the instance");
        scene.updateProtoDeclaration("Other", declaration);
        equal(scene.createProto("Other").getFieldDefinitions().length, 1, "updateProtoDeclaration");
        scene.removeProtoDeclaration("Other");
        fails(InvalidNameException.class, () -> scene.getProtoDeclaration("Other"), "a prototype which was removed");
        fails(InvalidNameException.class, () -> scene.createProto("Other"), "an instance of it");
        X3DExternProtoDeclaration external = scene.getExternProtoDeclaration("Missing");
        check(!(external instanceof X3DScene), "external prototype");
        equal(external.getFieldDefinitions()[0].getName(), "x", "fields of the external prototype");
        int state = external.getLoadState();
        check(state == X3DLoadStateTypes.LOAD_NOT_STARTED || state == X3DLoadStateTypes.LOAD_FAILED, "state of the external prototype");
        fails(InvalidNodeException.class, () -> external.createInstance(), "an instance of a missing prototype");
    }

    private void testCreate(X3DScene scene) throws Exception {
        X3DScene other = browser.createX3DFromString("PROFILE Interchange DEF X Shape { geometry Sphere { radius 5 } }");
        X3DNode[] nodes = other.getRootNodes();
        equal(nodes.length, 1, "createX3DFromString");
        check(other.getNamedNode("X").equals(nodes[0]) && other.getRoutes() == null, "nodes of the new scene");
        fails(NodeInUseException.class, () -> scene.addRootNode(nodes[0]), "a node of another scene");
        other.removeRootNode(nodes[0]);
        check(other.getRootNodes() == null, "no nodes");
        scene.addRootNode(nodes[0]);
        fails(InvalidX3DException.class, () -> browser.createX3DFromString("Group { children [ "), "wrong text");

        String xml = "<X3D profile='Immersive' version='3.3'><Scene><Group DEF='G\u00e9'/></Scene></X3D>";
        X3DScene read = browser.createX3DFromStream(new ByteArrayInputStream(xml.getBytes(StandardCharsets.UTF_8)));
        equal(read.getEncoding(), X3DExecutionContext.XML_ENCODING, "encoding of a stream");
        equal(read.getNamedNode("G\u00e9").getNodeName(), "Group", "createX3DFromStream");
        X3DScene imported = browser.importDocument(
            DocumentBuilderFactory.newInstance().newDocumentBuilder().parse(new InputSource(new StringReader(xml))));
        equal(imported.getNamedNode("G\u00e9").getNodeName(), "Group", "importDocument");

        X3DScene empty = browser.createScene(browser.getProfile("Interchange"), new ComponentInfo[] { browser.getComponent("Text", 1) });
        check(empty.getRootNodes() == null && empty.getEncoding() == X3DExecutionContext.SCRIPTED_ENCODING, "createScene");
        equal(empty.getComponents()[0].getName(), "Text", "component of the new scene");
        check(browser.createScene(browser.getProfile("Core"), null).getComponents() == null, "no components");
        empty.dispose();
        fails(InvalidExecutionContextException.class, () -> empty.getRootNodes(), "a scene after dispose");
        check(browser.createX3DFromURL(new String[] { "missing.x3dv" }) == null, "a missing file");
    }
}
