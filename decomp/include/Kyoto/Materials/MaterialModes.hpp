#pragma once

#include "rstl/enum_traits.hpp"

// What the shaders of each kind of material can be told to do. The values' names are the game's own.

namespace NMaterialBakedLightingProbeTexture {
enum EBakedLightingProbeTextureShaderMode { kBLPTSM_WriteProbeBuffer };
} // namespace NMaterialBakedLightingProbeTexture
namespace NMaterialBloom {
enum EBloomShaderMode {
  kBSM_BrightPass, kBSM_ReduceBy16, kBSM_ReduceBy16AndBrightPass, kBSM_ReduceBy4Blur,
  kBSM_ReduceBy4BlurAndBrightPass, kBSM_UpscaleBy4Blur, kBSM_Apply
};
} // namespace NMaterialBloom
namespace NMaterialBlur {
enum EBlurShaderMode { kBSM_Blur3, kBSM_Blur5, kBSM_Blur9 };
} // namespace NMaterialBlur
namespace NMaterialClearRect {
enum EClearRectShaderMode {
  kCRSM_RectBounds_Depth_Color0, kCRSM_Color0_Color1, kCRSM_CopyDepthTextureValues,
  kCRSM_CopyDepthTextureValues_FlipY
};
} // namespace NMaterialClearRect
namespace NMaterialClusteredLightPrePass {
enum EFeatureFlag { kFF_CLDF, kFF_CIDF, kFF_Count }; // known by their tags only
} // namespace NMaterialClusteredLightPrePass
namespace NMaterialColorAccessibility {
enum EColorAccessibilityMode { kCAM_ApplyLUT };
} // namespace NMaterialColorAccessibility
namespace NMaterialComputeTest {
enum EComputeTestShaderMode {
  kCTSM_ComputeTest, kCTSM_IndirectDrawTest, kCTSM_IndirectDispatchProducerTest,
  kCTSM_IndirectDispatchConsumerTest, kCTSM_BindlessTextureTest, kCTSM_MutableTextureTest
};
} // namespace NMaterialComputeTest
namespace NMaterialDataView {
enum EDataViewShaderMode {
  kDVSM_EmptyView, kDVSM_ScalarView, kDVSM_ColorView, kDVSM_VertexColorView, kDVSM_TextureView,
  kDVSM_FrameBufferView
};
enum EDataViewTextureViewMode { kDVTVM_Default, kDVTVM_MipLevel, kDVTVM_TexelDensity };
} // namespace NMaterialDataView
namespace NMaterialDecalGeometryStreamOut {
enum EDecalGeometryStreamOutMode { kDGSOM_GeometryOutput, kDGSOM_GeometryOutput_GPUParams };
} // namespace NMaterialDecalGeometryStreamOut
namespace NMaterialDeferredDecalGBuffer {
enum EMode { kM_Encode, kM_Decode };
} // namespace NMaterialDeferredDecalGBuffer
namespace NMaterialEnvFX {
enum EMode { kM_Rain, kM_Snow, kM_Underwater };
} // namespace NMaterialEnvFX
namespace NMaterialFXAA {
enum EFXAAShaderMode { kFXAASM_Default, kFXAASM_HighQuality };
} // namespace NMaterialFXAA
namespace NMaterialFogParams {
enum EFogParamsShaderMode { kFPSM_FogVolume, kFPSM_FogVolume_Fresnel, kFPSM_WaterVolume };
} // namespace NMaterialFogParams
namespace NMaterialFont {
enum EFeatureFlag { kFF_FFTX, kFF_FHOL, kFF_FHIG, kFF_FMUL, kFF_FDEP, kFF_FSDF }; // known by their tags only
} // namespace NMaterialFont
namespace NMaterialGuiMap {
enum EGuiMapShaderMode {
  kGMSM_RenderContent, kGMSM_RenderContentLit, kGMSM_RenderMap, kGMSM_RenderMapColorBlind,
  kGMSM_RenderDoors, kGMSM_RenderIcons, kGMSM_RenderBasis, kGMSM_RenderWorldHexSurface,
  kGMSM_RenderWorldHexOutline, kGMSM_RenderTextureUntransformed, kGMSM_ClearColorAndDepth
};
} // namespace NMaterialGuiMap
namespace NMaterialHeatDistortion {
enum EMode { kM_ScreenSpace, kM_ScreenSpace_Debug };
} // namespace NMaterialHeatDistortion
namespace NMaterialLightShafts {
enum EMode { kM_BlurReduce2x, kM_BlurReduce4x, kM_LightRayExpand, kM_CompositeBasic };
} // namespace NMaterialLightShafts
namespace NMaterialLumaStats {
enum ELumaStatsShaderMode {
  kLSSM_CalcLumaCopyRgb, kLSSM_CalcLumaMeanVariance, kLSSM_ReduceMeanVariance
};
} // namespace NMaterialLumaStats
namespace NMaterialLumaUpdate {
enum ELumaUpdateShaderMode {
  kLUSM_LightmapTileUpdate, kLUSM_LightmapTexelUpdate, kLUSM_FrameTileUpdate
};
} // namespace NMaterialLumaUpdate
namespace NMaterialMorphSprite {
enum EMorphSpriteShaderMode {
  kMSSM_TransformedTextured, kMSSM_UntransformedTextured, kMSSM_TransformedUntextured,
  kMSSM_UntransformedUntextured, kMSSM_TransformedTexturedZoom
};
} // namespace NMaterialMorphSprite
namespace NMaterialParticle {
enum EParticleOrientation { kPO_CPU, kPO_GPU_Sprite, kPO_GPU_VectorOrientedSprite };
enum EFeatureFlag { kFF_PFNM, kFF_PROT, kFF_AERO }; // known by their tags only
} // namespace NMaterialParticle
namespace NMaterialProbeLighting {
enum EProbeLightingShaderMode {
  kPLSM_UniformFull, kPLSM_UniformAmbientOnly, kPLSM_TextureFull, kPLSM_TextureAmbientOnly
};
} // namespace NMaterialProbeLighting
namespace NMaterialReflectionProbe {
enum EReflectionProbeShaderMode {
  kRPSM_ConvolutionGGX, kRPSM_CubeMapToEquirectangular, kRPSM_LinearBlend2, kRPSM_LinearBlend3,
  kRPSM_LinearBlend4, kRPSM_DebugView
};
} // namespace NMaterialReflectionProbe
namespace NMaterialSSAO {
enum ESSAOShaderMode {
  kSSAOSM_DepthToCameraZ, kSSAOSM_CameraZDownsample, kSSAOSM_DepthToCameraZWithDownsample,
  kSSAOSM_ScalableAmbientObscurance, kSSAOSM_ApplyAo
};
} // namespace NMaterialSSAO
namespace NMaterialShadowDecalRender {
enum EMode { kM_DecalBlob, kM_DecalShadowMap, kM_DecalScreenSpaceShadowMap };
} // namespace NMaterialShadowDecalRender
namespace NMaterialSimpleColor {
enum ESimpleColorShaderMode {
  kSCSM_Untransformed_UniformColor, kSCSM_Transformed_UniformColor,
  kSCSM_Transformed_UniformColor_AdditiveAlpha, kSCSM_Transformed_VertexColor,
  kSCSM_Transformed_VertexColor_LuminanceOutput, kSCSM_Transformed_VertexColor_UniformColor
};
} // namespace NMaterialSimpleColor
namespace NMaterialSimpleDepth {
enum ESimpleDepthShaderMode { kSDSM_Transformed, kSDSM_Transformed_TextureAlphaTest };
} // namespace NMaterialSimpleDepth
namespace NMaterialSimpleShadow {
enum ESimpleShadowShaderMode { kSSSM_Texture };
} // namespace NMaterialSimpleShadow
namespace NMaterialSimpleShadowReceiver {
enum ESimpleShadowReceiverShaderMode { kSSRSM_ProjectedTextureReceiver };
} // namespace NMaterialSimpleShadowReceiver
namespace NMaterialSimpleTexture {
enum ESimpleTextureShaderMode {
  kSTSM_Untransformed, kSTSM_Transformed, kSTSM_Transformed_AlphaIgnore,
  kSTSM_Transformed_OutputSRGB, kSTSM_Transformed_UniformColorModulate,
  kSTSM_Transformed_UniformColorModulate_UniformAlpha,
  kSTSM_Transformed_UniformColorModulate_AlphaTest,
  kSTSM_Transformed_UniformColorModulate_TexCoordAnim,
  kSTSM_Transformed_UniformColorModulate_TexCoordAnim_MipLevel,
  kSTSM_Transformed_VertexColorModulate, kSTSM_Transformed_VertexColorModulate_TexCoordAnim,
  kSTSM_Untransformed_UniformColorModulate, kSTSM_Untransformed_RedExpand_UniformColorModulate
};
} // namespace NMaterialSimpleTexture
namespace NMaterialSpriteList {
enum ESpriteListShaderMode { kSLSM_Transformed, kSLSM_Untransformed };
} // namespace NMaterialSpriteList
namespace NMaterialStreamOutTest {
enum EStreamOutTestShaderMode { kSOTSM_VertexOutput, kSOTSM_GeometryOutput };
} // namespace NMaterialStreamOutTest
namespace NMaterialTerrain {
enum EFeatureFlag { kFF_TFIM, kFF_TFSP }; // known by their tags only
} // namespace NMaterialTerrain
namespace NMaterialTerrainClutterInstances {
enum EClutterInstanceMode { kCIM_VertexStage, kCIM_GeometryStage };
} // namespace NMaterialTerrainClutterInstances
namespace NMaterialTonemap {
enum EFeatureFlag { kFF_TFDV }; // known by their tags only
} // namespace NMaterialTonemap
namespace NMaterialVolumetricFog {
enum EShaderMode { kSM_LightInjection, kSM_RayMarch, kSM_DebugSSBO };
} // namespace NMaterialVolumetricFog
namespace NMaterialWater {
enum EFeatureFlag { kFF_WBOT = 1, kFF_WLIT = 6, kFF_WBPT }; // known by their tags only
} // namespace NMaterialWater
namespace NMaterialWaterSurfaceDynamics {
enum EWaterSurfaceDynamicsMode { kWSDM_Initialize, kWSDM_Update, kWSDM_TimeBlend };
} // namespace NMaterialWaterSurfaceDynamics

RSTL_ENUM_NAMES(NMaterialBakedLightingProbeTexture::EBakedLightingProbeTextureShaderMode,
                string_l("WriteProbeBuffer"))
RSTL_ENUM_NAMES(NMaterialBloom::EBloomShaderMode, string_l("BrightPass"), string_l("ReduceBy16"),
                string_l("ReduceBy16AndBrightPass"), string_l("ReduceBy4Blur"),
                string_l("ReduceBy4BlurAndBrightPass"), string_l("UpscaleBy4Blur"),
                string_l("Apply"))
RSTL_ENUM_NAMES(NMaterialBlur::EBlurShaderMode, string_l("Blur3"), string_l("Blur5"),
                string_l("Blur9"))
RSTL_ENUM_NAMES_4(NMaterialClearRect::EClearRectShaderMode, string_l("RectBounds_Depth_Color0"),
                  string_l("Color0_Color1"), string_l("CopyDepthTextureValues"),
                  string_l("CopyDepthTextureValues_FlipY"))
RSTL_ENUM_NAMES(NMaterialColorAccessibility::EColorAccessibilityMode, string_l("ApplyLUT"))
RSTL_ENUM_NAMES(NMaterialComputeTest::EComputeTestShaderMode, string_l("ComputeTest"),
                string_l("IndirectDrawTest"), string_l("IndirectDispatchProducerTest"),
                string_l("IndirectDispatchConsumerTest"), string_l("BindlessTextureTest"),
                string_l("MutableTextureTest"))
RSTL_ENUM_NAMES(NMaterialDataView::EDataViewShaderMode, string_l("EmptyView"),
                string_l("ScalarView"), string_l("ColorView"), string_l("VertexColorView"),
                string_l("TextureView"), string_l("FrameBufferView"))
RSTL_ENUM_NAMES(NMaterialDataView::EDataViewTextureViewMode, string_l("Default"),
                string_l("MipLevel"), string_l("TexelDensity"))
RSTL_ENUM_NAMES(NMaterialDecalGeometryStreamOut::EDecalGeometryStreamOutMode,
                string_l("GeometryOutput"), string_l("GeometryOutput_GPUParams"))
RSTL_ENUM_NAMES(NMaterialDeferredDecalGBuffer::EMode, string_l("Encode"), string_l("Decode"))
RSTL_ENUM_NAMES(NMaterialEnvFX::EMode, string_l("Rain"), string_l("Snow"), string_l("Underwater"))
RSTL_ENUM_NAMES(NMaterialFXAA::EFXAAShaderMode, string_l("Default"), string_l("HighQuality"))
RSTL_ENUM_NAMES(NMaterialFogParams::EFogParamsShaderMode, string_l("FogVolume"),
                string_l("FogVolume_Fresnel"), string_l("WaterVolume"))
RSTL_ENUM_NAMES(NMaterialGuiMap::EGuiMapShaderMode, string_l("RenderContent"),
                string_l("RenderContentLit"), string_l("RenderMap"),
                string_l("RenderMapColorBlind"), string_l("RenderDoors"), string_l("RenderIcons"),
                string_l("RenderBasis"), string_l("RenderWorldHexSurface"),
                string_l("RenderWorldHexOutline"), string_l("RenderTextureUntransformed"),
                string_l("ClearColorAndDepth"))
RSTL_ENUM_NAMES(NMaterialHeatDistortion::EMode, string_l("ScreenSpace"),
                string_l("ScreenSpace_Debug"))
RSTL_ENUM_NAMES_4(NMaterialLightShafts::EMode, string_l("BlurReduce2x"), string_l("BlurReduce4x"),
                  string_l("LightRayExpand"), string_l("CompositeBasic"))
RSTL_ENUM_NAMES(NMaterialLumaStats::ELumaStatsShaderMode, string_l("CalcLumaCopyRgb"),
                string_l("CalcLumaMeanVariance"), string_l("ReduceMeanVariance"))
RSTL_ENUM_NAMES(NMaterialLumaUpdate::ELumaUpdateShaderMode, string_l("LightmapTileUpdate"),
                string_l("LightmapTexelUpdate"), string_l("FrameTileUpdate"))
RSTL_ENUM_NAMES(NMaterialMorphSprite::EMorphSpriteShaderMode, string_l("TransformedTextured"),
                string_l("UntransformedTextured"), string_l("TransformedUntextured"),
                string_l("UntransformedUntextured"), string_l("TransformedTexturedZoom"))
RSTL_ENUM_NAMES(NMaterialParticle::EParticleOrientation, string_l("CPU"), string_l("GPU_Sprite"),
                string_l("GPU_VectorOrientedSprite"))
RSTL_ENUM_NAMES_4(NMaterialProbeLighting::EProbeLightingShaderMode, string_l("UniformFull"),
                  string_l("UniformAmbientOnly"), string_l("TextureFull"),
                  string_l("TextureAmbientOnly"))
RSTL_ENUM_NAMES(NMaterialReflectionProbe::EReflectionProbeShaderMode, string_l("ConvolutionGGX"),
                string_l("CubeMapToEquirectangular"), string_l("LinearBlend2"),
                string_l("LinearBlend3"), string_l("LinearBlend4"), string_l("DebugView"))
RSTL_ENUM_NAMES(NMaterialSSAO::ESSAOShaderMode, string_l("DepthToCameraZ"),
                string_l("CameraZDownsample"), string_l("DepthToCameraZWithDownsample"),
                string_l("ScalableAmbientObscurance"), string_l("ApplyAo"))
RSTL_ENUM_NAMES(NMaterialShadowDecalRender::EMode, string_l("DecalBlob"),
                string_l("DecalShadowMap"), string_l("DecalScreenSpaceShadowMap"))
RSTL_ENUM_NAMES(NMaterialSimpleColor::ESimpleColorShaderMode,
                string_l("Untransformed_UniformColor"), string_l("Transformed_UniformColor"),
                string_l("Transformed_UniformColor_AdditiveAlpha"),
                string_l("Transformed_VertexColor"),
                string_l("Transformed_VertexColor_LuminanceOutput"),
                string_l("Transformed_VertexColor_UniformColor"))
RSTL_ENUM_NAMES(NMaterialSimpleDepth::ESimpleDepthShaderMode, string_l("Transformed"),
                string_l("Transformed_TextureAlphaTest"))
RSTL_ENUM_NAMES(NMaterialSimpleShadow::ESimpleShadowShaderMode, string_l("Texture"))
RSTL_ENUM_NAMES(NMaterialSimpleShadowReceiver::ESimpleShadowReceiverShaderMode,
                string_l("ProjectedTextureReceiver"))
RSTL_ENUM_NAMES(NMaterialSimpleTexture::ESimpleTextureShaderMode, string_l("Untransformed"),
                string_l("Transformed"), string_l("Transformed_AlphaIgnore"),
                string_l("Transformed_OutputSRGB"), string_l("Transformed_UniformColorModulate"),
                string_l("Transformed_UniformColorModulate_UniformAlpha"),
                string_l("Transformed_UniformColorModulate_AlphaTest"),
                string_l("Transformed_UniformColorModulate_TexCoordAnim"),
                string_l("Transformed_UniformColorModulate_TexCoordAnim_MipLevel"),
                string_l("Transformed_VertexColorModulate"),
                string_l("Transformed_VertexColorModulate_TexCoordAnim"),
                string_l("Untransformed_UniformColorModulate"),
                string_l("Untransformed_RedExpand_UniformColorModulate"))
RSTL_ENUM_NAMES(NMaterialSpriteList::ESpriteListShaderMode, string_l("Transformed"),
                string_l("Untransformed"))
RSTL_ENUM_NAMES(NMaterialStreamOutTest::EStreamOutTestShaderMode, string_l("VertexOutput"),
                string_l("GeometryOutput"))
RSTL_ENUM_NAMES(NMaterialTerrainClutterInstances::EClutterInstanceMode, string_l("VertexStage"),
                string_l("GeometryStage"))
RSTL_ENUM_NAMES(NMaterialVolumetricFog::EShaderMode, string_l("LightInjection"),
                string_l("RayMarch"), string_l("DebugSSBO"))
RSTL_ENUM_NAMES(NMaterialWaterSurfaceDynamics::EWaterSurfaceDynamicsMode, string_l("Initialize"),
                string_l("Update"), string_l("TimeBlend"))
