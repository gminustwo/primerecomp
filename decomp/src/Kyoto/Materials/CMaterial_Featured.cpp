#include "Kyoto/Materials/CMaterial_Featured.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CShaderCore.hpp"
#include "Kyoto/Graphics/IShaderSharedBufferCache.hpp"
#include "Kyoto/Graphics/SBuildShaderParams.hpp"
#include "Kyoto/Materials/CMaterialSharedBufferCache.hpp"
#include "Kyoto/Materials/IMaterialShaderVisitor.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

using NMaterialFormat::CMaterialIdentifierRuntime;
using NMaterialUtil::CFeatureSet;
using NMaterialUtil::CPermutation;
using NMaterialUtil::TFeatureOptionValues;

static const int kAdditionalDataVersion = 1;

CMaterial_Featured::SShaderData::SShaderData() : mReferences(0), mUsed(false) {}

CMaterial_Featured::SShaderData::SShaderData(const rstl::ncrc_ptr< CShader_Featured >& shader)
: mShader(shader), mReferences(0), mUsed(false) {}

CMaterial_Featured::SOverrideState::SOverrideState(CInputStream& in) : mCondition(in), mState(in) {}

CMaterial_Featured::SOverrideState::SOverrideState(SOverrideState&& other) = default;

CMaterial_Featured::SOverrideState&
CMaterial_Featured::SOverrideState::operator=(SOverrideState&& other) = default;

CMaterial_Featured::STechniqueDataEntry::STechniqueDataEntry() {}

CMaterial_Featured::CMaterial_Featured(const NMaterialArchive::SMaterialImportDesc& desc, const CGuid& type,
                                       EPermutationLifetime lifetime)
: CMaterial(type), mLifetime(lifetime), mHasTechniques(false) {
  if (desc.mVersion == kAdditionalDataVersion) {
    CMemoryInStream in(desc.mAdditionalData.data(), desc.mAdditionalData.size());
    LoadAdditionalDataFromStream(in);
  }
}

void CMaterial_Featured::LoadAdditionalDataFromStream(CInputStream& in) {
  mTechniques.clear();
  mTechniques.resize(kMT_Max);
  for (int i = 0; i < kMT_Max; ++i) {
    STechniqueDataEntry& entry = mTechniques[i];
    if (in.ReadBool()) {
      entry.mFeatures = rstl::make_ncrc_ptr< CFeatureSet >(in);
    } else {
      entry.mFeatures = rstl::ncrc_ptr< CFeatureSet >();
    }
    if (entry.mFeatures.get() != nullptr) {
      entry.mState = CGraphicsState(in);
      entry.mOverrideStates = rstl::vector< SOverrideState >(in);
    }
  }
}

CMaterial_Featured::~CMaterial_Featured() {}

bool CMaterial_Featured::BuildFromArchive(NMaterialArchive::SMaterialImportDesc& desc,
                                          const NMaterialArchive::SShaderImportRange& range) {
  return BuildFromArchive_AnyThread(desc, range) && BuildFromArchive_GraphicsThread(desc, range);
}

bool CMaterial_Featured::BuildFromArchive_AnyThread(NMaterialArchive::SMaterialImportDesc& desc,
                                                    const NMaterialArchive::SShaderImportRange& range) const {
  if (desc.mVersion != kAdditionalDataVersion) {
    return false;
  }
  desc.mBuilt.resize(desc.mShaders.size(), rstl::ncrc_ptr< CShader >());

  for (long i = range.mFirst; i < range.mEnd; ++i) {
    const NMaterialArchive::SShaderImportDesc& shader = desc.mShaders[i];
    const STechniqueDataEntry& entry = mTechniques[shader.mIdentifier.GetTechnique()];
    const CPermutation& permutation = shader.mIdentifier.GetPermutation();
    const CGraphicsState state = BuildGraphicsOverrideState(*entry.mFeatures, permutation, entry.mOverrideStates);
    rstl::ncrc_ptr< CShader_Featured > built =
        rstl::make_ncrc_ptr< CShader_Featured >(entry.mFeatures.get(), permutation, state);
    built->SetShaderHash(shader.mHash);
    desc.mBuilt[i] = rstl::ncrc_ptr< CShader >(rstl::move(built));
  }

  const rstl::ncrc_ptr< IShaderSharedBufferCache > noSharedBuffers;
  for (long i = range.mFirst; i < range.mEnd; ++i) {
    const rstl::ncrc_ptr< CShader > shader = desc.mBuilt[i];
    SBuildShaderParams params = NMaterialArchive::BuildShaderParams(desc.mMaterialId, desc.mShaders[i], noSharedBuffers);
    if (!shader->ShaderCore()->BuildShader_AnyThread(*shader, params)) {
      return false;
    }
  }
  return true;
}

CGraphicsState
CMaterial_Featured::BuildGraphicsOverrideState(const CFeatureSet& features, const CPermutation& permutation,
                                               const rstl::vector< SOverrideState >& overrideStates) {
  CGraphicsState state;
  if (!overrideStates.empty()) {
    TFeatureOptionValues values;
    NMaterialUtil::accumulate_feature_set_option_values(values, features, permutation);
    for (const SOverrideState& overrideState : overrideStates) {
      if (!overrideState.mCondition.IsValid() ||
          overrideState.mCondition.Evaluate(
              NBoolExpressionEvaluator::CRefBitSetIdentifierValues< TFeatureOptionValues >(values))) {
        state.Merge(overrideState.mState);
      }
    }
  }
  return state;
}

bool CMaterial_Featured::BuildFromArchive_GraphicsThread(NMaterialArchive::SMaterialImportDesc& desc,
                                                         const NMaterialArchive::SShaderImportRange& range) {
  CGraphicsDevice& device = CGraphicsServerDevice::DefaultDevice();
  for (long i = range.mFirst; i < range.mEnd; ++i) {
    const NMaterialArchive::SShaderImportDesc& shader = desc.mShaders[i];
    SShaderData& data = mTechniques[shader.mIdentifier.GetTechnique()].mShaders[shader.mIdentifier.GetPermutation()];
    if (NMaterialArchive::ShouldRebuildShader(data.mShader.get(), shader)) {
      {
        SBuildShaderParams params = NMaterialArchive::BuildShaderParams(
            desc.mMaterialId, shader,
            reinterpret_cast< const rstl::ncrc_ptr< IShaderSharedBufferCache >& >(mSharedBufferCache));
        if (!desc.mBuilt[i]->ShaderCore()->BuildShader_GraphicsThread(device, *desc.mBuilt[i], params)) {
          return false;
        }
      }
      // BuildFromArchive_AnyThread made it.
      data.mShader = rstl::ncrc_ptr< CShader_Featured >(
          rstl::move(reinterpret_cast< rstl::ncrc_ptr< CShader_Featured >& >(desc.mBuilt[i])));
    }
    ++data.mReferences;
  }

  if (range.mEnd == desc.mShaders.size()) {
    mHasTechniques = false;
    for (int i = 0; i < kMT_Max; ++i) {
      if (i != 0) {
        mHasTechniques |= mTechniques[i].mShaders.size() != 0;
      }
    }
  }
  return true;
}

const CShader* CMaterial_Featured::FindMatchingShader(const CMaterialParams& params, const SMaterialDrawInfo& info,
                                                      const CMaterialIdentifierRuntime* identifier) const {
  const EMaterialTechnique technique = SelectTechnique(info.mTechnique);
  const STechniqueDataEntry& entry = mTechniques[technique];
  if (entry.mFeatures.get() == nullptr) {
    return nullptr;
  }
  CPermutation permutation;
  if (identifier != nullptr) {
    const rstl::optional_object< NMaterialUtil::CDynamicRuntimeId > id = entry.mFeatures->SelectDynamicRuntimeId(
        params.GetInstance(), identifier->GetImplicitStaticFeatureMask(technique));
    if (!id.valid()) {
      return nullptr;
    }
    permutation = identifier->FindShaderId(technique, *id).GetPermutation();
  } else {
    const rstl::optional_object< CPermutation > selected = entry.mFeatures->SelectPermutation(params.GetInstance());
    if (!selected.valid()) {
      return nullptr;
    }
    permutation = *selected;
  }
  const TShaders::const_iterator it = entry.mShaders.find(permutation);
  return it != entry.mShaders.end() ? it->second.mShader.get() : nullptr;
}

bool CMaterial_Featured::ApplyMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                                       SMaterialDrawInfo& info) const {
  const EMaterialTechnique technique = SelectTechnique(info.mTechnique);
  const CFeatureSet* features = mTechniques[technique].mFeatures.get();
  if (features == nullptr) {
    return false;
  }
  const rstl::optional_object< CPermutation > permutation = features->SelectPermutation(params.GetInstance());
  if (!permutation.valid()) {
    return false;
  }
  return ApplyShaderPermutation(context, params, CShaderIdentifier(technique, *permutation), info);
}

bool CMaterial_Featured::ApplyShaderPermutation(CGraphicsDeviceContext& context, const CMaterialParams& params,
                                                const CShaderIdentifier& identifier, SMaterialDrawInfo& info) const {
  const STechniqueDataEntry& entry = mTechniques[identifier.GetTechnique()];
  const TShaders::const_iterator it = entry.mShaders.find(identifier.GetPermutation());
  if (it == entry.mShaders.end()) {
    return false;
  }
  it->second.mUsed = true;
  CShader_Featured& shader = *it->second.mShader;
  const CGraphicsState& shaderState = shader.GetOverrideState();
  if (!shaderState.SetsNothing() || !entry.mState.SetsNothing()) {
    info.mPreviousState = context.GetBoundState();
    const bool isStateBound = !context.GetBoundState().SetsNothing();
    CGraphicsState state;
    if (!entry.mState.SetsNothing()) {
      state.Merge(entry.mState);
    }
    if (isStateBound) {
      state.Merge(context.GetBoundState());
    }
    if (!shaderState.SetsNothing()) {
      state.Merge(shaderState);
    }
    context.BindExplicitState(state);
  }
  return ApplyShader(context, identifier, shader, params);
}

bool CMaterial_Featured::ApplyIdentifiedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                                                 const CMaterialIdentifierRuntime& identifier,
                                                 SMaterialDrawInfo& info) const {
  const EMaterialTechnique technique = SelectTechnique(info.mTechnique);
  const CFeatureSet* features = mTechniques[technique].mFeatures.get();
  if (features == nullptr) {
    return false;
  }
  const rstl::optional_object< NMaterialUtil::CDynamicRuntimeId > id =
      features->SelectDynamicRuntimeId(params.GetInstance(), identifier.GetImplicitStaticFeatureMask(technique));
  if (!id.valid()) {
    return false;
  }
  return ApplyShaderPermutation(context, params, identifier.FindShaderId(technique, *id), info);
}

bool CMaterial_Featured::BuildIdentifierFromLoadedMaterial(NMaterialFormat::SMaterialIdentifier& identifier) const {
  identifier.mShaders.clear();
  identifier.mMaterialId = GetType();
  const CShaderRuntimePermId noRuntimeId(EMaterialTechnique(0), NMaterialUtil::CDynamicRuntimeId());
  identifier.mShaders.reserve(CalculateShaderCount());
  for (int i = 0; i < kMT_Max; ++i) {
    const TShaders& shaders = mTechniques[i].mShaders;
    for (TShaders::const_iterator it = shaders.begin(); it != shaders.end(); ++it) {
      if (it->second.mUsed) {
        identifier.mShaders.push_back(NMaterialFormat::CMaterialIdentifierShaderEntry(
            CShaderIdentifier(EMaterialTechnique(i), it->first), noRuntimeId));
      }
    }
  }
  return true;
}

uint CMaterial_Featured::CalculateShaderCount() const {
  uint count = 0;
  for (const STechniqueDataEntry& entry : mTechniques) {
    count += entry.mShaders.size();
  }
  return count;
}

namespace {

struct SPermutationPlace {
  uint mTechnique;
  uint mIndex;
};

// Where the permutation with this number is when those of all techniques are counted. Behind the last one it starts
// again.
inline SPermutationPlace find_place(const CMaterialIdentifierRuntime& identifier, uint index) {
  for (uint i = 0; i < kMT_Max; ++i) {
    const uint count = identifier.GetUniquePermutationCount(EMaterialTechnique(i));
    if (index < count) {
      return {i, index};
    }
    index -= count;
  }
  return {0, 0};
}

} // namespace

int CMaterial_Featured::AlterPermutationReferenceCounts(const CMaterialIdentifierRuntime& identifier, int change,
                                                        uint* counts,
                                                        const rstl::optional_object< float, true >& lifetime) {
  if (mLifetime != kPL_WhileUsed) {
    return true;
  }
  const long start = CStopwatch::Now();
  SPermutationPlace place = {0, 0};
  if (counts != nullptr) {
    place = find_place(identifier, *counts);
  }
  uint done = 0;
  for (uint i = place.mTechnique; i < kMT_Max; ++i) {
    const CMaterialIdentifierRuntime::SPermutationRange range =
        identifier.GetUniquePermutationRange(EMaterialTechnique(i));
    TShaders& shaders = mTechniques[i].mShaders;
    for (uint k = place.mIndex + range.mFirst; k < range.mEnd; ++k) {
      if (lifetime.valid() && CStopwatch::ToSeconds(CStopwatch::Now() - start) > *lifetime) {
        if (counts != nullptr) {
          *counts += done;
        }
        return false;
      }
      const TShaders::iterator it = shaders.find(identifier.GetUniquePermutation(k));
      if (it != shaders.end()) {
        it->second.mReferences += change;
      }
      ++done;
    }
    place.mIndex = 0;
  }
  if (counts != nullptr) {
    *counts += done;
  }
  return true;
}

bool CMaterial_Featured::FlushUnusedPermutations() {
  if (mLifetime == kPL_WhileUsed) {
    for (STechniqueDataEntry& entry : mTechniques) {
      for (TShaders::iterator it = entry.mShaders.begin(); it != entry.mShaders.end();) {
        const TShaders::iterator at = it;
        ++it;
        if (at->second.mReferences == 0) {
          entry.mShaders.erase(at);
        }
      }
    }
  }
  return true;
}

void CMaterial_Featured::VisitShaders_GraphicsThread(IMaterialShaderVisitor& visitor) const {
  for (int i = 0; i < kMT_Max; ++i) {
    const TShaders& shaders = mTechniques[i].mShaders;
    for (TShaders::const_iterator it = shaders.begin(); it != shaders.end(); ++it) {
      visitor.VisitShader(*this, EMaterialTechnique(i), it->first, it->second.mShader.get(), it->second.mReferences,
                          it->second.mUsed);
    }
  }
}
