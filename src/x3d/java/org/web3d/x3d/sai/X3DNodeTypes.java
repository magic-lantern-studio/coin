// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

package org.web3d.x3d.sai;

/** The values which X3DNode.getNodeType() returns. */
public interface X3DNodeTypes {
    int X3DBoundedObject = 1;
    int X3DMetadataObject = 2;
    int X3DUrlObject = 3;
    int X3DAppearanceNode = 10;
    int X3DAppearanceChildNode = 11;
    int X3DMaterialNode = 12;
    int X3DTextureNode = 13;
    int X3DTexture2DNode = 14;
    int X3DTextureTransformNode = 16;
    int X3DTextureTransform2DNode = 17;
    int X3DGeometryNode = 18;
    int X3DGeometricPropertyNode = 19;
    int X3DParametricGeometryNode = 20;
    int X3DNurbsSurfaceGeometryNode = 21;
    int X3DColorNode = 22;
    int X3DCoordinateNode = 23;
    int X3DNormalNode = 24;
    int X3DTextureCoordinateNode = 25;
    int X3DFontStyleNode = 26;
    int X3DProtoInstance = 27;
    int X3DChildNode = 28;
    int X3DBindableNode = 29;
    int X3DBackgroundNode = 30;
    int X3DGroupingNode = 31;
    int X3DShapeNode = 32;
    int X3DInterpolatorNode = 33;
    int X3DLightNode = 34;
    int X3DScriptNode = 35;
    int X3DSensorNode = 36;
    int X3DEnvironmentalSensorNode = 37;
    int X3DKeyDeviceSensorNode = 38;
    int X3DNetworkSensorNode = 39;
    int X3DPointingDeviceSensorNode = 40;
    int X3DDragSensorNode = 41;
    int X3DTouchSensorNode = 42;
    int X3DSequencerNode = 43;
    int X3DTimeDependentNode = 44;
    int X3DSoundSourceNode = 45;
    int X3DTriggerNode = 46;
    int X3DInfoNode = 47;
    int X3DNurbsControlCurveNode = 48;

    // ISO/IEC 19777-2 has no values for these.
    int X3DAudioClipNode = 100;
    int X3DChaserNode = 101;
    int X3DComposableVolumeRenderStyleNode = 102;
    int X3DComposedGeometryNode = 103;
    int X3DDamperNode = 104;
    int X3DEnvironmentTextureNode = 105;
    int X3DFogObject = 106;
    int X3DFollowerNode = 107;
    int X3DLayerNode = 108;
    int X3DLayoutNode = 109;
    int X3DNBodyCollidableNode = 110;
    int X3DNBodyCollisionSpaceNode = 111;
    int X3DParticleEmitterNode = 112;
    int X3DParticlePhysicsModelNode = 113;
    int X3DPickSensorNode = 114;
    int X3DPickableObject = 115;
    int X3DProductStructureChildNode = 116;
    int X3DProgrammableShaderObject = 117;
    int X3DRigidJointNode = 118;
    int X3DShaderNode = 119;
    int X3DSoundNode = 120;
    int X3DTextNode = 121;
    int X3DTexture3DNode = 122;
    int X3DVertexAttributeNode = 123;
    int X3DViewpointNode = 124;
    int X3DViewportNode = 125;
    int X3DVolumeDataNode = 126;
    int X3DVolumeRenderStyleNode = 127;
}
