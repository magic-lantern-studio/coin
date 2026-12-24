add_executable(CoinX3DTest x3d/main.cpp)
target_link_libraries(CoinX3DTest Coin ${COIN_TARGET_LINK_LIBRARIES})
target_include_directories(CoinX3DTest PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_BINARY_DIR}/include
  ${COIN_TARGET_INCLUDE_DIRECTORIES})
foreach(_x3d_case typeinfo nodes fields group io box material interpolator render
                  shapes transform properties interpolators
                  faceset trianglesets lines shapenode rendershapes
                  textures texcoords rendertextures
                  lights bindable time background
                  events switch elevationgrid pointlights
                  touch drag anchor keys environmental
                  readfields readscene readerrors readfiles scene
                  prototypes externalfiles
                  extrusion geometry2d text lod billboard collision
                  fog lineproperties loadsensor)
  add_test(NAME X3D_${_x3d_case} COMMAND CoinX3DTest ${_x3d_case})
  set_tests_properties(X3D_${_x3d_case} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 60)
endforeach()
