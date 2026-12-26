/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifndef COIN_SOX3DNODES_H
#define COIN_SOX3DNODES_H

#include <Inventor/X3Dnodes/SoX3DAnchor.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DArc2D.h>
#include <Inventor/X3Dnodes/SoX3DArcClose2D.h>
#include <Inventor/X3Dnodes/SoX3DAudioClip.h>
#include <Inventor/X3Dnodes/SoX3DBackground.h>
#include <Inventor/X3Dnodes/SoX3DBackgroundNode.h>
#include <Inventor/X3Dnodes/SoX3DBallJoint.h>
#include <Inventor/X3Dnodes/SoX3DBillboard.h>
#include <Inventor/X3Dnodes/SoX3DBindableNode.h>
#include <Inventor/X3Dnodes/SoX3DBlendedVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DBooleanFilter.h>
#include <Inventor/X3Dnodes/SoX3DBooleanSequencer.h>
#include <Inventor/X3Dnodes/SoX3DBooleanToggle.h>
#include <Inventor/X3Dnodes/SoX3DBooleanTrigger.h>
#include <Inventor/X3Dnodes/SoX3DBoundaryEnhancementVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DBoundedPhysicsModel.h>
#include <Inventor/X3Dnodes/SoX3DBox.h>
#include <Inventor/X3Dnodes/SoX3DCADAssembly.h>
#include <Inventor/X3Dnodes/SoX3DCADFace.h>
#include <Inventor/X3Dnodes/SoX3DCADLayer.h>
#include <Inventor/X3Dnodes/SoX3DCADPart.h>
#include <Inventor/X3Dnodes/SoX3DCamera.h>
#include <Inventor/X3Dnodes/SoX3DCartoonVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DChaserNode.h>
#include <Inventor/X3Dnodes/SoX3DChildrenNode.h>
#include <Inventor/X3Dnodes/SoX3DCircle2D.h>
#include <Inventor/X3Dnodes/SoX3DClipPlane.h>
#include <Inventor/X3Dnodes/SoX3DCollidableOffset.h>
#include <Inventor/X3Dnodes/SoX3DCollidableShape.h>
#include <Inventor/X3Dnodes/SoX3DCollision.h>
#include <Inventor/X3Dnodes/SoX3DCollisionCollection.h>
#include <Inventor/X3Dnodes/SoX3DCollisionSensor.h>
#include <Inventor/X3Dnodes/SoX3DCollisionSpace.h>
#include <Inventor/X3Dnodes/SoX3DColor.h>
#include <Inventor/X3Dnodes/SoX3DColorChaser.h>
#include <Inventor/X3Dnodes/SoX3DColorDamper.h>
#include <Inventor/X3Dnodes/SoX3DColorInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DColorRGBA.h>
#include <Inventor/X3Dnodes/SoX3DComposableVolumeRenderStyleNode.h>
#include <Inventor/X3Dnodes/SoX3DComposedCubeMapTexture.h>
#include <Inventor/X3Dnodes/SoX3DComposedGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DComposedShader.h>
#include <Inventor/X3Dnodes/SoX3DComposedTexture3D.h>
#include <Inventor/X3Dnodes/SoX3DComposedVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DCone.h>
#include <Inventor/X3Dnodes/SoX3DConeEmitter.h>
#include <Inventor/X3Dnodes/SoX3DContact.h>
#include <Inventor/X3Dnodes/SoX3DContour2D.h>
#include <Inventor/X3Dnodes/SoX3DContourPolyline2D.h>
#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateChaser.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateDamper.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateDouble.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DCoordinateInterpolator2D.h>
#include <Inventor/X3Dnodes/SoX3DCylinder.h>
#include <Inventor/X3Dnodes/SoX3DCylinderSensor.h>
#include <Inventor/X3Dnodes/SoX3DDamperNode.h>
#include <Inventor/X3Dnodes/SoX3DDirectionalLight.h>
#include <Inventor/X3Dnodes/SoX3DDISEntityManager.h>
#include <Inventor/X3Dnodes/SoX3DDISEntityTypeMapping.h>
#include <Inventor/X3Dnodes/SoX3DDisk2D.h>
#include <Inventor/X3Dnodes/SoX3DDoubleAxisHingeJoint.h>
#include <Inventor/X3Dnodes/SoX3DDragSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DEaseInEaseOut.h>
#include <Inventor/X3Dnodes/SoX3DEdgeEnhancementVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DElevationGrid.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>
#include <Inventor/X3Dnodes/SoX3DEspduTransform.h>
#include <Inventor/X3Dnodes/SoX3DExplosionEmitter.h>
#include <Inventor/X3Dnodes/SoX3DExtrusion.h>
#include <Inventor/X3Dnodes/SoX3DFillProperties.h>
#include <Inventor/X3Dnodes/SoX3DFloatVertexAttribute.h>
#include <Inventor/X3Dnodes/SoX3DFog.h>
#include <Inventor/X3Dnodes/SoX3DFogCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DFollowerNode.h>
#include <Inventor/X3Dnodes/SoX3DFontStyle.h>
#include <Inventor/X3Dnodes/SoX3DForcePhysicsModel.h>
#include <Inventor/X3Dnodes/SoX3DGeneratedCubeMapTexture.h>
#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DGeoElevationGrid.h>
#include <Inventor/X3Dnodes/SoX3DGeoLocation.h>
#include <Inventor/X3Dnodes/SoX3DGeoLOD.h>
#include <Inventor/X3Dnodes/SoX3DGeoMetadata.h>
#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DGeoOrigin.h>
#include <Inventor/X3Dnodes/SoX3DGeoPositionInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DGeoProximitySensor.h>
#include <Inventor/X3Dnodes/SoX3DGeoTouchSensor.h>
#include <Inventor/X3Dnodes/SoX3DGeoTransform.h>
#include <Inventor/X3Dnodes/SoX3DGeoViewpoint.h>
#include <Inventor/X3Dnodes/SoX3DGroup.h>
#include <Inventor/X3Dnodes/SoX3DGroupingNode.h>
#include <Inventor/X3Dnodes/SoX3DHAnimDisplacer.h>
#include <Inventor/X3Dnodes/SoX3DHAnimHumanoid.h>
#include <Inventor/X3Dnodes/SoX3DHAnimJoint.h>
#include <Inventor/X3Dnodes/SoX3DHAnimSegment.h>
#include <Inventor/X3Dnodes/SoX3DHAnimSite.h>
#include <Inventor/X3Dnodes/SoX3DImageCubeMapTexture.h>
#include <Inventor/X3Dnodes/SoX3DImageTexture.h>
#include <Inventor/X3Dnodes/SoX3DImageTexture3D.h>
#include <Inventor/X3Dnodes/SoX3DIndexedFaceSet.h>
#include <Inventor/X3Dnodes/SoX3DIndexedLineSet.h>
#include <Inventor/X3Dnodes/SoX3DIndexedQuadSet.h>
#include <Inventor/X3Dnodes/SoX3DIndexedTriangleFanSet.h>
#include <Inventor/X3Dnodes/SoX3DIndexedTriangleSet.h>
#include <Inventor/X3Dnodes/SoX3DIndexedTriangleStripSet.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DIntegerSequencer.h>
#include <Inventor/X3Dnodes/SoX3DIntegerTrigger.h>
#include <Inventor/X3Dnodes/SoX3DInterpolatorNode.h>
#include <Inventor/X3Dnodes/SoX3DIsoSurfaceVolumeData.h>
#include <Inventor/X3Dnodes/SoX3DKeyDeviceSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DKeySensor.h>
#include <Inventor/X3Dnodes/SoX3DLayer.h>
#include <Inventor/X3Dnodes/SoX3DLayerNode.h>
#include <Inventor/X3Dnodes/SoX3DLayerSet.h>
#include <Inventor/X3Dnodes/SoX3DLayout.h>
#include <Inventor/X3Dnodes/SoX3DLayoutGroup.h>
#include <Inventor/X3Dnodes/SoX3DLayoutLayer.h>
#include <Inventor/X3Dnodes/SoX3DLinePickSensor.h>
#include <Inventor/X3Dnodes/SoX3DLocalFog.h>
#include <Inventor/X3Dnodes/SoX3DLOD.h>
#include <Inventor/X3Dnodes/SoX3DLineGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DLineProperties.h>
#include <Inventor/X3Dnodes/SoX3DLineSet.h>
#include <Inventor/X3Dnodes/SoX3DLoadSensor.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DMatrix3VertexAttribute.h>
#include <Inventor/X3Dnodes/SoX3DMatrix4VertexAttribute.h>
#include <Inventor/X3Dnodes/SoX3DMeshGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DMetadataBoolean.h>
#include <Inventor/X3Dnodes/SoX3DMetadataDouble.h>
#include <Inventor/X3Dnodes/SoX3DMetadataFloat.h>
#include <Inventor/X3Dnodes/SoX3DMetadataInteger.h>
#include <Inventor/X3Dnodes/SoX3DMetadataSet.h>
#include <Inventor/X3Dnodes/SoX3DMetadataString.h>
#include <Inventor/X3Dnodes/SoX3DMotorJoint.h>
#include <Inventor/X3Dnodes/SoX3DMovieTexture.h>
#include <Inventor/X3Dnodes/SoX3DMultiChannelNode.h>
#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureTransform.h>
#include <Inventor/X3Dnodes/SoX3DNBodyCollidableNode.h>
#include <Inventor/X3Dnodes/SoX3DNBodyCollisionSpaceNode.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>
#include <Inventor/X3Dnodes/SoX3DNormalInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DNurbsControlCurveNode.h>
#include <Inventor/X3Dnodes/SoX3DNurbsCurve.h>
#include <Inventor/X3Dnodes/SoX3DNurbsCurve2D.h>
#include <Inventor/X3Dnodes/SoX3DNurbsOrientationInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DNurbsPatchSurface.h>
#include <Inventor/X3Dnodes/SoX3DNurbsPositionInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSet.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSurfaceGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSurfaceInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSweptSurface.h>
#include <Inventor/X3Dnodes/SoX3DNurbsSwungSurface.h>
#include <Inventor/X3Dnodes/SoX3DNurbsTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNurbsTrimmedSurface.h>
#include <Inventor/X3Dnodes/SoX3DOpacityMapVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DOrientationChaser.h>
#include <Inventor/X3Dnodes/SoX3DOrientationDamper.h>
#include <Inventor/X3Dnodes/SoX3DOrientationInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DOrthoViewpoint.h>
#include <Inventor/X3Dnodes/SoX3DPackagedShader.h>
#include <Inventor/X3Dnodes/SoX3DParticleEmitterNode.h>
#include <Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h>
#include <Inventor/X3Dnodes/SoX3DParticleSystem.h>
#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>
#include <Inventor/X3Dnodes/SoX3DPickSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DPixelTexture.h>
#include <Inventor/X3Dnodes/SoX3DPixelTexture3D.h>
#include <Inventor/X3Dnodes/SoX3DPlaneSensor.h>
#include <Inventor/X3Dnodes/SoX3DPointEmitter.h>
#include <Inventor/X3Dnodes/SoX3DPointLight.h>
#include <Inventor/X3Dnodes/SoX3DPointPickSensor.h>
#include <Inventor/X3Dnodes/SoX3DPointSet.h>
#include <Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DPolyline2D.h>
#include <Inventor/X3Dnodes/SoX3DPolylineEmitter.h>
#include <Inventor/X3Dnodes/SoX3DPolypoint2D.h>
#include <Inventor/X3Dnodes/SoX3DPositionChaser.h>
#include <Inventor/X3Dnodes/SoX3DPositionChaser2D.h>
#include <Inventor/X3Dnodes/SoX3DPositionDamper.h>
#include <Inventor/X3Dnodes/SoX3DPositionDamper2D.h>
#include <Inventor/X3Dnodes/SoX3DPositionInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DPositionInterpolator2D.h>
#include <Inventor/X3Dnodes/SoX3DPrimitivePickSensor.h>
#include <Inventor/X3Dnodes/SoX3DProgramShader.h>
#include <Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DProximitySensor.h>
#include <Inventor/X3Dnodes/SoX3DQuadSet.h>
#include <Inventor/X3Dnodes/SoX3DRadioPduNode.h>
#include <Inventor/X3Dnodes/SoX3DReceiverPdu.h>
#include <Inventor/X3Dnodes/SoX3DRectangle2D.h>
#include <Inventor/X3Dnodes/SoX3DRigidBody.h>
#include <Inventor/X3Dnodes/SoX3DRigidBodyCollection.h>
#include <Inventor/X3Dnodes/SoX3DRigidJointNode.h>
#include <Inventor/X3Dnodes/SoX3DScalarChaser.h>
#include <Inventor/X3Dnodes/SoX3DScalarDamper.h>
#include <Inventor/X3Dnodes/SoX3DScalarInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScreenFontStyle.h>
#include <Inventor/X3Dnodes/SoX3DScreenGroup.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/X3Dnodes/SoX3DScriptNode.h>
#include <Inventor/X3Dnodes/SoX3DSegmentedVolumeData.h>
#include <Inventor/X3Dnodes/SoX3DSelectorNode.h>
#include <Inventor/X3Dnodes/SoX3DSequencerNode.h>
#include <Inventor/X3Dnodes/SoX3DShadedVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DShaderNode.h>
#include <Inventor/X3Dnodes/SoX3DShaderPart.h>
#include <Inventor/X3Dnodes/SoX3DShaderProgram.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DSignalPdu.h>
#include <Inventor/X3Dnodes/SoX3DSilhouetteEnhancementVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DSingleAxisHingeJoint.h>
#include <Inventor/X3Dnodes/SoX3DSliderJoint.h>
#include <Inventor/X3Dnodes/SoX3DSound.h>
#include <Inventor/X3Dnodes/SoX3DSoundSourceNode.h>
#include <Inventor/X3Dnodes/SoX3DSphere.h>
#include <Inventor/X3Dnodes/SoX3DSphereSensor.h>
#include <Inventor/X3Dnodes/SoX3DSplinePositionInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DSplinePositionInterpolator2D.h>
#include <Inventor/X3Dnodes/SoX3DSplineScalarInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DSpotLight.h>
#include <Inventor/X3Dnodes/SoX3DSquadOrientationInterpolator.h>
#include <Inventor/X3Dnodes/SoX3DStaticGroup.h>
#include <Inventor/X3Dnodes/SoX3DStringSensor.h>
#include <Inventor/X3Dnodes/SoX3DSurfaceEmitter.h>
#include <Inventor/X3Dnodes/SoX3DSwitch.h>
#include <Inventor/X3Dnodes/SoX3DTexCoordChaser2D.h>
#include <Inventor/X3Dnodes/SoX3DTexCoordDamper2D.h>
#include <Inventor/X3Dnodes/SoX3DText.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>
#include <Inventor/X3Dnodes/SoX3DTextureBackground.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate3D.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate4D.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinateGenerator.h>
#include <Inventor/X3Dnodes/SoX3DTextureProperties.h>
#include <Inventor/X3Dnodes/SoX3DTextureTransform.h>
#include <Inventor/X3Dnodes/SoX3DTextureTransform3D.h>
#include <Inventor/X3Dnodes/SoX3DTextureTransformMatrix3D.h>
#include <Inventor/X3Dnodes/SoX3DTimeDependentNode.h>
#include <Inventor/X3Dnodes/SoX3DTimeSensor.h>
#include <Inventor/X3Dnodes/SoX3DTimeTrigger.h>
#include <Inventor/X3Dnodes/SoX3DToneMappedVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DTouchSensor.h>
#include <Inventor/X3Dnodes/SoX3DTransform.h>
#include <Inventor/X3Dnodes/SoX3DTransformationNode.h>
#include <Inventor/X3Dnodes/SoX3DTransformSensor.h>
#include <Inventor/X3Dnodes/SoX3DTransmitterPdu.h>
#include <Inventor/X3Dnodes/SoX3DTriangleFanSet.h>
#include <Inventor/X3Dnodes/SoX3DTriangleSet.h>
#include <Inventor/X3Dnodes/SoX3DTriangleSet2D.h>
#include <Inventor/X3Dnodes/SoX3DTriangleStripSet.h>
#include <Inventor/X3Dnodes/SoX3DTwoSidedMaterial.h>
#include <Inventor/X3Dnodes/SoX3DUniversalJoint.h>
#include <Inventor/X3Dnodes/SoX3DUnlitGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DVertexAttributeNode.h>
#include <Inventor/X3Dnodes/SoX3DViewpoint.h>
#include <Inventor/X3Dnodes/SoX3DViewpointGroup.h>
#include <Inventor/X3Dnodes/SoX3DViewpointNode.h>
#include <Inventor/X3Dnodes/SoX3DViewport.h>
#include <Inventor/X3Dnodes/SoX3DVisibilitySensor.h>
#include <Inventor/X3Dnodes/SoX3DVolumeData.h>
#include <Inventor/X3Dnodes/SoX3DVolumeDataNode.h>
#include <Inventor/X3Dnodes/SoX3DVolumeEmitter.h>
#include <Inventor/X3Dnodes/SoX3DVolumePickSensor.h>
#include <Inventor/X3Dnodes/SoX3DVolumeRenderStyleNode.h>
#include <Inventor/X3Dnodes/SoX3DWindPhysicsModel.h>
#include <Inventor/X3Dnodes/SoX3DWorldInfo.h>

#endif // !COIN_SOX3DNODES_H
