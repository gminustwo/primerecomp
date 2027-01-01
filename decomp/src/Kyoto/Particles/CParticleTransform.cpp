#include "Kyoto/Particles/CParticleTransform.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"

static const int skForever = 0x1000000; // the name is a guess

// The game inlines this; the name is a guess.
static inline void SetSystemTime(NEvaluator::CVarContext& ctx, int time) {
  ctx.mTimes[NEvaluator::kVCT_System].mTime = time;
  ctx.mTimes[NEvaluator::kVCT_System].mLifetime = skForever;
  ctx.mTimes[NEvaluator::kVCT_System].mLifetimeReal = float(skForever);
  ctx.mTimes[NEvaluator::kVCT_System].UpdateLifetimeTweenValues(time);
}

CParticleTransform::CParticleTransform(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const TLockedToken< CParticleTransformDesc >& description,
                                       const CParticleSystemParms& parms)
: CParticleGen(scene, TLockedToken< CParticleDescription >(description),
               CParticleTransformDesc::ResType(), parms)
, mTransformDesc(*description) {
  mBoundsEval.reset(new CBoundsShellEval);
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetSystemTime(ctx, mTime);
  mTransformDesc->mSystemVars->Init(ctx, mVars.get());
}

CParticleTransform::~CParticleTransform() = default;

void CParticleTransform::TickSystem(NEvaluator::CVarContext& ctx) {
  SetSystemTime(ctx, mTime);
  mTransformDesc->mSystemVars->Update(ctx, mVars.get());
}

bool CParticleTransform::Update(double dt, NParticle::TUpdateFlags flags) {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  if (mNeedsInit) {
    mNeedsInit = false;
    SetSystemTime(ctx, mTime);
    mTransformDesc->mSystemVars->Init(ctx, mVars.get());
  }

  // In 256ths of a tick, of which a second has 60.
  double ticks = double(long(dt * 15360.0 + 0.5)) * 0.00390625;
  if (ticks > 0.0) {
    double time = double(mTime);
    do {
      double step = ticks > 1.0 ? 1.0 : ticks;
      if (mTimeLeft - time + step >= 1.0) {
        step = 1.0 - (mTimeLeft - time);
        TickSystem(ctx);
        ++mTime;
        time += 1.0;
        ++ctx.mTimes[NEvaluator::kVCT_System].mTime;
      }
      if (mChildren.size() != 0) {
        UpdateChildSystems(step * (1.0 / 60.0), flags, ctx);
        xa1_1_ = true;
      }
      ticks -= step;
      mTimeLeft += step;
    } while (ticks != 0.0);
    mBoundsEval->Solve(ctx);
    if (mChildren.size() == 0) {
      xa0_1_ = true;
      mDeletable = true;
    } else {
      mDeletable = IsSystemDeletable();
    }
  }
  return true;
}

void CParticleTransform::Render() {}

bool CParticleTransform::UpdateChildSystems(double dt, NParticle::TUpdateFlags flags,
                                            NEvaluator::CVarContext& ctx) {
  int i = 0;
  while (i < mChildren.size()) {
    CParticleGen* const child = mChildren[i];
    child->SetExternalDataSet(GetVar< CVector3f >(mDescription->mChildTranslation),
                              GetVar< CQuaternion >(mDescription->mChildRotation),
                              GetVar< CVector3f >(mDescription->mChildScale),
                              GetVar< CColor4f16 >(mDescription->mExternalColor), mUpdateTimeOffset);
    child->Update(dt, flags);
    if (child->mDeletable) {
      CParticleResourceRef::AddParticleEffectToGraveyard(child);
      mChildren.erase(i);
    } else {
      ++i;
    }
  }
  return mChildren.size() == 0;
}

void CParticleTransform::AddChildSystem(CParticleGen* child) {
  child->SetExternalDataSet(GetVar< CVector3f >(mDescription->mChildTranslation),
                            GetVar< CQuaternion >(mDescription->mChildRotation),
                            GetVar< CVector3f >(mDescription->mChildScale),
                            GetVar< CColor4f16 >(mDescription->mExternalColor), mUpdateTimeOffset);
  CParticleGen::AddChildSystem(child);
  mFogMode = child->mFogMode;
}

void CParticleTransform::SetSharedCoords(const rstl::strong_ptr< CCoords >& coords) {
  mSharedCoords = coords;
}

void CParticleTransform::Internal_CopySharedPtrData() {
  if (const CCoords* const coords = mSharedCoords.get()) {
    GetVar< CQuaternion >(mDescription->mExternalRotation) = coords->GetRotation();
    GetVar< CVector3f >(mDescription->mExternalScale) = coords->GetScale();
    GetVar< CVector3f >(mDescription->mExternalTranslation) = coords->GetTranslation();
  }
}

void CParticleTransform::MPT_SetOrientation(const CTransform4f& xf) {}
void CParticleTransform::MPT_SetTranslation(const CVector3f& translation) {}
void CParticleTransform::MPT_SetGlobalOrientation(const CTransform4f& xf) {}
void CParticleTransform::MPT_SetGlobalTranslation(const CVector3f& translation) {}
void CParticleTransform::MPT_SetGlobalScale(const CVector3f& scale) {}
void CParticleTransform::MPT_SetLocalScale(const CVector3f& scale) {}

CTransform4f CParticleTransform::MPT_GetOrientation() const { return CTransform4f::skIdentity; }

const CVector3f& CParticleTransform::MPT_GetTranslation() const { return CVector3f::skZeroVector; }

CTransform4f CParticleTransform::MPT_GetGlobalOrientation() const {
  return CTransform4f::skIdentity;
}

const CVector3f& CParticleTransform::MPT_GetGlobalTranslation() const { return CVector3f::skZeroVector; }

const CVector3f& CParticleTransform::MPT_GetGlobalScale() const { return CVector3f::skOneVector; }
