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

# source files
set(COIN_X3D_FILES
	ToX3DAction.cpp
	X3DAnchor.cpp
	X3DAppearance.cpp
	X3DArc.cpp
	X3DArc2D.cpp
	X3DArcClose2D.cpp
	X3DAudioClip.cpp
	X3DAudioData.cpp
	X3DBackground.cpp
	X3DBackgroundNode.cpp
	X3DBallJoint.cpp
	X3DBillboard.cpp
	X3DBinaryInfoset.cpp
	X3DBinaryReader.cpp
	X3DBindableNode.cpp
	X3DBindingStack.cpp
	X3DBlendedVolumeStyle.cpp
	X3DBooleanFilter.cpp
	X3DBooleanSequencer.cpp
	X3DBooleanToggle.cpp
	X3DBooleanTrigger.cpp
	X3DBoundaryEnhancementVolumeStyle.cpp
	X3DBoundedPhysicsModel.cpp
	X3DBox.cpp
	X3DBrowser.cpp
	X3DCADAssembly.cpp
	X3DCADFace.cpp
	X3DCADLayer.cpp
	X3DCADPart.cpp
	X3DCamera.cpp
	X3DCartoonVolumeStyle.cpp
	X3DChaserNode.cpp
	X3DChildrenNode.cpp
	X3DCircle2D.cpp
	X3DClassicEncoder.cpp
	X3DClassicReader.cpp
	X3DClipPlane.cpp
	X3DCollidableOffset.cpp
	X3DCollidableShape.cpp
	X3DCollision.cpp
	X3DCollisionCollection.cpp
	X3DCollisionDetector.cpp
	X3DCollisionSensor.cpp
	X3DCollisionSpace.cpp
	X3DColor.cpp
	X3DColorChaser.cpp
	X3DColorDamper.cpp
	X3DColorInterpolator.cpp
	X3DColorRGBA.cpp
	X3DComposableVolumeRenderStyleNode.cpp
	X3DComposedCubeMapTexture.cpp
	X3DComposedGeometryNode.cpp
	X3DComposedShader.cpp
	X3DComposedTexture3D.cpp
	X3DComposedVolumeStyle.cpp
	X3DCone.cpp
	X3DConeEmitter.cpp
	X3DConnection.cpp
	X3DContact.cpp
	X3DContext.cpp
	X3DContour2D.cpp
	X3DContourPolyline2D.cpp
	X3DCoordinate.cpp
	X3DCoordinateChaser.cpp
	X3DCoordinateDamper.cpp
	X3DCoordinateDouble.cpp
	X3DCoordinateInterpolator.cpp
	X3DCoordinateInterpolator2D.cpp
	X3DCubeMapImage.cpp
	X3DCubeMaps.cpp
	X3DCylinder.cpp
	X3DCylinderSensor.cpp
	X3DDamperNode.cpp
	X3DDB.cpp
	X3DDeformer.cpp
	X3DDirectionalLight.cpp
	X3DDISEntityManager.cpp
	X3DDISEntityTypeMapping.cpp
	X3DDisk2D.cpp
	X3DDoubleAxisHingeJoint.cpp
	X3DDragSensorNode.cpp
	X3DEaseInEaseOut.cpp
	X3DEcmaScript.cpp
	X3DEdgeEnhancementVolumeStyle.cpp
	X3DElementEncoder.cpp
	X3DElementReader.cpp
	X3DElevationGrid.cpp
	X3DEncoder.cpp
	X3DEnvironmentalSensorNode.cpp
	X3DEnvironmentTextureNode.cpp
	X3DEspduTransform.cpp
	X3DEvents.cpp
	X3DExecutionContext.cpp
	X3DExplosionEmitter.cpp
	X3DExtrusion.cpp
	X3DFastInfoset.cpp
	X3DFieldRef.cpp
	X3DFieldValue.cpp
	X3DFields.cpp
	X3DFillProperties.cpp
	X3DFloatVertexAttribute.cpp
	X3DFog.cpp
	X3DFogCoordinate.cpp
	X3DFollowerNode.cpp
	X3DFontStyle.cpp
	X3DForcePhysicsModel.cpp
	X3DGeneratedCubeMapTexture.cpp
	X3DGeo.cpp
	X3DGeoCoordinate.cpp
	X3DGeoElevationGrid.cpp
	X3DGeoLocation.cpp
	X3DGeoLOD.cpp
	X3DGeoMetadata.cpp
	X3DGeometryNode.cpp
	X3DGeoOrigin.cpp
	X3DGeoPositionInterpolator.cpp
	X3DGeoProximitySensor.cpp
	X3DGeoTouchSensor.cpp
	X3DGeoTransform.cpp
	X3DGeoViewpoint.cpp
	X3DGLSLProgram.cpp
	X3DGroup.cpp
	X3DGroupingNode.cpp
	X3DHAnimDisplacer.cpp
	X3DHAnimHumanoid.cpp
	X3DHAnimJoint.cpp
	X3DHAnimSegment.cpp
	X3DHAnimSite.cpp
	X3DImageCubeMapTexture.cpp
	X3DImageTexture.cpp
	X3DImageTexture3D.cpp
	X3DIndexedFaceSet.cpp
	X3DIndexedLineSet.cpp
	X3DIndexedQuadSet.cpp
	X3DIndexedTriangleFanSet.cpp
	X3DIndexedTriangleSet.cpp
	X3DIndexedTriangleStripSet.cpp
	X3DInit.cpp
	X3DInline.cpp
	X3DIntegerSequencer.cpp
	X3DIntegerTrigger.cpp
	X3DInterpolatorNode.cpp
	X3DIsoSurfaceVolumeData.cpp
	X3DJava.cpp
	X3DJavaViewer.cpp
	X3DKeyDeviceSensorNode.cpp
	X3DKeySensor.cpp
	X3DLayer.cpp
	X3DLayerNode.cpp
	X3DLayerSet.cpp
	X3DLayout.cpp
	X3DLayoutElement.cpp
	X3DLayoutGroup.cpp
	X3DLayoutLayer.cpp
	X3DLinePickSensor.cpp
	X3DLocalFog.cpp
	X3DLOD.cpp
	X3DLights.cpp
	X3DLineGeometryNode.cpp
	X3DLineProperties.cpp
	X3DLineSet.cpp
	X3DLoadSensor.cpp
	X3DMaterial.cpp
	X3DMaterialState.cpp
	X3DMatrix3VertexAttribute.cpp
	X3DMatrix4VertexAttribute.cpp
	X3DMesh.cpp
	X3DMeshGeometryNode.cpp
	X3DMetadataBoolean.cpp
	X3DMetadataDouble.cpp
	X3DMetadataFloat.cpp
	X3DMetadataInteger.cpp
	X3DMetadataSet.cpp
	X3DMetadataString.cpp
	X3DMotorJoint.cpp
	X3DMovieDecoder.cpp
	X3DMovieTexture.cpp
	X3DMultiChannelNode.cpp
	X3DMultiTexture.cpp
	X3DMultiTextureCoordinate.cpp
	X3DMultiTextureTransform.cpp
	X3DNBodyCollidableNode.cpp
	X3DNBodyCollisionSpaceNode.cpp
	X3DNavigationInfo.cpp
	X3DNodeRef.cpp
	X3DNormal.cpp
	X3DNormalInterpolator.cpp
	X3DNurbs.cpp
	X3DNurbsControlCurveNode.cpp
	X3DNurbsCurve.cpp
	X3DNurbsCurve2D.cpp
	X3DNurbsOrientationInterpolator.cpp
	X3DNurbsPatchSurface.cpp
	X3DNurbsPositionInterpolator.cpp
	X3DNurbsSet.cpp
	X3DNurbsSurfaceGeometryNode.cpp
	X3DNurbsSurfaceInterpolator.cpp
	X3DNurbsSweptSurface.cpp
	X3DNurbsSwungSurface.cpp
	X3DNurbsTextureCoordinate.cpp
	X3DNurbsTrimmedSurface.cpp
	X3DNurbsTrimming.cpp
	X3DOpacityMapVolumeStyle.cpp
	X3DOrientationChaser.cpp
	X3DOrientationDamper.cpp
	X3DOrientationInterpolator.cpp
	X3DOrthoViewpoint.cpp
	X3DOwnCoordinates.cpp
	X3DPackagedShader.cpp
	X3DParticleEmitterNode.cpp
	X3DParticleGeometry.cpp
	X3DParticlePhysicsModelNode.cpp
	X3DParticles.cpp
	X3DParticleSystem.cpp
	X3DPdu.cpp
	X3DPduClient.cpp
	X3DPickableGroup.cpp
	X3DPicker.cpp
	X3DPickSensorNode.cpp
	X3DPixelTexture.cpp
	X3DPixelTexture3D.cpp
	X3DPlaneSensor.cpp
	X3DPointEmitter.cpp
	X3DPointLight.cpp
	X3DPointPickSensor.cpp
	X3DPointSet.cpp
	X3DPointer.cpp
	X3DPointingDeviceSensorNode.cpp
	X3DPolyline2D.cpp
	X3DPolylineEmitter.cpp
	X3DPolypoint2D.cpp
	X3DPositionChaser.cpp
	X3DPositionChaser2D.cpp
	X3DPositionDamper.cpp
	X3DPositionDamper2D.cpp
	X3DPositionInterpolator.cpp
	X3DPositionInterpolator2D.cpp
	X3DPrimitivePickSensor.cpp
	X3DProgramShader.cpp
	X3DProjectionVolumeStyle.cpp
	X3DProtoDeclaration.cpp
	X3DProximitySensor.cpp
	X3DQuadSet.cpp
	X3DRadioPduNode.cpp
	X3DReceiverPdu.cpp
	X3DRectangle2D.cpp
	X3DRigidBodies.cpp
	X3DRigidBody.cpp
	X3DRigidBodyCollection.cpp
	X3DRigidJointNode.cpp
	X3DRoute.cpp
	X3DScalarChaser.cpp
	X3DScalarDamper.cpp
	X3DScalarInterpolator.cpp
	X3DScene.cpp
	X3DSceneBuilder.cpp
	X3DSceneWriter.cpp
	X3DScoped.cpp
	X3DScreenFontStyle.cpp
	X3DScreenGroup.cpp
	X3DScript.cpp
	X3DScriptEngine.cpp
	X3DScriptNode.cpp
	X3DSegmentedVolumeData.cpp
	X3DSelectorNode.cpp
	X3DSequencerNode.cpp
	X3DShadedVolumeStyle.cpp
	X3DShaderNode.cpp
	X3DShaderPart.cpp
	X3DShaderProgram.cpp
	X3DShaderSource.cpp
	X3DShape.cpp
	X3DSignalPdu.cpp
	X3DSilhouetteEnhancementVolumeStyle.cpp
	X3DSingleAxisHingeJoint.cpp
	X3DSliderJoint.cpp
	X3DSound.cpp
	X3DSoundSourceNode.cpp
	X3DSphere.cpp
	X3DSphereSensor.cpp
	X3DSplinePositionInterpolator.cpp
	X3DSplinePositionInterpolator2D.cpp
	X3DSplineScalarInterpolator.cpp
	X3DSpotLight.cpp
	X3DSquadOrientationInterpolator.cpp
	X3DStaticGroup.cpp
	X3DStringSensor.cpp
	X3DSurfaceEmitter.cpp
	X3DSwitch.cpp
	X3DTexCoordChaser2D.cpp
	X3DTexCoordDamper2D.cpp
	X3DText.cpp
	X3DTexture2DNode.cpp
	X3DTexture3DNode.cpp
	X3DTextureBackground.cpp
	X3DTextureCoordinate.cpp
	X3DTextureCoordinate3D.cpp
	X3DTextureCoordinate4D.cpp
	X3DTextureCoordinateGenerator.cpp
	X3DTextureProperties.cpp
	X3DTextureSettings.cpp
	X3DTextureTransform.cpp
	X3DTextureTransform3D.cpp
	X3DTextureTransformMatrix3D.cpp
	X3DTimeDependentNode.cpp
	X3DTimeSensor.cpp
	X3DTimeTrigger.cpp
	X3DToneMappedVolumeStyle.cpp
	X3DTouchSensor.cpp
	X3DTransform.cpp
	X3DTransformationNode.cpp
	X3DTransformSensor.cpp
	X3DTransmitterPdu.cpp
	X3DTriangleFanSet.cpp
	X3DTriangleSet.cpp
	X3DTriangleSet2D.cpp
	X3DTriangleStripSet.cpp
	X3DTwoSidedMaterial.cpp
	X3DTypeInfo.cpp
	X3DUniversalJoint.cpp
	X3DUnlitGeometryNode.cpp
	X3DUpdates.cpp
	X3DUrl.cpp
	X3DUserFields.cpp
	X3DValueParser.cpp
	X3DVertexAttributeNode.cpp
	X3DVertexAttributes.cpp
	X3DViewpoint.cpp
	X3DViewpointGroup.cpp
	X3DViewpointNode.cpp
	X3DViewport.cpp
	X3DVisibilitySensor.cpp
	X3DVolumeData.cpp
	X3DVolumeDataNode.cpp
	X3DVolumeEmitter.cpp
	X3DVolumeFile.cpp
	X3DVolumePickSensor.cpp
	X3DVolumeRenderStyleNode.cpp
	X3DVolumeShader.cpp
	X3DVolumeTextures.cpp
	X3DWeakNode.cpp
	X3DWindPhysicsModel.cpp
	X3DWorldInfo.cpp
	X3DWriteAction.cpp
	X3DXMLInfoset.cpp
	X3DXMLReader.cpp
)

# Files excluded from public API documentation, included in complete documentation.
set(COIN_X3D_INTERNAL_FILES
	SoX3DBindingStackP.h
	SoX3DChildListP.h
	SoX3DTraversalP.h
	SoX3DCollisionActionP.h
	SoX3DColorPackerP.h
	SoX3DContextP.h
	SoX3DEcmaScriptLibraryP.h
	SoX3DEcmaScriptP.h
	SoX3DElementReaderP.h
	SoX3DEncoderP.h
	SoX3DEventsP.h
	SoX3DFastInfosetP.h
	SoX3DFieldRefP.h
	SoX3DFieldValueP.h
	SoX3DInputFieldsP.h
	SoX3DJavaP.h
	SoX3DLightsP.h
	SoX3DMacrosP.h
	SoX3DMeshP.h
	SoX3DNodeRefP.h
	SoX3DOwnCoordinatesP.h
	SoX3DPerThreadP.h
	SoX3DPointerP.h
	SoX3DProtoDeclarationP.h
	SoX3DPrototypeP.h
	SoX3DReadersP.h
	SoX3DRouteP.h
	SoX3DSceneBuilderP.h
	SoX3DSceneWriterP.h
	SoX3DTextureUnitsP.h
	SoX3DUpdatesP.h
	SoX3DUrlP.h
	SoX3DValueParserP.h
	SoX3DViewP.h
	SoX3DWeakNodeP.h
	generated/SoX3DNodeFieldsP.h
)

# The library of the Java virtual machine is loaded when it is needed.
if(HAVE_X3D_JAVA)
	set(COIN_X3D_JAR_DIR "${CMAKE_INSTALL_DATADIR}/java")
	file(TO_CMAKE_PATH "${JAVA_JVM_LIBRARY}" _x3d_jvm)
	get_filename_component(_x3d_jvm "${_x3d_jvm}" REALPATH)
	if(WIN32)
		# CMake finds lib/jvm.lib, which is only for linking.
		get_filename_component(_x3d_jvm "${_x3d_jvm}" DIRECTORY)
		get_filename_component(_x3d_jvm "${_x3d_jvm}/../bin/server/jvm.dll" ABSOLUTE)
	endif()
	if(IS_ABSOLUTE "${COIN_X3D_JAR_DIR}")
		set(_x3d_jar "${COIN_X3D_JAR_DIR}/coin-x3d.jar")
	else()
		set(_x3d_jar "${CMAKE_INSTALL_PREFIX}/${COIN_X3D_JAR_DIR}/coin-x3d.jar")
	endif()
	set(_x3d_java_definitions COIN_X3D_JAR="${_x3d_jar}" COIN_X3D_JVM="${_x3d_jvm}")
	# Java applications load Coin, and find it without a setting if it is installed.
	if(UNIX AND NOT APPLE)
		set(COIN_X3D_LIBRARY "${CMAKE_INSTALL_LIBDIR}/libCoin.so.${COIN_SO_VERSION}")
		if(NOT IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
			set(COIN_X3D_LIBRARY "${CMAKE_INSTALL_PREFIX}/${COIN_X3D_LIBRARY}")
		endif()
	elseif(APPLE AND NOT COIN_BUILD_MAC_FRAMEWORK)
		set(COIN_X3D_LIBRARY "${CMAKE_INSTALL_LIBDIR}/libCoin.${COIN_SO_VERSION}.dylib")
		if(NOT IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
			set(COIN_X3D_LIBRARY "${CMAKE_INSTALL_PREFIX}/${COIN_X3D_LIBRARY}")
		endif()
	endif()
	add_subdirectory(java)
	install(FILES ${CMAKE_CURRENT_BINARY_DIR}/java/coin-x3d.jar DESTINATION ${COIN_X3D_JAR_DIR} COMPONENT runtime)
endif()

# build library
if(COIN_BUILD_SINGLE_LIB)
	foreach(SRCFILE ${COIN_X3D_FILES})
		set(COIN_SOURCE ${COIN_SOURCE} x3d/${SRCFILE} CACHE INTERNAL "COIN_SOURCE")
	endforeach(SRCFILE)
	if(HAVE_X3D_JAVA)
		# The properties of a source file are for the directory of the library.
		set(COIN_X3D_JAVA_INCLUDES ${JAVA_INCLUDE_PATH} ${JAVA_INCLUDE_PATH2} CACHE INTERNAL "COIN_X3D_JAVA_INCLUDES")
		set(COIN_X3D_JAVA_DEFINITIONS ${_x3d_java_definitions} CACHE INTERNAL "COIN_X3D_JAVA_DEFINITIONS")
	endif()
else()
	add_library(x3d OBJECT ${COIN_X3D_FILES})
	if(HAVE_X3D_JAVA)
		set_property(SOURCE X3DJava.cpp APPEND PROPERTY INCLUDE_DIRECTORIES ${JAVA_INCLUDE_PATH} ${JAVA_INCLUDE_PATH2})
		set_property(SOURCE X3DJava.cpp APPEND PROPERTY COMPILE_DEFINITIONS ${_x3d_java_definitions})
	endif()
endif()

# define documentation
foreach(SRCFILE ${COIN_X3D_FILES})
	set(COIN_DOCUMENTATION_FILES ${COIN_DOCUMENTATION_FILES} ${PROJECT_SOURCE_DIR}/src/x3d/${SRCFILE} CACHE INTERNAL "COIN_DOCUMENTATION_FILES")
endforeach(SRCFILE)
foreach(SRCFILE ${COIN_X3D_INTERNAL_FILES})
	set(COIN_INTERNAL_DOCUMENTATION_FILES ${COIN_INTERNAL_DOCUMENTATION_FILES} ${PROJECT_SOURCE_DIR}/src/x3d/${SRCFILE} CACHE INTERNAL "COIN_INTERNAL_DOCUMENTATION_FILES")
endforeach(SRCFILE)
