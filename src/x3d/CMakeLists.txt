# source files
set(COIN_X3D_FILES
	X3DBox.cpp
	X3DFields.cpp
	X3DGeometryNode.cpp
	X3DGroup.cpp
	X3DGroupingNode.cpp
	X3DInit.cpp
	X3DInterpolatorNode.cpp
	X3DMaterial.cpp
	X3DPositionInterpolator.cpp
	X3DTypeInfo.cpp
)

# Files excluded from public API documentation, included in complete documentation.
set(COIN_X3D_INTERNAL_FILES
	SoX3DMacrosP.h
	generated/SoX3DNodeFieldsP.h
)

# build library
if(COIN_BUILD_SINGLE_LIB)
	foreach(SRCFILE ${COIN_X3D_FILES})
		set(COIN_SOURCE ${COIN_SOURCE} x3d/${SRCFILE} CACHE INTERNAL "COIN_SOURCE")
	endforeach(SRCFILE)
else()
	add_library(x3d OBJECT ${COIN_X3D_FILES})
endif()

# define documentation
foreach(SRCFILE ${COIN_X3D_FILES})
	set(COIN_DOCUMENTATION_FILES ${COIN_DOCUMENTATION_FILES} ${PROJECT_SOURCE_DIR}/src/x3d/${SRCFILE} CACHE INTERNAL "COIN_DOCUMENTATION_FILES")
endforeach(SRCFILE)
foreach(SRCFILE ${COIN_X3D_INTERNAL_FILES})
	set(COIN_INTERNAL_DOCUMENTATION_FILES ${COIN_INTERNAL_DOCUMENTATION_FILES} ${PROJECT_SOURCE_DIR}/src/x3d/${SRCFILE} CACHE INTERNAL "COIN_INTERNAL_DOCUMENTATION_FILES")
endforeach(SRCFILE)
