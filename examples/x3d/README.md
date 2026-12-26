# X3D examples

Small programs which use the X3D support of Coin, and scenes to try them with.

| Program | Source | What it shows |
|---|---|---|
| `x3dviewer FILE` | `viewer.cpp` | A window for X3D scenes, with viewpoints, sensors, links and scripts. Needs GLUT |
| `x3dsnapshot FILE IMAGE [SECONDS]` | `snapshot.cpp` | Drawing a scene to an image file, without a window |
| `x3dconvert INPUT OUTPUT` | `convert.cpp` | Converting Open Inventor, VRML97 and X3D files to X3D |
| `x3dcreate [DIRECTORY]` | `create.cpp` | Making a scene with routes in C++, and writing it in three encodings |
| `x3daccess` | `access.cpp` | The Scene Access Interface: names, fields, events, routes and prototypes |

## Building

Coin must be compiled with `HAVE_X3D=ON` and installed. From the Coin source directory:

```sh
cmake -S examples/x3d -B x3d-examples -DCMAKE_PREFIX_PATH=/path/to/coin-install
cmake --build x3d-examples
./x3d-examples/x3dviewer examples/x3d/scenes/hello.x3dv
```

They are also built with Coin itself if `COIN_BUILD_EXAMPLES` and `HAVE_X3D` are on. The other
examples of Coin are built then too, and need GLFW, Qt and SDL3.

## Java

`java/Viewer.java` is a small viewer in Java. It needs Coin with `HAVE_X3D_JAVA`:

```sh
javac -cp /usr/local/share/Coin/java/coin-x3d.jar -d . examples/x3d/java/Viewer.java
java --enable-native-access=ALL-UNNAMED -cp /usr/local/share/Coin/java/coin-x3d.jar:. Viewer examples/x3d/scenes/hello.x3dv
```

`src/x3d/java/README.md` describes scripts and applications in Java.

## Scenes

| File in `scenes` | What it shows |
|---|---|
| `hello.x3dv` | Shapes, text, a background and two viewpoints |
| `animation.x3d` | A time sensor, interpolators and routes, in the XML encoding |
| `interaction.x3dv` | Dragging, a switch which is held down, and a link to a viewpoint |
| `prototype.x3dv` | A new node made with `PROTO` |
| `script.x3dv` | ECMAScript which counts clicks. Needs `HAVE_X3D_SCRIPTING` |
| `inline.x3dv`, `part.x3dv` | A file which uses another one, with `IMPORT` and `EXPORT` |
| `physics.x3dv` | Falling boxes and a ball. Needs `HAVE_X3D_PHYSICS` |
| `particles.x3dv` | A fountain |
| `layers.x3dv` | A second view in a corner of the window |

## Keys and mouse of the viewer

| Input | Action |
|---|---|
| Drag with the left button | Turn around the scene |
| Wheel | Go nearer or away |
| Page Up, Page Down, Home, End | Previous, next, first and last viewpoint |
| `r` | Back to the viewpoint |
| Escape | Quit |

Clicks and drags on something with a sensor or link go to the scene.
