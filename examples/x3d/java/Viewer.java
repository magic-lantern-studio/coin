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

// A small viewer for X3D files in Java, which uses the component of Coin in a window.
//
// Usage: java -cp /usr/local/share/Coin/java/coin-x3d.jar:. Viewer FILE
//
// Mouse: drag to turn around the scene, wheel to go nearer or away.
// Keys:  Page Up, Page Down, Home, End for the viewpoints. Others go to the scene.

import java.awt.BorderLayout;
import java.awt.Component;
import java.io.File;

import javax.swing.JButton;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.SwingUtilities;

import org.web3d.x3d.sai.BrowserEvent;
import org.web3d.x3d.sai.BrowserFactory;
import org.web3d.x3d.sai.ExternalBrowser;
import org.web3d.x3d.sai.X3DComponent;

public final class Viewer {
    private Viewer() {
    }

    public static void main(String[] arguments) {
        if (arguments.length != 1) {
            System.err.println("Usage: Viewer FILE");
            System.exit(2);
        }
        SwingUtilities.invokeLater(() -> show(arguments[0]));
    }

    private static void show(String file) {
        // Scripts in Java are not run, as they could do everything this program can do.
        X3DComponent component = BrowserFactory.createX3DComponent(null);
        ExternalBrowser browser = component.getBrowser();

        JLabel status = new JLabel(file);
        // The browser calls this in its own thread.
        browser.addBrowserListener(event -> {
            int id = event.getID();
            if (id == BrowserEvent.URL_ERROR) SwingUtilities.invokeLater(() -> status.setText("The file can not be read: " + file));
        });

        JButton previous = new JButton("Previous viewpoint"), next = new JButton("Next viewpoint");
        previous.addActionListener(event -> browser.previousViewpoint());
        next.addActionListener(event -> browser.nextViewpoint());
        JPanel buttons = new JPanel();
        buttons.add(previous);
        buttons.add(next);
        buttons.add(status);

        JFrame frame = new JFrame("Coin X3D viewer");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.add((Component) component, BorderLayout.CENTER);
        frame.add(buttons, BorderLayout.SOUTH);
        frame.pack();
        frame.setVisible(true);
        browser.loadURL(new String[] { new File(file).getAbsolutePath() }, null);
    }
}
