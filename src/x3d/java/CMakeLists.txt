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

# coin-x3d.jar has the classes which scripts use, and those which use Coin. The
# interfaces of the concrete nodes are generated from the same table as in Coin.
file(GLOB_RECURSE COIN_X3D_JAVA_FILES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/com/*.java
  ${CMAKE_CURRENT_SOURCE_DIR}/org/*.java)
set(_x3d_table ${PROJECT_SOURCE_DIR}/src/x3d/generated/X3DTypeInfoData.icc)
set(_x3d_generator ${CMAKE_CURRENT_SOURCE_DIR}/tools/GenerateNodes.java)
set(_x3d_jar ${CMAKE_CURRENT_BINARY_DIR}/coin-x3d.jar)
add_custom_command(OUTPUT ${_x3d_jar}
  COMMAND ${CMAKE_COMMAND}
    -DJAVA=${Java_JAVA_EXECUTABLE} -DJAVAC=${Java_JAVAC_EXECUTABLE} -DJAR=${Java_JAR_EXECUTABLE}
    -DGENERATOR=${_x3d_generator} -DTABLE=${_x3d_table}
    -DSOURCE=${CMAKE_CURRENT_SOURCE_DIR} -DOUTPUT=${CMAKE_CURRENT_BINARY_DIR} -DFILE=${_x3d_jar}
    -DLIBRARY=${COIN_X3D_LIBRARY}
    -P ${CMAKE_CURRENT_SOURCE_DIR}/tools/BuildJar.cmake
  DEPENDS ${COIN_X3D_JAVA_FILES} ${CMAKE_CURRENT_SOURCE_DIR}/x3d.properties ${_x3d_generator} ${_x3d_table} ${CMAKE_CURRENT_SOURCE_DIR}/tools/BuildJar.cmake
  COMMENT "Building coin-x3d.jar"
  VERBATIM)
add_custom_target(CoinX3DJar ALL DEPENDS ${_x3d_jar})
