#include "Kyoto/Materials/CFeatureDefinitionCache.hpp"

#include "Kyoto/Materials/MaterialFeatures.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/TFeatureDefinitionBase.hpp"
#include "rstl/algorithm.hpp"

namespace NMaterialUtil {

CFeatureDefinitionCache* CFeatureDefinitionCache::spInstance = nullptr;
const rstl::rc_ptr< IFeatureDefinition > CFeatureDefinitionCache::sNullFeatureDefinitionPtr;

static TEnumerateFeatureDefinitionEntriesFunc sEnumerateFeatureDefinitionEntriesCallback =
    CFeatureDefinitionCache::DefaultAddRendererFeatureDefinitions;

SFeatureDefinitionEntry::SFeatureDefinitionEntry() : mType(0) {}

SFeatureDefinitionEntry::SFeatureDefinitionEntry(const CFourCC& type,
                                                 rstl::rc_ptr< IFeatureDefinition >&& definition)
: mType(type), mDefinition(rstl::move(definition)) {}

bool CFeatureDefinitionCache::SFeatureDefinitionEntryEqual4CC::operator()(
    const SFeatureDefinitionEntry& a, const SFeatureDefinitionEntry& b) const {
  return a.mType == b.mType;
}

bool CFeatureDefinitionCache::SFeatureDefinitionEntrySort::operator()(
    const CFourCC& a, const SFeatureDefinitionEntry& b) const {
  return a.GetValue() < b.mType.GetValue();
}

bool CFeatureDefinitionCache::SFeatureDefinitionEntrySort::operator()(
    const SFeatureDefinitionEntry& a, const CFourCC& b) const {
  return a.mType.GetValue() < b.GetValue();
}

bool CFeatureDefinitionCache::SFeatureDefinitionEntrySort::operator()(
    const SFeatureDefinitionEntry& a, const SFeatureDefinitionEntry& b) const {
  return a.mType.GetValue() < b.mType.GetValue();
}

template < typename TFeature >
static inline SFeatureDefinitionEntry feature_entry() {
  return SFeatureDefinitionEntry(TFeature::TType::Get(), rstl::make_ncrc_ptr< TFeature >());
}

void CFeatureDefinitionCache::DefaultAddRendererFeatureDefinitions(
    rstl::vector< SFeatureDefinitionEntry >& entries) {
  using namespace NMaterialFeatures;
  const std::initializer_list< SFeatureDefinitionEntry > features = {
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFTR' >, kMF_MFTR > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFMT' >, kMF_MFMT > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFSR' >, kMF_MFSR > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFSK' >, kMF_MFSK > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFVC' >, kMF_MFVC > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MF1B' >, kMF_MF1B > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MF1E' >, kMF_MF1E > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFAV' >, kMF_MFAV > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFIN' >, kMF_MFIN > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFCA' >, kMF_MFCA > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFIM' >, kMF_MFIM > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MTSM' >, kMF_MTSM > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFRL' >, kMF_MFRL > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFAE' >, kMF_MFOE > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFOT' >, kMF_MFOT > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFCI' >, kMF_MFCI > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFOI' >, kMF_MFOI > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFVA' >, kMF_MFVA > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFBP' >, kMF_MFBP > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFBL' >, kMF_MFBL > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFLB' >, kMF_MFLB > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFC0' >, kMF_MFC0 > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFC1' >, kMF_MFC1 > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFC2' >, kMF_MFC2 > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFC3' >, kMF_MFC3 > >(),
      feature_entry< TFeatureMaterialFlag< TFourCC< 'MFC4' >, kMF_MFC4 > >(),
      feature_entry< CFeatureAmbientSource >(),
      feature_entry< CFeatureBakedLightingProbeTexture >(),
      feature_entry< CFeatureBakedLightingProbeBuffer >(),
      feature_entry< CFeatureCausticLight >(),
      feature_entry< CFeatureClusteredCull >(),
      feature_entry< CFeatureClusteredDynamicLights >(),
      feature_entry< CFeatureDecalInstanceData >(),
      feature_entry< CFeatureDepthFX >(),
      feature_entry< CFeatureDirectionalDynamicLights >(),
      feature_entry< CFeatureDynamicLights >(),
      feature_entry< CFeatureDynamicShadows >(),
      feature_entry< CFeatureFloat1 >(),
      feature_entry< CFeatureFloat4 >(),
      feature_entry< CFeatureFloat4x4 >(),
      feature_entry< CFeatureFogShape >(),
      feature_entry< CFeatureFogVolume >(),
      feature_entry< CFeatureGlobalTransforms >(),
      feature_entry< CFeatureHasData >(),
      feature_entry< CFeatureHeightfieldData >(),
      feature_entry< CFeatureId32 >(),
      feature_entry< CFeatureInt1 >(),
      feature_entry< CFeatureInt4 >(),
      feature_entry< CFeatureMutableTexture >(),
      feature_entry< CFeatureOverflowLight >(),
      feature_entry< CFeaturePOD >(),
      feature_entry< CFeatureGlobalSystemValues >(),
      feature_entry< CFeatureReflectionProbe >(),
      feature_entry< CFeatureSimpleShadowClipBounds >(),
      feature_entry< CFeatureSimpleShadowProjectedReceiver >(),
      feature_entry< CFeatureSkinAnim >(),
      feature_entry< CFeatureStorageBuffer >(),
      feature_entry< CFeatureTerrainData >(),
      feature_entry< CFeatureTexCoordAnim >(),
      feature_entry< CFeatureTexture >(),
      feature_entry< CFeatureTextureLayered >(),
      feature_entry< CFeatureViewportMulticastDepth >(),
      feature_entry< CFeatureWindAnim >(),
      feature_entry< CFeatureVolumetricFog >(),
      feature_entry< CFeatureVolumetricFogDensityRegions >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'CLDF' >,
                     NMaterialClusteredLightPrePass::EFeatureFlag, NMaterialClusteredLightPrePass::kFF_CLDF > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'CIDF' >,
                     NMaterialClusteredLightPrePass::EFeatureFlag, NMaterialClusteredLightPrePass::kFF_CIDF > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'DVSM' >,
                     NMaterialDataView::EDataViewShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'DVTM' >,
                     NMaterialDataView::EDataViewTextureViewMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SCSM' >,
                     NMaterialSimpleColor::ESimpleColorShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'STSM' >,
                     NMaterialSimpleTexture::ESimpleTextureShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SDSM' >,
                     NMaterialSimpleDepth::ESimpleDepthShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'FPSM' >,
                     NMaterialFogParams::EFogParamsShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SSSM' >,
                     NMaterialSimpleShadow::ESimpleShadowShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SRSM' >,
                     NMaterialSimpleShadowReceiver::ESimpleShadowReceiverShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'PLSM' >,
                     NMaterialProbeLighting::EProbeLightingShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'CRSM' >,
                     NMaterialClearRect::EClearRectShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'FXSM' >, NMaterialFXAA::EFXAAShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'BMSM' >, NMaterialBloom::EBloomShaderMode > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'TFDV' >,
                     NMaterialTonemap::EFeatureFlag, NMaterialTonemap::kFF_TFDV > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'AOSM' >, NMaterialSSAO::ESSAOShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'LSSM' >,
                     NMaterialLumaStats::ELumaStatsShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'BRSM' >, NMaterialBlur::EBlurShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'CTSM' >,
                     NMaterialComputeTest::EComputeTestShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SOTM' >,
                     NMaterialStreamOutTest::EStreamOutTestShaderMode > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FFTX' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FFTX > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FHOL' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FHOL > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FHIG' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FHIG > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FMUL' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FMUL > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FDEP' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FDEP > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'FSDF' >,
                     NMaterialFont::EFeatureFlag, NMaterialFont::kFF_FSDF > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'PFNM' >,
                     NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_PFNM > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'PROT' >,
                     NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_PROT > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'AERO' >,
                     NMaterialParticle::EFeatureFlag, NMaterialParticle::kFF_AERO > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'TFIM' >,
                     NMaterialTerrain::EFeatureFlag, NMaterialTerrain::kFF_TFIM > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'TFSP' >,
                     NMaterialTerrain::EFeatureFlag, NMaterialTerrain::kFF_TFSP > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'WBOT' >,
                     NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WBOT > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'WLIT' >,
                     NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WLIT > >(),
      feature_entry< TFeatureEnumFlag< TFourCC< 'WBPT' >,
                     NMaterialWater::EFeatureFlag, NMaterialWater::kFF_WBPT > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'DMOD' >,
                     NMaterialDeferredDecalGBuffer::EMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'LSHM' >, NMaterialLightShafts::EMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'RPSM' >,
                     NMaterialReflectionProbe::EReflectionProbeShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SLSM' >,
                     NMaterialSpriteList::ESpriteListShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'MSSM' >,
                     NMaterialMorphSprite::EMorphSpriteShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'VFSM' >,
                     NMaterialVolumetricFog::EShaderMode > >(),
      feature_entry< CFeatureBakedLightingProbeTextureShaderMode >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'WSDM' >,
                     NMaterialWaterSurfaceDynamics::EWaterSurfaceDynamicsMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'PMOD' >,
                     NMaterialParticle::EParticleOrientation > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'LUSM' >,
                     NMaterialLumaUpdate::ELumaUpdateShaderMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SODG' >,
                     NMaterialDecalGeometryStreamOut::EDecalGeometryStreamOutMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'SDMD' >, NMaterialShadowDecalRender::EMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'CIMO' >,
                     NMaterialTerrainClutterInstances::EClutterInstanceMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'CACM' >,
                     NMaterialColorAccessibility::EColorAccessibilityMode > >()};
  entries.reserve(ulong(entries.size()) + features.size());
  entries.insert_into(entries.end(), features.size(), features.begin());
}

CFeatureDefinitionCache::CFeatureDefinitionCache() {
  const TEnumerateFeatureDefinitionEntriesFunc func =
      get_enumerate_feature_definition_entries_callback();
  if (func != nullptr) {
    func(mEntries);
    rstl::sort(mEntries.begin(), mEntries.end(), SFeatureDefinitionEntrySort());
  }
  if (spInstance == nullptr) {
    spInstance = this;
  }
}

CFeatureDefinitionCache::~CFeatureDefinitionCache() {
  if (spInstance == this) {
    spInstance = nullptr;
  }
}

const rstl::rc_ptr< IFeatureDefinition >&
CFeatureDefinitionCache::GetFeatureDefinitionPtr(const CFourCC& type) const {
  const auto last = mEntries.end();
  const auto it = rstl::binary_find(mEntries.begin(), last, type, SFeatureDefinitionEntrySort());
  return it == last ? sNullFeatureDefinitionPtr : it->mDefinition;
}

const CFeatureDefinitionCache* CFeatureDefinitionCache::Instance() { return spInstance; }

const CFeatureDefinitionCache& CFeatureDefinitionCache::GetInstance() { return *spInstance; }

NMaterialUtil::TEnumerateFeatureDefinitionEntriesFunc
get_enumerate_feature_definition_entries_callback() {
  return sEnumerateFeatureDefinitionEntriesCallback;
}

void set_enumerate_feature_definition_entries_callback(
    TEnumerateFeatureDefinitionEntriesFunc func) {
  sEnumerateFeatureDefinitionEntriesCallback = func;
}

} // namespace NMaterialUtil
