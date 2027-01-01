// The blocks that hold the features of TFeature_instances.cpp in the list of all features.
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/TFeatureDefinitionBase.hpp"
#include "rstl/rc_ptr.hpp"

namespace rstl {
namespace rc_ptr_private {
using namespace NMaterialFeatures;

template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFTR' >, kMF_MFTR > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFMT' >, kMF_MFMT > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFSR' >, kMF_MFSR > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFSK' >, kMF_MFSK > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFVC' >, kMF_MFVC > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MF1B' >, kMF_MF1B > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MF1E' >, kMF_MF1E > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFAV' >, kMF_MFAV > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFIN' >, kMF_MFIN > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFCA' >, kMF_MFCA > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFIM' >, kMF_MFIM > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MTSM' >, kMF_MTSM > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFRL' >, kMF_MFRL > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFAE' >, kMF_MFOE > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFOT' >, kMF_MFOT > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFCI' >, kMF_MFCI > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFOI' >, kMF_MFOI > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFVA' >, kMF_MFVA > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFBP' >, kMF_MFBP > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFBL' >, kMF_MFBL > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFLB' >, kMF_MFLB > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFC0' >, kMF_MFC0 > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFC1' >, kMF_MFC1 > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFC2' >, kMF_MFC2 > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFC3' >, kMF_MFC3 > >;
template class rc_ptr_emplace_control_block< TFeatureMaterialFlag< TFourCC< 'MFC4' >, kMF_MFC4 > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'CLDF' >,
    NMaterialClusteredLightPrePass::EFeatureFlag, NMaterialClusteredLightPrePass::kFF_CLDF > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'CIDF' >,
    NMaterialClusteredLightPrePass::EFeatureFlag, NMaterialClusteredLightPrePass::kFF_CIDF > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'DVSM' >,
    NMaterialDataView::EDataViewShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'DVTM' >,
    NMaterialDataView::EDataViewTextureViewMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SCSM' >,
    NMaterialSimpleColor::ESimpleColorShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'STSM' >,
    NMaterialSimpleTexture::ESimpleTextureShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SDSM' >,
    NMaterialSimpleDepth::ESimpleDepthShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'FPSM' >,
    NMaterialFogParams::EFogParamsShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SSSM' >,
    NMaterialSimpleShadow::ESimpleShadowShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SRSM' >,
    NMaterialSimpleShadowReceiver::ESimpleShadowReceiverShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'PLSM' >,
    NMaterialProbeLighting::EProbeLightingShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'CRSM' >,
    NMaterialClearRect::EClearRectShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'FXSM' >,
    NMaterialFXAA::EFXAAShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'BMSM' >,
    NMaterialBloom::EBloomShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'TFDV' >,
    NMaterialTonemap::EFeatureFlag, NMaterialTonemap::kFF_TFDV > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'AOSM' >,
    NMaterialSSAO::ESSAOShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'LSSM' >,
    NMaterialLumaStats::ELumaStatsShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'BRSM' >,
    NMaterialBlur::EBlurShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'CTSM' >,
    NMaterialComputeTest::EComputeTestShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SOTM' >,
    NMaterialStreamOutTest::EStreamOutTestShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FFTX' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FFTX > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FHOL' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FHOL > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FHIG' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FHIG > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FMUL' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FMUL > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FDEP' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FDEP > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'FSDF' >,
    NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FSDF > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'PFNM' >,
    NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_PFNM > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'PROT' >,
    NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_PROT > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'AERO' >,
    NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_AERO > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'TFIM' >,
    NMaterialTerrain::EFeatureFlag, NMaterialTerrain::kFF_TFIM > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'TFSP' >,
    NMaterialTerrain::EFeatureFlag, NMaterialTerrain::kFF_TFSP > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'WBOT' >,
    NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WBOT > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'WLIT' >,
    NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WLIT > >;
template class rc_ptr_emplace_control_block< TFeatureEnumFlag< TFourCC< 'WBPT' >,
    NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WBPT > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'DMOD' >,
    NMaterialDeferredDecalGBuffer::EMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'LSHM' >,
    NMaterialLightShafts::EMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'RPSM' >,
    NMaterialReflectionProbe::EReflectionProbeShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SLSM' >,
    NMaterialSpriteList::ESpriteListShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'MSSM' >,
    NMaterialMorphSprite::EMorphSpriteShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'VFSM' >,
    NMaterialVolumetricFog::EShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'PTSM' >,
    NMaterialBakedLightingProbeTexture::EBakedLightingProbeTextureShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'WSDM' >,
    NMaterialWaterSurfaceDynamics::EWaterSurfaceDynamicsMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'PMOD' >,
    NMaterialParticle::EParticleOrientation > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'LUSM' >,
    NMaterialLumaUpdate::ELumaUpdateShaderMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SODG' >,
    NMaterialDecalGeometryStreamOut::EDecalGeometryStreamOutMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'SDMD' >,
    NMaterialShadowDecalRender::EMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'CIMO' >,
    NMaterialTerrainClutterInstances::EClutterInstanceMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'CACM' >,
    NMaterialColorAccessibility::EColorAccessibilityMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'ENFM' >,
    NMaterialEnvFX::EMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'HETM' >,
    NMaterialHeatDistortion::EMode > >;
template class rc_ptr_emplace_control_block< TFeatureEnumOption< TFourCC< 'GMSM' >,
    NMaterialGuiMap::EGuiMapShaderMode > >;

} // namespace rc_ptr_private
} // namespace rstl
