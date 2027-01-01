#include "Kyoto/Materials/CShader_Featured.hpp"

#include "Kyoto/Graphics/CShaderMaterial.hpp"
#include "Kyoto/Graphics/CShaderVariableBinding_NVN.hpp"
#include "Kyoto/Materials/CFeatureSet.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CShader_Featured::SAdditionalData::SAdditionalData() {}

CShader_Featured::SAdditionalData::SAdditionalData(CInputStream& in) : mVariables(in) {}

void CShader_Featured::SAdditionalData::PutTo(COutputStream& out) const { mVariables.PutTo(out); }

CShader_Featured::SAdditionalData::~SAdditionalData() {}

CShader_Featured::CShader_Featured(const NMaterialUtil::CFeatureSet* features,
                                   const NMaterialUtil::CPermutation& permutation, const CGraphicsState& overrideState)
: mFeatures(features), mPermutation(permutation), mOverrideState(overrideState) {}

CShader_Featured::~CShader_Featured() {}

const CGraphicsState& CShader_Featured::GetOverrideState() const { return mOverrideState; }

bool CShader_Featured::BindShaderVariables(const CShaderMaterial& material, IShaderVariableBinder& binder) const {
  NMaterialUtil::CFeatureOptionVariableBinder featureBinder(binder);
  for (const NMaterialUtil::SFeatureOptionBindVariablesFunc& func : mBindFuncs) {
    if (!func.mFunc(featureBinder, func.mOption, material.GetInstance(), *func.mDataIds, func.mVariables,
                    func.mBindingFlags)) {
      return false;
    }
  }
  return true;
}

bool CShader_Featured::BindShaderVariables_IgnoreFailure(const CShaderMaterial& material,
                                                         IShaderVariableBinder& binder) const {
  NMaterialUtil::CFeatureOptionVariableBinder featureBinder(binder);
  for (const NMaterialUtil::SFeatureOptionBindVariablesFunc& func : mBindFuncs) {
    func.mFunc(featureBinder, func.mOption, material.GetInstance(), *func.mDataIds, func.mVariables,
               func.mBindingFlags);
  }
  return true;
}

bool CShader_Featured::LoadAdditionalDataFromStream_AnyThread(CInputStream& in) {
  mAdditionalData = SAdditionalData(in);
  mBindFuncs.clear();
  return mFeatures->AccumulateOptionBindVariablesFuncs(mBindFuncs, mPermutation, mAdditionalData.mVariables);
}
