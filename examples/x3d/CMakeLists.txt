# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this source file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

# The X3D examples. They can be built with Coin, or alone with an installed Coin:
#
#   cmake -S examples/x3d -B x3d-examples -DCMAKE_PREFIX_PATH=/path/to/coin-install
#   cmake --build x3d-examples

cmake_minimum_required(VERSION 3.15)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(CoinX3DExamples LANGUAGES CXX)
  find_package(Coin CONFIG REQUIRED)
  set(_coin Coin::Coin)
else()
  set(_coin Coin)
endif()

function(add_x3d_example name source)
  add_executable(${name} ${source})
  target_link_libraries(${name} PRIVATE ${_coin})
  if(NOT _coin STREQUAL "Coin::Coin")
    target_include_directories(${name} PRIVATE
      ${PROJECT_SOURCE_DIR}/include ${PROJECT_BINARY_DIR}/include ${COIN_TARGET_INCLUDE_DIRECTORIES})
  endif()
endfunction()

add_x3d_example(x3dcreate create.cpp)
add_x3d_example(x3dconvert convert.cpp)
add_x3d_example(x3dsnapshot snapshot.cpp)
add_x3d_example(x3daccess access.cpp)

# The viewer needs OpenGL and GLUT, for example FreeGLUT.
find_package(OpenGL)
find_package(GLUT)
if(OPENGL_FOUND AND GLUT_FOUND)
  add_x3d_example(x3dviewer viewer.cpp)
  target_link_libraries(x3dviewer PRIVATE GLUT::GLUT OpenGL::GL)
else()
  message(STATUS "GLUT was not found, so the X3D viewer example is not built")
endif()
