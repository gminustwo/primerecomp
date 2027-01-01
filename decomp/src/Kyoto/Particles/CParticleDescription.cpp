#include "Kyoto/Particles/CParticleDescription.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CAnimatedThresholdingDescription.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CGradientIndexingDescription.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"

using NEvaluator::SAddVarAddress;

namespace {

// Not null, so whoever asks without looking whether there is a texture gets a crash.
const CToken* const skNoToken = reinterpret_cast< const CToken* >(1);

inline IElement* NewVector(float value) {
  return new ("NA", nullptr) CVEFastConstant(CVector3f(value, value, value));
}

inline IElement* NewIdentity() {
  return new ("NA", nullptr) CERotationConst(CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));
}

inline SAddVarAddress DefineVector(CBuildContext& ctx, int id, IElement* value) {
  return ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, id, value);
}

inline SAddVarAddress DefineRotation(CBuildContext& ctx, int id, IElement* value) {
  return ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, id, value);
}

inline IElement* PositionOf(CBuildContext& ctx, const CMoverElement& mover) {
  return ctx.AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector,
                       mover.GetPositionAddlVarAddr().mId);
}

inline IElement* RotationOf(CBuildContext& ctx, const CMoverElement& mover) {
  return ctx.AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation,
                       mover.GetRotationAddlVarAddr().mId);
}

inline void Finalize(CBuildContext& ctx, SAddVarAddress& address) {
  if (address.mHasId) {
    address = ctx.FinalizeRef(address, 0xffff);
  }
}

} // namespace

int CParticleDescription::GetWaterSortMode() const { return mWaterSortMode; }

float CParticleDescription::GetSortBias() const { return mSortBias; }

bool CParticleDescription::GetRenderInDepthPass() const { return mRenderInDepthPass; }

bool CParticleDescription::HasDiffuseTexture() const { return false; }

bool CParticleDescription::HasAlphaTexture() const { return false; }

bool CParticleDescription::HasDiffuseTextureTransform() const { return false; }

bool CParticleDescription::HasAlphaTextureTransform() const { return false; }

int CParticleDescription::GetDiffuseTextureWrapMode() const { return -1; }

int CParticleDescription::GetAlphaTextureWrapMode() const { return -1; }

const CToken* CParticleDescription::GetDiffuseTextureToken() const { return skNoToken; }

const CToken* CParticleDescription::GetAlphaTextureToken() const { return skNoToken; }

const CToken* CParticleDescription::GetThresholdTextureToken() const { return skNoToken; }

const CToken* CParticleDescription::GetColorGradientTextureToken() const { return skNoToken; }

const CToken* CParticleDescription::GetOpacityGradientTextureToken() const { return skNoToken; }

bool CParticleDescription::HasAlphaArrayTexture() const { return false; }

bool CParticleDescription::HasPerSystemAlphaArrayTextureSlice() const { return false; }

bool CParticleDescription::HasPerParticleAlphaArrayTextureSlice() const { return false; }

float CParticleDescription::GetAlphaArrayTextureSlice(const NEvaluator::CVarContext&) const {
  return -1.0f;
}

NParticle::ESortMode CParticleDescription::GetSortMode() const { return NParticle::ESortMode(-1); }

uchar CParticleDescription::GetFaceReflectMode() const { return 0xff; }

const SAddVarAddress& CParticleDescription::GetOpacityErosionAdditionalVariableAddress() const {
  return SAddVarAddress::Invalid();
}

const CAnimatedThresholdingDescription*
CParticleDescription::GetAnimatedThresholdingDescriptionPtr() const {
  return nullptr;
}

const SAddVarAddress&
CParticleDescription::GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress()
    const {
  return SAddVarAddress::Invalid();
}

const SAddVarAddress&
CParticleDescription::GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress()
    const {
  return SAddVarAddress::Invalid();
}

const SAddVarAddress&
CParticleDescription::GetAnimatedThresholdingSoftnessAdditionalVariableAddress() const {
  return SAddVarAddress::Invalid();
}

const CGradientIndexingDescription* CParticleDescription::GetColorIndexingDescriptionPtr() const {
  return nullptr;
}

const SAddVarAddress&
CParticleDescription::GetColorGradientRowValueAdditionalVariableAddress() const {
  return SAddVarAddress::Invalid();
}

const CGradientIndexingDescription* CParticleDescription::GetOpacityIndexingDescriptionPtr() const {
  return nullptr;
}

const SAddVarAddress&
CParticleDescription::GetOpacityGradientRowValueAdditionalVariableAddress() const {
  return SAddVarAddress::Invalid();
}

CParticleDescription::CParticleDescription(NParticle::EParticleTypes type)
: mType(type)
, mIsCompiled(false)
, mUsesGroupNode(false)
, mGlobalRotation(nullptr)
, mGlobalScale(nullptr)
, mGlobalTranslation(nullptr)
, mGlobalOffset(nullptr)
, mTransformMode(NParticle::kTM_EmitterOnly)
, mWaterSortMode(0)
, x6a_(0)
, mFogMode(0)
, x6b_1_(false)
, x6b_2_(true)
, mFogSet(false)
, x6b_4_(false)
, x6b_5_(false)
, x6b_6_(false)
, mIsLegacy(false)
, mPassOnShutdownMode(true)
, mShutDownInstantly(true)
, mHasVisibilityQuery(false)
, mRenderInDepthPass(false)
, x6c_4_(0)
, mSystemTranslation(nullptr)
, mSystemRotation(nullptr)
, mSystemScale(nullptr)
, mSystemMover(nullptr)
, mEmitterTranslation(nullptr)
, mEmitterRotation(nullptr)
, mEmitterMover(nullptr)
, mShutdownMode(NParticle::kSM_StopEmission)
, mUpdateTimeOffset(0.0f)
, mSortBias(0.0f)
, mVisibilityQueryDesc{1.0f, 1.0f} {}

CParticleDescription::~CParticleDescription() { Clear(); }

void CParticleDescription::Clear() {
  mAudioEvents.reset();
  delete mGlobalTranslation.get();
  mGlobalTranslation = CElementTypeVector(nullptr);
  delete mGlobalRotation.get();
  mGlobalRotation = CElementTypeRotation(nullptr);
  delete mGlobalScale.get();
  mGlobalScale = CElementTypeVector(nullptr);
  delete mGlobalOffset.get();
  mGlobalOffset = CElementTypeVector(nullptr);
  delete mSystemTranslation.get();
  mSystemTranslation = CElementTypeVector(nullptr);
  delete mSystemRotation.get();
  mSystemRotation = CElementTypeRotation(nullptr);
  delete mSystemScale.get();
  mSystemScale = CElementTypeVector(nullptr);
  delete mEmitterTranslation.get();
  mEmitterTranslation = CElementTypeVector(nullptr);
  delete mEmitterRotation.get();
  mEmitterRotation = CElementTypeRotation(nullptr);
  mVariables.reset();
}

bool CParticleDescription::InitRenderState(CBuildContext& ctx, const CObjectId& material,
                                           const CObjectId& materialInstance) {
  mStaticRenderState.reset(new ("NA", nullptr)
                               CParticleStaticRenderState(*this, ctx, material, materialInstance));
  return true;
}

void CParticleDescription::GetCustomMaterialDataPtrs(
    const CTextureTransformCustomMaterialDataDescription*&,
    const CCustomMaterialDataDescription*&) const {}

bool CParticleDescription::InitStaticRenderStateImpl(uint&, CParticleStaticRenderState&) const {
  return false;
}

void CParticleDescription::SetupFogFromBlendMode(NParticle::EBlendMode mode) {
  if (!mFogSet && mode != NParticle::kBM_Unknown0 && mode != NParticle::kBM_Unknown3) {
    mFogSet = true;
  }
}

void CParticleDescription::SetupTransformMode(CBuildContext& ctx) {
  if (mTransformMode == NParticle::kTM_Separate) {
    mSystemRotation.reset(nullptr);
    mSystemScale.reset(nullptr);
    mSystemTranslation.reset(nullptr);
    mEmitterRotation.reset(nullptr);
    mEmitterTranslation.reset(nullptr);
  } else if (mSystemRotation.get() != nullptr || mSystemScale.get() != nullptr ||
             mSystemTranslation.get() != nullptr || mEmitterRotation.get() != nullptr ||
             mEmitterTranslation.get() != nullptr) {
    delete mSystemMover.get();
    mSystemMover.Clear();
    delete mEmitterMover.get();
    mEmitterMover.Clear();
    mTransformMode = NParticle::kTM_SystemAndEmitter;
  }

  switch (mTransformMode) {
  case NParticle::kTM_Identity:
  case NParticle::kTM_SystemAndEmitter:
    mSystemRotationVar = DefineRotation(
        ctx, 0xc, mSystemRotation.get() != nullptr ? mSystemRotation.get() : NewIdentity());
    mSystemRotation = CElementTypeRotation(nullptr);
    mSystemScaleVar = DefineVector(
        ctx, 0xf, mSystemScale.get() != nullptr ? mSystemScale.get() : NewVector(1.0f));
    mSystemScale = CElementTypeVector(nullptr);
    mSystemTranslationVar = DefineVector(
        ctx, 0x10,
        mSystemTranslation.get() != nullptr ? mSystemTranslation.get() : NewVector(0.0f));
    mSystemTranslation = CElementTypeVector(nullptr);
    mEmitterRotationVar = DefineRotation(
        ctx, 0xd, mEmitterRotation.get() != nullptr ? mEmitterRotation.get() : NewIdentity());
    mEmitterRotation = CElementTypeRotation(nullptr);
    mEmitterTranslationVar = DefineVector(
        ctx, 0x12,
        mEmitterTranslation.get() != nullptr ? mEmitterTranslation.get() : NewVector(0.0f));
    mEmitterTranslation = CElementTypeVector(nullptr);
    break;

  case NParticle::kTM_EmitterOnly: {
    delete mSystemRotation.get();
    delete mSystemTranslation.get();
    delete mSystemScale.get();
    mSystemRotationVar = DefineRotation(ctx, 0xc, NewIdentity());
    mSystemTranslationVar = DefineVector(ctx, 0x10, NewVector(0.0f));
    mSystemScaleVar = mChildScale;
    const CElementTypeVector scale(ctx.AddRefVar(mSystemScaleVar));
    const CElementTypeVector inverseScale(new ("NA", nullptr) CVEReciprocal(scale));
    const CElementTypeVector translation(ctx.AddRefVar(mChildTranslation));
    mEmitterTranslationVar =
        DefineVector(ctx, 0x12, new ("NA", nullptr) CVEMultiply(inverseScale, translation));
    mEmitterRotationVar = mChildRotation;
    break;
  }

  case NParticle::kTM_SystemOnly:
  case NParticle::kTM_Unknown6:
    mSystemTranslationVar = mChildTranslation;
    mSystemRotationVar = mChildRotation;
    mSystemScaleVar = mChildScale;
    mEmitterRotationVar = DefineRotation(ctx, 0xd, NewIdentity());
    mEmitterTranslationVar = DefineVector(ctx, 0x12, NewVector(0.0f));
    break;

  case NParticle::kTM_Movers: {
    CMoverElement* const systemMover = mSystemMover.get();
    if (systemMover == nullptr) {
      mSystemRotationVar = DefineRotation(ctx, 0xc, NewIdentity());
      mSystemScaleVar = DefineVector(ctx, 0xf, NewVector(1.0f));
      mSystemTranslationVar = DefineVector(ctx, 0x10, NewVector(0.0f));
    } else {
      mSystemMoverVar =
          ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Mover, 0, systemMover);
      mSystemMover = CElementTypeMover(nullptr);
      mSystemTranslationVar = DefineVector(ctx, 0x10, PositionOf(ctx, *systemMover));
      mSystemRotationVar = DefineRotation(ctx, 0xc,
                                          systemMover->GetRotationAddlVarAddr().mHasId
                                              ? RotationOf(ctx, *systemMover)
                                              : NewIdentity());
      mSystemScaleVar = DefineVector(ctx, 0xf, NewVector(1.0f));
    }

    if (mEmitterMover.get() == nullptr) {
      mEmitterTranslationVar = DefineVector(ctx, 0x12, NewVector(0.0f));
      mEmitterRotationVar = DefineRotation(ctx, 0xd, NewIdentity());
      mChildRotation = mSystemRotationVar;
      mChildTranslation = mSystemTranslationVar;
      break;
    }
    mEmitterMover.get()->SetParent(systemMover);
    CMoverElement* const emitterMover = mEmitterMover.get();
    mEmitterMoverVar =
        ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Mover, 1, emitterMover);
    mEmitterMover = CElementTypeMover(nullptr);
    mEmitterTranslationVar = DefineVector(ctx, 0x12, PositionOf(ctx, *emitterMover));

    IElement* childTranslation;
    if (systemMover == nullptr) {
      childTranslation = ctx.AddRefVar(mEmitterTranslationVar);
    } else if (!systemMover->GetRotationAddlVarAddr().mHasId) {
      const CElementTypeVector system(ctx.AddRefVar(mSystemTranslationVar));
      const CElementTypeVector emitter(ctx.AddRefVar(mEmitterTranslationVar));
      childTranslation = new ("NA", nullptr) CVEAdd(system, emitter);
    } else {
      const CElementTypeVector system(ctx.AddRefVar(mSystemTranslationVar));
      const CElementTypeRotation systemRotation(ctx.AddRefVar(mSystemRotationVar));
      const CElementTypeVector emitter(ctx.AddRefVar(mEmitterTranslationVar));
      const CElementTypeVector turned(new ("NA", nullptr) CVERotateVector(systemRotation, emitter));
      childTranslation = new ("NA", nullptr) CVEAdd(system, turned);
    }
    mChildTranslation = DefineVector(ctx, 0xd, childTranslation);

    IElement* childRotation;
    if (!emitterMover->GetRotationAddlVarAddr().mHasId) {
      mEmitterRotationVar = DefineRotation(ctx, 0xd, NewIdentity());
      childRotation = ctx.AddRefVar(mSystemRotationVar);
    } else {
      mEmitterRotationVar = DefineRotation(ctx, 0xd, RotationOf(ctx, *emitterMover));
      if (systemMover == nullptr || !systemMover->GetRotationAddlVarAddr().mHasId) {
        childRotation = ctx.AddRefVar(mEmitterRotationVar);
      } else {
        const CElementTypeRotation system(ctx.AddRefVar(mSystemRotationVar));
        const CElementTypeRotation emitter(ctx.AddRefVar(mEmitterRotationVar));
        childRotation = new ("NA", nullptr) CERotationAdd(system, emitter);
      }
    }
    mChildRotation = DefineRotation(ctx, 0xb, childRotation);
    break;
  }

  case NParticle::kTM_Separate: {
    IElement* const offset = mGlobalTranslation.get();
    mGlobalTranslation = CElementTypeVector(nullptr);
    mSystemRotationVar = DefineRotation(ctx, 0xc, nullptr);
    mSystemScaleVar = DefineVector(ctx, 0xf, nullptr);
    mSystemTranslationVar = DefineVector(ctx, 0x10, nullptr);
    mEmitterRotationVar = DefineRotation(ctx, 0xd, nullptr);
    mChildTranslation = DefineVector(ctx, 0xd, nullptr);
    const CElementTypeVector scale(ctx.AddRefVar(mSystemScaleVar));
    const CElementTypeVector inverseScale(new ("NA", nullptr) CVEReciprocal(scale));
    const CElementTypeVector translation(ctx.AddRefVar(mChildTranslation));
    IElement* emitterTranslation = new ("NA", nullptr) CVEMultiply(inverseScale, translation);
    if (offset != nullptr) {
      const CElementTypeVector a(emitterTranslation);
      const CElementTypeVector b(offset);
      emitterTranslation = new ("NA", nullptr) CVEAdd(a, b);
    }
    mEmitterTranslationVar = DefineVector(ctx, 0x12, emitterTranslation);
    break;
  }
  }

  const CElementTypeVector velocity(new ("NA", nullptr) CVEVelocityCalc(
      mEmitterTranslationVar,
      SAddVarAddress(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x15)));
  mLastEmitterTranslationVar = DefineVector(ctx, 0x15, nullptr);
  mEmitterVelocityVar = DefineVector(ctx, 0x16, velocity.get());
}

bool CParticleDescription::Compile(CBuildContext& ctx) {
  mIsCompiled = true;
  if (mAudioEvents.get() != nullptr) {
    mAudioEvents->Compile(ctx);
  }
  mExternalRotation = ctx.AddReservedVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, 0xa, 0);
  mExternalScale = ctx.AddReservedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0xa, 4);
  mExternalTranslation = ctx.AddReservedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0xb, 7);
  mExternalColor = ctx.AddReservedVar(NEvaluator::kVC_System, NEvaluator::kVT_Color, 0xa, 0xa);

  if (mTransformMode == NParticle::kTM_Separate) {
    mGlobalRotation.reset(nullptr);
    mGlobalScale.reset(nullptr);
    mGlobalOffset.reset(nullptr);
    mChildRotation = mExternalRotation;
    mChildScale = mExternalScale;
  } else {
    if (mGlobalRotation.get() != nullptr) {
      mChildRotation = DefineRotation(ctx, 0xb, mGlobalRotation.get());
      mGlobalRotation = CElementTypeRotation(nullptr);
    } else {
      mChildRotation = mExternalRotation;
    }
    if (mGlobalScale.get() != nullptr) {
      mChildScale = DefineVector(ctx, 0xc, mGlobalScale.get());
      mGlobalScale = CElementTypeVector(nullptr);
    } else {
      mChildScale = mExternalScale;
    }
    if (mGlobalOffset.get() != nullptr) {
      mGlobalOffsetVar = DefineVector(ctx, 0xe, mGlobalOffset.get());
      mGlobalOffset = CElementTypeVector(nullptr);
    }

    if (mGlobalTranslation.get() == nullptr) {
      if (!mGlobalOffsetVar.mHasId) {
        mChildTranslation = mExternalTranslation;
      } else {
        const CElementTypeVector offset(ctx.AddRefVar(mGlobalOffsetVar));
        const CElementTypeRotation rotation(ctx.AddRefVar(mChildRotation));
        mChildTranslation =
            DefineVector(ctx, 0xd, new ("NA", nullptr) CVERotateVector(rotation, offset));
      }
    } else if (!mGlobalOffsetVar.mHasId) {
      mChildTranslation = DefineVector(ctx, 0xd, mGlobalTranslation.get());
      mGlobalTranslation = CElementTypeVector(nullptr);
    } else {
      const CElementTypeVector offset(ctx.AddRefVar(mGlobalOffsetVar));
      const CElementTypeRotation rotation(ctx.AddRefVar(mChildRotation));
      const CElementTypeVector turned(new ("NA", nullptr) CVERotateVector(rotation, offset));
      mChildTranslation =
          DefineVector(ctx, 0xd, new ("NA", nullptr) CVEAdd(turned, mGlobalTranslation));
      mGlobalTranslation = CElementTypeVector(nullptr);
    }
  }

  SetupTransformMode(ctx);
  if (ctx.mAddresses[0].mHasId) {
    ctx.mAddresses[2] = mSystemScaleVar;
    ctx.mAddresses[3] = mSystemRotationVar;
    ctx.mAddresses[4] = mSystemTranslationVar;
  }
  if (ctx.mRefsToRemap.size() != 0) {
    FixUpAdditionalVariableReferences(ctx);
  }
  return true;
}

void CParticleDescription::CompileTextureData() {}

void CParticleDescription::FixUpAdditionalVariableReferences(CBuildContext& ctx) {
  if (mChildTranslation.mId != 0xd) {
    for (CElementAddVar* element : ctx.mRefsToRemap) {
      element->FixUpRefForRemappedVar(0xd, mChildTranslation);
    }
  }
  if (mChildRotation.mId != 0xb) {
    for (CElementAddVar* element : ctx.mRefsToRemap) {
      element->FixUpRefForRemappedVar(0xb, mChildRotation);
    }
  }
  if (mChildScale.mId != 0xc) {
    for (CElementAddVar* element : ctx.mRefsToRemap) {
      element->FixUpRefForRemappedVar(0xc, mChildScale);
    }
  }
}

void CParticleDescription::FinalizeRef(CBuildContext& ctx) {
  if (mAudioEvents.get() != nullptr) {
    mAudioEvents->FinalizeRef(ctx);
  }
  mExternalRotation = ctx.FinalizeRef(mExternalRotation, 0xffff);
  mExternalScale = ctx.FinalizeRef(mExternalScale, 0xffff);
  mExternalTranslation = ctx.FinalizeRef(mExternalTranslation, 0xffff);
  mExternalColor = ctx.FinalizeRef(mExternalColor, 0xffff);
  Finalize(ctx, mGlobalOffsetVar);
  Finalize(ctx, mChildRotation);
  Finalize(ctx, mChildScale);
  Finalize(ctx, mChildTranslation);
  Finalize(ctx, mSystemTranslationVar);
  Finalize(ctx, mSystemRotationVar);
  Finalize(ctx, mSystemScaleVar);
  Finalize(ctx, mSystemMoverVar);
  Finalize(ctx, mEmitterTranslationVar);
  Finalize(ctx, mEmitterRotationVar);
  Finalize(ctx, mEmitterMoverVar);
  Finalize(ctx, mLastEmitterTranslationVar);
  Finalize(ctx, mEmitterVelocityVar);
  Finalize(ctx, mShutdownTime);
  if (mVariables.get() != nullptr) {
    mVariables->FinalizeRef(ctx);
  }
}

void CParticleDescription::ClearCompile() {
  if (mSystemVars.get() != nullptr) {
    mSystemVars->ClearCompile();
  }
  if (mParticleVars.get() != nullptr) {
    mParticleVars->ClearCompile();
  }
  if (mAudioEvents.get() != nullptr) {
    mAudioEvents->ClearCompile();
  }
}

bool CParticleDescription::HasThresholdTexture() const {
  return GetAnimatedThresholdingDescriptionPtr()->GetTexture() != nullptr;
}

bool CParticleDescription::HasThresholdTextureTransform() const {
  return GetAnimatedThresholdingDescriptionPtr()->GetTransform() != nullptr;
}

int CParticleDescription::GetThresholdTextureWrapMode() const {
  return GetAnimatedThresholdingDescriptionPtr()->GetMode();
}

bool CParticleDescription::HasColorGradientTexture() const {
  return GetColorIndexingDescriptionPtr()->GetTexture() != nullptr;
}

bool CParticleDescription::HasColorGradientTextureTransform() const {
  return GetColorIndexingDescriptionPtr()->GetTransform() != nullptr;
}

int CParticleDescription::GetColorGradientTextureWrapMode() const {
  return GetColorIndexingDescriptionPtr()->GetMode();
}

bool CParticleDescription::HasOpacityGradientTexture() const {
  return GetOpacityIndexingDescriptionPtr()->GetTexture() != nullptr;
}

bool CParticleDescription::HasOpacityGradientTextureTransform() const {
  return GetOpacityIndexingDescriptionPtr()->GetTransform() != nullptr;
}

int CParticleDescription::GetOpacityGradientTextureWrapMode() const {
  return GetOpacityIndexingDescriptionPtr()->GetMode();
}

bool CParticleDescription::IsLitByDynamicLighting() const { return false; }

bool CParticleDescription::IsInverseExposed() const { return false; }

void CParticleDescription::SetAudioEventsDescription(
    rstl::single_ptr< CParticleSystemAudioEventsDescription >&& events) {
  mAudioEvents = rstl::move(events);
}

int CParticleDescription::GetNumLengthwiseQuads() const { return 1; }
