#include "MetroidPrime/Materials/NMetroidMaterial.hpp"

#include "Kyoto/Materials/CFeatureDefinitionCache.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Materials/TFeatureDefinitionBase.hpp"
#include "MetroidPrime/Materials/NMaterialBlurFilter.hpp"
#include "MetroidPrime/Materials/NMaterialDamageTint.hpp"
#include "MetroidPrime/Materials/NMaterialEnvFX.hpp"
#include "MetroidPrime/Materials/NMaterialGuiMap.hpp"
#include "MetroidPrime/Materials/NMaterialHeatDistortion.hpp"
#include "MetroidPrime/Materials/NMaterialInterference.hpp"
#include "MetroidPrime/Materials/NMaterialLavaFlow.hpp"
#include "MetroidPrime/Materials/NMaterialPlayerDeath.hpp"
#include "MetroidPrime/Materials/NMaterialSpaceWarp.hpp"
#include "MetroidPrime/Materials/NMaterialUberPostMP1.hpp"
#include "MetroidPrime/Materials/NMaterialXRay.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/memory_array.hpp"

using NMaterialUtil::SFeatureDefinitionEntry;

template < typename T, int N >
static constexpr int count_of(const T (&)[N]) {
  return N;
}

// The space at the end of the last name is the game's.
static SMaterialTechniqueDefinition sTechniqueOverrides[] = {
    {rstl::string_l("ThermalHot"), rstl::string_l("h"), EMaterialTechnique(8)},
    {rstl::string_l("XRay"), rstl::string_l("r"), EMaterialTechnique(9)},
    {rstl::string_l("ParticleTechniqueModel_XRay"), rstl::string_l("a"), EMaterialTechnique(10)},
    {rstl::string_l("ParticleTechniqueSprite_XRay"), rstl::string_l("y"), EMaterialTechnique(11)},
    {rstl::string_l("ParticleTechniqueSwoosh_XRay "), rstl::string_l("b"), EMaterialTechnique(12)},
};

static SMaterialFunctionDesc sFunctionDescs[] = {
    NMaterialEnvFX::get_function_desc(),        NMaterialHeatDistortion::get_function_desc(),
    NMaterialSpaceWarp::get_function_desc(),    NMaterialDamageTint::get_function_desc(),
    NMaterialBlurFilter::get_function_desc(),   NMaterialLavaFlow::get_function_desc(),
    NMaterialGuiMap::get_function_desc(),       NMaterialInterference::get_function_desc(),
    NMaterialXRay::get_function_desc(),         NMaterialPlayerDeath::get_function_desc(),
    NMaterialUberPostMP1::get_function_desc(),
};

void NMetroidMaterial::AddRendererMPTMaterialTechniqueOverrides() {
  NMaterialTechnique::register_technique_overrides(
      rstl::memory_array< const SMaterialTechniqueDefinition >(sTechniqueOverrides, count_of(sTechniqueOverrides)));
}

void NMetroidMaterial::AddRendererMPTMaterialFunctionDescs(NGraphicsMaterial::TDescriptions& descriptions) {
  rstl::sort(sFunctionDescs, sFunctionDescs + count_of(sFunctionDescs), SMaterialFunctionDescCompareTypeId());
  descriptions.push_back(
      rstl::memory_array< const SMaterialFunctionDesc >(sFunctionDescs, count_of(sFunctionDescs)));
}

template < typename TFeature >
static inline SFeatureDefinitionEntry feature_entry() {
  return SFeatureDefinitionEntry(TFeature::TType::Get(), rstl::make_ncrc_ptr< TFeature >());
}

void NMetroidMaterial::AddRendererMPTFeatureDefinitions(rstl::vector< SFeatureDefinitionEntry >& entries) {
  using namespace NMaterialFeatures;
  const std::initializer_list< SFeatureDefinitionEntry > features = {
      feature_entry< TFeatureEnumOption< TFourCC< 'ENFM' >, NMaterialEnvFX::EMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'HETM' >, NMaterialHeatDistortion::EMode > >(),
      feature_entry< TFeatureEnumOption< TFourCC< 'GMSM' >, NMaterialGuiMap::EGuiMapShaderMode > >(),
  };
  entries.reserve(ulong(long(entries.size())) + features.size());
  entries.insert_into(entries.end(), features.size(), features.begin());
}
