# source files
set(COIN_X3D_FILES
	X3DAppearance.cpp
	X3DBox.cpp
	X3DColor.cpp
	X3DColorInterpolator.cpp
	X3DColorRGBA.cpp
	X3DComposedGeometryNode.cpp
	X3DCone.cpp
	X3DCoordinate.cpp
	X3DCoordinateInterpolator.cpp
	X3DCylinder.cpp
	X3DFields.cpp
	X3DGeometryNode.cpp
	X3DGroup.cpp
	X3DGroupingNode.cpp
	X3DIndexedFaceSet.cpp
	X3DIndexedLineSet.cpp
	X3DIndexedTriangleFanSet.cpp
	X3DIndexedTriangleSet.cpp
	X3DIndexedTriangleStripSet.cpp
	X3DInit.cpp
	X3DInterpolatorNode.cpp
	X3DLineSet.cpp
	X3DMaterial.cpp
	X3DMesh.cpp
	X3DMetadataBoolean.cpp
	X3DMetadataDouble.cpp
	X3DMetadataFloat.cpp
	X3DMetadataInteger.cpp
	X3DMetadataSet.cpp
	X3DMetadataString.cpp
	X3DNormal.cpp
	X3DNormalInterpolator.cpp
	X3DOrientationInterpolator.cpp
	X3DPointSet.cpp
	X3DPositionInterpolator.cpp
	X3DScalarInterpolator.cpp
	X3DShape.cpp
	X3DSphere.cpp
	X3DTextureCoordinate.cpp
	X3DTextureTransform.cpp
	X3DTransform.cpp
	X3DTriangleFanSet.cpp
	X3DTriangleSet.cpp
	X3DTriangleStripSet.cpp
	X3DTypeInfo.cpp
	X3DUnlitGeometryNode.cpp
	X3DWorldInfo.cpp
)

# Files excluded from public API documentation, included in complete documentation.
set(COIN_X3D_INTERNAL_FILES
	SoX3DChildListP.h
	SoX3DColorPackerP.h
	SoX3DInputFieldsP.h
	SoX3DMacrosP.h
	SoX3DMeshP.h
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
