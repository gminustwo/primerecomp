#pragma once

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Materials/CBoolExpressionEvaluator.hpp"
#include "Kyoto/Materials/CFeatureSet.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/CShader_Featured.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "rstl/map.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// A material whose shaders are chosen by the features that are on: a set of features for each technique, and the
// shaders of the permutations that are loaded.
class CMaterial_Featured : public CMaterial {
public:
  // The names of the values are guesses.
  enum EPermutationLifetime : int { kPL_Forever, kPL_WhileUsed };

  CMaterial_Featured(const NMaterialArchive::SMaterialImportDesc& desc, const CGuid& type,
                     EPermutationLifetime lifetime);
  ~CMaterial_Featured() override;
  bool BuildFromArchive(NMaterialArchive::SMaterialImportDesc& desc,
                        const NMaterialArchive::SShaderImportRange& range) override;
  bool BuildFromArchive_AnyThread(NMaterialArchive::SMaterialImportDesc& desc,
                                  const NMaterialArchive::SShaderImportRange& range) const override;
  bool BuildFromArchive_GraphicsThread(NMaterialArchive::SMaterialImportDesc& desc,
                                       const NMaterialArchive::SShaderImportRange& range) override;
  const CShader* FindMatchingShader(const CMaterialParams& params, const SMaterialDrawInfo& info,
                                    const NMaterialFormat::CMaterialIdentifierRuntime* identifier) const override;
  bool ApplyMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                     SMaterialDrawInfo& info) const override;
  bool ApplyIdentifiedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                               const NMaterialFormat::CMaterialIdentifierRuntime& identifier,
                               SMaterialDrawInfo& info) const override;
  bool BuildIdentifierFromLoadedMaterial(NMaterialFormat::SMaterialIdentifier& identifier) const override;
  int AlterPermutationReferenceCounts(const NMaterialFormat::CMaterialIdentifierRuntime& identifier, int change,
                                      uint* counts, const rstl::optional_object< float, true >& lifetime) override;
  bool FlushUnusedPermutations() override;
  void VisitShaders_GraphicsThread(IMaterialShaderVisitor& visitor) const override;

  uint CalculateShaderCount() const;

private:
  struct SShaderData {
    SShaderData();
    SShaderData(const rstl::ncrc_ptr< CShader_Featured >& shader);

    rstl::ncrc_ptr< CShader_Featured > mShader;
    int mReferences;
    mutable bool mUsed; // drawn with at least once
  };
  // Changes the state for the permutations that fit.
  struct SOverrideState {
    SOverrideState(CInputStream& in);
    SOverrideState(SOverrideState&& other);
    SOverrideState& operator=(SOverrideState&& other);

    CBoolExpressionEvaluator mCondition;
    CGraphicsState mState;
  };
  typedef rstl::map< NMaterialUtil::CPermutation, SShaderData > TShaders;
  struct STechniqueDataEntry {
    STechniqueDataEntry();

    rstl::ncrc_ptr< NMaterialUtil::CFeatureSet > mFeatures; // null when the material doesn't have the technique
    TShaders mShaders;
    CGraphicsState mState;
    rstl::vector< SOverrideState > mOverrideStates;
  };

  void LoadAdditionalDataFromStream(CInputStream& in);
  static CGraphicsState BuildGraphicsOverrideState(const NMaterialUtil::CFeatureSet& features,
                                                   const NMaterialUtil::CPermutation& permutation,
                                                   const rstl::vector< SOverrideState >& overrideStates);
  bool ApplyShaderPermutation(CGraphicsDeviceContext& context, const CMaterialParams& params,
                              const CShaderIdentifier& identifier, SMaterialDrawInfo& info) const;
  inline EMaterialTechnique SelectTechnique(EMaterialTechnique technique) const {
    return mHasTechniques ? technique : EMaterialTechnique(0);
  }

  EPermutationLifetime mLifetime;
  rstl::reserved_vector< STechniqueDataEntry, kMT_Max > mTechniques;
  bool mHasTechniques; // shaders for more than the first one
};
CHECK_SIZEOF(CMaterial_Featured, 0x15c0);

template < CMaterial_Featured::EPermutationLifetime Lifetime >
class TMaterial_Featured : public CMaterial_Featured {
public:
  static constexpr bool kPermutationsMayGo = Lifetime != kPL_Forever; // the name is a guess

  inline TMaterial_Featured(const NMaterialArchive::SMaterialImportDesc& desc)
  : CMaterial_Featured(desc, desc.mMaterialId, Lifetime) {}
};
