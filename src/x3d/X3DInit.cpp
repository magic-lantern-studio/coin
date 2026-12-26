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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \defgroup coin_X3Dnodes X3D Classes

  \brief
  Nodes implementing the X3D 3.3 standard (ISO/IEC 19775-1:2013).

  \details
  Only available when Coin is built with the CMake option HAVE_X3D. An X3D
  node type \e Name is implemented by the class SoX3DName.
*/

#include <Inventor/X3Dnodes/SoX3D.h>
#include <Inventor/X3Dnodes/SoX3DNodes.h>
#include <Inventor/X3Dnodes/SoToX3DAction.h>
#include <Inventor/X3Dnodes/SoX3DWriteAction.h>
#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>

#include "x3d/SoX3DEcmaScriptP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DLayoutElementP.h"

/*!
  Initializes all X3D field and node classes. Called from SoDB::init().
*/
void
so_x3d_init(void)
{
  SoSFMatrix3f::initClass();
  SoSFMatrix3d::initClass();
  SoSFMatrix4d::initClass();
  SoMFMatrix3f::initClass();
  SoMFMatrix3d::initClass();
  SoMFMatrix4d::initClass();
  SoMFImage::initClass();

  SoX3DEvents::init();
  SoX3DGeoElement::initClass();
  SoX3DLayoutElement::initClass();
#ifdef HAVE_X3D_SCRIPTING
  SoX3DEcmaScript::init();
#endif // HAVE_X3D_SCRIPTING

  SoX3DBindableNode::initClass();
  SoX3DBackgroundNode::initClass();
  SoX3DGeometryNode::initClass();
  SoX3DMeshGeometryNode::initClass();
  SoX3DComposedGeometryNode::initClass();
  SoX3DPointingDeviceSensorNode::initClass();
  SoX3DDragSensorNode::initClass();
  SoX3DEnvironmentalSensorNode::initClass();
  SoX3DFollowerNode::initClass();
  SoX3DChaserNode::initClass();
  SoX3DDamperNode::initClass();
  SoX3DPickSensorNode::initClass();
  SoX3DNBodyCollidableNode::initClass();
  SoX3DRadioPduNode::initClass();
  SoX3DNBodyCollisionSpaceNode::initClass();
  SoX3DRigidJointNode::initClass();
  SoX3DChildrenNode::initClass();
  SoX3DGroupingNode::initClass();
  SoX3DParticlePhysicsModelNode::initClass();
  SoX3DParticleEmitterNode::initClass();
  SoX3DLayerNode::initClass();
  SoX3DInterpolatorNode::initClass();
  SoX3DKeyDeviceSensorNode::initClass();
  SoX3DLineGeometryNode::initClass();
  SoX3DMultiChannelNode::initClass();
  SoX3DScriptNode::initClass();
  SoX3DSelectorNode::initClass();
  SoX3DSequencerNode::initClass();
  SoX3DShaderNode::initClass();
  SoX3DTimeDependentNode::initClass();
  SoX3DSoundSourceNode::initClass();
  SoX3DTexture2DNode::initClass();
  SoX3DTexture3DNode::initClass();
  SoX3DTransformationNode::initClass();
  SoX3DUnlitGeometryNode::initClass();
  SoX3DVertexAttributeNode::initClass();
  SoX3DViewpointNode::initClass();
  SoX3DVolumeRenderStyleNode::initClass();
  SoX3DComposableVolumeRenderStyleNode::initClass();
  SoX3DVolumeDataNode::initClass();
  SoX3DNurbsControlCurveNode::initClass();
  SoX3DNurbsSurfaceGeometryNode::initClass();

  SoX3DBallJoint::initClass();
  SoX3DCollidableOffset::initClass();
  SoX3DCollidableShape::initClass();
  SoX3DCollisionCollection::initClass();
  SoX3DCollisionSensor::initClass();
  SoX3DCollisionSpace::initClass();
  SoX3DContact::initClass();
  SoX3DDISEntityManager::initClass();
  SoX3DDISEntityTypeMapping::initClass();
  SoX3DDoubleAxisHingeJoint::initClass();
  SoX3DEnvironmentTextureNode::initClass();
  SoX3DAnchor::initClass();
  SoX3DAppearance::initClass();
  SoX3DArc2D::initClass();
  SoX3DArcClose2D::initClass();
  SoX3DAudioClip::initClass();
  SoX3DBackground::initClass();
  SoX3DBillboard::initClass();
  SoX3DBlendedVolumeStyle::initClass();
  SoX3DBooleanFilter::initClass();
  SoX3DBooleanSequencer::initClass();
  SoX3DBooleanToggle::initClass();
  SoX3DBooleanTrigger::initClass();
  SoX3DBoundaryEnhancementVolumeStyle::initClass();
  SoX3DBoundedPhysicsModel::initClass();
  SoX3DBox::initClass();
  SoX3DCADAssembly::initClass();
  SoX3DCADFace::initClass();
  SoX3DCADLayer::initClass();
  SoX3DCADPart::initClass();
  SoX3DCamera::initClass();
  SoX3DCartoonVolumeStyle::initClass();
  SoX3DCircle2D::initClass();
  SoX3DClipPlane::initClass();
  SoX3DCollision::initClass();
  SoX3DColor::initClass();
  SoX3DColorChaser::initClass();
  SoX3DColorDamper::initClass();
  SoX3DColorInterpolator::initClass();
  SoX3DColorRGBA::initClass();
  SoX3DComposedCubeMapTexture::initClass();
  SoX3DComposedShader::initClass();
  SoX3DComposedTexture3D::initClass();
  SoX3DComposedVolumeStyle::initClass();
  SoX3DCone::initClass();
  SoX3DConeEmitter::initClass();
  SoX3DContour2D::initClass();
  SoX3DContourPolyline2D::initClass();
  SoX3DCoordinate::initClass();
  SoX3DCoordinateChaser::initClass();
  SoX3DCoordinateDamper::initClass();
  SoX3DCoordinateDouble::initClass();
  SoX3DCoordinateInterpolator::initClass();
  SoX3DCoordinateInterpolator2D::initClass();
  SoX3DCylinder::initClass();
  SoX3DCylinderSensor::initClass();
  SoX3DDirectionalLight::initClass();
  SoX3DDisk2D::initClass();
  SoX3DEaseInEaseOut::initClass();
  SoX3DEdgeEnhancementVolumeStyle::initClass();
  SoX3DElevationGrid::initClass();
  SoX3DEspduTransform::initClass();
  SoX3DExplosionEmitter::initClass();
  SoX3DExtrusion::initClass();
  SoX3DFillProperties::initClass();
  SoX3DFloatVertexAttribute::initClass();
  SoX3DFog::initClass();
  SoX3DFogCoordinate::initClass();
  SoX3DFontStyle::initClass();
  SoX3DForcePhysicsModel::initClass();
  SoX3DGeneratedCubeMapTexture::initClass();
  SoX3DGeoCoordinate::initClass();
  SoX3DGeoElevationGrid::initClass();
  SoX3DGeoLOD::initClass();
  SoX3DGeoLocation::initClass();
  SoX3DGeoMetadata::initClass();
  SoX3DGeoOrigin::initClass();
  SoX3DGeoPositionInterpolator::initClass();
  SoX3DGeoProximitySensor::initClass();
  SoX3DGeoTouchSensor::initClass();
  SoX3DGeoTransform::initClass();
  SoX3DGeoViewpoint::initClass();
  SoX3DGroup::initClass();
  SoX3DHAnimDisplacer::initClass();
  SoX3DHAnimHumanoid::initClass();
  SoX3DHAnimJoint::initClass();
  SoX3DHAnimSegment::initClass();
  SoX3DHAnimSite::initClass();
  SoX3DImageCubeMapTexture::initClass();
  SoX3DImageTexture::initClass();
  SoX3DImageTexture3D::initClass();
  SoX3DIndexedFaceSet::initClass();
  SoX3DIndexedLineSet::initClass();
  SoX3DIndexedQuadSet::initClass();
  SoX3DIndexedTriangleFanSet::initClass();
  SoX3DIndexedTriangleSet::initClass();
  SoX3DIndexedTriangleStripSet::initClass();
  SoX3DInline::initClass();
  SoX3DIntegerSequencer::initClass();
  SoX3DIntegerTrigger::initClass();
  SoX3DIsoSurfaceVolumeData::initClass();
  SoX3DKeySensor::initClass();
  SoX3DLayer::initClass();
  SoX3DLayerSet::initClass();
  SoX3DLayout::initClass();
  SoX3DLayoutGroup::initClass();
  SoX3DLayoutLayer::initClass();
  SoX3DLinePickSensor::initClass();
  SoX3DLocalFog::initClass();
  SoX3DLOD::initClass();
  SoX3DLineProperties::initClass();
  SoX3DLineSet::initClass();
  SoX3DLoadSensor::initClass();
  SoX3DMaterial::initClass();
  SoX3DMatrix3VertexAttribute::initClass();
  SoX3DMatrix4VertexAttribute::initClass();
  SoX3DMetadataBoolean::initClass();
  SoX3DMetadataDouble::initClass();
  SoX3DMetadataFloat::initClass();
  SoX3DMetadataInteger::initClass();
  SoX3DMetadataSet::initClass();
  SoX3DMetadataString::initClass();
  SoX3DMotorJoint::initClass();
  SoX3DMovieTexture::initClass();
  SoX3DMultiTexture::initClass();
  SoX3DMultiTextureCoordinate::initClass();
  SoX3DMultiTextureTransform::initClass();
  SoX3DNavigationInfo::initClass();
  SoX3DNormal::initClass();
  SoX3DNormalInterpolator::initClass();
  SoX3DNurbsCurve::initClass();
  SoX3DNurbsCurve2D::initClass();
  SoX3DNurbsOrientationInterpolator::initClass();
  SoX3DNurbsPatchSurface::initClass();
  SoX3DNurbsPositionInterpolator::initClass();
  SoX3DNurbsSet::initClass();
  SoX3DNurbsSurfaceInterpolator::initClass();
  SoX3DNurbsSweptSurface::initClass();
  SoX3DNurbsSwungSurface::initClass();
  SoX3DNurbsTextureCoordinate::initClass();
  SoX3DNurbsTrimmedSurface::initClass();
  SoX3DOpacityMapVolumeStyle::initClass();
  SoX3DOrientationChaser::initClass();
  SoX3DOrientationDamper::initClass();
  SoX3DOrientationInterpolator::initClass();
  SoX3DOrthoViewpoint::initClass();
  SoX3DPackagedShader::initClass();
  SoX3DPickableGroup::initClass();
  SoX3DPixelTexture::initClass();
  SoX3DPixelTexture3D::initClass();
  SoX3DPlaneSensor::initClass();
  SoX3DPointEmitter::initClass();
  SoX3DPointLight::initClass();
  SoX3DPointPickSensor::initClass();
  SoX3DPointSet::initClass();
  SoX3DPolyline2D::initClass();
  SoX3DPolylineEmitter::initClass();
  SoX3DPolypoint2D::initClass();
  SoX3DPositionChaser::initClass();
  SoX3DPositionChaser2D::initClass();
  SoX3DPositionDamper::initClass();
  SoX3DPositionDamper2D::initClass();
  SoX3DPositionInterpolator::initClass();
  SoX3DPositionInterpolator2D::initClass();
  SoX3DPrimitivePickSensor::initClass();
  SoX3DProgramShader::initClass();
  SoX3DProjectionVolumeStyle::initClass();
  SoX3DProximitySensor::initClass();
  SoX3DQuadSet::initClass();
  SoX3DReceiverPdu::initClass();
  SoX3DRectangle2D::initClass();
  SoX3DRigidBody::initClass();
  SoX3DRigidBodyCollection::initClass();
  SoX3DScalarChaser::initClass();
  SoX3DScalarDamper::initClass();
  SoX3DScalarInterpolator::initClass();
  SoX3DScene::initClass();
  SoX3DScreenFontStyle::initClass();
  SoX3DScreenGroup::initClass();
  SoX3DScript::initClass();
  SoX3DSegmentedVolumeData::initClass();
  SoX3DShadedVolumeStyle::initClass();
  SoX3DShaderPart::initClass();
  SoX3DShaderProgram::initClass();
  SoX3DShape::initClass();
  SoX3DParticleSystem::initClass();
  SoX3DSignalPdu::initClass();
  SoX3DSilhouetteEnhancementVolumeStyle::initClass();
  SoX3DSingleAxisHingeJoint::initClass();
  SoX3DSliderJoint::initClass();
  SoX3DSound::initClass();
  SoX3DSphere::initClass();
  SoX3DSphereSensor::initClass();
  SoX3DSplinePositionInterpolator::initClass();
  SoX3DSplinePositionInterpolator2D::initClass();
  SoX3DSplineScalarInterpolator::initClass();
  SoX3DSpotLight::initClass();
  SoX3DSquadOrientationInterpolator::initClass();
  SoX3DStaticGroup::initClass();
  SoX3DStringSensor::initClass();
  SoX3DSurfaceEmitter::initClass();
  SoX3DSwitch::initClass();
  SoX3DTexCoordChaser2D::initClass();
  SoX3DTexCoordDamper2D::initClass();
  SoX3DText::initClass();
  SoX3DTextureBackground::initClass();
  SoX3DTextureCoordinate::initClass();
  SoX3DTextureCoordinate3D::initClass();
  SoX3DTextureCoordinate4D::initClass();
  SoX3DTextureCoordinateGenerator::initClass();
  SoX3DTextureProperties::initClass();
  SoX3DTextureTransform::initClass();
  SoX3DTextureTransform3D::initClass();
  SoX3DTextureTransformMatrix3D::initClass();
  SoX3DTimeSensor::initClass();
  SoX3DTimeTrigger::initClass();
  SoX3DToneMappedVolumeStyle::initClass();
  SoX3DTouchSensor::initClass();
  SoX3DTransform::initClass();
  SoX3DTransformSensor::initClass();
  SoX3DTransmitterPdu::initClass();
  SoX3DTriangleFanSet::initClass();
  SoX3DTriangleSet::initClass();
  SoX3DTriangleSet2D::initClass();
  SoX3DTriangleStripSet::initClass();
  SoX3DTwoSidedMaterial::initClass();
  SoX3DUniversalJoint::initClass();
  SoX3DViewpoint::initClass();
  SoX3DViewpointGroup::initClass();
  SoX3DViewport::initClass();
  SoX3DVisibilitySensor::initClass();
  SoX3DVolumeData::initClass();
  SoX3DVolumeEmitter::initClass();
  SoX3DVolumePickSensor::initClass();
  SoX3DWindPhysicsModel::initClass();
  SoX3DWorldInfo::initClass();

  SoToX3DAction::initClass();
  SoX3DWriteAction::initClass();
}

#endif // HAVE_X3D
