#include "Kyoto/Particles/CParticleStaticRenderState.hpp"

#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "rstl/new.hpp"

static const float skDefaultSpriteExtents[4] = {-0.5f, -0.5f, 0.5f, 0.5f};

static SBlendModeState sBlendModes[] = { // by the description's blend mode
    SBlendModeState(kBE_Add, kBF_SourceAlpha, kBF_OneMinusSourceAlpha, kBE_Add, kBF_One, kBF_OneMinusSourceAlpha,
                    STargetBlendMode::skDefaultConstantColor),
    SBlendModeState(kBE_Add, kBF_One, kBF_OneMinusSourceAlpha, kBE_Add, kBF_Zero, kBF_One,
                    STargetBlendMode::skDefaultConstantColor),
    SBlendModeState(kBE_Add, kBF_SourceAlpha, kBF_One, kBE_Add, kBF_Zero, kBF_One,
                    STargetBlendMode::skDefaultConstantColor),
    SBlendModeState(kBE_Add, kBF_One, kBF_Zero, kBE_Add, kBF_One, kBF_Zero,
                    STargetBlendMode::skDefaultConstantColor),
};

SParticleStaticCustomMaterialData::SParticleStaticCustomMaterialData()
: mTextureTransformSlotCount(0)
, mInstancingSlotCount(0) {}

CParticleStaticRenderState::CParticleStaticRenderState(const CParticleDescription& description, CBuildContext& ctx,
                                                       const CObjectId& material, const CObjectId& materialInstance)
: mFlags(0)
, mMeshKind(-1)
, mSpriteExtents(skDefaultSpriteExtents[0], skDefaultSpriteExtents[1], skDefaultSpriteExtents[2],
                 skDefaultSpriteExtents[3])
, mBlendMode(3)
, mBlendState(kBM_Opaque)
, mShadingRate(0)
, mSides(0)
, mSplineNodeCount(0) {
  if (materialInstance != gkInvalidAssetId) {
    const rstl::optional_object< CToken > token =
        ctx.GetToken(NMaterialInstanceFormat::build_tag(materialInstance, ctx.mTag.GetRequester()));
    if (token.valid()) {
      mMaterialInstance.reset(NEW TToken< NMaterialInstance::CMaterialInstanceResource >(*token));
      mMaterialInstance->Lock();
      SetupCustomMaterialData(description, ctx);
    }
  } else if (material != gkInvalidAssetId) {
    const rstl::optional_object< CToken > token =
        ctx.GetToken(NMaterialFormat::build_tag(material, ctx.mTag.GetRequester()));
    if (token.valid()) {
      mMaterial.reset(NEW TLockedToken< CMaterial >(*token));
    }
  }

  uint flags = 0;
  switch (description.mType) {
  case NParticle::kPT_Element: {
    const CGenDescription& element = static_cast< const CGenDescription& >(description);
    const CGenDescription::SParticle& particle = element.mParticle;
    switch (particle.mPrimitiveType) {
    case NParticle::kPrT_Sprite:
      mMeshKind = 1;
      break;
    case NParticle::kPrT_Transformed:
      mMeshKind = 2;
      break;
    case NParticle::kPrT_Model:
      mMeshKind = 0;
      break;
    default:
      break;
    }
    flags = uint(element.mFogSet) << kF_Fogged;
    if (particle.mRender.mDiffuse.get() != nullptr) {
      mDiffuseTexture = *particle.mRender.mDiffuse->GetValueTexture();
      if (IElement::IsArrayTextureEvaluator(particle.mRender.mDiffuse.get())) {
        flags |= 1 << kF_DiffuseTextureIsArray;
      }
    }
    if (particle.mPrimitiveType == NParticle::kPrT_Model && particle.mModel.mModel.get() != nullptr) {
      particle.mModel.mModel->GetAllAssets(mModelAssets);
    }
    flags |= uint(element.mSystem.mIsLitByDynamicLighting) << kF_Unknown13;
    flags |= uint(element.mSystem.xc0_3_) << kF_Unknown14;
    const bool isTurned = particle.mSprite.x3d_ != 0 || particle.mSprite.x30_.mHasId;
    if (particle.mRender.mIsIndirectTextured && !isTurned && particle.mRender.mIndirect.get() != nullptr) {
      mAlphaTexture = *particle.mRender.mIndirect->GetValueTexture();
      flags |= 1 << kF_HasAlphaTexture | 1 << kF_Blends;
      if (IElement::IsArrayTextureEvaluator(particle.mRender.mIndirect.get())) {
        flags |= 1 << kF_AlphaTextureIsArray;
      }
      flags |= uint(particle.mRender.xa0_0_) << kF_Unknown4;
    }
    if (isTurned) {
      flags |= 1 << kF_RotatesOrStretches | 1 << kF_Unknown1;
    } else {
      flags |= uint(!particle.mSprite.mIsNotTurned) << kF_Unknown1;
    }
    flags |= uint(element.mSystem.xc0_0_) << kF_Unknown6;
    flags |= uint(element.mSystem.xc0_1_) << kF_Unknown7;
    if (particle.mSprite.mIsEnabled) {
      mSpriteExtents = *reinterpret_cast< const CVector4f* >(particle.mSprite.GetSpriteExtents());
    }
    flags |= uint(element.mSystem.x70_.mHasId) << kF_Unknown5;
    TFlags all(flags);
    ProcessBlendMode(particle.mRender.mBlendMode, all);
    flags = all.GetBits();
    ProcessShadingRate(NParticle::EShadingRate(particle.mRender.xa4_));
    if (mMeshKind == 0) {
      flags |= 1 << kF_Unsorted | 1 << kF_DepthSorted;
    } else if ((flags & (1 << kF_Blends)) == 0) {
      flags |= 1 << kF_Unsorted;
    } else {
      flags |= element.x6b_4_ ? 1 << kF_DepthSorted | 1 << kF_Unknown18 : 1 << kF_DepthSorted;
    }
    break;
  }
  case NParticle::kPT_Swoosh: {
    const CSwooshDescription& swoosh = static_cast< const CSwooshDescription& >(description);
    if (swoosh.mSides < 2) {
      return;
    }
    mMeshKind = 3;
    flags = uint(swoosh.mFogSet) << kF_Fogged;
    if (swoosh.mDiffuse.get() != nullptr) {
      mDiffuseTexture = *swoosh.mDiffuse->GetValueTexture();
      if (IElement::IsArrayTextureEvaluator(swoosh.mDiffuse.get())) {
        flags |= 1 << kF_DiffuseTextureIsArray;
      }
    }
    mSides = swoosh.mSides;
    mSplineNodeCount = swoosh.mSplineNodeCount;
    flags |= uint(swoosh.mOrientsToView) << kF_Unknown10;
    flags |= uint(swoosh.mZBUF) << kF_Unknown6;
    flags |= uint(swoosh.x22c_9_) << kF_Unknown7;
    flags |= uint(swoosh.mCrossed) << kF_Unknown11;
    flags |= uint(swoosh.mTEXW) << kF_Unknown12;
    flags |= uint(swoosh.mBLIT) << kF_Unknown14;
    TFlags all(flags);
    ProcessBlendMode(swoosh.mBlendMode, all);
    flags = all.GetBits();
    ProcessShadingRate(NParticle::EShadingRate(swoosh.mShadingRate));
    if ((flags & (1 << kF_Blends)) == 0) {
      flags |= 1 << kF_Unsorted;
    } else {
      flags |= swoosh.x6b_4_ ? 1 << kF_DepthSorted | 1 << kF_Unknown18 : 1 << kF_DepthSorted;
    }
    break;
  }
  case NParticle::kPT_Electric2:
    if (!description.InitStaticRenderStateImpl(flags, *this)) {
      return;
    }
    mMeshKind = 4;
    break;
  default:
    return;
  }
  mFlags = TFlags(mFlags.GetBits() | flags);
}

void CParticleStaticRenderState::SetupCustomMaterialData(const CParticleDescription& description,
                                                         const CBuildContext& ctx) {
  mCustomMaterialData.reset(NEW SParticleStaticCustomMaterialData);
  mCustomMaterialData->mTextureTransformSlotCount = 0;
  mCustomMaterialData->mInstancingSlotCount = 0;
  const CTextureTransformCustomMaterialDataDescription* transforms = nullptr;
  const CCustomMaterialDataDescription* data = nullptr;
  switch (description.mType) {
  case NParticle::kPT_Element: {
    const CGenDescription::SRender& render = static_cast< const CGenDescription& >(description).mParticle.mRender;
    transforms = render.mTextureTransforms.get();
    data = render.mParticleCustomMaterialData.get();
    break;
  }
  case NParticle::kPT_Swoosh: {
    const CSwooshDescription& swoosh = static_cast< const CSwooshDescription& >(description);
    transforms = swoosh.mTextureTransforms.get();
    data = swoosh.mParticleCustomMaterialData.get();
    break;
  }
  case NParticle::kPT_Electric2:
    description.GetCustomMaterialDataPtrs(transforms, data);
    break;
  default:
    return;
  }
  if (transforms != nullptr) {
    mCustomMaterialData->mTextureTransformSlotCount = transforms->GetTransformCount();
  }
  if (data != nullptr) {
    mCustomMaterialData->mInstancingSlotCount = data->CountNumInstancingSlots(ctx);
  }
}

bool CParticleStaticRenderState::ProcessBlendMode(int mode, TFlags& flags) {
  mBlendMode = mode;
  mBlendState = sBlendModes[mBlendMode];
  const bool isOff = mBlendState.GetTargetBlendMode(kBMT_Target0).IsBlendOff();
  if (!isOff) {
    flags.Set(kF_Blends, true);
  }
  return isOff;
}

CParticleStaticRenderState::~CParticleStaticRenderState() {}

void CParticleStaticRenderState::ProcessShadingRate(NParticle::EShadingRate rate) {
  switch (rate) {
  case NParticle::kSR_Full:
    mShadingRate = 0;
    break;
  case NParticle::kSR_Unknown1:
    mShadingRate = 0;
    break;
  case NParticle::kSR_Unknown2:
    mShadingRate = 1;
    break;
  }
}

const SParticleStaticCustomMaterialData*
CParticleStaticRenderState::GetCustomMaterialData() const {
  return mCustomMaterialData.get();
}

const TToken< NMaterialInstance::CMaterialInstanceResource >*
CParticleStaticRenderState::GetMaterialInstanceResourceToken() const {
  return mMaterialInstance.get();
}

bool CParticleStaticRenderState::HasCustomMaterial() const {
  return mCustomMaterialData.get() != nullptr;
}
