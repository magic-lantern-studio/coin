# source files
set(COIN_X3D_FILES
	X3DAnchor.cpp
	X3DAppearance.cpp
	X3DBackground.cpp
	X3DBackgroundNode.cpp
	X3DBindableNode.cpp
	X3DBindingStack.cpp
	X3DBooleanFilter.cpp
	X3DBooleanSequencer.cpp
	X3DBooleanToggle.cpp
	X3DBooleanTrigger.cpp
	X3DBox.cpp
	X3DClassicReader.cpp
	X3DColor.cpp
	X3DColorInterpolator.cpp
	X3DColorRGBA.cpp
	X3DComposedGeometryNode.cpp
	X3DCone.cpp
	X3DCoordinate.cpp
	X3DCoordinateInterpolator.cpp
	X3DCylinder.cpp
	X3DCylinderSensor.cpp
	X3DDB.cpp
	X3DDirectionalLight.cpp
	X3DDragSensorNode.cpp
	X3DElevationGrid.cpp
	X3DEnvironmentalSensorNode.cpp
	X3DEvents.cpp
	X3DFields.cpp
	X3DGeometryNode.cpp
	X3DGroup.cpp
	X3DGroupingNode.cpp
	X3DImageTexture.cpp
	X3DIndexedFaceSet.cpp
	X3DIndexedLineSet.cpp
	X3DIndexedTriangleFanSet.cpp
	X3DIndexedTriangleSet.cpp
	X3DIndexedTriangleStripSet.cpp
	X3DInit.cpp
	X3DInline.cpp
	X3DIntegerSequencer.cpp
	X3DIntegerTrigger.cpp
	X3DInterpolatorNode.cpp
	X3DKeyDeviceSensorNode.cpp
	X3DKeySensor.cpp
	X3DLights.cpp
	X3DLineSet.cpp
	X3DMaterial.cpp
	X3DMesh.cpp
	X3DMeshGeometryNode.cpp
	X3DMetadataBoolean.cpp
	X3DMetadataDouble.cpp
	X3DMetadataFloat.cpp
	X3DMetadataInteger.cpp
	X3DMetadataSet.cpp
	X3DMetadataString.cpp
	X3DMultiChannelNode.cpp
	X3DMultiTexture.cpp
	X3DMultiTextureCoordinate.cpp
	X3DMultiTextureTransform.cpp
	X3DNavigationInfo.cpp
	X3DNodeRef.cpp
	X3DNormal.cpp
	X3DNormalInterpolator.cpp
	X3DOrientationInterpolator.cpp
	X3DPixelTexture.cpp
	X3DPlaneSensor.cpp
	X3DPointLight.cpp
	X3DPointSet.cpp
	X3DPointer.cpp
	X3DPointingDeviceSensorNode.cpp
	X3DPositionInterpolator.cpp
	X3DProximitySensor.cpp
	X3DScalarInterpolator.cpp
	X3DScene.cpp
	X3DSceneBuilder.cpp
	X3DSequencerNode.cpp
	X3DShape.cpp
	X3DSphere.cpp
	X3DSphereSensor.cpp
	X3DSpotLight.cpp
	X3DStringSensor.cpp
	X3DSwitch.cpp
	X3DTexture2DNode.cpp
	X3DTextureCoordinate.cpp
	X3DTextureCoordinateGenerator.cpp
	X3DTextureProperties.cpp
	X3DTextureTransform.cpp
	X3DTimeDependentNode.cpp
	X3DTimeSensor.cpp
	X3DTimeTrigger.cpp
	X3DTouchSensor.cpp
	X3DTransform.cpp
	X3DTriangleFanSet.cpp
	X3DTriangleSet.cpp
	X3DTriangleStripSet.cpp
	X3DTypeInfo.cpp
	X3DUnlitGeometryNode.cpp
	X3DUrl.cpp
	X3DValueParser.cpp
	X3DViewpoint.cpp
	X3DViewpointNode.cpp
	X3DVisibilitySensor.cpp
	X3DWorldInfo.cpp
	X3DXMLReader.cpp
)

# Files excluded from public API documentation, included in complete documentation.
set(COIN_X3D_INTERNAL_FILES
	SoX3DBindingStackP.h
	SoX3DChildListP.h
	SoX3DColorPackerP.h
	SoX3DEventsP.h
	SoX3DInputFieldsP.h
	SoX3DLightsP.h
	SoX3DMacrosP.h
	SoX3DMeshP.h
	SoX3DNodeRefP.h
	SoX3DPerThreadP.h
	SoX3DPointerP.h
	SoX3DPrototypeP.h
	SoX3DReadersP.h
	SoX3DSceneBuilderP.h
	SoX3DTextureUnitsP.h
	SoX3DUrlP.h
	SoX3DValueParserP.h
	SoX3DViewP.h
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
