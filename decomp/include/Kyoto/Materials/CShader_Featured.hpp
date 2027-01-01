#pragma once

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/CShaderVariable.hpp"
#include "Kyoto/Materials/IFeatureInstance.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class COutputStream;
namespace NMaterialUtil {
class CFeatureSet;
}

// The shader for one permutation of a material's features, which know what to bind.
class CShader_Featured : public CShader {
public:
  struct SAdditionalData {
    SAdditionalData();
    SAdditionalData(CInputStream& in);
    ~SAdditionalData();
    SAdditionalData& operator=(SAdditionalData&& other) = default;

    void PutTo(COutputStream& out) const;

    rstl::vector< CShaderVariable > mVariables;
  };

  CShader_Featured(const NMaterialUtil::CFeatureSet* features, const NMaterialUtil::CPermutation& permutation,
                   const CGraphicsState& overrideState);
  ~CShader_Featured() override;
  bool BindShaderVariables(const CShaderMaterial& material, IShaderVariableBinder& binder) const override;
  bool BindShaderVariables_IgnoreFailure(const CShaderMaterial& material,
                                         IShaderVariableBinder& binder) const override;
  bool LoadAdditionalDataFromStream_AnyThread(CInputStream& in) override;

  // What the material changes for this permutation.
  const CGraphicsState& GetOverrideState() const;

private:
  const NMaterialUtil::CFeatureSet* mFeatures;
  NMaterialUtil::CPermutation mPermutation;
  SAdditionalData mAdditionalData;
  rstl::vector< NMaterialUtil::SFeatureOptionBindVariablesFunc > mBindFuncs;
  CGraphicsState mOverrideState;
};
CHECK_SIZEOF(CShader_Featured, 0x170);
