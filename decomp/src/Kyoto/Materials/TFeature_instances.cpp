// The features that are only a number or a flag of the material. The game has them where the list of
// all features is put together, in this order.
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/TFeatureDefinitionBase.hpp"

namespace NMaterialFeatures {

template class TFeatureMaterialFlag< TFourCC< 'MFTR' >, kMF_MFTR >;
template class TFeatureMaterialFlag< TFourCC< 'MFMT' >, kMF_MFMT >;
template class TFeatureMaterialFlag< TFourCC< 'MFSR' >, kMF_MFSR >;
template class TFeatureMaterialFlag< TFourCC< 'MFSK' >, kMF_MFSK >;
template class TFeatureMaterialFlag< TFourCC< 'MFVC' >, kMF_MFVC >;
template class TFeatureMaterialFlag< TFourCC< 'MF1B' >, kMF_MF1B >;
template class TFeatureMaterialFlag< TFourCC< 'MF1E' >, kMF_MF1E >;
template class TFeatureMaterialFlag< TFourCC< 'MFAV' >, kMF_MFAV >;
template class TFeatureMaterialFlag< TFourCC< 'MFIN' >, kMF_MFIN >;
template class TFeatureMaterialFlag< TFourCC< 'MFCA' >, kMF_MFCA >;
template class TFeatureMaterialFlag< TFourCC< 'MFIM' >, kMF_MFIM >;
template class TFeatureMaterialFlag< TFourCC< 'MTSM' >, kMF_MTSM >;
template class TFeatureMaterialFlag< TFourCC< 'MFRL' >, kMF_MFRL >;
template class TFeatureMaterialFlag< TFourCC< 'MFAE' >, kMF_MFOE >;
template class TFeatureMaterialFlag< TFourCC< 'MFOT' >, kMF_MFOT >;
template class TFeatureMaterialFlag< TFourCC< 'MFCI' >, kMF_MFCI >;
template class TFeatureMaterialFlag< TFourCC< 'MFOI' >, kMF_MFOI >;
template class TFeatureMaterialFlag< TFourCC< 'MFVA' >, kMF_MFVA >;
template class TFeatureMaterialFlag< TFourCC< 'MFBP' >, kMF_MFBP >;
template class TFeatureMaterialFlag< TFourCC< 'MFBL' >, kMF_MFBL >;
template class TFeatureMaterialFlag< TFourCC< 'MFLB' >, kMF_MFLB >;
template class TFeatureMaterialFlag< TFourCC< 'MFC0' >, kMF_MFC0 >;
template class TFeatureMaterialFlag< TFourCC< 'MFC1' >, kMF_MFC1 >;
template class TFeatureMaterialFlag< TFourCC< 'MFC2' >, kMF_MFC2 >;
template class TFeatureMaterialFlag< TFourCC< 'MFC3' >, kMF_MFC3 >;
template class TFeatureMaterialFlag< TFourCC< 'MFC4' >, kMF_MFC4 >;
template class TFeatureEnumFlag< TFourCC< 'CLDF' >, NMaterialClusteredLightPrePass::EFeatureFlag,
    NMaterialClusteredLightPrePass::kFF_CLDF >;
template class TFeatureEnumFlag< TFourCC< 'CIDF' >, NMaterialClusteredLightPrePass::EFeatureFlag,
    NMaterialClusteredLightPrePass::kFF_CIDF >;
template class TFeatureEnumOption< TFourCC< 'DVSM' >, NMaterialDataView::EDataViewShaderMode >;
template class TFeatureEnumOption< TFourCC< 'DVTM' >, NMaterialDataView::EDataViewTextureViewMode >;
template class TFeatureEnumOption< TFourCC< 'SCSM' >, NMaterialSimpleColor::ESimpleColorShaderMode
    >;
template class TFeatureEnumOption< TFourCC< 'STSM' >,
    NMaterialSimpleTexture::ESimpleTextureShaderMode >;
template class TFeatureEnumOption< TFourCC< 'SDSM' >, NMaterialSimpleDepth::ESimpleDepthShaderMode
    >;
template class TFeatureEnumOption< TFourCC< 'FPSM' >, NMaterialFogParams::EFogParamsShaderMode >;
template class TFeatureEnumOption< TFourCC< 'SSSM' >, NMaterialSimpleShadow::ESimpleShadowShaderMode
    >;
template class TFeatureEnumOption< TFourCC< 'SRSM' >,
    NMaterialSimpleShadowReceiver::ESimpleShadowReceiverShaderMode >;
template class TFeatureEnumOption< TFourCC< 'PLSM' >,
    NMaterialProbeLighting::EProbeLightingShaderMode >;
template class TFeatureEnumOption< TFourCC< 'CRSM' >, NMaterialClearRect::EClearRectShaderMode >;
template class TFeatureEnumOption< TFourCC< 'FXSM' >, NMaterialFXAA::EFXAAShaderMode >;
template class TFeatureEnumOption< TFourCC< 'BMSM' >, NMaterialBloom::EBloomShaderMode >;
template class TFeatureEnumFlag< TFourCC< 'TFDV' >, NMaterialTonemap::EFeatureFlag,
    NMaterialTonemap::kFF_TFDV >;
template class TFeatureEnumOption< TFourCC< 'AOSM' >, NMaterialSSAO::ESSAOShaderMode >;
template class TFeatureEnumOption< TFourCC< 'LSSM' >, NMaterialLumaStats::ELumaStatsShaderMode >;
template class TFeatureEnumOption< TFourCC< 'BRSM' >, NMaterialBlur::EBlurShaderMode >;
template class TFeatureEnumOption< TFourCC< 'CTSM' >, NMaterialComputeTest::EComputeTestShaderMode
    >;
template class TFeatureEnumOption< TFourCC< 'SOTM' >,
    NMaterialStreamOutTest::EStreamOutTestShaderMode >;
template class TFeatureEnumFlag< TFourCC< 'FFTX' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FFTX >;
template class TFeatureEnumFlag< TFourCC< 'FHOL' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FHOL >;
template class TFeatureEnumFlag< TFourCC< 'FHIG' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FHIG >;
template class TFeatureEnumFlag< TFourCC< 'FMUL' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FMUL >;
template class TFeatureEnumFlag< TFourCC< 'FDEP' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FDEP >;
template class TFeatureEnumFlag< TFourCC< 'FSDF' >, NMaterialFont::EFeatureFlag,
    NMaterialFont::kFF_FSDF >;
template class TFeatureEnumFlag< TFourCC< 'PFNM' >, NMaterialParticle::EFeatureFlag,
    NMaterialParticle::kFF_PFNM >;
template class TFeatureEnumFlag< TFourCC< 'PROT' >, NMaterialParticle::EFeatureFlag,
    NMaterialParticle::kFF_PROT >;
template class TFeatureEnumFlag< TFourCC< 'AERO' >, NMaterialParticle::EFeatureFlag,
    NMaterialParticle::kFF_AERO >;
template class TFeatureEnumFlag< TFourCC< 'TFIM' >, NMaterialTerrain::EFeatureFlag,
    NMaterialTerrain::kFF_TFIM >;
template class TFeatureEnumFlag< TFourCC< 'TFSP' >, NMaterialTerrain::EFeatureFlag,
    NMaterialTerrain::kFF_TFSP >;
template class TFeatureEnumFlag< TFourCC< 'WBOT' >, NMaterialWater::EFeatureFlag,
    NMaterialWater::kFF_WBOT >;
template class TFeatureEnumFlag< TFourCC< 'WLIT' >, NMaterialWater::EFeatureFlag,
    NMaterialWater::kFF_WLIT >;
template class TFeatureEnumFlag< TFourCC< 'WBPT' >, NMaterialWater::EFeatureFlag,
    NMaterialWater::kFF_WBPT >;
template class TFeatureEnumOption< TFourCC< 'DMOD' >, NMaterialDeferredDecalGBuffer::EMode >;
template class TFeatureEnumOption< TFourCC< 'LSHM' >, NMaterialLightShafts::EMode >;
template class TFeatureEnumOption< TFourCC< 'RPSM' >,
    NMaterialReflectionProbe::EReflectionProbeShaderMode >;
template class TFeatureEnumOption< TFourCC< 'SLSM' >, NMaterialSpriteList::ESpriteListShaderMode >;
template class TFeatureEnumOption< TFourCC< 'MSSM' >, NMaterialMorphSprite::EMorphSpriteShaderMode
    >;
template class TFeatureEnumOption< TFourCC< 'VFSM' >, NMaterialVolumetricFog::EShaderMode >;
template class TFeatureEnumOption< TFourCC< 'PTSM' >,
    NMaterialBakedLightingProbeTexture::EBakedLightingProbeTextureShaderMode >;
template class TFeatureEnumOption< TFourCC< 'WSDM' >,
    NMaterialWaterSurfaceDynamics::EWaterSurfaceDynamicsMode >;
template class TFeatureEnumOption< TFourCC< 'PMOD' >, NMaterialParticle::EParticleOrientation >;
template class TFeatureEnumOption< TFourCC< 'LUSM' >, NMaterialLumaUpdate::ELumaUpdateShaderMode >;
template class TFeatureEnumOption< TFourCC< 'SODG' >,
    NMaterialDecalGeometryStreamOut::EDecalGeometryStreamOutMode >;
template class TFeatureEnumOption< TFourCC< 'SDMD' >, NMaterialShadowDecalRender::EMode >;
template class TFeatureEnumOption< TFourCC< 'CIMO' >,
    NMaterialTerrainClutterInstances::EClutterInstanceMode >;
template class TFeatureEnumOption< TFourCC< 'CACM' >,
    NMaterialColorAccessibility::EColorAccessibilityMode >;
template class TFeatureEnumOption< TFourCC< 'ENFM' >, NMaterialEnvFX::EMode >;
template class TFeatureEnumOption< TFourCC< 'HETM' >, NMaterialHeatDistortion::EMode >;
template class TFeatureEnumOption< TFourCC< 'GMSM' >, NMaterialGuiMap::EGuiMapShaderMode >;

} // namespace NMaterialFeatures
