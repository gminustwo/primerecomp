#include "Kyoto/Particles/CGenDescription.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CParticleVelocity.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/CSpawnSystemComponentDescription.hpp"
#include "Kyoto/Particles/CSpawnSystemKeyframeData.hpp"
#include "rstl/reserved_vector.hpp"

using NEvaluator::SAddVarAddress;

namespace {

// Left, bottom, right and top, by the place of the middle.
const float skSpriteExtents[9][4] = {
    {-0.5f, -0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f, 1.0f},   {-0.5f, 0.0f, 0.5f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 1.0f},  {-1.0f, -0.5f, 0.0f, 0.5f}, {-1.0f, -1.0f, 0.0f, 0.0f},
    {-0.5f, -1.0f, 0.5f, 0.0f}, {0.0f, -1.0f, 1.0f, 0.0f},  {0.0f, -0.5f, 1.0f, 0.5f},
};

template < typename T > inline void Destroy(T& element) {
  delete element.get();
  element = T(nullptr);
}

template < typename T > inline T Take(T& element) {
  const T taken = element;
  element = T(nullptr);
  return taken;
}

inline void FinalizeElement(CBuildContext& ctx, IElement* element) {
  if (element != nullptr) {
    element->FinalizeRef(ctx);
  }
}

inline void FinalizeAddress(CBuildContext& ctx, SAddVarAddress& address) {
  if (address.mHasId) {
    address = ctx.FinalizeRef(address, 0xffff);
  }
}

inline void ClearCompileElement(IElement* element) {
  if (element != nullptr) {
    element->ClearCompile();
  }
}

template < typename T >
inline void ModifyElement(T& element, bool& modified, CBuildContext& ctx,
                          NEvaluator::EVarContext context, ushort component) {
  if (element.get() != nullptr) {
    CParticleDataFactory::ModifyElementForStorage(reinterpret_cast< IElement** >(&element),
                                                  modified, ctx, context, component);
  }
}

// Only what the element depends on gets variables.
inline bool ModifyInputs(IElement* element, CBuildContext& ctx, NEvaluator::EVarContext context,
                         ushort component) {
  return element != nullptr && !element->GetIsConstant() &&
         element->ModifyInputsForStorage(ctx, context, component);
}

inline bool ModifyChangingInputs(IElement* element, CBuildContext& ctx,
                                 NEvaluator::EVarContext context, ushort component) {
  return element != nullptr && !element->GetIsConstant() && !element->GetIsInitialOnly() &&
         element->ModifyInputsForStorage(ctx, context, component);
}

struct SStorageRequest {
  inline SStorageRequest(IElement* element, NEvaluator::EVarContext context)
  : mElement(element)
  , mContext(context) {}

  IElement* mElement;
  NEvaluator::EVarContext mContext;
};

} // namespace

CGenDescription::SSystem::SSystem()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SSystem)
, mSeed(nullptr)
, mLifetime(nullptr)
, mTimeScale(nullptr)
, x50_(nullptr)
, x58_(nullptr)
, x60_(nullptr)
, mEndsSystem(nullptr)
, mSortMode(0)
, mFaceReflectMode(0)
, xc0_0_(false)
, xc0_1_(true)
, mIsLitByDynamicLighting(false)
, xc0_3_(false)
, xc0_4_(false)
, xc0_5_(false)
, xc0_6_(false)
, xc0_7_(true)
, xc0_8_(false)
, xc0_9_(false)
, xc0_10_(false)
, xc0_11_(true)
, xc0_12_(false)
, xc0_13_(false)
, xc0_14_(true)
, mWarmupTicks(0)
, xc8_(0) {}

CGenDescription::SSystem::~SSystem() { Clear(); }

void CGenDescription::SSystem::Clear() {
  mSeed.reset(nullptr);
  mLifetime.reset(nullptr);
  mTimeScale.reset(nullptr);
  x50_.reset(nullptr);
  x58_.reset(nullptr);
  x60_.reset(nullptr);
  mEndsSystem.reset(nullptr);
  mVisorEffect.Delete();
}

void CGenDescription::SSystem::GatherInputs() {
  IElement* const inputs[] = {mSeed.get(),
                              mLifetime.get(),
                              mTimeScale.get(),
                              x50_.get(),
                              x58_.get(),
                              x60_.get(),
                              mEndsSystem.get(),
                              mVisorEffect.mOuterTint.get(),
                              mVisorEffect.mInnerTint.get(),
                              mVisorEffect.mTint.get(),
                              mVisorEffect.mBloomScale.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 11));
  IElement::GatherInputs();
}

bool CGenDescription::SSystem::ModifyInputsForStorage(CBuildContext& ctx,
                                                      NEvaluator::EVarContext context,
                                                      ushort component) {
  bool modified = false;
  ModifyElement(mTimeScale, modified, ctx, context, component);
  ModifyElement(x50_, modified, ctx, context, component);
  ModifyElement(x58_, modified, ctx, context, component);
  ModifyElement(x60_, modified, ctx, context, component);
  return modified;
}

void CGenDescription::SSystem::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, mSeed.get());
  FinalizeElement(ctx, mLifetime.get());
  FinalizeElement(ctx, mTimeScale.get());
  FinalizeElement(ctx, x50_.get());
  FinalizeElement(ctx, x58_.get());
  FinalizeElement(ctx, x60_.get());
  FinalizeElement(ctx, mEndsSystem.get());
  mVisorEffect.FinalizeRef(ctx);
  FinalizeAddress(ctx, x70_);
}

bool CGenDescription::SSystem::CompileSystem(CBuildContext& ctx, CGenDescription&) {
  if (mSeed.get() != nullptr) {
    mSeed->InitInputs(this);
    if (!mSeed->GetIsConstant()) {
      mSeed.reset(nullptr);
    }
  }
  if (mTimeScale.get() != nullptr) {
    mTimeScale->InitInputs(this);
    if (mTimeScale->GetIsConstant()) {
      float scale = 1.0f;
      if (mTimeScale->GetConstValue(scale) && scale == 1.0f) {
        mTimeScale.reset(nullptr);
      }
    }
  }

  if (x60_.get() != nullptr && x58_.get() != nullptr) {
    xc0_7_ = false;
    xc0_8_ = true;
    xc0_9_ = true;
    if (x50_.get() == nullptr) {
      x50_ = CElementTypeReal(nullptr);
    }
    if (!xc0_13_) {
      xc0_12_ = true;
    }
  } else if (x50_.get() != nullptr) {
    xc0_7_ = false;
    xc0_8_ = true;
    xc0_10_ = true;
    if (x60_.get() == nullptr) {
      x60_ = CElementTypeVector(nullptr);
    }
    if (!xc0_13_) {
      xc0_12_ = true;
    }
  } else {
    xc0_7_ = true;
    xc0_8_ = false;
    xc0_11_ = false;
  }

  if (mSortMode != 1 && mSortMode != 3 && x70_.mHasId) {
    x70_.mHasId = false;
  }
  mVisorEffect.Compile();
  return IElement::Compile(ctx, nullptr);
}

CGenDescription::SChildSystems::SChildSystems()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SChildSystems)
, x38_(nullptr)
, x40_(nullptr)
, x48_(nullptr)
, x50_(nullptr)
, x60_(nullptr)
, x68_(nullptr)
, x70_(nullptr)
, mSwoosh(nullptr)
, mElectric(nullptr)
, mTranslation(nullptr)
, mRotation(nullptr)
, mScale(nullptr)
, mColor(nullptr)
, mHasAny(false)
, mSpawns(false)
, xe0_2_(false) {}

CGenDescription::SChildSystems::~SChildSystems() { Clear(); }

void CGenDescription::SChildSystems::Clear() {
  for (CSpawnSystemComponentDescription* component : mComponents) {
    delete component;
  }
  mComponents.clear();
  for (CSpawnSystemKeyframeData* keyframes : mKeyframes) {
    delete keyframes;
  }
  mKeyframes.clear();
  x40_.reset(nullptr);
  x50_.reset(nullptr);
  x68_.reset(nullptr);
  mTokens.clear();
  Destroy(mTranslation);
  Destroy(mRotation);
  Destroy(mScale);
  Destroy(mColor);
}

bool CGenDescription::SChildSystems::ClearCompile() {
  for (CSpawnSystemComponentDescription* component : mComponents) {
    component->ClearCompile();
  }
  for (CSpawnSystemKeyframeData* keyframes : mKeyframes) {
    keyframes->ClearCompile();
  }
  return IElement::ClearCompile();
}

void CGenDescription::SChildSystems::GatherInputs() {
  IElement* const inputs[] = {x40_.get(), x50_.get(), x68_.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 3));
  IElement::GatherInputs();
}

bool CGenDescription::SChildSystems::ModifyInputsForStorage(CBuildContext&, NEvaluator::EVarContext,
                                                            ushort) {
  return false;
}

bool CGenDescription::SChildSystems::SwapInput(IElement* from, IElement* to) {
  return IElement::SwapInput(from, to);
}

void CGenDescription::SChildSystems::FinalizeRef(CBuildContext& ctx) {
  FinalizeAddress(ctx, x58_);
  FinalizeAddress(ctx, x78_);
  FinalizeAddress(ctx, x7c_);
  FinalizeAddress(ctx, x88_);
  FinalizeAddress(ctx, x98_);
  FinalizeAddress(ctx, mRotationVar);
  FinalizeAddress(ctx, mTranslationVar);
  FinalizeAddress(ctx, mScaleVar);
  FinalizeAddress(ctx, mColorVar);
  for (CSpawnSystemComponentDescription* component : mComponents) {
    component->FinalizeRef(ctx);
    component->PostCompileAndFinalize(*this);
  }
  for (CSpawnSystemKeyframeData* keyframes : mKeyframes) {
    keyframes->FinalizeRef(ctx);
  }
  IElement::FinalizeRef(ctx);
}

bool CGenDescription::SChildSystems::SetupSpawn(CGenDescription& description, CBuildContext& ctx) {
  if (mTranslation.get() != nullptr) {
    mTranslationVar =
        ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x14, mTranslation.get());
    mTranslation = CElementTypeVector(nullptr);
  } else {
    mTranslationVar = description.mChildTranslation;
  }
  if (mRotation.get() != nullptr) {
    mRotationVar =
        ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, 0xe, mRotation.get());
    mRotation = CElementTypeRotation(nullptr);
  } else {
    mRotationVar = description.mChildRotation;
  }
  if (mScale.get() != nullptr) {
    mScaleVar =
        ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x13, mScale.get());
    mScale = CElementTypeVector(nullptr);
  } else {
    mScaleVar = description.mChildScale;
  }
  if (mColor.get() != nullptr) {
    mColorVar = ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Color, 0xb, mColor.get());
    mColor = CElementTypeColor(nullptr);
  } else {
    mColorVar = description.mExternalColor;
  }
  return true;
}

bool CGenDescription::SChildSystems::CompileSystem(CBuildContext& ctx,
                                                   CGenDescription& description) {
  if (mKeyframes.size() > 0) {
    mSpawns = true;
  }
  if (ctx.x12c_ != CObjectId::Invalid() || ctx.x13c_ != CObjectId::Invalid() ||
      ctx.x14c_ != CObjectId::Invalid() || ctx.x15c_ != CObjectId::Invalid() ||
      ctx.x16c_ != CObjectId::Invalid()) {
    mSpawns = true;
  }
  if (ctx.x118_ != CObjectId::Invalid()) {
    xe0_2_ = true;
  }
  mHasAny = mSpawns || xe0_2_;
  if (mSpawns) {
    SetupSpawn(description, ctx);
  }
  return IElement::Compile(ctx, &description.mSystem);
}

CGenDescription::SEmitter::SEmitter()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SEmitter)
, mRate(nullptr)
, x20_(nullptr)
, mEmitter(nullptr)
, mInheritedVelocity(nullptr)
, mMaxParticles(nullptr)
, x48_(1)
, x4a_0_(false)
, mIsDisabled(false)
, x4a_2_(true)
, x4a_3_(true)
, mIsCodeControlled(false) {}

CGenDescription::SEmitter::~SEmitter() { Clear(); }

void CGenDescription::SEmitter::Clear() {
  IElement::Clear();
  Destroy(mRate);
  Destroy(x20_);
  Destroy(mEmitter);
  Destroy(mInheritedVelocity);
  mMaxParticles.reset(nullptr);
}

bool CGenDescription::SEmitter::ClearCompile() {
  ClearCompileElement(mRate.get());
  ClearCompileElement(x20_.get());
  ClearCompileElement(mEmitter.get());
  ClearCompileElement(mInheritedVelocity.get());
  ClearCompileElement(mMaxParticles.get());
  return IElement::ClearCompile();
}

void CGenDescription::SEmitter::GatherInputs() {
  IElement* const inputs[] = {mRate.get(), x20_.get(), mEmitter.get(), mInheritedVelocity.get(),
                              mMaxParticles.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 5));
  IElement::GatherInputs();
}

bool CGenDescription::SEmitter::ModifyInputsForStorage(CBuildContext& ctx,
                                                       NEvaluator::EVarContext context,
                                                       ushort component) {
  bool modified = false;
  ModifyElement(mRate, modified, ctx, context, component);
  ModifyElement(mInheritedVelocity, modified, ctx, context, component);
  if (ModifyInputs(mEmitter.get(), ctx, context, component)) {
    modified = true;
  }
  return modified;
}

void CGenDescription::SEmitter::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, mRate.get());
  FinalizeElement(ctx, x20_.get());
  FinalizeElement(ctx, mEmitter.get());
  FinalizeElement(ctx, mInheritedVelocity.get());
  FinalizeAddress(ctx, x38_);
  FinalizeElement(ctx, mMaxParticles.get());
}

bool CGenDescription::SEmitter::ParticlesInheritEmitterVelocity() {
  if (mInheritedVelocity.get() == nullptr) {
    return false;
  }
  float share = 0.0f;
  return !mInheritedVelocity->IsConstant(this) || !mInheritedVelocity->GetConstValue(share) ||
         share != 0.0f;
}

bool CGenDescription::SEmitter::CompileSystem(CBuildContext& ctx, CGenDescription& description) {
  if (mRate.get() == nullptr) {
    Clear();
    mIsDisabled = true;
    return true;
  }
  if (mIsCodeControlled) {
    ClearCodeControlledElements();
  }
  if (mRate.get() != nullptr && mRate->IsConstant(this)) {
    float rate = 0.0f; // nobody looks at it
    mRate->GetConstValue(rate);
  }
  if (!ParticlesInheritEmitterVelocity()) {
    Destroy(mInheritedVelocity);
  }
  if (mEmitter.get() != nullptr) {
    mEmitter->Compile(ctx, this);
  }
  return IElement::Compile(ctx, &description.mSystem);
}

void CGenDescription::SEmitter::ClearCodeControlledElements() {
  mRate.reset(nullptr);
  x20_.reset(nullptr);
  mEmitter.reset(nullptr);
}

CGenDescription::SSpritePrim::SSpritePrim()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SSpritePrim)
, mSize(nullptr)
, mRotation(nullptr)
, x28_(nullptr)
, mIsEnabled(false)
, mIsNotTurned(false)
, x34_2_(false)
, x35_(4)
, mCenter(0)
, x3c_(0)
, x3d_(0) {}

CGenDescription::SSpritePrim::~SSpritePrim() { Clear(); }

void CGenDescription::SSpritePrim::Clear() {
  IElement::Clear();
  Destroy(mSize);
  Destroy(mRotation);
  Destroy(x28_);
}

void CGenDescription::SSpritePrim::GatherInputs() {
  IElement* const inputs[] = {mSize.get(), mRotation.get(), x28_.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 3));
  IElement::GatherInputs();
}

bool CGenDescription::SSpritePrim::ModifyInputsForStorage(CBuildContext& ctx,
                                                          NEvaluator::EVarContext context,
                                                          ushort component) {
  bool modified = false;
  modified |= ModifyChangingInputs(mSize.get(), ctx, context, component);
  modified |= ModifyChangingInputs(mRotation.get(), ctx, context, component);
  modified |= ModifyChangingInputs(x28_.get(), ctx, context, component);
  return modified;
}

void CGenDescription::SSpritePrim::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, mSize.get());
  FinalizeElement(ctx, mRotation.get());
  FinalizeElement(ctx, x28_.get());
  FinalizeAddress(ctx, x30_);
}

void CGenDescription::SSpritePrim::SetCenterFromInt(int center) {
  if (center >= 0 && center <= 8) {
    mCenter = center;
  }
}

const float* CGenDescription::SSpritePrim::GetSpriteExtents() const {
  return skSpriteExtents[mCenter];
}

void CGenDescription::SSpritePrim::Fixup(SParticle& particle, const CGenDescription& description) {
  if (!mIsEnabled) {
    return;
  }
  if (mRotation.get() != nullptr && mRotation->IsConstant(this)) {
    float angle = 0.0f;
    if (mRotation->GetConstValue(angle) && angle == 0.0f) {
      Destroy(mRotation);
    }
  }
  mIsNotTurned = mRotation.get() == nullptr;
  if (mSize.get() == nullptr) {
    mSize = CElementTypeReal(new ("NA", nullptr) CREConstant(description.GetDefaultParticleSize()));
  }
  particle.mSize = mSize;
  particle.mRotation = mRotation;
  particle.x50_ = x28_;
}

float CGenDescription::GetDefaultParticleSize() const {
  switch (x6a_) {
  case 1:
  case 2:
  case 3:
  case 4:
    return 1.0f;
  default:
    return 0.1f;
  }
}

void CGenDescription::SSpritePrim::SetupAddVars(SParticle&) {}

CGenDescription::STransformedPrim::STransformedPrim()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_STransformedPrim)
, x18_(nullptr)
, mRotation(nullptr)
, mEulerRotation(nullptr)
, x30_(nullptr)
, x38_(nullptr)
, x40_(nullptr)
, mConstantRotation(CQuaternion::sNoRotation)
, x58_0_(false)
, mIsTurned(false)
, mIsConstantlyTurned(false)
, x58_3_(false)
, x58_4_(false)
, x58_5_(false)
, mIsEnabled(false)
, mSpriteRotation(nullptr)
, mSpriteSize(nullptr)
, x70_(nullptr) {}

CGenDescription::STransformedPrim::~STransformedPrim() { Clear(); }

void CGenDescription::STransformedPrim::GatherInputs() {
  IElement* const inputs[] = {x18_.get(), mRotation.get(), mEulerRotation.get(),  x30_.get(),
                              x38_.get(), x40_.get(),      mSpriteRotation.get(), mSpriteSize.get(),
                              x70_.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 9));
  IElement::GatherInputs();
}

bool CGenDescription::STransformedPrim::ModifyInputsForStorage(CBuildContext& ctx,
                                                               NEvaluator::EVarContext context,
                                                               ushort component) {
  bool modified = false;
  ModifyElement(x18_, modified, ctx, context, component);
  ModifyElement(mRotation, modified, ctx, context, component);
  ModifyElement(mEulerRotation, modified, ctx, context, component);
  ModifyElement(x30_, modified, ctx, context, component);
  ModifyElement(x38_, modified, ctx, context, component);
  ModifyElement(x40_, modified, ctx, context, component);
  if (ModifyChangingInputs(mSpriteRotation.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyChangingInputs(mSpriteSize.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyChangingInputs(x70_.get(), ctx, context, component)) {
    modified = true;
  }
  return modified;
}

void CGenDescription::STransformedPrim::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, x18_.get());
  FinalizeElement(ctx, mRotation.get());
  FinalizeElement(ctx, mEulerRotation.get());
  FinalizeElement(ctx, x30_.get());
  FinalizeElement(ctx, x38_.get());
  FinalizeElement(ctx, x40_.get());
  FinalizeElement(ctx, mSpriteRotation.get());
  FinalizeElement(ctx, mSpriteSize.get());
  FinalizeElement(ctx, x70_.get());
}

void CGenDescription::STransformedPrim::Clear() {
  IElement::Clear();
  x58_4_ = false;
  x18_.reset(nullptr);
  mRotation.reset(nullptr);
  mEulerRotation.reset(nullptr);
  x30_.reset(nullptr);
  x38_.reset(nullptr);
  x40_.reset(nullptr);
  mSpriteRotation.reset(nullptr);
  mSpriteSize.reset(nullptr);
  x70_.reset(nullptr);
}

void CGenDescription::STransformedPrim::Fixup(CBuildContext&, SParticle& particle) {
  if (!mIsEnabled) {
    return;
  }
  if (x38_.get() != nullptr) {
    x58_4_ = false;
  }
  mIsConstantlyTurned = false;
  if (x58_0_ && mRotation.get() == nullptr) {
    x58_0_ = false;
  }
  if (x58_5_ && mRotation.get() == nullptr) {
    x58_5_ = false;
  }

  if (x58_0_ || x58_5_) {
    x38_.reset(nullptr);
    mEulerRotation.reset(nullptr);
    x58_4_ = false;
  } else if (mRotation.get() != nullptr) {
    CQuaternion rotation(CQuaternion::sNoRotation);
    if (mRotation->IsConstant(this) && mRotation->GetConstValue(rotation)) {
      if (close_enough(rotation, CQuaternion::sNoRotation, 0.001f)) {
        mIsTurned = false;
      } else {
        mConstantRotation = rotation;
        mIsTurned = true;
        mIsConstantlyTurned = true;
      }
      mRotation.reset(nullptr);
    } else {
      mIsTurned = true;
    }
    mEulerRotation.reset(nullptr);
  } else if (mEulerRotation.get() != nullptr) {
    CVector3f angles(CVector3f::skZeroVector);
    if (mEulerRotation->IsConstant(this) && mEulerRotation->GetConstValue(angles)) {
      if (close_enough(angles, CVector3f::skZeroVector, 0.0001f)) {
        mIsTurned = false;
      } else {
        mConstantRotation =
            CQuaternion::FromMatrix(CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(angles));
        mIsTurned = true;
        mIsConstantlyTurned = true;
      }
      mEulerRotation.reset(nullptr);
    } else {
      mIsTurned = true;
    }
  } else {
    mIsTurned = false;
  }
  SetupAddVars(particle);
}

void CGenDescription::STransformedPrim::SetupAddVars(SParticle& particle) {
  if (!mIsEnabled) {
    return;
  }
  if (particle.mSprite.mRotation.get() != nullptr) {
    mSpriteRotation = Take(particle.mSprite.mRotation);
    particle.mRotation = mSpriteRotation;
  }
  if (particle.mSprite.mSize.get() != nullptr) {
    mSpriteSize = Take(particle.mSprite.mSize);
    particle.mSize = mSpriteSize;
  }
  if (particle.mSprite.x28_.get() != nullptr) {
    x70_ = Take(particle.mSprite.x28_);
    particle.x50_ = x70_;
  }
}

CGenDescription::SModelPrim::SModelPrim()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SModelPrim)
, mModel(nullptr)
, mModelCount(0)
, mIsEnabled(false) {}

CGenDescription::SModelPrim::~SModelPrim() { Clear(); }

bool CGenDescription::SModelPrim::SetupModels(CBuildContext&) {
  mModelCount = 0;
  if (mModel.get() != nullptr) {
    mModelCount = mModel->GetAssetCount();
  }
  return true;
}

void CGenDescription::SModelPrim::GatherInputs() {
  AddInput(mModel.get());
  IElement::GatherInputs();
}

bool CGenDescription::SModelPrim::ModifyInputsForStorage(CBuildContext& ctx,
                                                         NEvaluator::EVarContext context,
                                                         ushort component) {
  return ModifyInputs(mModel.get(), ctx, context, component);
}

void CGenDescription::SModelPrim::FinalizeRef(CBuildContext& ctx) {
  if (mIsEnabled) {
    mLifetimeVar = ctx.FinalizeRef(mLifetimeVar, 0xffff);
  }
  FinalizeElement(ctx, mModel.get());
}

void CGenDescription::SModelPrim::Clear() {
  IElement::Clear();
  if (mModel.get() != nullptr) {
    Destroy(mModel);
  }
  mModelCount = 0;
}

void CGenDescription::SModelPrim::Fixup(CBuildContext& ctx, SParticle& particle) {
  if (mIsEnabled) {
    particle.mRender.RemoveModelTextures();
    SetupAddVars(ctx, particle);
  }
}

void CGenDescription::SRender::RemoveModelTextures() {
  if (mOwnsDiffuseAndIndirect) {
    delete mDiffuse.get();
    delete mIndirect.get();
  }
  mDiffuse = CElementTypeTexture(nullptr);
  mIndirect = CElementTypeTexture(nullptr);
  mIsIndirectTextured = false;
  if (mOwnsAlpha) {
    delete mAlpha.get();
  }
  mAlpha = CElementTypeTexture(nullptr);
  mAlphaTransform.reset(nullptr);
}

void CGenDescription::SModelPrim::SetupAddVars(CBuildContext& ctx, SParticle&) {
  if (!mLifetimeVar.mHasId) {
    const CElementTypeReal lifetime(
        new ("NA", nullptr) CREBlendByLifetimeConstant(NEvaluator::kVCT_Particle, 0.0f, 1.0f));
    mLifetimeVar =
        ctx.AddDefinedVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, 0xa, lifetime.get());
  }
}

CGenDescription::SRender::SRender()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SRender)
, mDiffuse(nullptr)
, mIndirect(nullptr)
, mDiffuseTransform(nullptr)
, mDiffuseWrapMode(-1)
, mAlpha(nullptr)
, mAlphaTransform(nullptr)
, mAlphaWrapMode(-1)
, mSleepDistanceSq(0.f)
, x98_(nullptr)
, xa0_0_(false)
, xa0_1_(false)
, xa0_2_(false)
, mIsEnabled(false)
, mIsIndirectTextured(false)
, mIsDiffuseConstant(true)
, xa0_6_(true)
, mIsIndirectConstant(true)
, mOwnsDiffuseAndIndirect(true)
, mOwnsAlpha(true)
, mIsInverseExposed(false)
, mParticleTextures(0)
, mBlendMode(NParticle::kBM_Unknown0)
, xa4_(0) {}

CGenDescription::SRender::~SRender() { Clear(); }

void CGenDescription::SRender::Clear() {
  IElement::Clear();
  if (mOwnsDiffuseAndIndirect) {
    delete mDiffuse.get();
    delete mIndirect.get();
  }
  mDiffuse = CElementTypeTexture(nullptr);
  mIndirect = CElementTypeTexture(nullptr);
  mDiffuseTransform.reset(nullptr);
  if (mOwnsAlpha) {
    mAlpha.reset(nullptr);
  }
  mAlphaTransform.reset(nullptr);
  Destroy(x98_);
  mAnimatedThresholding.reset();
  mColorIndexing.reset();
  mOpacityIndexing.reset();
  mSystemCustomMaterialData.reset();
  mParticleCustomMaterialData.reset();
  mTextureTransforms.reset();
}

void CGenDescription::SRender::GatherInputs() {
  IElement* const inputs[] = {
      mDiffuse.get(),        mIndirect.get(), mDiffuseTransform.get(),     mAlpha.get(),
      mAlphaTransform.get(), x98_.get(),      mAnimatedThresholding.get(), mColorIndexing.get(),
      mOpacityIndexing.get()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 9));
  IElement::GatherInputs();
}

bool CGenDescription::SRender::ModifyInputsForStorage(CBuildContext& ctx,
                                                      NEvaluator::EVarContext context,
                                                      ushort component) {
  bool modified = false;
  if (ModifyInputs(mDiffuseTransform.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyInputs(mAlphaTransform.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyInputs(mAnimatedThresholding.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyInputs(mColorIndexing.get(), ctx, context, component)) {
    modified = true;
  }
  if (ModifyInputs(mOpacityIndexing.get(), ctx, context, component)) {
    modified = true;
  }
  ModifyElement(x98_, modified, ctx, NEvaluator::kVC_System, component);
  return modified;
}

void CGenDescription::SRender::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, x98_.get());
  FinalizeAddress(ctx, mDiffuseVar);
  FinalizeAddress(ctx, mIndirectVar);
  FinalizeElement(ctx, mDiffuseTransform.get());
  FinalizeElement(ctx, mAlpha.get());
  FinalizeElement(ctx, mAlphaTransform.get());
  FinalizeAddress(ctx, mAlphaSliceVar);
  FinalizeAddress(ctx, mOpacityErosionVar);
  FinalizeAddress(ctx, x94_);
  FinalizeElement(ctx, mAnimatedThresholding.get());
  FinalizeElement(ctx, mColorIndexing.get());
  FinalizeElement(ctx, mOpacityIndexing.get());
  FinalizeElement(ctx, mSystemCustomMaterialData.get());
  FinalizeElement(ctx, mParticleCustomMaterialData.get());
  FinalizeElement(ctx, mTextureTransforms.get());
}

void CGenDescription::SRender::Fixup(CBuildContext& ctx, CGenDescription& description) {
  if (!mIsEnabled) {
    return;
  }
  if (description.mParticle.mModel.mIsEnabled) {
    RemoveModelTextures();
  }
  description.SetupFogFromBlendMode(mBlendMode);
  if (mDiffuse.get() != nullptr && mIndirect.get() != nullptr) {
    mIsIndirectTextured = true;
    description.x6b_1_ = true;
  } else {
    mIsIndirectTextured = false;
  }
  mIsDiffuseConstant = true;
  xa0_6_ = true;
  if (mDiffuse.get() != nullptr) {
    mIsDiffuseConstant = mDiffuse->IsConstant(this);
    if (!mIsDiffuseConstant) {
      xa0_6_ = false;
    }
  }
  mIsIndirectConstant = true;
  if (mIndirect.get() != nullptr) {
    mIsIndirectConstant = mIndirect->IsConstant(this);
  }
  SetupAddVars(ctx);
}

void CGenDescription::SRender::SetupAddVars(CBuildContext& ctx) {
  if (!mIsEnabled) {
    return;
  }
  uchar textures = 0;
  if (mDiffuse.get() != nullptr) {
    mDiffuseVar =
        ctx.AddDefinedVar(mIsDiffuseConstant ? NEvaluator::kVC_System : NEvaluator::kVC_Particle,
                          NEvaluator::kVT_Texture, 0xa, mDiffuse.get());
    if (!mIsDiffuseConstant) {
      textures |= 1;
    }
  }
  if (mIndirect.get() != nullptr) {
    mIndirectVar =
        ctx.AddDefinedVar(mIsIndirectConstant ? NEvaluator::kVC_System : NEvaluator::kVC_Particle,
                          NEvaluator::kVT_Texture, 0xb, mIndirect.get());
    if (!mIsIndirectConstant) {
      textures |= 2;
    }
  }
  mParticleTextures = textures;
  mOwnsDiffuseAndIndirect = false;
}

CGenDescription::SParticle::SParticle(NParticle::EPrimitiveType type)
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_GenDescription_SParticle)
, mPrimitiveType(type)
, x1c_0_(false)
, x1c_1_(false)
, mHasNoParticles(false)
, x1c_3_(false)
, x1c_4_(false)
, x1c_5_(false)
, x1c_6_(false)
, x1c_7_(false)
, x1c_8_(false)
, mVelocity(nullptr)
, mLifetime(nullptr)
, mColor(nullptr)
, mSize(nullptr)
, mRotation(nullptr)
, x50_(nullptr) {}

CGenDescription::SParticle::~SParticle() { Clear(); }

void CGenDescription::SParticle::Clear() {
  IElement::Clear();
  if (mVelocity != nullptr) {
    delete mVelocity;
    mVelocity = nullptr;
  }
  Destroy(mLifetime);
  Destroy(mColor);
  x38_.mHasId = false;
  mSize = CElementTypeReal(nullptr);
  mRotation = CElementTypeReal(nullptr);
  x50_ = CElementTypeReal(nullptr);
  mSprite.Clear();
  mTransformed.Clear();
  mModel.Clear();
  mVelocityMods.Clear();
  mRender.Clear();
}

bool CGenDescription::SParticle::ClearCompile() {
  ClearCompileElement(mLifetime.get());
  ClearCompileElement(mColor.get());
  ClearCompileElement(mSize.get());
  ClearCompileElement(mRotation.get());
  ClearCompileElement(x50_.get());
  return IElement::ClearCompile();
}

void CGenDescription::SParticle::GatherInputs() {
  IElement* const inputs[] = {mLifetime.get(),   mColor.get(), mSize.get(),      mRotation.get(),
                              x50_.get(),        GetSprite(),  GetTransformed(), GetModel(),
                              GetVelocityMods(), GetRender()};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 10));
  IElement::GatherInputs();
}

bool CGenDescription::SParticle::ModifyInputsForStorage(CBuildContext& ctx,
                                                        NEvaluator::EVarContext context,
                                                        ushort component) {
  bool modified = false;
  modified |= ModifyChangingInputs(mColor.get(), ctx, context, component);
  modified |= ModifyInputs(GetSprite(), ctx, context, component);
  modified |= ModifyInputs(GetTransformed(), ctx, context, component);
  modified |= ModifyInputs(GetModel(), ctx, context, component);
  modified |= ModifyInputs(GetVelocityMods(), ctx, context, component);
  modified |= ModifyInputs(GetRender(), ctx, context, component);
  return modified;
}

void CGenDescription::SParticle::FinalizeRef(CBuildContext& ctx) {
  FinalizeElement(ctx, mLifetime.get());
  FinalizeElement(ctx, mColor.get());
  FinalizeAddress(ctx, x38_);
  FinalizeElement(ctx, mSize.get());
  FinalizeElement(ctx, mRotation.get());
  FinalizeElement(ctx, x50_.get());
  mSprite.FinalizeRef(ctx);
  mTransformed.FinalizeRef(ctx);
  mModel.FinalizeRef(ctx);
  mVelocityMods.FinalizeRef(ctx);
  mRender.FinalizeRef(ctx);
  if (mVelocityMods.mIsEnabled) {
    mVelocity = mVelocityMods.BuildInfo(ctx);
  }
}

bool CGenDescription::SParticle::SetupPrimitiveTypes(CBuildContext& ctx) {
  if (uint(mPrimitiveType) > NParticle::kPrT_Unknown5) {
    ctx.ErrorMessage(rstl::string_l("Invalid primitive type for particle"));
    return false;
  }
  mSprite.mIsEnabled = false;
  mVelocityMods.mIsEnabled = false;
  mModel.mIsEnabled = false;
  mTransformed.mIsEnabled = false;
  mRender.mIsEnabled = false;
  x1c_3_ = false;
  x1c_4_ = false;
  x1c_5_ = false;
  x1c_6_ = false;
  if (!mHasNoParticles) {
    switch (mPrimitiveType) {
    case NParticle::kPrT_None:
    case NParticle::kPrT_Light:
    case NParticle::kPrT_Unknown5:
      mHasNoParticles = true;
      break;
    case NParticle::kPrT_Sprite:
      x1c_4_ = true;
      mSprite.mIsEnabled = true;
      break;
    case NParticle::kPrT_Transformed:
      mTransformed.mIsEnabled = true;
      x1c_3_ = true;
      x1c_5_ = true;
      break;
    case NParticle::kPrT_Model:
      if (mModel.mModelCount != 0) {
        mTransformed.mIsEnabled = true;
        x1c_3_ = true;
        x1c_6_ = true;
        mModel.mIsEnabled = true;
      } else {
        ctx.ErrorMessage(rstl::string_l("Expecting valid # of models"));
        mPrimitiveType = NParticle::kPrT_None;
        mHasNoParticles = true;
      }
      break;
    default:
      ctx.ErrorMessage(rstl::string_l("Unexpected kPrimitiveType!"));
      mHasNoParticles = true;
      break;
    }
  }
  if (!mHasNoParticles) {
    mVelocityMods.mIsEnabled = true;
    mRender.mIsEnabled = true;
  }
  return true;
}

void CGenDescription::SParticle::FixAndClean(CBuildContext& ctx, CGenDescription& description) {
  if (mSprite.mIsEnabled) {
    mSprite.Fixup(*this, description);
  }
  if (mTransformed.mIsEnabled) {
    mTransformed.Fixup(ctx, *this);
  }
  if (mModel.mIsEnabled) {
    mModel.Fixup(ctx, *this);
  }
  if (mVelocityMods.mIsEnabled) {
    mVelocityMods.Fixup();
  }
  if (mRender.mIsEnabled) {
    mRender.Fixup(ctx, description);
  }
  if (!mSprite.mIsEnabled) {
    mSprite.Clear();
  }
  if (!mTransformed.mIsEnabled) {
    mTransformed.Clear();
  }
  if (!mModel.mIsEnabled) {
    if (mModel.mModel.get() != nullptr) {
      ctx.ErrorMessage(rstl::string_l("This system should not have models"));
    }
    mModel.Clear();
  }
  if (!mVelocityMods.mIsEnabled) {
    mVelocityMods.Clear();
  }
  if (!mRender.mIsEnabled) {
    mRender.Clear();
  }
  x1c_7_ = mTransformed.mIsEnabled && mTransformed.x58_4_;
}

bool CGenDescription::SParticle::CompileSystem(CBuildContext& ctx, CGenDescription& description) {
  if (mLifetime.get() == nullptr) {
    mHasNoParticles = true;
  } else if (mLifetime->IsConstant(this)) {
    int lifetime = 0;
    if (mLifetime->GetConstValue(lifetime)) {
      if (lifetime == 1) {
        if (x1c_0_ && x1c_1_) {
          mLifetime.reset(nullptr);
          mLifetime = CElementTypeInt(new ("NA", nullptr) CIEConstant(0));
        }
      } else if (lifetime == 0) {
        mHasNoParticles = true;
      }
    }
  }
  if (!mHasNoParticles && description.mEmitter.mIsDisabled) {
    mHasNoParticles = true;
  }
  if (!SetupPrimitiveTypes(ctx)) {
    return false;
  }
  FixAndClean(ctx, description);
  if (mHasNoParticles) {
    static_cast< IElement* >(this)->Clear();
  } else {
    IElement::Compile(ctx, this);
  }
  return true;
}

CGenDescription::CGenDescription(NParticle::EPrimitiveType type)
: CParticleDescription(NParticle::kPT_Element)
, mParticle(type)
, mLight(type == NParticle::kPrT_Light ? new ("NA", nullptr) CParticleLightDescription : nullptr)
, x548_(0) {}

CGenDescription::~CGenDescription() {}

bool CGenDescription::Compile(CBuildContext& ctx) {
  CParticleDescription::Compile(ctx);
  x6b_5_ = mParticle.mRender.mSleepBounds.get() != nullptr;
  mSystem.CompileSystem(ctx, *this);
  mChildSystems.CompileSystem(ctx, *this);
  mEmitter.CompileSystem(ctx, *this);
  mParticle.CompileSystem(ctx, *this);
  if (mLight.get() != nullptr && !mLight->Compile(ctx, &mSystem)) {
    mLight.reset();
  }
  if (mParticle.mHasNoParticles) {
    mEmitter.Clear();
    mSystem.xc0_7_ = false;
  }
  if (!mChildSystems.mHasAny && mLight.get() == nullptr) {
    mSystem.xc0_12_ = true;
  }
  mUsesGroupNode = mChildSystems.mHasAny;
  mHasVisibilityQuery = ctx.x55_;

  rstl::reserved_vector< SStorageRequest, 5 > requests;
  requests.push_back(SStorageRequest(&mSystem, NEvaluator::kVC_System));
  requests.push_back(SStorageRequest(&mChildSystems, NEvaluator::kVC_System));
  if (mEmitter.GetDep() != nullptr) {
    requests.push_back(SStorageRequest(&mEmitter, NEvaluator::kVC_System));
  }
  if (mParticle.GetDep() != nullptr) {
    requests.push_back(SStorageRequest(&mParticle, NEvaluator::kVC_Particle));
  }
  if (mLight.get() != nullptr) {
    requests.push_back(SStorageRequest(mLight.get(), NEvaluator::kVC_System));
  }
  for (const SStorageRequest& request : requests) {
    request.mElement->ModifyInputsForStorage(ctx, request.mContext, 0xffff);
  }

  mSystemVars.reset(ctx.CompileAddVars(NEvaluator::kVC_System));
  if (!mParticle.mHasNoParticles) {
    mParticleVars.reset(ctx.CompileAddVars(NEvaluator::kVC_Particle));
  }
  for (CSpawnSystemComponentDescription* component : mChildSystems.mComponents) {
    component->Compile(ctx);
  }

  mSystem.FinalizeRef(ctx);
  mChildSystems.FinalizeRef(ctx);
  mEmitter.FinalizeRef(ctx);
  FinalizeElement(ctx, mLight.get());
  mParticle.FinalizeRef(ctx);
  CParticleDescription::FinalizeRef(ctx);

  if (HasSpawnedComponents()) {
    if (!mParticle.mHasNoParticles) {
      mSystem.mTickSystem = &CElementGen::TickSystem_Complete;
      mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Complete;
    } else if (mParticle.mPrimitiveType == NParticle::kPrT_Light) {
      mSystem.mTickSystem = &CElementGen::TickSystem_Light;
      mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Light;
    } else {
      mSystem.mTickSystem = &CElementGen::TickSystem_Shell;
      mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Shell;
    }
  } else {
    mSystem.mTickSystem = &CElementGen::TickSystem_Node;
    mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Node;
    if (mParticle.mHasNoParticles) {
      if (mParticle.mPrimitiveType == NParticle::kPrT_None) {
        mSystem.mTickSystem = &CElementGen::TickSystem_Shell;
        mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Noop;
      } else if (mParticle.mPrimitiveType == NParticle::kPrT_Unknown5) {
        mSystem.mUpdateRenderState = &CElementGen::UpdateRenderState_Noop;
      }
    }
  }

  mSystem.ClearCompile();
  mChildSystems.ClearCompile();
  mEmitter.ClearCompile();
  mParticle.ClearCompile();
  ClearCompileElement(mLight.get());
  CParticleDescription::ClearCompile();
  IElement::StatView();
  return true;
}

bool CGenDescription::HasSpawnedComponents() const {
  return mChildSystems.mHasAny || mParticle.mPrimitiveType == NParticle::kPrT_Light ||
         mAudioEvents.get() != nullptr;
}

bool CGenDescription::HasDiffuseTexture() const {
  return mParticle.mRender.mDiffuse.get() != nullptr;
}

bool CGenDescription::HasAlphaTexture() const { return mParticle.mRender.mAlpha.get() != nullptr; }

bool CGenDescription::HasDiffuseTextureTransform() const {
  return mParticle.mRender.mDiffuseTransform.get() != nullptr;
}

bool CGenDescription::HasAlphaTextureTransform() const {
  return mParticle.mRender.mAlphaTransform.get() != nullptr;
}

int CGenDescription::GetDiffuseTextureWrapMode() const {
  return mParticle.mRender.mDiffuseWrapMode;
}

int CGenDescription::GetAlphaTextureWrapMode() const { return mParticle.mRender.mAlphaWrapMode; }

const CToken* CGenDescription::GetDiffuseTextureToken() const {
  return mParticle.mRender.mDiffuse->GetValueTexture();
}

const CToken* CGenDescription::GetAlphaTextureToken() const {
  return mParticle.mRender.mAlpha->GetValueTexture();
}

const CToken* CGenDescription::GetThresholdTextureToken() const {
  return mParticle.mRender.mAnimatedThresholding->GetTexture()->GetValueTexture();
}

const CToken* CGenDescription::GetColorGradientTextureToken() const {
  return mParticle.mRender.mColorIndexing->GetTexture()->GetValueTexture();
}

const CToken* CGenDescription::GetOpacityGradientTextureToken() const {
  return mParticle.mRender.mOpacityIndexing->GetTexture()->GetValueTexture();
}

float CGenDescription::GetAlphaArrayTextureSlice(const NEvaluator::CVarContext& context) const {
  return context.Var< SUVElementSet >(mParticle.mRender.mAlphaSliceVar).mSlice;
}

bool CGenDescription::IsLitByDynamicLighting() const { return mSystem.mIsLitByDynamicLighting; }

bool CGenDescription::IsInverseExposed() const { return mParticle.mRender.mIsInverseExposed; }

NParticle::ESortMode CGenDescription::GetSortMode() const { return NParticle::ESortMode(mSystem.mSortMode); }

uchar CGenDescription::GetFaceReflectMode() const { return mSystem.mFaceReflectMode; }

void CGenDescription::InitAllChildSystemTokens(
    CBuildContext& ctx, const rstl::vector< TLockedToken< CParticleDescription > >& tokens) {
  for (CSpawnSystemKeyframeData* keyframes : mChildSystems.mKeyframes) {
    keyframes->InitAllSpawnedSystemTokens(ctx, *this, tokens);
  }
  const CBuildContext* const own = CBuildContext::BuildContextForDescription(*this, ctx, tokens);
  if (own->x118_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x118_, own->x128_, token);
    mChildSystems.x38_ = token;
  }
  if (own->x12c_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x12c_, 'GENP', token);
    mChildSystems.x48_ = token;
  }
  if (own->x13c_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x13c_, 'GENP', token);
    mChildSystems.x60_ = token;
  }
  if (own->x14c_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x14c_, 'GENP', token);
    mChildSystems.x70_ = token;
  }
  if (own->x15c_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x15c_, 'SWSH', token);
    mChildSystems.mSwoosh = token;
  }
  if (own->x16c_ != CObjectId::Invalid()) {
    TChildToken token = nullptr;
    CBuildContext::InitChildSystemToken(ctx, *this, tokens, own->x16c_, 'ELSM', token);
    mChildSystems.mElectric = token;
  }
}

uint CGenDescription::ResType() { return 'GENP'; }

bool CGenDescription::ReferencesLight() const {
  if (mParticle.mPrimitiveType == NParticle::kPrT_Light) {
    return true;
  }
  for (const TLockedToken< CParticleDescription >& token : mChildSystems.mTokens) {
    const CParticleDescription* const child = *token;
    if (child->mType == NParticle::kPT_Element &&
        static_cast< const CGenDescription* >(child)->mParticle.mPrimitiveType ==
            NParticle::kPrT_Light) {
      return true;
    }
  }
  return false;
}

CVector3f CGenDescription::GetDefaultParticleVelocity() const {
  switch (x6a_) {
  case 1:
    return CVector3f(0.0f, 0.0f, 1.1f);
  case 2:
  case 3:
    return CVector3f(0.0f, 1.1f, 0.0f);
  case 4:
    return CVector3f(0.0f, 0.25f, 0.0f);
  default:
    return CVector3f::skZeroVector;
  }
}

bool CGenDescription::GetDefaultInverseExposure() const { return x6a_ == 3 || x6a_ == 4; }

bool CGenDescription::HasAlphaArrayTexture() const {
  return HasAlphaTexture() && mParticle.mRender.mAlphaSliceVar.mHasId;
}

bool CGenDescription::HasPerSystemAlphaArrayTextureSlice() const {
  return HasAlphaArrayTexture() &&
         mParticle.mRender.mAlphaSliceVar.mContext == NEvaluator::kVC_System;
}

bool CGenDescription::HasPerParticleAlphaArrayTextureSlice() const {
  return HasAlphaArrayTexture() &&
         mParticle.mRender.mAlphaSliceVar.mContext == NEvaluator::kVC_Particle;
}

const SAddVarAddress& CGenDescription::GetOpacityErosionAdditionalVariableAddress() const {
  return mParticle.mRender.mOpacityErosionVar;
}

const CAnimatedThresholdingDescription*
CGenDescription::GetAnimatedThresholdingDescriptionPtr() const {
  return mParticle.mRender.mAnimatedThresholding.get();
}

const SAddVarAddress&
CGenDescription::GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress() const {
  return mParticle.mRender.mAnimatedThresholding->GetValue1();
}

const SAddVarAddress&
CGenDescription::GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress() const {
  return mParticle.mRender.mAnimatedThresholding->GetValue2();
}

const SAddVarAddress&
CGenDescription::GetAnimatedThresholdingSoftnessAdditionalVariableAddress() const {
  return mParticle.mRender.mAnimatedThresholding->GetValue3();
}

const CGradientIndexingDescription* CGenDescription::GetColorIndexingDescriptionPtr() const {
  return mParticle.mRender.mColorIndexing.get();
}

const SAddVarAddress& CGenDescription::GetColorGradientRowValueAdditionalVariableAddress() const {
  return mParticle.mRender.mColorIndexing->GetAddress();
}

const CGradientIndexingDescription* CGenDescription::GetOpacityIndexingDescriptionPtr() const {
  return mParticle.mRender.mOpacityIndexing.get();
}

const SAddVarAddress& CGenDescription::GetOpacityGradientRowValueAdditionalVariableAddress() const {
  return mParticle.mRender.mOpacityIndexing->GetAddress();
}
