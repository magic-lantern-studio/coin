add_executable(CoinX3DTest x3d/main.cpp)
target_link_libraries(CoinX3DTest Coin ${COIN_TARGET_LINK_LIBRARIES})
target_include_directories(CoinX3DTest PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_BINARY_DIR}/include
  ${COIN_TARGET_INCLUDE_DIRECTORIES})
set(_x3d_scripting)
if(HAVE_X3D_SCRIPTING)
  target_compile_definitions(CoinX3DTest PRIVATE HAVE_X3D_SCRIPTING)
  set(_x3d_scripting ecmascript)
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
                  fog lineproperties loadsensor audio movie script browser services inlinebinding largescenes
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
                  ${_x3d_scripting})
  add_test(NAME X3D_${_x3d_case} COMMAND CoinX3DTest ${_x3d_case})
  set_tests_properties(X3D_${_x3d_case} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 60)
endforeach()
