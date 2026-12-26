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

import java.awt.Color;
import java.awt.Dimension;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.event.ComponentEvent;
import java.awt.event.ComponentListener;
import java.awt.event.InputEvent;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.awt.event.MouseWheelEvent;
import java.awt.geom.AffineTransform;
import java.awt.image.BufferedImage;
import java.awt.image.DataBufferInt;

import javax.swing.JComponent;

import org.web3d.x3d.sai.ExternalBrowser;
import org.web3d.x3d.sai.InvalidBrowserException;
import org.web3d.x3d.sai.X3DComponent;

/**
 * Shows a scene. Coin draws it to an image in its own thread, and this is painted like
 * other components of Swing. So it can be used together with them.
 */
final class CoinComponent extends JComponent implements X3DComponent {
    private static final long serialVersionUID = 1L;
    private static final int MOVED = 0, PRESSED = 1, RELEASED = 2, WHEEL = 3;

    private final transient ExternalBrowser browser;
    /** Is 0 when the browser has been disposed. */
    private volatile long viewer;
    /** The size of the image. There is no component to look at in the thread of Coin. */
    private volatile Dimension size = new Dimension();
    private volatile boolean resized;
    private transient BufferedImage image;
    /** Whether the last image has not been painted yet. */
    private volatile boolean painting;

    CoinComponent(boolean allowJava) {
        Application.start();
        CoinExternalBrowser created = new CoinExternalBrowser(this);
        run(0, () -> {
            Native.allowJava(allowJava);
            viewer = Native.viewerCreate(created);
            Application.add(this);
        });
        browser = (ExternalBrowser) Application.guard(created, viewer);
        created.setSource(browser);
        setFocusable(true);
        // Tab is also a key for the scene.
        setFocusTraversalKeysEnabled(false);
        setPreferredSize(new Dimension(640, 480));
        Input input = new Input();
        addMouseListener(input);
        addMouseMotionListener(input);
        addMouseWheelListener(input);
        addKeyListener(input);
        addComponentListener(input);
    }

    private static void run(long viewer, Runnable function) {
        try {
            Application.call(viewer, () -> {
                function.run();
                return null;
            });
        } catch (RuntimeException | Error problem) {
            throw problem;
        } catch (Throwable problem) {
            throw new InvalidBrowserException(problem.toString());
        }
    }

    @Override
    public ExternalBrowser getBrowser() {
        return browser;
    }

    // *** Called in the thread of Coin

    void close() {
        if (viewer == 0) return;
        Application.remove(this);
        Native.viewerDestroy(viewer);
        viewer = 0;
        repaint();
    }

    void drawFrame() {
        Dimension wanted = size;
        if (wanted.width <= 0 || wanted.height <= 0 || painting) return;
        Native.enter(viewer);
        try {
            if (!Native.viewerIsChanged() && !resized) return;
            resized = false;
            BufferedImage next = new BufferedImage(wanted.width, wanted.height, BufferedImage.TYPE_INT_RGB);
            if (!Native.viewerDraw(wanted.width, wanted.height, ((DataBufferInt) next.getRaster().getDataBuffer()).getData())) return;
            synchronized (this) {
                image = next;
            }
            painting = true;
            repaint();
        } finally {
            Native.leave();
        }
    }

    // *** Called in the thread of the user interface

    /** Pixels of the screen for one of the user interface. */
    private double getScale(Graphics2D graphics) {
        AffineTransform transform = graphics.getDeviceConfiguration().getDefaultTransform();
        return Math.max(transform.getScaleX(), 1.0);
    }

    private double scale = 1.0;

    private void updateSize() {
        Dimension wanted = new Dimension((int) Math.round(getWidth() * scale), (int) Math.round(getHeight() * scale));
        if (wanted.equals(size)) return;
        size = wanted;
        resized = true;
    }

    @Override
    protected void paintComponent(Graphics graphics) {
        Graphics2D target = (Graphics2D) graphics.create();
        scale = getScale(target);
        updateSize();
        BufferedImage current;
        synchronized (this) {
            current = viewer == 0 ? null : image;
        }
        painting = false;
        target.setColor(getBackground() == null ? Color.BLACK : getBackground());
        if (current == null) target.fillRect(0, 0, getWidth(), getHeight());
        else {
            target.setRenderingHint(RenderingHints.KEY_INTERPOLATION, RenderingHints.VALUE_INTERPOLATION_BILINEAR);
            target.drawImage(current, 0, 0, getWidth(), getHeight(), null);
        }
        target.dispose();
    }

    private final class Input extends MouseAdapter implements KeyListener, ComponentListener {
        private int getModifiers(InputEvent event) {
            return (event.isShiftDown() ? 1 : 0) + (event.isControlDown() ? 2 : 0) + (event.isAltDown() ? 4 : 0);
        }

        /** Coin gets the events later, as the user interface must not wait for it. */
        private void send(Runnable function) {
            Application.post(() -> {
                if (viewer == 0) return;
                Native.enter(viewer);
                try {
                    function.run();
                } catch (RuntimeException problem) {
                    ScriptRunner.postError(problem);
                } finally {
                    Native.leave();
                }
            });
        }

        private void sendMouse(MouseEvent event, int type, double wheel) {
            int x = (int) (event.getX() * scale), y = (int) (event.getY() * scale);
            int button = event.getButton(), modifiers = getModifiers(event);
            send(() -> Native.viewerMouse(type, button, x, y, modifiers, wheel));
        }

        @Override
        public void mousePressed(MouseEvent event) {
            requestFocusInWindow();
            sendMouse(event, PRESSED, 0);
        }

        @Override
        public void mouseReleased(MouseEvent event) {
            sendMouse(event, RELEASED, 0);
        }

        @Override
        public void mouseMoved(MouseEvent event) {
            sendMouse(event, MOVED, 0);
        }

        @Override
        public void mouseDragged(MouseEvent event) {
            sendMouse(event, MOVED, 0);
        }

        @Override
        public void mouseWheelMoved(MouseWheelEvent event) {
            sendMouse(event, WHEEL, event.getPreciseWheelRotation());
        }

        private void sendKey(KeyEvent event, boolean down) {
            int code = event.getKeyCode(), modifiers = getModifiers(event);
            char character = event.getKeyChar();
            send(() -> Native.viewerKey(code, character == KeyEvent.CHAR_UNDEFINED ? 0 : character, down, modifiers));
        }

        @Override
        public void keyPressed(KeyEvent event) {
            sendKey(event, true);
        }

        @Override
        public void keyReleased(KeyEvent event) {
            sendKey(event, false);
        }

        @Override
        public void keyTyped(KeyEvent event) {
        }

        @Override
        public void componentResized(ComponentEvent event) {
            updateSize();
        }

        @Override
        public void componentShown(ComponentEvent event) {
            updateSize();
        }

        @Override
        public void componentMoved(ComponentEvent event) {
        }

        @Override
        public void componentHidden(ComponentEvent event) {
            // Coin does not have to draw what nobody sees.
            size = new Dimension();
        }
    }
}
