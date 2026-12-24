# A library built without HAVE_X3D must not export anything from X3D.
execute_process(COMMAND ${NM} -D --defined-only ${LIBRARY}
  RESULT_VARIABLE result OUTPUT_VARIABLE symbols)
if(NOT result EQUAL 0 OR NOT symbols MATCHES "SoSeparator")
  message(FATAL_ERROR "Could not list the symbols of ${LIBRARY}")
endif()
string(REGEX MATCH "[^\n]*(SoX3D|so_x3d|[SM]FMatrix(3[fd]|4d)|MFImage)[^\n]*" found "${symbols}")
if(found)
  message(FATAL_ERROR "X3D symbol in a library built without X3D: ${found}")
endif()
