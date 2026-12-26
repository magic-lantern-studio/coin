# The Java binding of X3D

With the option `HAVE_X3D_JAVA`, `Script` nodes can use classes written in Java, as in ISO/IEC 19777-2:2005.
`url` has the name of a class file:

    Script { inputOnly SFBool isOver outputOnly SFColor diffuseColor_changed url "Touched.class" }

The class implements `org.web3d.x3d.sai.X3DScriptImplementation`. It is compiled with `coin-x3d.jar`, which is
installed in `share/Coin/java`:

    javac -cp /usr/local/share/Coin/java/coin-x3d.jar Touched.java

## Classes are not run by default

A class can do everything that the user of the application can do. It can read and delete files, and use the network.
Java has no way to limit this any more. So the application must decide which classes are used:

    static SbBool allow(const SbString & filename, void *) { return is_trusted(filename); }
    SoX3DDB::setJavaCallback(allow, NULL);

The limits of `SoX3DDB::setLimits()` for time and memory of scripts are only for ECMAScript.

## Finding Java

Coin is not linked with Java, and loads its library when a scene needs it. It uses the first of these:

1. the virtual machine which the application has started already,
2. the one in the directory `JAVA_HOME`,
3. the one Coin was compiled with.

`COIN_X3D_JAR` is the name of `coin-x3d.jar`, if it is not where it was installed. Java 11 is needed for compiling Coin,
and the classes are compiled for Java 8 or later. This has only been tested with Java 25 on Linux.

## Directories

| Directory | Contents |
| --- | --- |
| `org/web3d/x3d/sai` | the interfaces and classes of the standard |
| `com/wizzerworks/coin/x3d` | how they work in Coin. Everything goes through the class `Native`, whose functions are in `src/x3d/X3DJava.cpp` |
| `tools` | makes the interfaces of the 233 nodes from the table that Coin uses, and builds `coin-x3d.jar` |

The interface of a node is in the package of its component in lower case and without "-", such as
`org.web3d.x3d.sai.grouping.Transform` and `org.web3d.x3d.sai.hanim.HAnimHumanoid`.

## Rules for scripts

- In a program in C++, the browser and its nodes can only be used while Coin calls the script, and in the same thread. Otherwise there is an
  `InvalidOperationTimingException`.
- After `shutdown()`, the nodes, fields and scenes the script had do not exist for it any more, as Java can keep its
  objects for a long time. So they must not be shared with other scripts.
- Other classes a script uses are loaded from the same directory.
- A script which throws an exception in `initialize()` is not used, and the next `url` is tried.
- Exceptions from other methods are printed with `SoDebugError`, at most 20 for each script.

## Java applications

`BrowserFactory.createX3DComponent()` makes a Swing component which shows scenes, and `getBrowser()` of it is for
changing them. `examples/x3d/java/Viewer.java` is an example.

    X3DComponent component = BrowserFactory.createX3DComponent(null);
    frame.add((java.awt.Component) component);
    component.getBrowser().loadURL(new String[] { "scene.x3d" }, null);

    java --enable-native-access=ALL-UNNAMED -cp /usr/local/share/Coin/java/coin-x3d.jar:. Program

- Coin is loaded from where it was installed. The system property `com.wizzerworks.coin.library` can have another file
  name. Java 24 and later print a warning without `--enable-native-access`.
- All threads can use the browser, its nodes and fields. One thread does everything in Coin, and each method waits for
  it. Listeners are called by this thread, so they must not wait for the thread of the user interface: use
  `SwingUtilities.invokeLater()`, and not `invokeAndWait()`.
- Coin draws to an image, and Swing paints it. So other components can be above it, but large windows need more time.
- Scripts in Java are only used if the parameter `com.wizzerworks.coin.allowJava` of `createX3DComponent()` is true.
  This is for all components, and the last one which was made decides.
- A program in C++ which uses Coin and starts Java can not make components, as Coin can only be used by one thread.

## Where this is not the text of the standard

The text contradicts itself in some places, and is older than X3D 3.3.

- Both names exist if it uses two: `addX3DEventListener()` and `addFieldEventListener()`, `size()` and `getSize()`.
- `X3DNode` has `getNodeType()`, but not `getType()`, which would be the field `type` of some nodes.
- The numbers in `X3DFieldTypes` are from Annex B, not from table 5.3. New types have the numbers 29 to 42. New node
  types start at 100.
- `Matrix3` and `Matrix4` have `set(row, column, value)`. The methods of `Matrix4` return a `Matrix4`, and
  multiplying a vector returns a `float[]`.
- `append()` and `insertValue()` accept single values as well as arrays.
- `updateExportedNode()` has the name in the scene first, and then the exported name. `updateImportedNode()` has the
  exported name, the new name, and the `Inline` node.
- `getNumLoops()`, `setNumLoops()` and `TouchSensor.getEnterTime()` throw an `InvalidFieldException`, as X3D has no
  such fields.

## What is missing

- Applets, which Java does not have any more, and browsers on other computers. `BrowserFactory.getBrowser()` throws a
  `NotSupportedException`.
- `ProfileInfo.getComponents()` has no components.
- Scripts for the older interface of VRML97, with `vrml.node.Script`.
