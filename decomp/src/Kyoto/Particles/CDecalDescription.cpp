#include "Kyoto/Particles/CDecalDescription.hpp"

#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"

template < typename T > static inline void Destroy(T& element) {
  delete element.get();
  element = T(nullptr);
}

template < typename T > static inline void ClearCompileElement(const T& element) {
  if (element.get() != nullptr) {
    element->ClearCompile();
  }
}

SDecalDescriptionContext::SDecalDescriptionContext() : mMaterials(2, CObjectId::Invalid()) {}

SDecalMaterialLayer::SDecalMaterialLayer() : mMaterialId(CObjectId::Invalid()) {}

CDecalDescription::CDecalDescription()
: mMSTL(nullptr)
, mMSTR(nullptr)
, mMSTW(nullptr)
, mMSTH(nullptr)
, mDUL1(nullptr)
, mDUL2(nullptr)
, mDLFT(nullptr)
, mDMOP(nullptr)
, mDMRT(nullptr)
, mDMSC(nullptr)
, mDMCL(nullptr)
, mDVVN(0)
, mDMAB(false)
, mDMOO(false) {}

CDecalDescription::~CDecalDescription() {
  Destroy(mMSTL);
  Destroy(mMSTR);
  Destroy(mMSTW);
  Destroy(mMSTH);
  Destroy(mDUL1);
  Destroy(mDUL2);
  Destroy(mDLFT);
  Destroy(mDMOP);
  Destroy(mDMRT);
  Destroy(mDMSC);
  Destroy(mDMCL);
}

uint CDecalDescription::ResType() { return 'DPSM'; }

bool CDecalDescription::Compile(CBuildContext& ctx, SDecalDescriptionContext& context) {
  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));

  for (int i = 0; i < 2; ++i) {
    SDecalMaterialLayer& layer = mLayers[i];
    layer.mMaterialId = context.mMaterials[i];
    if (layer.mMaterialId != gkInvalidAssetId) {
      const rstl::optional_object< CToken > token =
          ctx.GetToken(NMaterialInstanceFormat::build_tag(context.mMaterials[i], ctx.mTag.GetRequester()));
      if (token.valid()) {
        layer.mMaterial.reset(NEW CToken(*token));
        layer.mMaterial->Lock();
      }
    }
  }
  for (int i = 0; i < 2; ++i) {
    SDecalMaterialLayer& layer = mLayers[i];
    if (layer.mCustomData.get() != nullptr) {
      layer.mCustomData->FinalizeRef(ctx);
    }
    if (layer.mTextureTransforms.get() != nullptr) {
      layer.mTextureTransforms->FinalizeRef(ctx);
    }
  }

  ClearCompile();
  return true;
}

void CDecalDescription::ClearCompile() {
  ClearCompileElement(mMSTL);
  ClearCompileElement(mMSTR);
  ClearCompileElement(mMSTW);
  ClearCompileElement(mMSTH);
  ClearCompileElement(mDUL1);
  ClearCompileElement(mDUL2);
  ClearCompileElement(mDLFT);
  ClearCompileElement(mDMOP);
  ClearCompileElement(mDMRT);
  ClearCompileElement(mDMSC);
  ClearCompileElement(mDMCL);
  ClearCompileElement(mSystemVars);
}
