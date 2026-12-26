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

import java.awt.Component;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseEvent;
import java.awt.image.BufferedImage;
import java.net.InetAddress;
import java.util.Collections;
import java.util.concurrent.Callable;
import java.util.concurrent.atomic.AtomicInteger;

import javax.swing.SwingUtilities;

import org.web3d.x3d.sai.*;
import org.web3d.x3d.sai.shape.Material;

/** An application which shows scenes. It does not need a window. */
public final class Viewing {
    private static final int SIZE = 100;
    private static final String START = "PROFILE Immersive NavigationInfo { headlight FALSE } ";
    private static final String BOX = "Shape { appearance Appearance { material DEF MAT Material { diffuseColor 0 0 0 emissiveColor 1 0 0 } } "
        + "geometry Box { size 20 20 1 } } ";
    private static boolean failed;

    private Viewing() {
    }

    private static void check(boolean ok, String what) {
        if (ok) return;
        failed = true;
        System.out.println("failed: " + what);
    }

    private static void fails(Class<? extends Exception> type, Callable<?> code, String what) {
        try {
            code.call();
        } catch (Exception problem) {
            check(type.isInstance(problem), what + " throws " + problem);
            return;
        }
        check(false, what + " throws nothing");
    }

    private static int paint(Component component) throws Exception {
        BufferedImage image = new BufferedImage(SIZE, SIZE, BufferedImage.TYPE_INT_RGB);
        SwingUtilities.invokeAndWait(() -> component.paint(image.getGraphics()));
        return image.getRGB(SIZE / 2, SIZE / 2) & 0xffffff;
    }

    /** The pixel is drawn later by another thread. */
    private static void expect(Component component, int color, String what) throws Exception {
        int found = paint(component);
        for (int i = 0; i < 200 && found != color; i++) {
            Thread.sleep(20);
            found = paint(component);
        }
        check(found == color, what + String.format(": the color is %06x instead of %06x", found, color));
    }

    private static void sendMouse(Component component, int type, int button) {
        SwingUtilities.invokeLater(() -> component.dispatchEvent(
            new MouseEvent(component, type, System.currentTimeMillis(), 0, SIZE / 2, SIZE / 2, 1, false, button)));
    }

    private static void waitFor(AtomicInteger value, int wanted, String what) throws Exception {
        for (int i = 0; i < 200 && value.get() < wanted; i++) Thread.sleep(20);
        check(value.get() == wanted, what + ": " + value.get() + " instead of " + wanted);
    }

    private static Component create(boolean allowJava) {
        X3DComponent created = BrowserFactory.createX3DComponent(
            allowJava ? Collections.singletonMap("com.wizzerworks.coin.allowJava", true) : null);
        Component component = (Component) created;
        component.setSize(SIZE, SIZE);
        return component;
    }

    public static void main(String[] arguments) throws Exception {
        Component component = create(false);
        ExternalBrowser browser = ((X3DComponent) component).getBrowser();
        check(browser.getName().equals("Coin") && browser.equals(((X3DComponent) component).getBrowser()), "browser");
        check(browser.getExecutionContext().getRootNodes() == null, "the first scene is empty");
        fails(X3DException.class, () -> {
            BrowserFactory.setBrowserFactoryImpl(new com.wizzerworks.coin.x3d.CoinBrowserFactory());
            return null;
        }, "a second factory");
        fails(NotSupportedException.class, () -> BrowserFactory.getBrowser(InetAddress.getLoopbackAddress(), 1), "getBrowser");

        AtomicInteger initialized = new AtomicInteger();
        browser.addBrowserListener(event -> {
            if (event.getID() == BrowserEvent.INITIALIZED && event.getSource() == browser) initialized.incrementAndGet();
        });
        browser.replaceWorld(browser.createX3DFromString(START + BOX + "DEF TOUCH TouchSensor { } DEF KEY KeySensor { }"));
        waitFor(initialized, 1, "INITIALIZED");
        testScene(component, browser);
        testThreads(browser);
        testJava(arguments[0]);

        browser.dispose();
        check(paint(component) != 0xff0000, "nothing is shown after dispose");
        fails(InvalidBrowserException.class, () -> browser.getName(), "a browser after dispose");
        System.out.println(failed ? "not ok" : "ok");
        System.exit(failed ? 1 : 0);
    }

    private static void testScene(Component component, ExternalBrowser browser) throws Exception {
        expect(component, 0xff0000, "a red box");
        X3DExecutionContext scene = browser.getExecutionContext();
        Material material = (Material) scene.getNamedNode("MAT");
        material.setEmissiveColor(new float[] { 0, 1, 0 });
        expect(component, 0x00ff00, "another color");
        browser.beginUpdate();
        material.setEmissiveColor(new float[] { 0, 0, 1 });
        Thread.sleep(150);
        check(paint(component) == 0x00ff00, "changes between beginUpdate and endUpdate are not shown");
        browser.endUpdate();
        expect(component, 0x0000ff, "endUpdate");

        // Listeners, and what the user does
        AtomicInteger changes = new AtomicInteger(), touches = new AtomicInteger(), keys = new AtomicInteger();
        material.getField("transparency").addX3DEventListener(event -> {
            if (((SFFloat) event.getSource()).getValue() == 0.25f) changes.incrementAndGet();
        });
        material.setTransparency(0.25f);
        waitFor(changes, 1, "event of a field");
        scene.getNamedNode("TOUCH").getField("touchTime").addX3DEventListener(event -> touches.incrementAndGet());
        sendMouse(component, MouseEvent.MOUSE_MOVED, 0);
        sendMouse(component, MouseEvent.MOUSE_PRESSED, 1);
        sendMouse(component, MouseEvent.MOUSE_RELEASED, 1);
        waitFor(touches, 1, "TouchSensor");
        scene.getNamedNode("KEY").getField("keyPress").addX3DEventListener(event -> {
            if (((SFString) event.getSource()).getValue().equals("a")) keys.incrementAndGet();
        });
        // Without a window, no component has the focus.
        KeyEvent key = new KeyEvent(component, KeyEvent.KEY_PRESSED, System.currentTimeMillis(), 0, KeyEvent.VK_A, 'a');
        SwingUtilities.invokeLater(() -> {
            for (KeyListener listener : component.getKeyListeners()) listener.keyPressed(key);
        });
        waitFor(keys, 1, "KeySensor");

        // Objects which are not proxies in scripts
        X3DNode a = scene.createNode("Transform"), b = scene.createNode("Transform");
        X3DRoute route = scene.addRoute(a, "translation_changed", b, "set_translation");
        check(scene.getRoutes().length == 1 && route.getSourceNode().equals(a), "a route");
        ((SFVec3f) a.getField("translation")).setValue(new float[] { 1, 2, 3 });
        float[] value = new float[3];
        for (int i = 0; i < 100 && value[2] != 3; i++) {
            Thread.sleep(20);
            ((SFVec3f) b.getField("translation")).getValue(value);
        }
        check(value[2] == 3, "the event of the route");
        scene.deleteRoute(route);
        check(scene.getRoutes() == null && scene.equals(browser.getExecutionContext()), "the scene");
        try {
            scene.getNamedNode("MISSING");
            check(false, "a missing node");
        } catch (InvalidNodeException problem) {
            boolean found = false;
            for (StackTraceElement element : problem.getStackTrace()) found |= element.getMethodName().equals("testScene");
            check(found, "the stack trace has the place in the program");
        }
        fails(InvalidX3DException.class, () -> browser.createX3DFromString("Group { children [ "), "wrong text");
    }

    private static void testThreads(ExternalBrowser browser) throws Exception {
        X3DExecutionContext scene = browser.getExecutionContext();
        X3DGroupingNode group = (X3DGroupingNode) scene.createNode("Group");
        Thread[] threads = new Thread[4];
        for (int i = 0; i < threads.length; i++) {
            threads[i] = new Thread(() -> {
                for (int j = 0; j < 100; j++) group.addChild(scene.createNode("Transform"));
            });
            threads[i].start();
        }
        for (Thread thread : threads) thread.join();
        check(group.getNumChildren() == 400, "children from several threads: " + group.getNumChildren());
    }

    /** Two components, and scripts in Java if the application allows them. */
    private static void testJava(String script) throws Exception {
        Component component = create(true);
        ExternalBrowser browser = ((X3DComponent) component).getBrowser();
        browser.replaceWorld(browser.createX3DFromString(START + BOX + "DEF SCRIPT Script { inputOnly SFBool isOver outputOnly SFColor diffuseColor_changed "
            + "url \"" + script + "\" } ROUTE SCRIPT.diffuseColor_changed TO MAT.emissiveColor"));
        expect(component, 0xff0000, "the second component");
        // Touched.java sets the color to blue for FALSE.
        ((SFBool) browser.getExecutionContext().getNamedNode("SCRIPT").getField("isOver")).setValue(false);
        expect(component, 0x0000ff, "a script in Java");
        browser.dispose();
    }
}
