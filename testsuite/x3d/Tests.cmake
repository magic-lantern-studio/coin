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

add_executable(CoinX3DTest x3d/main.cpp)
target_link_libraries(CoinX3DTest Coin ${COIN_TARGET_LINK_LIBRARIES})
target_include_directories(CoinX3DTest PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_BINARY_DIR}/include
  ${COIN_TARGET_INCLUDE_DIRECTORIES})
target_compile_definitions(CoinX3DTest PRIVATE
  COIN_X3D_EXAMPLES="${PROJECT_SOURCE_DIR}/examples/x3d/scenes")
if(MSVC)
  # The file is large.
  target_compile_options(CoinX3DTest PRIVATE /bigobj)
endif()
set(_x3d_scripting)
if(HAVE_X3D_SCRIPTING)
  target_compile_definitions(CoinX3DTest PRIVATE HAVE_X3D_SCRIPTING)
  set(_x3d_scripting ecmascript)
endif()
set(_x3d_java)
if(HAVE_X3D_JAVA)
  set(_x3d_java java javaexamples javaevents)
  set(_x3d_separator ":")
  if(WIN32)
    set(_x3d_separator "$<SEMICOLON>") # otherwise, CMake makes two arguments
  endif()
  set(_x3d_jar ${PROJECT_BINARY_DIR}/src/x3d/java/coin-x3d.jar)
  set(_x3d_classes ${PROJECT_BINARY_DIR}/testsuite/x3djava)
  file(GLOB_RECURSE _x3d_java_files CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/x3d/java/*.java)
  file(MAKE_DIRECTORY ${_x3d_classes})
  add_custom_command(OUTPUT ${_x3d_classes}/Check.class
    COMMAND ${Java_JAVAC_EXECUTABLE} --release 8 -Xlint:-options -encoding UTF-8 -cp ${_x3d_jar} -d ${_x3d_classes} ${_x3d_java_files}
    DEPENDS CoinX3DJar ${_x3d_jar} ${_x3d_java_files}
    COMMENT "Building the Java classes of the tests"
    VERBATIM)
  add_custom_target(CoinX3DTestClasses DEPENDS ${_x3d_classes}/Check.class)
  add_dependencies(CoinX3DTest CoinX3DTestClasses)
  target_compile_definitions(CoinX3DTest PRIVATE HAVE_X3D_JAVA
    COIN_X3D_TEST_JAR="${_x3d_jar}" COIN_X3D_TEST_CLASSES="${_x3d_classes}")
endif()
if(HAVE_X3D_PHYSICS)
  target_compile_definitions(CoinX3DTest PRIVATE HAVE_X3D_PHYSICS)
  set(_x3d_physics rigidbodies contacts collisionsensor joints physicserrors)
else()
  set(_x3d_physics nophysics)
endif()
if(HAVE_X3D_DIS)
  target_compile_definitions(CoinX3DTest PRIVATE HAVE_X3D_DIS)
  if(NOT WIN32)
    set(_x3d_dis diswriter disreader disradio disnetwork dismanager)
  endif()
else()
  set(_x3d_dis nodis)
endif()
if(HAVE_X3D_JAVA)
  # An application in Java. Its window is only an image.
  add_test(NAME X3D_javaapplication COMMAND ${Java_JAVA_EXECUTABLE} -Djava.awt.headless=true
    -Dcom.wizzerworks.coin.library=$<TARGET_FILE:Coin> -cp ${_x3d_jar}${_x3d_separator}${_x3d_classes} Viewing ${_x3d_classes}/Touched.class)
  set_tests_properties(X3D_javaapplication PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 60)
endif()
foreach(_x3d_case typeinfo nodes fields group io box material interpolator render
                  shapes transform properties interpolators
                  faceset trianglesets quadsets cad lines shapenode rendershapes
                  textures texcoords rendertextures
                  lights ambient bindable time background
                  events switch elevationgrid pointlights
                  touch drag anchor keys environmental
                  readfields readscene readerrors readfiles scene
                  prototypes externalfiles
                  extrusion geometry2d text lod billboard collision
                  fog lineproperties loadsensor audio movie script browser services inlinebinding largescenes examplescenes
                  writescene shaders shaderfields vertexattributes texture3d volumefiles clipplanes fillproperties
                  orthoviewpoint viewpointgroups curves2d
                  volumes volumestyles volumesegments
                  splines localfog twosidedmaterial texturebackground transformsensor cubemap
                  generatedcubemap chasers dampers linepick linepicksurfaces pointpick primitivepick
                  volumepick pickablegroup picktargets layers layerevents viewport layout
                  screengroup screentext geosystem geolocation geoorigin geogeometry
                  geosensors geolod nurbscurve nurbssurface nurbstexcoords nurbstrimming
                  nurbssweeps nurbsset nurbsinterpolators hanimskeleton hanimskin hanimdisplacers
                  particleemitters particlephysics particledrawing particleevents
                  collidables ${_x3d_physics}
                  disnodes ${_x3d_dis}
                  binary convert convertvrml
                  ${_x3d_scripting} ${_x3d_java})
  add_test(NAME X3D_${_x3d_case} COMMAND CoinX3DTest ${_x3d_case})
  set_tests_properties(X3D_${_x3d_case} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 60)
  if(WIN32 AND DEFINED ENV{COIN_CI_TEST_DLLS})
    # See .github/workflows/x3d-build.yml, which gets Mesa.
    set_tests_properties(X3D_${_x3d_case} PROPERTIES ENVIRONMENT "COIN_X3D_TEST_NEEDS_OPENGL=1")
  endif()
endforeach()
