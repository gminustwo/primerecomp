#pragma once

#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/TFeatureDefinitionBase.hpp"
#include "rstl/ncrc_ptr.hpp"

class CGraphicsStorageBufferToken;
class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CLightMaterialData;
enum ETextureType : int;

namespace NMaterialFeatures {

bool is_int_material_data_id(EMaterialDataId id);
bool is_int4_material_data_id(EMaterialDataId id);
bool is_float_material_data_id(EMaterialDataId id);
bool is_float4_material_data_id(EMaterialDataId id);
bool is_float4x4_material_data_id(EMaterialDataId id);
bool is_texture_material_data_id(EMaterialDataId id);
bool is_complex_material_data_id(EMaterialDataId id);
bool is_texture_layered_material_data_id(EMaterialDataId id);
bool is_debug_material_data_id(EMaterialDataId id);

// Stand-ins for the data of a material that is only there to try out what it selects.
rstl::ncrc_ptr< CGraphicsTextureToken > build_mock_texture(ETextureType type);
rstl::ncrc_ptr< CGraphicsTextureSampler > build_mock_sampler();
rstl::ncrc_ptr< CGraphicsStorageBufferToken > build_mock_storage_buffer();

// What every feature with variables of its own declares.
#define MATERIAL_FEATURE(Tag)                                                                      \
  typedef TFourCC< Tag > TType;                                                                    \
  int SelectOption(const CMaterialInstance& material, const TFeatureDataIds& dataIds,              \
                   const uint& available) const override;                                          \
  template < typename TBinder >                                                                    \
  const NMaterialUtil::TFeatureBindFunc< TBinder > BuildOptionBindFunc(                            \
      uint option, const uint& bindingFlags) const

// The values' names are the game's own.

// Any plain data.
class CFeaturePOD final : public TFeatureDefinitionBase< CFeaturePOD > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('POD_');
};
extern template class TFeatureDefinitionBase< CFeaturePOD >;

// A number below 32 that picks the shader.
class CFeatureId32 : public TFeatureDefinitionBase< CFeatureId32 > {
public:
  enum EOption {
    kO_0, kO_1, kO_2, kO_3, kO_4, kO_5, kO_6, kO_7, kO_8, kO_9, kO_10, kO_11, kO_12, kO_13, kO_14,
    kO_15, kO_16, kO_17, kO_18, kO_19, kO_20, kO_21, kO_22, kO_23, kO_24, kO_25, kO_26, kO_27,
    kO_28, kO_29, kO_30, kO_31
  };

  MATERIAL_FEATURE('ID32');
};
extern template class TFeatureDefinitionBase< CFeatureId32 >;

class CFeatureInt1 : public TFeatureDefinitionBase< CFeatureInt1 > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('INT1');
};
extern template class TFeatureDefinitionBase< CFeatureInt1 >;

class CFeatureInt4 : public TFeatureDefinitionBase< CFeatureInt4 > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('INT4');
};
extern template class TFeatureDefinitionBase< CFeatureInt4 >;

class CFeatureFloat1 : public TFeatureDefinitionBase< CFeatureFloat1 > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('FLT1');
};
extern template class TFeatureDefinitionBase< CFeatureFloat1 >;

class CFeatureFloat4 : public TFeatureDefinitionBase< CFeatureFloat4 > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('FLT4');
};
extern template class TFeatureDefinitionBase< CFeatureFloat4 >;

class CFeatureDepthFX : public TFeatureDefinitionBase< CFeatureDepthFX > {
public:
  enum EOption { kO_No, kO_Yes };
  enum EDataId { kDI_NodeId, kDI_SceneId };
  enum ESemanticId { kSI_ColorDensityMap, kSI_DepthMap, kSI_DepthDensityRamp, kSI_FogParams };

  MATERIAL_FEATURE('DEFX');
};
extern template class TFeatureDefinitionBase< CFeatureDepthFX >;

// Only whether the data is there.
class CFeatureHasData : public TFeatureDefinitionBase< CFeatureHasData > {
public:
  enum EOption { kO_No, kO_Yes };

  MATERIAL_FEATURE('DATA');
};
extern template class TFeatureDefinitionBase< CFeatureHasData >;

class CFeatureTexture : public TFeatureDefinitionBase< CFeatureTexture > {
public:
  enum EOption {
    kO_None, kO_Any, kO_1D, kO_2D, kO_3D, kO_Cube, kO_1D_Array, kO_2D_Array, kO_2D_MSAA,
    kO_2D_MSAA_Array, kO_Cube_Array
  };
  enum ESemanticId { kSI_Texture, kSI_TexCoordIndex, kSI_TextureSizeParams };
  enum EBindingFlag {
    kBF_AsBindless, kBF_AsMultiTexCoord, kBF_BindTextureSizeParams, kBF_IgnoreTexture
  };

  MATERIAL_FEATURE('TEXS');
};
extern template class TFeatureDefinitionBase< CFeatureTexture >;

class CFeatureFloat4x4 : public TFeatureDefinitionBase< CFeatureFloat4x4 > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('MAT4');
};
extern template class TFeatureDefinitionBase< CFeatureFloat4x4 >;

class CFeatureFogShape final : public TFeatureDefinitionBase< CFeatureFogShape > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_DepthDensityRamp, kSI_ColorRamp, kSI_FogParams, kSI_ColorRampParams };

  MATERIAL_FEATURE('FOGS');
};
extern template class TFeatureDefinitionBase< CFeatureFogShape >;

class CFeatureSkinAnim : public TFeatureDefinitionBase< CFeatureSkinAnim > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_BoneData };
  enum EBindingFlag { kBF_AsInstanced };

  MATERIAL_FEATURE('SKIN');
};
extern template class TFeatureDefinitionBase< CFeatureSkinAnim >;

class CFeatureWindAnim : public TFeatureDefinitionBase< CFeatureWindAnim > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_WindAnimData };

  MATERIAL_FEATURE('WIND');
};
extern template class TFeatureDefinitionBase< CFeatureWindAnim >;

class CFeatureFogVolume : public TFeatureDefinitionBase< CFeatureFogVolume > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_DensityScale, kSI_DensityOffset, kSI_DensityTexture, kSI_ViewToModel };

  MATERIAL_FEATURE('FOGV');
};
extern template class TFeatureDefinitionBase< CFeatureFogVolume >;

class CFeatureTerrainData : public TFeatureDefinitionBase< CFeatureTerrainData > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_TerrainData };

  MATERIAL_FEATURE('TERR');
};
extern template class TFeatureDefinitionBase< CFeatureTerrainData >;

class CFeatureCausticLight : public TFeatureDefinitionBase< CFeatureCausticLight > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Data, kSI_Texture };

  MATERIAL_FEATURE('CAUS');
};
extern template class TFeatureDefinitionBase< CFeatureCausticLight >;

class CFeatureTexCoordAnim : public TFeatureDefinitionBase< CFeatureTexCoordAnim > {
public:
  enum EOption { kO_No, kO_Yes, kO_Yes_UniformSimpleTransU, kO_Yes_InstancedSimpleTransU };
  enum ESemanticId { kSI_TexCoordTransform, kSI_TexCoordTransU };
  enum EBindingFlag { kBF_AsMultiTexCoord };

  MATERIAL_FEATURE('ANUV');
};
extern template class TFeatureDefinitionBase< CFeatureTexCoordAnim >;

class CFeatureAmbientSource : public TFeatureDefinitionBase< CFeatureAmbientSource > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_AmbientSource };

  MATERIAL_FEATURE('AMBS');
};
extern template class TFeatureDefinitionBase< CFeatureAmbientSource >;

class CFeatureClusteredCull : public TFeatureDefinitionBase< CFeatureClusteredCull > {
public:
  enum EOption { kO_1Channel_Raster, kO_2Channel_Raster };
  enum ESemanticId {
    kSI_Params, kSI_LightSpheres0, kSI_LightSpheres1, kSI_CullPlanesX, kSI_CullPlanesY,
    kSI_CullPlanesZ, kSI_ClusterMask
  };

  MATERIAL_FEATURE('CCLL');
};
extern template class TFeatureDefinitionBase< CFeatureClusteredCull >;

// Up to eight lights.
class CFeatureDynamicLights : public TFeatureDefinitionBase< CFeatureDynamicLights > {
public:
  enum EOption { kO_0, kO_1, kO_2, kO_4, kO_8 };
  enum ESemanticId { kSI_LightData };

  // The lights an option has room for; the ones that are missing give no light.
  static bool BindLightMaterialData(CFeatureOptionVariableBinder& binder,
                                    const rstl::memory_array< const CShaderVariable >& vars,
                                    EOption option, const CLightMaterialData& data);

  MATERIAL_FEATURE('LIT_');
};
extern template class TFeatureDefinitionBase< CFeatureDynamicLights >;

// The lights beyond the ones with their own data, as spherical harmonics.
class CFeatureOverflowLight : public TFeatureDefinitionBase< CFeatureOverflowLight > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId {
    kSI_OverflowCoeff_X_Y_Z_C_R, kSI_OverflowCoeff_X_Y_Z_C_G, kSI_OverflowCoeff_X_Y_Z_C_B,
    kSI_OverflowCoeff_XY_XZ_YZ_Z2_R, kSI_OverflowCoeff_XY_XZ_YZ_Z2_G,
    kSI_OverflowCoeff_XY_XZ_YZ_Z2_B, kSI_OverflowCoeff_X2Y2_RGB
  };

  MATERIAL_FEATURE('SH9L');
};
extern template class TFeatureDefinitionBase< CFeatureOverflowLight >;

class CFeatureStorageBuffer : public TFeatureDefinitionBase< CFeatureStorageBuffer > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('SBUF');
};
extern template class TFeatureDefinitionBase< CFeatureStorageBuffer >;

class CFeatureVolumetricFog final : public TFeatureDefinitionBase< CFeatureVolumetricFog > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_FogValues, kSI_FogParams };

  MATERIAL_FEATURE('VFOG');
};
extern template class TFeatureDefinitionBase< CFeatureVolumetricFog >;

class CFeatureDynamicShadows : public TFeatureDefinitionBase< CFeatureDynamicShadows > {
public:
  enum EOption {
    kO_None, kO_SpotLight_GoboMap, kO_SpotLight_GoboMap_RadialTransform, kO_SpotLight_ShadowMap,
    kO_PointLight_GoboMap, kO_PointLight_ShadowMap, kO_DirectionalLight_GoboMap,
    kO_DirectionalLight_ShadowMap
  };
  enum ESemanticId {
    kSI_ViewToGoboMap, kSI_GoboMapTexture, kSI_GoboMapRadialTransform, kSI_ViewToShadowMap,
    kSI_ShadowMapTexture, kSI_ShadowColor, kSI_ViewToLight, kSI_ShadowMapProjParams,
    kSI_ShadowDecayRange, kSI_ShadowCascadeRanges, kSI_ViewToCascadeShadowMap0,
    kSI_ViewToCascadeShadowMap1, kSI_ViewToCascadeShadowMap2, kSI_ViewToCascadeShadowMap3,
    kSI_ShadowMapTextureSizeParams
  };
  enum EBindingFlag { kBF_IgnoreShadowMapTextureSizeParams };

  MATERIAL_FEATURE('SHDW');
};
extern template class TFeatureDefinitionBase< CFeatureDynamicShadows >;

class CFeatureMutableTexture : public TFeatureDefinitionBase< CFeatureMutableTexture > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Value };

  MATERIAL_FEATURE('MTEX');
};
extern template class TFeatureDefinitionBase< CFeatureMutableTexture >;

class CFeatureTextureLayered : public TFeatureDefinitionBase< CFeatureTextureLayered > {
public:
  enum EOption {
    kO_No, kO_Yes_BlendDisabled, kO_Yes_BlendEmbedded, kO_Yes_BlendExternal, kO_Yes_BlendSeparate,
    kO_Yes_BlendEmbedded_1TangentStream, kO_Yes_BlendExternal_1TangentStream,
    kO_Yes_BlendSeparate_1TangentStream, kO_Yes_BlendEmbedded_2TangentStream,
    kO_Yes_BlendExternal_2TangentStream, kO_Yes_BlendSeparate_2TangentStream
  };
  enum ESemanticId {
    kSI_Texture0, kSI_Texture1, kSI_BlendTexture, kSI_TexCoordIndex0, kSI_TexCoordIndex1,
    kSI_BlendTexCoordIndex, kSI_Texture0SizeParams, kSI_Texture1SizeParams,
    kSI_BlendTextureSizeParams
  };
  enum EBindingFlag {
    kBF_AsMultiTexCoord, kBF_IgnoreTexture0, kBF_IgnoreTexture1, kBF_IgnoreBlendTexture,
    kBF_BindTexture0SizeParams, kBF_BindTexture1SizeParams, kBF_BindBlendTextureSizeParams
  };

  MATERIAL_FEATURE('LAYR');
};
extern template class TFeatureDefinitionBase< CFeatureTextureLayered >;

class CFeatureHeightfieldData : public TFeatureDefinitionBase< CFeatureHeightfieldData > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_HeightfieldData };

  MATERIAL_FEATURE('HFUD');
};
extern template class TFeatureDefinitionBase< CFeatureHeightfieldData >;

class CFeatureReflectionProbe : public TFeatureDefinitionBase< CFeatureReflectionProbe > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_BRDF, kSI_Params };

  MATERIAL_FEATURE('REFL');
};
extern template class TFeatureDefinitionBase< CFeatureReflectionProbe >;

class CFeatureGlobalTransforms : public TFeatureDefinitionBase< CFeatureGlobalTransforms > {
public:
  typedef NMaterialUtil::IFeatureDefinition::EDataId EDataId; // it reads none
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_GlobalTransforms };

  MATERIAL_FEATURE('XFRM');
};
extern template class TFeatureDefinitionBase< CFeatureGlobalTransforms >;

class CFeatureDecalInstanceData final : public TFeatureDefinitionBase< CFeatureDecalInstanceData > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_DecalInstanceData };

  MATERIAL_FEATURE('DCAL');
};
extern template class TFeatureDefinitionBase< CFeatureDecalInstanceData >;

class CFeatureGlobalSystemValues : public TFeatureDefinitionBase< CFeatureGlobalSystemValues > {
public:
  typedef NMaterialUtil::IFeatureDefinition::EDataId EDataId; // it reads none
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_Values };

  MATERIAL_FEATURE('GSV_');
};
extern template class TFeatureDefinitionBase< CFeatureGlobalSystemValues >;

class CFeatureClusteredDynamicLights : public TFeatureDefinitionBase< CFeatureClusteredDynamicLights > {
public:
  enum EOption {
    kO_No, kO_ExcludeShadowedLights_LightMaskTexture, kO_IncludeShadowedLights_LightMaskTexture
  };
  enum ESemanticId {
    kSI_ClusterSizeParams, kSI_ClusterDepthParams, kSI_ClusterIndexParams, kSI_ClusterLightMask,
    kSI_ClusterShadowMapLightMask, kSI_UnshadowedLights, kSI_SpotShadowMapLights,
    kSI_SpotShadowMapData, kSI_SpotSharedShadowMapTexture, kSI_PointShadowMapLights,
    kSI_PointShadowMapData, kSI_PointSharedShadowMapTexture
  };

  MATERIAL_FEATURE('CLPP');
};
extern template class TFeatureDefinitionBase< CFeatureClusteredDynamicLights >;

class CFeatureSimpleShadowClipBounds : public TFeatureDefinitionBase< CFeatureSimpleShadowClipBounds > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId { kSI_PositionBounds, kSI_TexCoordBounds };

  MATERIAL_FEATURE('SSCB');
};
extern template class TFeatureDefinitionBase< CFeatureSimpleShadowClipBounds >;

class CFeatureDirectionalDynamicLights : public TFeatureDefinitionBase< CFeatureDirectionalDynamicLights > {
public:
  enum EOption { kO_No, kO_Yes, kO_Yes_1_Unshadowed, kO_Yes_1_ShadowMapped };
  enum ESemanticId {
    kSI_CountParams, kSI_Lights, kSI_ShadowMapLights, kSI_ShadowMapData, kSI_ShadowMapDitherTexture,
    kSI_ShadowMapDitherTextureSizeParams, kSI_SharedShadowMapTexture
  };

  MATERIAL_FEATURE('DDLT');
};
extern template class TFeatureDefinitionBase< CFeatureDirectionalDynamicLights >;

class CFeatureVolumetricFogDensityRegions : public TFeatureDefinitionBase< CFeatureVolumetricFogDensityRegions > {
public:
  enum EOption {
    kO_0Regions, kO_1Regions, kO_2Regions, kO_3Regions, kO_4Regions, kO_5Regions, kO_6Regions,
    kO_7Regions, kO_8Regions
  };
  enum EDataId {
    kDI_Params, kDI_DensityMap0, kDI_DensityMap1, kDI_DensityMap2, kDI_DensityMap3, kDI_DensityMap4,
    kDI_DensityMap5, kDI_DensityMap6, kDI_DensityMap7
  };
  enum ESemanticId {
    kSI_Params, kSI_DensityMap0, kSI_DensityMap1, kSI_DensityMap2, kSI_DensityMap3, kSI_DensityMap4,
    kSI_DensityMap5, kSI_DensityMap6, kSI_DensityMap7
  };

  MATERIAL_FEATURE('VFDR');
};
extern template class TFeatureDefinitionBase< CFeatureVolumetricFogDensityRegions >;

class CFeatureSimpleShadowProjectedReceiver : public TFeatureDefinitionBase< CFeatureSimpleShadowProjectedReceiver > {
public:
  enum EOption { kO_No, kO_Yes };
  enum ESemanticId {
    kSI_ShadowBoundsMin, kSI_ShadowBoundsMax, kSI_OpacityRangeParams, kSI_OpacityAttenuationParams,
    kSI_SizeScaleRangeParams, kSI_SizeScaleAttenuationParams
  };

  MATERIAL_FEATURE('SSPR');
};
extern template class TFeatureDefinitionBase< CFeatureSimpleShadowProjectedReceiver >;

class CFeatureViewportMulticastDepth : public TFeatureDefinitionBase< CFeatureViewportMulticastDepth > {
public:
  enum EOption { kO_No, kO_Cascaded };
  enum ESemanticId { kSI_CascadeCount, kSI_CascadeViewportScale, kSI_CascadeViewportTranslate };

  CFeatureViewportMulticastDepth();

  MATERIAL_FEATURE('VMCD');
};
extern template class TFeatureDefinitionBase< CFeatureViewportMulticastDepth >;

class CFeatureBakedLightingProbeTexture : public TFeatureDefinitionBase< CFeatureBakedLightingProbeTexture > {
public:
  enum EOption { kO_No, kO_Yes, kO_Yes_AmbientOnly };
  enum ESemanticId {
    kSI_ViewToTextureTransform, kSI_ViewToProbeSpaceInverseTranspose, kSI_Texture_Ambient,
    kSI_Texture_MidpointRGB, kSI_Texture_RangeRGB, kSI_Texture_ExponentRGB,
    kSI_Texture_GradientDirR, kSI_Texture_GradientDirG, kSI_Texture_GradientDirB
  };
  enum EBindingFlag { kBF_IgnoreTransform };

  CFeatureBakedLightingProbeTexture();

  MATERIAL_FEATURE('BPTX');
};
extern template class TFeatureDefinitionBase< CFeatureBakedLightingProbeTexture >;

class CFeatureBakedLightingProbeTextureShaderMode
: public TFeatureEnumOption<
      TFourCC< 'PTSM' >,
      NMaterialBakedLightingProbeTexture::EBakedLightingProbeTextureShaderMode > {};

class CFeatureBakedLightingProbeBuffer : public CFeatureStorageBuffer {
public:
  typedef TFourCC< 'BLPB' > TType;

  CFourCC GetFeatureType() const override;
};

} // namespace NMaterialFeatures

RSTL_ENUM_NAMES(NMaterialFeatures::CFeaturePOD::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeaturePOD::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureId32::EOption, string_l("0"), string_l("1"),
                string_l("2"), string_l("3"), string_l("4"), string_l("5"), string_l("6"),
                string_l("7"), string_l("8"), string_l("9"), string_l("10"), string_l("11"),
                string_l("12"), string_l("13"), string_l("14"), string_l("15"), string_l("16"),
                string_l("17"), string_l("18"), string_l("19"), string_l("20"), string_l("21"),
                string_l("22"), string_l("23"), string_l("24"), string_l("25"), string_l("26"),
                string_l("27"), string_l("28"), string_l("29"), string_l("30"), string_l("31"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureInt1::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureInt1::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureInt4::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureInt4::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat1::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat1::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat4::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat4::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDepthFX::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDepthFX::EDataId, string_l("NodeId"),
                string_l("SceneId"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureDepthFX::ESemanticId, string_l("ColorDensityMap"),
                  string_l("DepthMap"), string_l("DepthDensityRamp"), string_l("FogParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureHasData::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTexture::EOption, string_l("None"), string_l("Any"),
                string_l("1D"), string_l("2D"), string_l("3D"), string_l("Cube"),
                string_l("1D_Array"), string_l("2D_Array"), string_l("2D_MSAA"),
                string_l("2D_MSAA_Array"), string_l("Cube_Array"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTexture::ESemanticId, string_l("Texture"),
                string_l("TexCoordIndex"), string_l("TextureSizeParams"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureTexture::EBindingFlag, string_l("AsBindless"),
                  string_l("AsMultiTexCoord"), string_l("BindTextureSizeParams"),
                  string_l("IgnoreTexture"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat4x4::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFloat4x4::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFogShape::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureFogShape::ESemanticId, string_l("DepthDensityRamp"),
                  string_l("ColorRamp"), string_l("FogParams"), string_l("ColorRampParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSkinAnim::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSkinAnim::ESemanticId, string_l("BoneData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSkinAnim::EBindingFlag, string_l("AsInstanced"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureWindAnim::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureWindAnim::ESemanticId, string_l("WindAnimData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureFogVolume::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureFogVolume::ESemanticId, string_l("DensityScale"),
                  string_l("DensityOffset"), string_l("DensityTexture"), string_l("ViewToModel"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTerrainData::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTerrainData::ESemanticId, string_l("TerrainData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureCausticLight::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureCausticLight::ESemanticId, string_l("Data"),
                string_l("Texture"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureTexCoordAnim::EOption, string_l("No"), string_l("Yes"),
                  string_l("Yes_UniformSimpleTransU"), string_l("Yes_InstancedSimpleTransU"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTexCoordAnim::ESemanticId, string_l("TexCoordTransform"),
                string_l("TexCoordTransU"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTexCoordAnim::EBindingFlag, string_l("AsMultiTexCoord"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureAmbientSource::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureAmbientSource::ESemanticId, string_l("AmbientSource"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureClusteredCull::EOption, string_l("1Channel_Raster"),
                string_l("2Channel_Raster"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureClusteredCull::ESemanticId, string_l("Params"),
                string_l("LightSpheres0"), string_l("LightSpheres1"), string_l("CullPlanesX"),
                string_l("CullPlanesY"), string_l("CullPlanesZ"), string_l("ClusterMask"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDynamicLights::EOption, string_l("0"), string_l("1"),
                string_l("2"), string_l("4"), string_l("8"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDynamicLights::ESemanticId, string_l("LightData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureOverflowLight::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureOverflowLight::ESemanticId,
                string_l("OverflowCoeff_X_Y_Z_C_R"), string_l("OverflowCoeff_X_Y_Z_C_G"),
                string_l("OverflowCoeff_X_Y_Z_C_B"), string_l("OverflowCoeff_XY_XZ_YZ_Z2_R"),
                string_l("OverflowCoeff_XY_XZ_YZ_Z2_G"), string_l("OverflowCoeff_XY_XZ_YZ_Z2_B"),
                string_l("OverflowCoeff_X2Y2_RGB"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureStorageBuffer::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureStorageBuffer::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureVolumetricFog::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureVolumetricFog::ESemanticId, string_l("FogValues"),
                string_l("FogParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDynamicShadows::EOption, string_l("None"),
                string_l("SpotLight_GoboMap"), string_l("SpotLight_GoboMap_RadialTransform"),
                string_l("SpotLight_ShadowMap"), string_l("PointLight_GoboMap"),
                string_l("PointLight_ShadowMap"), string_l("DirectionalLight_GoboMap"),
                string_l("DirectionalLight_ShadowMap"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDynamicShadows::ESemanticId, string_l("ViewToGoboMap"),
                string_l("GoboMapTexture"), string_l("GoboMapRadialTransform"),
                string_l("ViewToShadowMap"), string_l("ShadowMapTexture"), string_l("ShadowColor"),
                string_l("ViewToLight"), string_l("ShadowMapProjParams"),
                string_l("ShadowDecayRange"), string_l("ShadowCascadeRanges"),
                string_l("ViewToCascadeShadowMap0"), string_l("ViewToCascadeShadowMap1"),
                string_l("ViewToCascadeShadowMap2"), string_l("ViewToCascadeShadowMap3"),
                string_l("ShadowMapTextureSizeParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDynamicShadows::EBindingFlag,
                string_l("IgnoreShadowMapTextureSizeParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureMutableTexture::EOption, string_l("No"), string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureMutableTexture::ESemanticId, string_l("Value"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTextureLayered::EOption, string_l("No"),
                string_l("Yes_BlendDisabled"), string_l("Yes_BlendEmbedded"),
                string_l("Yes_BlendExternal"), string_l("Yes_BlendSeparate"),
                string_l("Yes_BlendEmbedded_1TangentStream"),
                string_l("Yes_BlendExternal_1TangentStream"),
                string_l("Yes_BlendSeparate_1TangentStream"),
                string_l("Yes_BlendEmbedded_2TangentStream"),
                string_l("Yes_BlendExternal_2TangentStream"),
                string_l("Yes_BlendSeparate_2TangentStream"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTextureLayered::ESemanticId, string_l("Texture0"),
                string_l("Texture1"), string_l("BlendTexture"), string_l("TexCoordIndex0"),
                string_l("TexCoordIndex1"), string_l("BlendTexCoordIndex"),
                string_l("Texture0SizeParams"), string_l("Texture1SizeParams"),
                string_l("BlendTextureSizeParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureTextureLayered::EBindingFlag,
                string_l("AsMultiTexCoord"), string_l("IgnoreTexture0"), string_l("IgnoreTexture1"),
                string_l("IgnoreBlendTexture"), string_l("BindTexture0SizeParams"),
                string_l("BindTexture1SizeParams"), string_l("BindBlendTextureSizeParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureHeightfieldData::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureHeightfieldData::ESemanticId,
                string_l("HeightfieldData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureReflectionProbe::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureReflectionProbe::ESemanticId, string_l("BRDF"),
                string_l("Params"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureGlobalTransforms::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureGlobalTransforms::ESemanticId,
                string_l("GlobalTransforms"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDecalInstanceData::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDecalInstanceData::ESemanticId,
                string_l("DecalInstanceData"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureGlobalSystemValues::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureGlobalSystemValues::ESemanticId, string_l("Values"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureClusteredDynamicLights::EOption, string_l("No"),
                string_l("ExcludeShadowedLights_LightMaskTexture"),
                string_l("IncludeShadowedLights_LightMaskTexture"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureClusteredDynamicLights::ESemanticId,
                string_l("ClusterSizeParams"), string_l("ClusterDepthParams"),
                string_l("ClusterIndexParams"), string_l("ClusterLightMask"),
                string_l("ClusterShadowMapLightMask"), string_l("UnshadowedLights"),
                string_l("SpotShadowMapLights"), string_l("SpotShadowMapData"),
                string_l("SpotSharedShadowMapTexture?"), string_l("PointShadowMapLights"),
                string_l("PointShadowMapData"), string_l("PointSharedShadowMapTexture?"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSimpleShadowClipBounds::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSimpleShadowClipBounds::ESemanticId,
                string_l("PositionBounds"), string_l("TexCoordBounds"))
RSTL_ENUM_NAMES_4(NMaterialFeatures::CFeatureDirectionalDynamicLights::EOption, string_l("No"),
                  string_l("Yes"), string_l("Yes_1_Unshadowed"), string_l("Yes_1_ShadowMapped"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureDirectionalDynamicLights::ESemanticId,
                string_l("CountParams"), string_l("Lights"), string_l("ShadowMapLights"),
                string_l("ShadowMapData"), string_l("ShadowMapDitherTexture?"),
                string_l("ShadowMapDitherTextureSizeParams?"), string_l("SharedShadowMapTexture?"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureVolumetricFogDensityRegions::EOption,
                string_l("0Regions"), string_l("1Regions"), string_l("2Regions"),
                string_l("3Regions"), string_l("4Regions"), string_l("5Regions"),
                string_l("6Regions"), string_l("7Regions"), string_l("8Regions"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureVolumetricFogDensityRegions::EDataId, string_l("Params"),
                string_l("DensityMap0"), string_l("DensityMap1"), string_l("DensityMap2"),
                string_l("DensityMap3"), string_l("DensityMap4"), string_l("DensityMap5"),
                string_l("DensityMap6"), string_l("DensityMap7"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureVolumetricFogDensityRegions::ESemanticId,
                string_l("Params"), string_l("DensityMap0"), string_l("DensityMap1"),
                string_l("DensityMap2"), string_l("DensityMap3"), string_l("DensityMap4"),
                string_l("DensityMap5"), string_l("DensityMap6"), string_l("DensityMap7"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSimpleShadowProjectedReceiver::EOption, string_l("No"),
                string_l("Yes"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureSimpleShadowProjectedReceiver::ESemanticId,
                string_l("ShadowBoundsMin"), string_l("ShadowBoundsMax"),
                string_l("OpacityRangeParams"), string_l("OpacityAttenuationParams"),
                string_l("SizeScaleRangeParams"), string_l("SizeScaleAttenuationParams"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureViewportMulticastDepth::EOption, string_l("No"),
                string_l("Cascaded"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureViewportMulticastDepth::ESemanticId,
                string_l("CascadeCount"), string_l("CascadeViewportScale"),
                string_l("CascadeViewportTranslate"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureBakedLightingProbeTexture::EOption, string_l("No"),
                string_l("Yes"), string_l("Yes_AmbientOnly"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureBakedLightingProbeTexture::ESemanticId,
                string_l("ViewToTextureTransform"), string_l("ViewToProbeSpaceInverseTranspose"),
                string_l("Texture_Ambient"), string_l("Texture_MidpointRGB"),
                string_l("Texture_RangeRGB"), string_l("Texture_ExponentRGB"),
                string_l("Texture_GradientDirR"), string_l("Texture_GradientDirG"),
                string_l("Texture_GradientDirB"))
RSTL_ENUM_NAMES(NMaterialFeatures::CFeatureBakedLightingProbeTexture::EBindingFlag,
                string_l("IgnoreTransform"))
