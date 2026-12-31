#include "Kyoto/Particles/CElementGen.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRefCoords.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBoundsEval.hpp"
#include "Kyoto/Particles/CColorElement.hpp"
#include "Kyoto/Particles/CComponentInstance.hpp"
#include "Kyoto/Particles/CEmitterElement.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CModelElement.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CParticleVelocity.hpp"
#include "Kyoto/Particles/CSpawnSystemComponentDescription.hpp"
#include "Kyoto/Particles/CSpawnSystemKeyframeData.hpp"
#include "Kyoto/Particles/CWarp.hpp"
#include "Kyoto/Particles/NParticleUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

static const int skForever = 0x1000000;  // the name is a guess
static const int skSortByDepth = 3;      // this one, too

static bool sInitialized;

CElementGen::SIndexSystemPair::SIndexSystemPair(int index, rstl::single_ptr< CParticleGen >&& system)
: mIndex(index), mSystem(static_cast< rstl::single_ptr< CParticleGen >&& >(system)) {}

// The game inlines this; the name is a guess.
static inline void SetTime(NEvaluator::CVarContextTime& time, int now, int lifetime) {
  time.mTime = now;
  time.mLifetime = lifetime;
  time.mLifetimeReal = float(lifetime);
  time.UpdateLifetimeTweenValues(now);
}
inline void CElementGen::SetCurrentTime(NEvaluator::CVarContext& ctx) const {
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
}

CElementGen::CElementGen(const rstl::ncrc_ptr< CSceneProxy >& scene, const TLockedToken< CGenDescription >& description,
                         const CParticleSystemParms& parms)
: CParticleGen(scene, TLockedToken< CParticleDescription >(description), CGenDescription::ResType(), parms)
, mGenDescription(*description)
, mParticleCount(0)
, mParticleCapacity(0)
, mMaxParticles(1)
, mGenericParticleCount(0)
, mLifetime(skForever)
, mColorElement(nullptr)
, x1b0_(-1)
, mGeneratorRemainder(0.f)
, mGeneratorRateScalar(1.f)
, mSleepDistanceSq(description->mParticle.mRender.mSleepDistanceSq)
, mVelocityContext(nullptr)
, x1c8_(1.f)
, mTotalParticlesCreated(0)
, mParticleCountRecursive(0)
, mIsDeletable(nullptr)
, x208_0_(false)
, mLightsEnabled(parms.mLightsEnabled)
, mEmitting(parms.mEmit)
, x208_3_(true)
, mForcedCreation(false)
, mCanSleep(!mNoGroupNode && mSleepDistanceSq > 0.f)
, mAwake(true)
, x208_7_(false)
, x209_0_(true)
, x209_1_(false)
, x209_2_(parms.x0_6_)
, x209_3_(parms.x0_7_)
, x209_4_(false)
, mModulatedColor(nullptr)
, mModulationConstant(nullptr) {
  DoGameSpecificSetup(parms);

  if (!mGenDescription->mParticle.mHasNoParticles ||
      mGenDescription->mParticle.mPrimitiveType == NParticle::kPrT_Light) {
    mEmitting = x208_3_ && mEmit;
    mColorElement = mGenDescription->mParticle.mColor.get();
    if (reinterpret_cast< const int& >(mModulationColor) != -1) {
      SetModulationColor(mModulationColor, false);
    }
  } else {
    mEmitting = false;
    x208_3_ = false;
  }
  mDrawFlags = mGenDescription->x548_;
  x208_0_ = mGenDescription->mSystem.xc0_4_;

  if (mGenDescription->mSystem.mSeed.get() != nullptr) {
    NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
    int seed;
    mGenDescription->mSystem.mSeed->GetValue(ctx, mTime, seed);
    mSeed = seed;
  }
  mRandom.SetSeed(mSeed);

  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CQuaternion >(mGenDescription->mSystemRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mGenDescription->mSystemScaleVar) = CVector3f::skOneVector;
    GetVar< CVector3f >(mGenDescription->mSystemTranslationVar) = CVector3f::skZeroVector;
    GetVar< CQuaternion >(mGenDescription->mEmitterRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mGenDescription->mChildTranslation) = CVector3f::skZeroVector;
  }
  int lifetime = skForever;
  if (mGenDescription->mSystem.mLifetime.get() != nullptr) {
    mGenDescription->mSystem.mLifetime->GetValue(ctx, 0, mLifetime);
    lifetime = rstl::min_val(mLifetime, skForever);
  }
  mLifetime = lifetime;
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Init(ctx, mVars.get());
  x208_7_ = mGenDescription->mSystem.mIsLitByDynamicLighting;

  InitBounds(parms);
  InitVelocityModifiers();
  InitAdditionalEval();

  int max = 1;
  if (mGenDescription->mEmitter.mMaxParticles.get() != nullptr) {
    mGenDescription->mEmitter.mMaxParticles->GetValue(ctx, 0, max);
  } else {
    max = 0;
  }
  mMaxParticles = short(max);
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    int children;
    if (mGenDescription->mChildSystems.x40_.get() != nullptr) {
      mGenDescription->mChildSystems.x40_->GetValue(ctx, 0, children);
    } else {
      children = int(CMath::CeilingF(float(max) * 1.1f));
    }
    mParticleChildren.reserve(children);
  }

  mParticleCount = 0;
  mParticleCapacity = max + 1;
  const int size = int(uint(mParticleCapacity) * uint(sizeof(NParticle::CParticle)));
  if (size > 0) {
    mParticles.set(TParticlePooledPtr< NParticle::CParticle >::Alloc(size, nullptr, false));
  }
  if (mHasParticleVars) {
    mParticleVars.Alloc(max * mGenDescription->mParticleVars->GetVarCount());
  }
  if (mGenDescription->mParticle.mTransformed.x58_4_) {
    if (mRotations.get() == nullptr) {
      mRotations.Alloc(max, false);
    }
    for (int i = 0; i < max; ++i) {
      mRotations.get()[i] = CQuaternion::sNoRotation;
    }
  }

  const NEvaluator::SAddVarAddress& diffuse = mGenDescription->mParticle.mRender.mDiffuseVar;
  if (diffuse.mHasId) {
    switch (diffuse.mContext) {
    case NEvaluator::kVC_System:
      mUVs.SetDynamicUV(&mVars.get()[diffuse.mPlace], 0);
      break;
    case NEvaluator::kVC_Particle:
      mUVs.SetDynamicUV(&mParticleVars.get()[diffuse.mPlace], mGenDescription->mParticleVars->GetVarCount());
      break;
    }
  }
  if (mGenDescription->mParticle.mRender.mIndirect.get() != nullptr) {
    const NEvaluator::SAddVarAddress& indirect = mGenDescription->mParticle.mRender.mIndirectVar;
    switch (indirect.mContext) {
    case NEvaluator::kVC_System:
      mUVs.SetDynamicIndUV(&mVars.get()[indirect.mPlace], 0);
      break;
    case NEvaluator::kVC_Particle:
      mUVs.SetDynamicIndUV(&mParticleVars.get()[indirect.mPlace], mGenDescription->mParticleVars->GetVarCount());
      break;
    }
  }
  if (mGenDescription->mLight.get() != nullptr) {
    mLight = CParticleLight::Create(ctx, *this, scene);
  }
}

void CElementGen::DoGameSpecificSetup(const CParticleSystemParms& parms) {
  if (mGenDescription->mSystem.xc0_6_ || parms.x0_7_) {
    mIsDeletable = &CElementGen::IsSystemDeletable_MP1;
  } else {
    mIsDeletable = &CElementGen::IsSystemDeletable_Default;
  }
}

void CElementGen::InitBounds(const CParticleSystemParms& parms) {
  if (mGenDescription->mParticle.mPrimitiveType == NParticle::kPrT_Light) {
    mBoundsEval.reset(new CBoundsNullEval);
    return;
  }
  if (parms.x0_5_ && !mGenDescription->x6b_1_) {
    if (const CParticleGen* const top = GetTopMostParentGenericSystem()) {
      mBoundsEval.reset(new CBoundsSharedEval(top->mBoundsEval->BoundsPtr()));
      return;
    }
  }
  CBoundsEval* own = nullptr;
  if (mGenDescription->mSystem.xc0_8_) {
    own = new CBoundsFixedEval;
  } else if (mGenDescription->mSystem.xc0_7_) {
    if (mGenDescription->mParticle.x1c_4_) {
      own = new CBoundsSpriteEval;
    } else if (mGenDescription->mParticle.x1c_5_) {
      own = new CBoundsPlanarEval;
    } else if (mGenDescription->mParticle.x1c_6_) {
      own = new CBoundsModelEval;
    }
  }
  if (!mGenDescription->mSystem.xc0_12_) {
    CBoundsEval* const children = new CBoundsShellEval;
    if (own != nullptr) {
      own = new CBoundsPairEval(own, children);
    } else {
      own = children;
    }
  }
  if (own == nullptr) {
    own = new CBoundsNullEval;
  }
  mBoundsEval.reset(own);
}

void CElementGen::InitVelocityModifiers() {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(NParticle::CVelocityDataContext), true,
                                                  IAllocator::ECategory(15), nullptr);
  mVelocityContext = ::new (memory) NParticle::CVelocityDataContext(this);
}

CElementGen::~CElementGen() {
  if (mVelocityContext != nullptr) {
    CMemoryPooled::FreePooled(mVelocityContext);
    mVelocityContext = nullptr;
  }
  mColorElement = nullptr;
  if (mModulatedColor != nullptr) {
    delete mModulatedColor;
    mModulatedColor = nullptr;
    mModulationConstant = nullptr;
  }
}

void CElementGen::Initialize() {
  if (!sInitialized) {
    sInitialized = true;
  }
}
void CElementGen::ShutDown() { sInitialized = false; }

void CElementGen::NewModulateColorEval() {
  const CColor4f16 color = CColor4f16::FromColor4i(mModulationColor);
  const CElementTypeColor& own = mGenDescription->mParticle.mColor;
  if (own.get() != nullptr) {
    CColor4f16 constant;
    if (mGenDescription->mParticle.x1c_8_ && own->GetConstValue(constant)) {
      mModulationConstant = NEW CCEFastConstant(CColor4f16::Modulate(constant, color));
      mModulatedColor = mModulationConstant;
    } else {
      mModulationConstant = NEW CCEFastConstant(color);
      const CElementTypeColor modulation(mModulationConstant);
      CCEMultiply* const product = NEW CCEMultiply(own, modulation);
      product->SetOwnsInput1(false);
      mModulatedColor = product;
    }
  } else {
    mModulationConstant = NEW CCEFastConstant(color);
    mModulatedColor = mModulationConstant;
  }
}

bool CElementGen::SetModulationColor(const CColor4i& color, bool recursive) {
  CParticleGen::SetModulationColor(color, recursive);
  if (mGenDescription->mParticle.mHasNoParticles) {
    return true;
  }
  if (recursive && mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->SetModulationColor(color, true);
      }
    }
  }
  if (reinterpret_cast< const int& >(mModulationColor) == -1) {
    mColorElement = mGenDescription->mParticle.mColor.get();
    return true;
  }
  if (mModulatedColor != nullptr) {
    CColor4f16 constant;
    if (mGenDescription->mParticle.x1c_8_ && mGenDescription->mParticle.mColor->GetConstValue(constant)) {
      mModulationConstant
          ->SetValue(CColor4f16::Modulate(constant, CColor4f16::FromColor4i(mModulationColor)));
    } else {
      mModulationConstant->SetValue(CColor4f16::FromColor4i(mModulationColor));
    }
  } else {
    NewModulateColorEval();
  }
  mColorElement = mModulatedColor;
  return true;
}

void CElementGen::SetGeneratorRateScalar(float scale) {
  mGeneratorRateScalar = __builtin_fmaxf(scale, 0.f);
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->SetGeneratorRateScalar(mGeneratorRateScalar);
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->SetGeneratorRateScalar(mGeneratorRateScalar);
      }
    }
  }
}

void CElementGen::InitialUpdate(NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Init(ctx, mVars.get());
  if (mGenDescription->mSystem.mWarmupTicks != 0) {
    InternalUpdate(double(mGenDescription->mSystem.mWarmupTicks) * (1.0 / 60.0), flags, ctx);
  }
  mNeedsInit = false;
}

bool CElementGen::InternalUpdate(double dt, NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  double ticks = CalculateUpdateTicksRequired(ctx, dt, mGenDescription->mSystem.mTimeScale);
  if (ticks <= 0.0) {
    return false;
  }
  double time = double(mTime);
  do {
    double step = __builtin_fmin(ticks, 1.0);
    const double passed = mTimeLeft - time;
    if (passed + step >= 1.0) {
      (this->*mGenDescription->mSystem.mTickSystem)(ctx);
      UpdateCountdownTimerForShutdown();
      time += 1.0;
      step = 1.0 - passed;
    }
    const double seconds = step * CParticleValues::skTickPerSecondInv;
    if (mChildren.size() != 0) {
      UpdateChildSystems(seconds, flags, ctx);
    }
    if (mParticleChildren.size() != 0) {
      UpdateParticleSpawnedSystems(ctx, seconds, flags);
    }
    ticks -= step;
    mTimeLeft += step;
  } while (ticks != 0.0);

  if (ctx.xa0_) {
    TrimParticleChildSystems();
  }
  int count = mGenericParticleCount;
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    if ((*it)->mDescription->mType == NParticle::kPT_Element) {
      count += static_cast< const CElementGen* >(*it)->mParticleCountRecursive;
    }
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr && it->mSystem->mDescription->mType == NParticle::kPT_Element) {
        count += static_cast< const CElementGen* >(it->mSystem.get())->mParticleCountRecursive;
      }
    }
  }
  mParticleCountRecursive = count;
  return false;
}

bool CElementGen::Update(double dt, NParticle::TUpdateFlags flags) {
  if (xa0_1_) {
    return false;
  }
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  if (mNeedsInit) {
    InitialUpdate(flags, ctx);
  } else if (mCanSleep) {
    EnableSystemDueToSleepDistance(GetDistanceSquaredToCamera(ctx) < mSleepDistanceSq);
    if (!mAwake) {
      return false;
    }
  }
  InternalUpdate(dt, flags, ctx);
  mBoundsEval->Solve(ctx);
  if (mGenDescription->mSystem.mEndsSystem.get() != nullptr) {
    bool ends = false;
    mGenDescription->mSystem.mEndsSystem->GetValue(ctx, mTime, ends);
    if (ends) {
      xa0_0_ = true;
      x208_3_ = false;
    }
  }
  mDeletable = IsSystemDeletable();
  if (!x208_3_ && mDeletable) {
    xa0_1_ = true;
  }
  if (flags.Has(NParticle::kUF_Default) && !xa0_1_) {
    (this->*mGenDescription->mSystem.mUpdateRenderState)(ctx);
  }
  return false;
}

void CElementGen::HACK_ForceUpdateSysAndEmitter(ERecursive recursive) {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->HACK_ForceUpdateSysAndEmitter(ctx, mVars.get());
  if (recursive != kR_Yes) {
    return;
  }
  for (int i = 0; i < mChildren.size(); ++i) {
    CParticleGen* const child = mChildren[i];
    if (child->mDescription->mType != NParticle::kPT_Element) {
      continue;
    }
    CComponentInstance* const component = mComponents[i];
    if (component != nullptr) {
      component->HACK_ForceUpdate(ctx);
    }
    UpdateChildSystemExternalDataSet(ctx, child, component);
    static_cast< CElementGen* >(child)->HACK_ForceUpdateSysAndEmitter(kR_Yes);
  }
}

void CElementGen::UpdateChildSystemExternalDataSet(NEvaluator::CVarContext& ctx, CParticleGen* child,
                                                   CComponentInstance* component) {
  // The two kinds of transforms don't go together.
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate &&
      (child->mDescription->mType == NParticle::kPT_Electric ||
       child->mDescription->mTransformMode != NParticle::kTM_Separate)) {
    return;
  }
  const CGenDescription::SChildSystems& systems = mGenDescription->mChildSystems;
  if (component != nullptr) {
    const CMoverElement* const mover =
        static_cast< const CSpawnSystemComponentDescription& >(component->GetDescription()).GetMover();
    const NEvaluator::SAddVarAddress& position = mover->GetPositionAddlVarAddr();
    const NEvaluator::SAddVarAddress& rotation = mover->GetRotationAddlVarAddr();
    const NEvaluator::SAddVarAddress& scale = mover->GetScaleAddlVarAddr();
    ctx.mVars[NEvaluator::kVC_Component] = component->GetVars();
    child->SetExternalDataSet(ctx.Var< CVector3f >(position), ctx.Var< CQuaternion >(rotation),
                              ctx.Var< CVector3f >(scale), GetVar< CColor4f16 >(systems.mColorVar), mUpdateTimeOffset);
  } else {
    child->SetExternalDataSet(GetVar< CVector3f >(systems.mTranslationVar), GetVar< CQuaternion >(systems.mRotationVar),
                              GetVar< CVector3f >(systems.mScaleVar), GetVar< CColor4f16 >(systems.mColorVar),
                              mUpdateTimeOffset);
  }
}

void CElementGen::HACK_ForceUpdateRenderState(ERecursive recursive) {
  if (recursive == kR_Yes) {
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      if ((*it)->mDescription->mType == NParticle::kPT_Element) {
        static_cast< CElementGen* >(*it)->HACK_ForceUpdateRenderState(kR_Yes);
      }
    }
  }
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetCurrentTime(ctx);
  mBoundsEval->Solve(ctx);
  if (mRenderNode != nullptr) {
    (this->*mGenDescription->mSystem.mUpdateRenderState)(ctx);
  }
}

void CElementGen::UpdateRenderState_Light(NEvaluator::CVarContext& ctx) {}
void CElementGen::UpdateRenderState_Noop(NEvaluator::CVarContext& ctx) {}

void CElementGen::RemoveParticlesOlderThanTimeIncludingChildren(int ticks) {
  RemoveParticlesOlderThanTime(ticks);
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    if (*it != nullptr && (*it)->mDescription->mType == NParticle::kPT_Element) {
      static_cast< CElementGen* >(*it)->RemoveParticlesOlderThanTimeIncludingChildren(ticks);
    }
  }
}

void CElementGen::RemoveParticlesOlderThanTime(int ticks) {
  NParticle::CParticle* const particles = mParticles.get();
  const int oldest = mTime - ticks;
  for (NParticle::CParticle* it = particles; it != particles + mParticleCount; ++it) {
    if (oldest >= it->mStartTime) {
      it->mEndTime = -1;
    }
  }
}

// The game inlines this; the name is a guess.
static inline bool IsIdentity(const CQuaternion& rotation, const CVector3f& scale, const CVector3f& translation) {
  return rotation.GetScalar() == 1.f && rotation.GetVector() == CVector3f::skZeroVector &&
         scale == CVector3f::skOneVector && translation == CVector3f::skZeroVector;
}

void CElementGen::UpdateParticleSpawnedSystems(NEvaluator::CVarContext& ctx, double dt, NParticle::TUpdateFlags flags) {
  const CRefCoords coords(GetVar< CQuaternion >(mDescription->mSystemRotationVar),
                          GetVar< CVector3f >(mDescription->mSystemScaleVar),
                          GetVar< CVector3f >(mDescription->mSystemTranslationVar));
  if (IsIdentity(coords.mRotation, coords.mScale, coords.mTranslation)) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mIndex != -1 && it->mSystem.get() != nullptr) {
        it->mSystem->SetExternalTranslation(mParticles.get()[it->mIndex].mPos);
      }
    }
  } else {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mIndex != -1 && it->mSystem.get() != nullptr) {
        it->mSystem->SetExternalTranslation(coords.Transform(mParticles.get()[it->mIndex].mPos));
      }
    }
  }
  for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
    if (it->mSystem.get() != nullptr) {
      it->mSystem->Update(dt, flags);
      if (it->mSystem->mDeletable) {
        CParticleResourceRef::AddParticleEffectToGraveyard(it->mSystem.release());
        ctx.xa0_ = true;
      }
    }
  }
}

void CElementGen::TrimParticleChildSystems() {
  SIndexSystemPair* const end = mParticleChildren.data() + mParticleChildren.size();
  SIndexSystemPair* out = mParticleChildren.data();
  while (out != end && out->mSystem.get() != nullptr) {
    ++out;
  }
  if (out != end) {
    for (SIndexSystemPair* it = out + 1; it != end; ++it) {
      if (it->mSystem.get() != nullptr) {
        *out = static_cast< SIndexSystemPair&& >(*it);
        ++out;
      }
    }
  }
  if (out != end) {
    mParticleChildren.erase(mParticleChildren.begin() + (out - mParticleChildren.data()), mParticleChildren.end());
  }
}

int CElementGen::CountGenericParticlesRecursive() const {
  int count = mGenericParticleCount;
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    if ((*it)->mDescription->mType == NParticle::kPT_Element) {
      count += static_cast< const CElementGen* >(*it)->mParticleCountRecursive;
    }
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr && it->mSystem->mDescription->mType == NParticle::kPT_Element) {
        count += static_cast< const CElementGen* >(it->mSystem.get())->mParticleCountRecursive;
      }
    }
  }
  return count;
}

bool CElementGen::AllParticleChildSystemsAreDeletable() const {
  for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
    if (it->mSystem.get() != nullptr && !it->mSystem->IsSystemDeletable()) {
      return false;
    }
  }
  return true;
}

bool CElementGen::UpdateChildSystems(double dt, NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx) {
  for (int i = 0; i < mChildren.size(); ++i) {
    CParticleGen* const child = mChildren[i];
    UpdateChildSystemExternalDataSet(ctx, child, mComponents[i]);
    child->Update(dt, flags);
    if (child->mDeletable) {
      CParticleResourceRef::AddParticleEffectToGraveyard(child);
      mChildren.erase(i);
      if (mComponents[i] != nullptr) {
        CParticleResourceRef::AddParticleSpawnEventInstanceToGraveyard(mComponents[i]);
      }
      mComponents.erase(i);
      --i;
    }
  }
  return mChildren.size() == 0;
}

void CElementGen::AddChildSystemsToCollectionRecursive(const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const {
  if (group.get() != mGroupNode.get()) {
    return;
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->AddChildSystemsToCollectionRecursive(group);
      }
    }
  }
  CParticleGen::AddChildSystemsToCollectionRecursive(group);
}

void CElementGen::DoShutdownBehavior(NParticle::EShutdownMode mode) {
  CParticleGen::DoShutdownBehavior(mode);
  if (mGenDescription->mChildSystems.x38_ == nullptr) {
    return;
  }
  if (mGenDescription->mShutDownInstantly) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->DoShutdownBehavior(mode);
      }
    }
  } else {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->ShutdownEffect();
      }
    }
  }
}

void CElementGen::DoResumeBehavior() {
  CParticleGen::DoResumeBehavior();
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->ResumeEffect();
      }
    }
  }
}

inline void CElementGen::EndTick(NEvaluator::CVarContext& ctx) {
  mForcedCreation = false;
  ++mTime;
  ++ctx.mTimes[NEvaluator::kVCT_System].mTime;
}

bool CElementGen::TickSystem_Shell(NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Update(ctx, mVars.get());
  for (CComponentInstance** it = mComponents.begin(); it != mComponents.end(); ++it) {
    if (*it != nullptr) {
      (*it)->Update(ctx);
    }
  }
  SpawnChildSystems(ctx);
  if (mGenDescription->mAudioEvents.get() != nullptr) {
    CreateAudioEventsForCurrentTime(mLifetime);
  }
  EndTick(ctx);
  if (mTime >= mLifetime) {
    mEmitting = false;
    x208_3_ = false;
  }
  return true;
}

// Unless it already is in one of its kind, where some aren't started.
inline void CElementGen::SpawnChild(const TLockedToken< CParticleDescription >& token, NEvaluator::CVarContext& ctx) {
  if (x209_2_ && static_cast< const CGenDescription* >(*token)->mSystem.xc0_5_) {
    return;
  }
  ConstructChildParticleSystem(token, nullptr, ctx);
}

static void SpawnKeyframed(NEvaluator::CVarContext& ctx, const CSpawnSystemKeyframeEntry::TInfos* infos, void* user) {
  static_cast< CElementGen* >(user)->SpawnKeyframedChildSystems(ctx, *infos);
}

void CElementGen::SpawnChildSystems(NEvaluator::CVarContext& ctx) {
  if (mTime <= x1b0_) {
    return;
  }
  const CGenDescription::SChildSystems& systems = mGenDescription->mChildSystems;
  if (systems.x60_ != nullptr && mTime == mLifetime) {
    int count = 1;
    if (systems.x68_.get() != nullptr) {
      systems.x68_->GetValue(ctx, 0, count);
    }
    if (count > 0) {
      mChildren.reserve_more(count, 4);
      for (int i = 0; i < count; ++i) {
        SpawnChild(*mGenDescription->mChildSystems.x60_, ctx);
      }
    }
  }
  if (mTime >= mLifetime) {
    return;
  }
  if (mGenDescription->mChildSystems.x48_ != nullptr) {
    const NEvaluator::SAddVarAddress& start = mGenDescription->mChildSystems.x58_;
    if (mTime == (start.mHasId ? ctx.Var< int >(start) : 0)) {
      int count = 1;
      if (mGenDescription->mChildSystems.x50_.get() != nullptr) {
        mGenDescription->mChildSystems.x50_->GetValue(ctx, mTime, count);
      }
      if (count > 0) {
        mChildren.reserve_more(count, 4);
        for (int i = 0; i < count; ++i) {
          SpawnChild(*mGenDescription->mChildSystems.x48_, ctx);
        }
      }
    }
  }
  if (mGenDescription->mChildSystems.x70_ != nullptr && mEmitting) {
    const NEvaluator::SAddVarAddress& start = mGenDescription->mChildSystems.x7c_;
    const int first = start.mHasId ? ctx.Var< int >(start) : 16;
    if (mTime >= first) {
      const NEvaluator::SAddVarAddress& period = mGenDescription->mChildSystems.x78_;
      const int ticks = period.mHasId ? rstl::max_val(ctx.Var< int >(period), 1) : 16;
      if ((mTime - first) % ticks == 0) {
        SpawnChild(*mGenDescription->mChildSystems.x70_, ctx);
      }
    }
  }
  if (mGenDescription->mChildSystems.mSwoosh != nullptr) {
    const NEvaluator::SAddVarAddress& start = mGenDescription->mChildSystems.x88_;
    if (mTime == (start.mHasId ? ctx.Var< int >(start) : 0)) {
      ConstructChildParticleSystem(*mGenDescription->mChildSystems.mSwoosh, nullptr, ctx);
    }
  }
  if (mGenDescription->mChildSystems.mElectric != nullptr) {
    const NEvaluator::SAddVarAddress& start = mGenDescription->mChildSystems.x98_;
    if (mTime == (start.mHasId ? ctx.Var< int >(start) : 0)) {
      ConstructChildParticleSystem(*mGenDescription->mChildSystems.mElectric, nullptr, ctx);
    }
  }
  const rstl::vector< CSpawnSystemKeyframeData* >& keyframes = mGenDescription->mChildSystems.mKeyframes;
  for (auto it = keyframes.begin(); it != keyframes.end(); ++it) {
    (*it)->Update(ctx, mTime, SpawnKeyframed, this);
  }
  x1b0_ = mTime;
}

// How many come out in this tick; the rest is kept for the next.
inline float CElementGen::GetDueParticles(NEvaluator::CVarContext& ctx) {
  float rate = 0.f;
  mGenDescription->mEmitter.mRate->GetValue(ctx, mTime, rate);
  return mGeneratorRemainder + CMath::FastMax(0.f, rate * mGeneratorRateScalar);
}

bool CElementGen::TickSystem_Node(NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Update(ctx, mVars.get());
  const CVector3f& scale = *mVelocityContext->mGlobal.mScale;
  mVelocityContext->mGlobal.mInverseScale.SetX(FastReciprocalF(scale.GetX()));
  mVelocityContext->mGlobal.mInverseScale.SetY(FastReciprocalF(scale.GetY()));
  mVelocityContext->mGlobal.mInverseScale.SetZ(FastReciprocalF(scale.GetZ()));
  if (mParticleCount != 0) {
    UpdateExistingParticles(ctx);
  }
  if (mGenDescription->mEmitter.x20_.get() != nullptr) {
    bool emit = true;
    mGenDescription->mEmitter.x20_->GetValue(ctx, mTime, emit);
    if (mEmit != emit) {
      SetParticleEmission(emit, kR_No);
    }
  }
  if (mEmitting && !mGenDescription->mEmitter.mIsCodeControlled && mParticleCount < mMaxParticles) {
    const float due = GetDueParticles(ctx);
    mGeneratorRemainder = due;
    if (due >= 1.f) {
      const int count = int(due);
      mGeneratorRemainder = due - float(count);
      CreateNewParticles(ctx, count, GetVar< CVector3f >(mGenDescription->mEmitterVelocityVar));
    }
  }
  EndTick(ctx);
  mVelocityContext->mTime = mTime;
  if (mTime >= mLifetime) {
    mEmitting = false;
    x208_3_ = false;
  }
  return true;
}

// The game inlines this; the name is a guess.
static inline void ReadSizes(const CGenDescription::SParticle& description, NEvaluator::CVarContext& ctx, int age,
                             NParticle::CParticle& particle) {
  if (description.mSize.get() != nullptr) {
    description.mSize->GetValue(ctx, age, particle.mLineLengthOrSize);
  }
  if (description.x50_.get() != nullptr) {
    description.x50_->GetValue(ctx, age, particle.mSecondarySize);
  } else {
    particle.mSecondarySize = particle.mLineLengthOrSize;
  }
  if (description.mRotation.get() != nullptr) {
    description.mRotation->GetValue(ctx, age, particle.mLineWidthOrRota);
  }
}

void CElementGen::UpdateExistingParticles(NEvaluator::CVarContext& ctx) {
  mGenericParticleCount = 0;
  ctx.mVars[NEvaluator::kVC_Particle] = mParticleVars.get();
  int i = 0;
  while (i < mParticleCount) {
    NParticle::CParticle& particle = mParticles.get()[i];
    if (particle.mEndTime + int(mGenDescription->mParticle.x1c_1_) <= mTime) {
      RemoveParticle(particle, i);
      continue;
    }
    ctx.mParticle = &particle;
    const int age = mTime - particle.mStartTime;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], age, particle.mEndTime - particle.mStartTime);
    if (const CAddVarSystem* const system = mGenDescription->mParticleVars.get()) {
      float* const vars = mParticleVars.get() + system->GetVarCount() * i;
      ctx.mVars[NEvaluator::kVC_Particle] = vars;
      if (mHasParticleVarUpdates) {
        system->_Update_Particle(ctx, age, vars);
      }
    }
    particle.mPrevPos = particle.mPos;
    if (mGenDescription->mParticle.mVelocity->ApplyVelocity(ctx, mVelocityContext, &particle)) {
      RemoveParticle(particle, i);
      continue;
    }
    ++mGenericParticleCount;
    ReadSizes(mGenDescription->mParticle, ctx, age, particle);
    if (mColorElement != nullptr) {
      mColorElement->GetValue(ctx, age, particle.mColor);
    }
    ++i;
  }
  if (mParticleCount > 0) {
    for (auto it = mModifiers.begin(); it != mModifiers.end(); ++it) {
      if ((*it)->UpdateWarp()) {
        NParticle::CParticle* const particles = mParticles.get();
        (*it)->ModifyParticles(mParticleCount, sizeof(NParticle::CParticle), &particles->mEndTime, &particles->mPrevPos,
                               &particles->mPos, &particles->mVel, &particles->mColor,
                               &particles->mLineLengthOrSize, &particles->mLineWidthOrRota);
      }
    }
  }
}

void CElementGen::CreateNewParticles(NEvaluator::CVarContext& ctx, int count, const CVector3f& velocity) {
  const int number = rstl::min_val(int(mMaxParticles) - mParticleCount, count);
  if (number == 0) {
    return;
  }
  CVector3f inherited(CVector3f::skZeroVector);
  if (mGenDescription->mEmitter.mInheritedVelocity.get() != nullptr) {
    inherited = velocity;
    if (mGenDescription->mEmitter.x38_.mHasId) {
      const float limit = GetVar< float >(mGenDescription->mEmitter.x38_);
      const float magSq = inherited.MagSquared();
      if (magSq > limit * limit) {
        inherited = inherited * (limit * CMath::InvSqrtF(magSq));
      }
    }
    float part = 0.f;
    mGenDescription->mEmitter.mInheritedVelocity->GetValue(ctx, mTime, part);
    inherited = inherited * part;
  }

  CCoords coords(GetVar< CQuaternion >(mDescription->mEmitterRotationVar), CVector3f::skOneVector,
                 GetVar< CVector3f >(mDescription->mEmitterTranslationVar));
  // Those of one tick are spread along the way that the emitter came.
  CVector3f step(CVector3f::skZeroVector);
  if (count > 1 && mGenDescription->mEmitter.x4a_3_ && velocity.Magnitude() > 1.1920929e-07f) {
    step = velocity * FastReciprocalF(float(count + 1));
    coords.mTranslation = coords.mTranslation - step * float(count);
  }

  const int sortMode = mGenDescription->GetSortMode();
  CVector3f axis;
  if (sortMode == skSortByDepth) {
    const NEvaluator::SAddVarAddress& own = mGenDescription->mSystem.x70_;
    axis = own.mHasId ? GetVar< CVector3f >(own) : GenerateSortAxisFromCamera(ctx);
  }

  rstl::optional_object< CRefCoords > systemCoords;
  bool spawns = false;
  bool isIdentity = false;
  if (const TLockedToken< CParticleDescription >* const child = mGenDescription->mChildSystems.x38_) {
    if (!(x209_2_ && (*child)->mType == NParticle::kPT_Element &&
          static_cast< const CGenDescription* >(**child)->mSystem.xc0_5_)) {
      systemCoords = CRefCoords(GetVar< CQuaternion >(mDescription->mSystemRotationVar),
                                GetVar< CVector3f >(mDescription->mSystemScaleVar),
                                GetVar< CVector3f >(mDescription->mSystemTranslationVar));
      isIdentity = IsIdentity((*systemCoords).mRotation, (*systemCoords).mScale, (*systemCoords).mTranslation);
      spawns = true;
    }
  }

  CBasics::FastZeroMemory(&mParticles.get()[mParticleCount], size_t(long(number * int(sizeof(NParticle::CParticle)))));
  for (int i = 0; i < number; ++i) {
    const int index = mParticleCount++;
    if (mGenDescription->mParticle.mTransformed.x58_4_) {
      mRotations.get()[index] = coords.mRotation;
    }
    NParticle::CParticle& particle = mParticles.get()[index];
    particle.mStartTime = mTime;
    particle.mEndTime = 0;
    particle.mLineLengthOrSize = 0.f;
    particle.mSecondarySize = 0.f;
    particle.mLineWidthOrRota = 0.f;
    particle.mColor = CColor4f16::White();
    mGenDescription->mParticle.mLifetime->GetValue(ctx, 0, particle.mEndTime);
    ctx.mParticle = &particle;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], 0, particle.mEndTime);
    particle.mEndTime += mTime;
    if (mHasParticleVars) {
      InitAdditionalParticleInfo(ctx, index, 0);
    }
    if (mGenDescription->mEmitter.mEmitter.get() != nullptr) {
      mGenDescription->mEmitter.mEmitter->GetValue(ctx, mTime, particle.mPos, particle.mVel);
      particle.mPos = coords.Transform(particle.mPos);
    } else {
      particle.mPos = coords.mTranslation;
      particle.mVel = mGenDescription->GetDefaultParticleVelocity();
    }
    if (mGenDescription->mEmitter.x4a_2_) {
      particle.mVel = coords.TransformVelocity(particle.mVel);
    }
    particle.mPrevPos = particle.mPos;
    if (sortMode == skSortByDepth) {
      InsertParticleIntoSortedList(particle, index, axis);
    }
    particle.mVel = inherited + particle.mVel;
    if (mGenDescription->mParticle.mSprite.x3d_ == 1) {
      const NEvaluator::SAddVarAddress& up = mGenDescription->mParticle.mSprite.x30_;
      if (ctx.mVars[up.mContext] != nullptr) {
        CVector3f& direction = ctx.Var< CVector3f >(up);
        direction = particle.mVel.IsNormalizable()
                        ? particle.mVel.AsNormalized()
                        : GetVar< CQuaternion >(mDescription->mEmitterRotationVar).GetForwardVector();
      }
    }
    if (mColorElement != nullptr) {
      mColorElement->GetValue(ctx, 0, particle.mColor);
    }
    ReadSizes(mGenDescription->mParticle, ctx, 0, particle);
    ++mTotalParticlesCreated;
    if (mGenDescription->mParticle.mVelocityMods.x48_1_ &&
        mGenDescription->mParticle.mVelocity->ApplyVelocity(ctx, mVelocityContext, &particle)) {
      RemoveParticle(particle, index);
      coords.mTranslation = step + coords.mTranslation;
      continue;
    }
    if (spawns) {
      ConstructParticleSpawnedChildSystem(ctx, particle, index, *systemCoords, isIdentity);
    }
    coords.mTranslation = step + coords.mTranslation;
    ++mGenericParticleCount;
  }
}

bool CElementGen::TickSystem_Complete(NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Update(ctx, mVars.get());
  const CVector3f& scale = *mVelocityContext->mGlobal.mScale;
  mVelocityContext->mGlobal.mInverseScale.SetX(FastReciprocalF(scale.GetX()));
  mVelocityContext->mGlobal.mInverseScale.SetY(FastReciprocalF(scale.GetY()));
  mVelocityContext->mGlobal.mInverseScale.SetZ(FastReciprocalF(scale.GetZ()));
  if (mParticleCount != 0) {
    UpdateExistingParticles(ctx);
  }
  if (mGenDescription->mEmitter.x20_.get() != nullptr) {
    bool emit = true;
    mGenDescription->mEmitter.x20_->GetValue(ctx, mTime, emit);
    if (mEmit != emit) {
      SetParticleEmission(emit, kR_No);
    }
  }
  if (mEmitting && !mGenDescription->mEmitter.mIsCodeControlled && mParticleCount < mMaxParticles) {
    const float due = GetDueParticles(ctx);
    mGeneratorRemainder = due;
    if (due >= 1.f) {
      const int count = int(due);
      mGeneratorRemainder = due - float(count);
      CreateNewParticles(ctx, count, GetVar< CVector3f >(mGenDescription->mEmitterVelocityVar));
    }
  }
  if (mGenDescription->mChildSystems.mSpawns) {
    for (CComponentInstance** it = mComponents.begin(); it != mComponents.end(); ++it) {
      if (*it != nullptr) {
        (*it)->Update(ctx);
      }
    }
    SpawnChildSystems(ctx);
  }
  if (mGenDescription->mAudioEvents.get() != nullptr) {
    CreateAudioEventsForCurrentTime(mLifetime);
  }
  EndTick(ctx);
  mVelocityContext->mTime = mTime;
  if (mTime >= mLifetime) {
    mEmitting = false;
    x208_3_ = false;
  }
  return true;
}

bool CElementGen::TickSystem_Light(NEvaluator::CVarContext& ctx) {
  SetCurrentTime(ctx);
  mGenDescription->mSystemVars->Update(ctx, mVars.get());
  mLight->Update(ctx, *this);
  EndTick(ctx);
  if (mTime >= mLifetime) {
    mEmitting = false;
    x208_3_ = false;
  }
  return true;
}

bool CElementGen::SystemHasLight() const { return mLight.get() != nullptr; }
double CElementGen::GetEmitterTimeSeconds() const { return mTimeLeft * CParticleValues::skTickPerSecondInv; }

CAABox CElementGen::GetTransformedSleepBounds() const {
  return mGenDescription->mParticle.mRender.mSleepBounds->GetTransformedAABox(BuildCombinedSystemEmitterTransform());
}

void CElementGen::AddParticleChildSystemBounds(CAABoxOptional& bounds) const {
  for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
    if (it->mSystem.get() != nullptr) {
      const CAABoxOptional& own = it->mSystem->GetRenderBounds();
      if (own.valid()) {
        bounds.Accumulate(*own.get());
      }
    }
  }
}

void CElementGen::InitAdditionalParticleInfo(NEvaluator::CVarContext& ctx, uint index, int time) {
  float* const vars = mParticleVars.get() + int(mGenDescription->mParticleVars->GetVarCount() * index);
  ctx.mVars[NEvaluator::kVC_Particle] = vars;
  mGenDescription->mParticleVars->_Init_Particle(ctx, time, vars);
}

void CElementGen::RemoveParticle(NParticle::CParticle& particle, int index) {
  const int sortMode = mGenDescription->GetSortMode();
  const int count = mParticleCount;
  particle.mEndTime = -1;
  if (index + 1 == count) {
    mParticleCount = count - 1;
    if (sortMode == skSortByDepth) {
      short* const sorted = mSortedParticles.data();
      int i = 0;
      while (i < count && sorted[i] != index) {
        ++i;
      }
      for (; i + 1 < count; ++i) {
        sorted[i] = sorted[i + 1];
      }
      mSortedParticles.resize_uninitialized(count - 1);
    }
    if (mGenDescription->mChildSystems.x38_ != nullptr) {
      for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
        if (it->mIndex == index) {
          it->mIndex = -1;
          break;
        }
      }
    }
    return;
  }

  // The last one takes its place.
  const int last = count - 1;
  particle = mParticles.get()[last];
  mParticles.get()[last].mEndTime = -1;
  if (mGenDescription->mParticle.mTransformed.x58_4_) {
    mRotations.get()[mGenericParticleCount] = mRotations.get()[last];
  }
  if (mHasParticleVars) {
    const int vars = mGenDescription->mParticleVars->GetVarCount();
    float* const to = &mParticleVars.get()[long(mGenericParticleCount) * vars];
    const float* const from = &mParticleVars.get()[long(last) * vars];
    for (int i = 0; i < vars; ++i) {
      to[i] = from[i];
    }
  }
  mParticleCount = last;
  if (sortMode == skSortByDepth) {
    short* const sorted = mSortedParticles.data();
    int i = 0;
    for (; i < count; ++i) {
      if (sorted[i] == index) {
        break;
      }
      if (sorted[i] == last) {
        sorted[i] = short(index);
      }
    }
    for (; i + 1 < count; ++i) {
      if (sorted[i + 1] == last) {
        sorted[i + 1] = short(index);
      }
      sorted[i] = sorted[i + 1];
    }
    mSortedParticles.resize_uninitialized(last);
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    const int children = mParticleChildren.size();
    SIndexSystemPair* const pairs = mParticleChildren.data();
    bool searches = true;
    int i = 0;
    for (; i < children; ++i) {
      if (pairs[i].mIndex == index) {
        pairs[i].mIndex = -1;
        break;
      }
      if (pairs[i].mIndex == last) {
        pairs[i].mIndex = index;
        searches = false;
      }
    }
    if (searches) {
      for (++i; i < children; ++i) {
        if (pairs[i].mIndex == last) {
          pairs[i].mIndex = index;
          break;
        }
      }
    }
  }
}

CVector3f CElementGen::GenerateSortAxisFromCamera(NEvaluator::CVarContext& ctx) {
  const CTransform4f& camera = GetCameraTransform(ctx);
  const CQuaternion& rotation = GetVar< CQuaternion >(mDescription->mSystemRotationVar);
  if (mGenDescription->mParticle.mSprite.x3d_ == 0 && !mGenDescription->mParticle.mSprite.x30_.mHasId) {
    const CVector3f& scale = GetVar< CVector3f >(mDescription->mSystemScaleVar);
    const double total = double(scale.GetX() + scale.GetY() + scale.GetZ());
    const float average = __builtin_fabs(total + -3.0) < CParticleValues::skAvgScaleTotalIdentityThreshold
                              ? 1.f
                              : float(total * (1.0 / 3.0));
    // Turned to the camera. Nobody uses it here.
    CTransform4f sprites = camera.GetRotation() * CGraphicsMath::GetRetroToGfxSpaceTransform();
    sprites = CQuaternion(rotation.GetScalar(), -rotation.GetVector().GetX(), -rotation.GetVector().GetY(),
                          -rotation.GetVector().GetZ())
                  .BuildTransform4f() *
              sprites;
    sprites.ScaleBy(average);
    sprites = rotation.BuildTransform4f(GetVar< CVector3f >(mDescription->mSystemTranslationVar)) * sprites;
  }
  CTransform4f view;
  CTransform4f::GetInverse(&view, camera);
  const CTransform4f system = view * rotation.BuildTransform4f(GetVar< CVector3f >(mDescription->mSystemTranslationVar),
                                                               GetVar< CVector3f >(mDescription->mSystemScaleVar));
  return system.GetRow(2);
}

void CElementGen::InsertParticleIntoSortedList(const NParticle::CParticle& particle, int index, const CVector3f& axis) {
  int next = -1; // the one just behind
  float nearest = 3.4028235e+38f;
  const float depth = CVector3f::Dot(axis, particle.mPos);
  for (int i = 0; i < mParticleCount - 1; ++i) {
    const float other = CVector3f::Dot(axis, mParticles.get()[i].mPos);
    if (other > depth && other < nearest) {
      nearest = other;
      next = i;
    }
  }
  const int count = mSortedParticles.size();
  mSortedParticles.resize_uninitialized(count + 1);
  int at = 0;
  if (next != -1) {
    at = -1;
    for (int i = 0; i < count; ++i) {
      if (mSortedParticles[i] == next) {
        at = i + 1;
        break;
      }
    }
  }
  if (count > 0) {
    for (int i = count; i > at; --i) {
      mSortedParticles[i] = mSortedParticles[i - 1];
    }
  }
  mSortedParticles[at] = short(index);
}

CParticleGen* CElementGen::ConstructParticleSpawnedChildSystem(NEvaluator::CVarContext& ctx,
                                                               const NParticle::CParticle& particle, int index,
                                                               const CRefCoords& coords, bool isIdentity) {
  if (mParticleChildren.capacity() == mParticleChildren.size()) {
    return nullptr;
  }
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  parms.mEmit = mEmit;
  parms.mCoords.mTranslation = isIdentity ? particle.mPos : coords.Transform(particle.mPos);
  parms.mModulationColor = reinterpret_cast< const int& >(mModulationColor);
  parms.mExternalData = mExternalData;
  parms.mLighting = mLighting;
  parms.mParent = this;
  parms.x0_6_ = x209_2_;
  parms.x0_7_ = mGenDescription->mSystem.xc0_6_ ? true : x209_3_;
  parms.mNoGroupNode = true;
  parms.mShutdownMode = mGenDescription->mPassOnShutdownMode ? mShutdownMode : NParticle::kSM_Default;
  const TLockedToken< CParticleDescription >& token = *mGenDescription->mChildSystems.x38_;
  parms.mSeed = NParticle::generate_random_seed_for_child_system(mSeed, token.GetObjectTag().GetId(), mTime,
                                                                 mParticleChildren.size());
  parms.mAreaAssetId = mAreaAssetId;
  parms.mOwnerId = mOwnerId;
  CParticleGen* const child = ConstructNewParticleSystem(mRenderNode->GetScene(), token, parms);
  child->SetGeneratorRateScalar(GetGeneratorRateScalar());
  mParticleChildren.emplace_back(index, rstl::single_ptr< CParticleGen >(child));
  return child;
}

void CElementGen::_CreateNewParticleAtPositionsIncludingChildren(int count, const CVector3f* positions) {
  if (mChildren.size() != 0) {
    NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
    SetCurrentTime(ctx);
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      if (*it != nullptr && (*it)->mDescription->mType == NParticle::kPT_Element) {
        CElementGen* const child = static_cast< CElementGen* >(*it);
        const int before = child->mParticleCountRecursive;
        child->_CreateNewParticleAtPositionsIncludingChildren(count, positions);
        const int after = child->mParticleCountRecursive;
        if (after > before) {
          mParticleCountRecursive += after - before;
        }
      }
    }
  }
  _CreateNewParticlesAtPositions(count, positions, nullptr);
}

void CElementGen::_CreateNewParticlesAtPositions(int count, const CVector3f* positions) {
  _CreateNewParticlesAtPositions(count, positions, nullptr);
}

void CElementGen::_CreateNewParticlesAtPositions(int count, const CVector3f* positions, const CVector3f* velocities) {
  const int number = rstl::min_val(int(mMaxParticles) - mParticleCount, count);
  if (number == 0) {
    return;
  }
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetCurrentTime(ctx);
  CBasics::FastZeroMemory(&mParticles.get()[mParticleCount], size_t(long(number * int(sizeof(NParticle::CParticle)))));
  for (int i = 0; i < number; ++i) {
    const int index = mParticleCount++;
    NParticle::CParticle& particle = mParticles.get()[index];
    particle.mStartTime = mTime;
    particle.mEndTime = 0;
    particle.mLineLengthOrSize = 0.f;
    particle.mSecondarySize = 0.f;
    particle.mLineWidthOrRota = 0.f;
    particle.mColor = CColor4f16::White();
    mGenDescription->mParticle.mLifetime->GetValue(ctx, 0, particle.mEndTime);
    ctx.mParticle = &particle;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], 0, particle.mEndTime);
    particle.mEndTime += mTime;
    particle.mPos = positions[i];
    particle.mPrevPos = positions[i];
    particle.mVel = velocities != nullptr ? velocities[i] : CVector3f::skZeroVector;
    if (mHasParticleVars) {
      InitAdditionalParticleInfo(ctx, index, 0);
    }
    if (mColorElement != nullptr) {
      mColorElement->GetValue(ctx, 0, particle.mColor);
    }
    ReadSizes(mGenDescription->mParticle, ctx, 0, particle);
    ++mTotalParticlesCreated;
    ++mGenericParticleCount;
    ++mParticleCountRecursive;
  }
}

void CElementGen::SpawnKeyframedChildSystems(NEvaluator::CVarContext& ctx, const TKeyframeInfos& infos) {
  for (auto it = infos.begin(); it != infos.end(); ++it) {
    const CParticleDescription* const description = **it->GetToken();
    if (description->mType == NParticle::kPT_Element &&
        static_cast< const CGenDescription* >(description)->mSystem.xc0_5_ && x209_2_) {
      continue;
    }
    for (int i = it->Occurrences().GetNumInstances(ctx); i > 0; --i) {
      ConstructChildParticleSystem(*it->GetToken(), it->GetComponent(), ctx);
    }
  }
}

CParticleGen* CElementGen::ConstructChildParticleSystem(const TLockedToken< CParticleDescription >& description,
                                                        const CComponentDescription* component,
                                                        NEvaluator::CVarContext& ctx) {
  CParticleGen* const child = CParticleGen::ConstructChildParticleSystem(description, component, ctx);
  if (child != nullptr && mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    child->MPT_SetGlobalTranslation(MPT_GetGlobalTranslation());
    child->MPT_SetGlobalOrientation(MPT_GetGlobalOrientation());
    child->MPT_SetGlobalScale(MPT_GetGlobalScale());
    child->MPT_SetTranslation(MPT_GetTranslation());
    child->MPT_SetOrientation(MPT_GetOrientation());
  }
  return child;
}

void CElementGen::ConstructChildSystemCoords(CParticleSystemParms& parms, NEvaluator::CVarContext& ctx) const {
  const CGenDescription::SChildSystems& systems = mGenDescription->mChildSystems;
  if (const CComponentInstance* const component = static_cast< const CComponentInstance* >(parms.x50_)) {
    const CMoverElement* const mover =
        static_cast< const CSpawnSystemComponentDescription& >(component->GetDescription()).GetMover();
    const NEvaluator::SAddVarAddress& position = mover->GetPositionAddlVarAddr();
    const NEvaluator::SAddVarAddress& rotation = mover->GetRotationAddlVarAddr();
    const NEvaluator::SAddVarAddress& scale = mover->GetScaleAddlVarAddr();
    ctx.mVars[NEvaluator::kVC_Component] = component->GetVars();
    parms.mCoords.mRotation = ctx.Var< CQuaternion >(rotation);
    parms.mCoords.mTranslation = ctx.Var< CVector3f >(position);
    parms.mCoords.mScale = ctx.Var< CVector3f >(scale);
  } else {
    parms.mCoords.mRotation = GetVar< CQuaternion >(systems.mRotationVar);
    parms.mCoords.mTranslation = GetVar< CVector3f >(systems.mTranslationVar);
    parms.mCoords.mScale = GetVar< CVector3f >(systems.mScaleVar);
  }
  parms.mColor = GetVar< CColor4f16 >(systems.mColorVar);
}

bool CElementGen::SetParticleEmission(bool emit, ERecursive recursive) {
  CParticleGen::SetParticleEmission(emit, recursive);
  if (mGenDescription->mChildSystems.x38_ != nullptr && recursive == kR_Yes) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->SetParticleEmission(emit, recursive);
      }
    }
  }
  mEmitting = x208_3_ && mEmit;
  return true;
}

void CElementGen::ResetSystemTimeRecursive() {
  CParticleGen::ResetSystemTimeRecursive();
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->ResetSystemTimeRecursive();
      }
    }
  }
}

bool CElementGen::ForceParticleCreation(int count, bool recursive) {
  const bool created = CParticleGen::ForceParticleCreation(count, recursive);
  if (mGenDescription->mParticle.mHasNoParticles) {
    return created;
  }
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetCurrentTime(ctx);
  int number = count;
  if (count == -1) {
    const float due = GetDueParticles(ctx);
    mGeneratorRemainder = due;
    number = 0;
    if (due >= 1.f) {
      number = int(due);
      mGeneratorRemainder = due - float(number);
    }
  }
  if (number > 0) {
    CreateNewParticles(ctx, number, GetVar< CVector3f >(mGenDescription->mEmitterVelocityVar));
  }
  mForcedCreation = true;
  return true;
}

void CElementGen::SetMaxLifetime(int ticks) {
  if (mLifetime > ticks) {
    mLifetime = ticks;
  }
  const int end = mTime + ticks;
  for (int i = 0; i < mParticleCount; ++i) {
    NParticle::CParticle& particle = mParticles.get()[i];
    if (particle.mEndTime > end) {
      particle.mEndTime = end;
    }
  }
  for (int i = 0; i < mChildren.size(); ++i) {
    mChildren[i]->SetMaxLifetime(ticks);
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->SetMaxLifetime(ticks);
      }
    }
  }
}

void CElementGen::DestroyParticles(ERecursive recursive) {
  if (recursive == kR_Yes) {
    CParticleGen::DestroyParticles(kR_Yes);
  }
  mParticleCount = 0;
  mSortedParticles.clear();
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      it->mIndex = -1;
    }
  }
  mGenericParticleCount = 0;
}

bool CElementGen::IsSystemDeletable() const { return (this->*mIsDeletable)(); }

bool CElementGen::IsSystemDeletable_Default() const {
  if (xa0_0_) {
    return true;
  }
  if (mParticleCount != 0 || !CParticleGen::IsSystemDeletable()) {
    return false;
  }
  const CGenDescription::SChildSystems& systems = mGenDescription->mChildSystems;
  if (systems.x38_ != nullptr && !AllParticleChildSystemsAreDeletable()) {
    return false;
  }
  if (mLifetime < mTime) {
    return true;
  }
  if (mTime < 2 || mEmitting) {
    return false;
  }
  for (auto it = systems.mKeyframes.begin(); it != systems.mKeyframes.end(); ++it) {
    if ((*it)->HasSystemsRemaining(mTime)) {
      return false;
    }
  }
  // Nothing left to start.
  if (systems.x48_ != nullptr && mTime <= (systems.x58_.mHasId ? GetVar< int >(systems.x58_) : 0)) {
    return false;
  }
  if (systems.x60_ != nullptr) {
    return false;
  }
  if (systems.x70_ != nullptr && mTime <= (systems.x7c_.mHasId ? GetVar< int >(systems.x7c_) : 0)) {
    return false;
  }
  if (systems.mSwoosh != nullptr && mTime <= (systems.x88_.mHasId ? GetVar< int >(systems.x88_) : 0)) {
    return false;
  }
  if (systems.mElectric != nullptr && mTime <= (systems.x98_.mHasId ? GetVar< int >(systems.x98_) : 0)) {
    return false;
  }
  return mGenDescription->mEmitter.x20_.get() == nullptr;
}

bool CElementGen::IsSystemDeletable_MP1() const {
  if (xa0_0_) {
    return true;
  }
  if (!CParticleGen::IsSystemDeletable()) {
    return false;
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr && !AllParticleChildSystemsAreDeletable()) {
    return false;
  }
  if (mLifetime >= mTime) {
    return false;
  }
  return mParticleCount == 0;
}

void CElementGen::FixLifetime() {
  const int last = mTime - 1;
  for (int i = 0; i < mParticleCount; ++i) {
    NParticle::CParticle& particle = mParticles.get()[i];
    if (last - particle.mStartTime < 0) {
      particle.mStartTime = last;
    }
  }
}

bool CElementGen::GetSystemEnabled() const { return mEnabled && mAwake; }
bool CElementGen::GetSystemLightsEnabled() const { return GetSystemEnabled() && mLightsEnabled; }

bool CElementGen::EnableSystem(bool enable) {
  if (enable == mEnabled) {
    return false;
  }
  mEnabled = enable;
  if (mLight.get() != nullptr) {
    mLight->SetActive(GetSystemLightsEnabled());
  }
  CParticleGen::EnableSystem(enable);
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->EnableSystem(enable);
      }
    }
  }
  return true;
}

void CElementGen::UpdateEnabledStateForRenderComponents() {
  if (mLight.get() != nullptr) {
    mLight->SetActive(GetSystemLightsEnabled());
  }
}

void CElementGen::EnableSystemDueToSleepDistance(bool enable) {
  if (enable == mAwake) {
    return;
  }
  mAwake = enable;
  if (mLight.get() != nullptr) {
    mLight->SetActive(GetSystemLightsEnabled());
  }
  CParticleGen::EnableSystemDueToSleepDistance(enable);
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->EnableSystemDueToSleepDistance(enable);
      }
    }
  }
}

bool CElementGen::EnableSystemLights(bool enable) {
  if (enable == mLightsEnabled) {
    return false;
  }
  mLightsEnabled = enable;
  if (mLight.get() != nullptr) {
    mLight->SetActive(GetSystemEnabled() && enable);
  }
  CParticleGen::EnableSystemLights(enable);
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        it->mSystem->EnableSystemLights(enable);
      }
    }
  }
  return true;
}

CAABoxOptional CElementGen::GetLightInfluenceBounds() const {
  CAABoxOptional bounds;
  if (mLight.get() != nullptr) {
    const CAABoxOptional own = mLight->GetInfluenceBounds();
    if (own.valid()) {
      bounds.Accumulate(*own.get());
    }
  }
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    const CAABoxOptional child = (*it)->GetLightInfluenceBounds();
    if (child.valid()) {
      bounds.Accumulate(*child.get());
    }
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        const CAABoxOptional child = it->mSystem->GetLightInfluenceBounds();
        if (child.valid()) {
          bounds.Accumulate(*child.get());
        }
      }
    }
  }
  return bounds;
}

void CElementGen::EnableSystemNonParticleRenderComponents(bool enable) { EnableSystemLights(enable); }

bool CElementGen::ShouldRender() const {
  if (mParticleCount != 0) {
    return true;
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr && it->mSystem->ShouldRender()) {
        return true;
      }
    }
  }
  return CParticleGen::ShouldRender();
}

bool CElementGen::HasAnyParticlesRecursive() const {
  if (mParticleCount != 0 || CParticleGen::HasAnyParticlesRecursive()) {
    return true;
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr && it->mSystem->HasAnyParticlesRecursive()) {
        return true;
      }
    }
  }
  return false;
}

int CElementGen::GetSystemCount() const {
  int count = CParticleGen::GetSystemCount();
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      if (it->mSystem.get() != nullptr) {
        count += it->mSystem->GetSystemCount();
      }
    }
  }
  return count;
}

void CElementGen::MPT_SetOrientation(const CTransform4f& xf) {
  const CQuaternion rotation = CQuaternion::FromMatrix(xf);
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CQuaternion >(mGenDescription->mEmitterRotationVar) = rotation;
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->MPT_SetOrientation(xf);
    }
  } else {
    SetExternalRotation(rotation);
  }
}

void CElementGen::MPT_SetTranslation(const CVector3f& translation) {
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CVector3f >(mGenDescription->mChildTranslation) = translation;
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->MPT_SetTranslation(translation);
    }
  } else {
    SetExternalTranslation(translation);
  }
}

void CElementGen::MPT_SetGlobalOrientation(const CTransform4f& xf) {
  const CQuaternion rotation = CQuaternion::FromMatrix(xf);
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CQuaternion >(mGenDescription->mSystemRotationVar) = rotation;
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->MPT_SetGlobalOrientation(xf);
    }
  } else {
    SetExternalRotation(rotation);
  }
}

void CElementGen::MPT_SetGlobalTranslation(const CVector3f& translation) {
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CVector3f >(mGenDescription->mSystemTranslationVar) = translation;
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->MPT_SetGlobalTranslation(translation);
    }
  } else {
    SetExternalTranslation(translation);
  }
}

void CElementGen::MPT_SetGlobalScale(const CVector3f& scale) {
  if (mGenDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CVector3f >(mGenDescription->mSystemScaleVar) = scale;
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->MPT_SetGlobalScale(scale);
    }
  } else {
    SetExternalScale(scale);
  }
}

void CElementGen::MPT_SetLocalScale(const CVector3f& scale) {}

CTransform4f CElementGen::MPT_GetOrientation() const {
  return GetVar< CQuaternion >(mGenDescription->mTransformMode == NParticle::kTM_Separate
                                   ? mGenDescription->mEmitterRotationVar
                                   : mGenDescription->mExternalRotation)
      .BuildTransform4f();
}
const CVector3f& CElementGen::MPT_GetTranslation() const {
  return GetVar< CVector3f >(mGenDescription->mTransformMode == NParticle::kTM_Separate
                                 ? mGenDescription->mChildTranslation
                                 : mGenDescription->mExternalTranslation);
}
CTransform4f CElementGen::MPT_GetGlobalOrientation() const {
  return GetVar< CQuaternion >(mGenDescription->mTransformMode == NParticle::kTM_Separate
                                   ? mGenDescription->mSystemRotationVar
                                   : mGenDescription->mExternalRotation)
      .BuildTransform4f();
}
const CVector3f& CElementGen::MPT_GetGlobalTranslation() const {
  return GetVar< CVector3f >(mGenDescription->mTransformMode == NParticle::kTM_Separate
                                 ? mGenDescription->mSystemTranslationVar
                                 : mGenDescription->mExternalTranslation);
}
const CVector3f& CElementGen::MPT_GetGlobalScale() const {
  return GetVar< CVector3f >(mGenDescription->mTransformMode == NParticle::kTM_Separate
                                 ? mGenDescription->mSystemScaleVar
                                 : mGenDescription->mExternalScale);
}

SVisorEffectDataResult CElementGen::MPT_GetVisorEffectData() {
  SVisorEffectDataResult result;
  if (mGenDescription->mSystem.mVisorEffect.mIsUsed) {
    NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
    SetCurrentTime(ctx);
    SVisorEffectData_MP1::ExtractCurrentData(ctx, mTime, mGenDescription->mSystem.mVisorEffect, result);
  }
  return result;
}

void CElementGen::MPT_EndLifetime() {
  mLifetime = 0;
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    CParticleGen* const child = *it;
    if (child->GetResType() == CGenDescription::ResType()) {
      static_cast< CElementGen* >(child)->MPT_EndLifetime();
    } else {
      child->SetParticleEmission(false, kR_Yes);
    }
  }
  if (mGenDescription->mChildSystems.x38_ != nullptr) {
    for (auto it = mParticleChildren.begin(); it != mParticleChildren.end(); ++it) {
      CParticleGen* const child = it->mSystem.get();
      if (child == nullptr) {
        continue;
      }
      if (child->GetResType() == CGenDescription::ResType()) {
        static_cast< CElementGen* >(child)->MPT_EndLifetime();
      } else {
        child->SetParticleEmission(false, kR_Yes);
      }
    }
  }
}

int CElementGen::GetTotalParticlesCreated() const { return mTotalParticlesCreated; }
bool CElementGen::GetParticleEmission() const { return mEmitting; }
float CElementGen::GetGeneratorRateScalar() const { return mGeneratorRateScalar; }
NParticle::EBlendMode CElementGen::GetBlendMode() const { return mGenDescription->mParticle.mRender.mBlendMode; }
rstl::optional_object< double > CElementGen::GetSystemLifetime() const {
  return rstl::optional_object< double >(double(mLifetime));
}
bool CElementGen::GetSystemLightsEnabledFlag() const { return mLightsEnabled; }

// From here on: what the scene nodes draw.

CParticleDynamicRenderState* CElementGen::AllocRenderState() {
  CParticleDynamicRenderState* state = mRenderStates.FindAvail();
  if (state == nullptr) {
    state = new CParticleDynamicRenderState;
    if (mMaxParticles != 0) {
      if (mGenDescription->mParticle.x1c_3_) {
        const int count = mMaxParticles;
        state->mModelCount = 0;
        state->mModelCapacity = count;
        if (count > 0) {
          state->mModels.set(TParticlePooledPtr< SModelParticleRenderData >::Alloc(
              count * int(sizeof(SModelParticleRenderData)), nullptr, false));
        }
      } else if (mGenDescription->mParticle.mPrimitiveType == NParticle::kPrT_Sprite) {
        state->mSprites.reset(SSpriteParticleRenderData::New(*mGenDescription, mMaxParticles));
      }
      if (mGenDescription->mStaticRenderState->HasCustomMaterial()) {
        state->mCustomMaterial.reset(new SParticleDynamicCustomMaterialData);
      }
    }
    mRenderStates.push_back_non_atomic(state);
  }
  return state;
}

// The game inlines these two; the names are guesses.
static inline CVector3f& MatrixRow(CTransform4f& xf, int row) {
  return *reinterpret_cast< CVector3f* >(const_cast< float* >(xf.GetRowPtr(row)));
}
static inline void ScaleColumns(CTransform4f& xf, const CVector3f& scale) {
  for (int i = 0; i < 3; ++i) {
    CVector3f& row = MatrixRow(xf, i);
    row = CVector3f(scale.GetX() * row.GetX(), scale.GetY() * row.GetY(), scale.GetZ() * row.GetZ());
  }
}

void CElementGen::SolveParticleTransform(const NEvaluator::CVarContext& ctx, CTransform4f& out,
                                         const NParticle::CParticle& particle, const CTransform4f& systemXf) {
  const int time = mTime - particle.mStartTime - 1;
  const CGenDescription::STransformedPrim& prim = mGenDescription->mParticle.mTransformed;
  bool solved = false;
  if (prim.x38_.get() != nullptr) {
    // It looks to where the element says.
    CVector3f& direction = MatrixRow(out, 2);
    direction = CVector3f::skZeroVector;
    prim.x38_->GetValue(ctx, time, direction);
    const float squared = direction.GetX() * direction.GetX() + direction.GetY() * direction.GetY() +
                          direction.GetZ() * direction.GetZ();
    if (squared > CParticleValues::skMinNormalizableMagSqd) {
      const float scale = CMath::InvSqrtF(squared);
      direction = CVector3f(scale * direction.GetX(), scale * direction.GetY(), scale * direction.GetZ());
      CVector3f& up = MatrixRow(out, 1);
      up = CVector3f::skUpVector;
      if (prim.x58_3_) {
        up = GetVar< CQuaternion >((*mDescription)->mEmitterRotationVar).Transform(CVector3f::skUpVector);
      }
      const float dot = up.GetX() * direction.GetX() + up.GetY() * direction.GetY() + up.GetZ() * direction.GetZ();
      CMatrix3f* const rows = reinterpret_cast< CMatrix3f* >(&out);
      if (!(1.f - __builtin_fabsf(dot) < 4.7683716e-07f)) {
        CParticleMath::CrossIntoMatrixRow(rows, 4, 8, 0);
        CParticleMath::CrossIntoMatrixRow(rows, 8, 0, 4);
      } else {
        MatrixRow(out, 0) = CVector3f::skLeftVector;
        CParticleMath::CrossIntoMatrixRow(rows, 8, 0, 4);
        CParticleMath::CrossIntoMatrixRow(rows, 4, 8, 0);
      }
      float* const m = const_cast< float* >(out.GetRowPtr(0));
      rstl::swap(m[1], m[4]);
      rstl::swap(m[2], m[8]);
      rstl::swap(m[6], m[9]);
      solved = true;
    }
  } else if (prim.x58_0_ || prim.x58_5_) {
    CQuaternion rotation = CQuaternion::sNoRotation;
    prim.mRotation->GetValue(ctx, time, rotation);
    out = rotation.BuildTransform4f();
    solved = true;
  } else if (prim.x58_4_) {
    out = mRotations.get()[int(&particle - mParticles.get())].BuildTransform4f();
    solved = true;
  }
  if (!solved) {
    out = GetVar< CQuaternion >((*mDescription)->mEmitterRotationVar).BuildTransform4f();
  }
  out.SetTranslation(particle.mPos);

  if (prim.x18_.get() != nullptr) {
    CVector3f offset = CVector3f::skZeroVector;
    prim.x18_->GetValue(ctx, time, offset);
    out.AddTranslation(out.Rotate(offset));
  }
  if (prim.mIsTurned) {
    CTransform4f turn;
    if (prim.mRotation.get() != nullptr) {
      CQuaternion rotation = CQuaternion::sNoRotation;
      prim.mRotation->GetValue(ctx, time, rotation);
      turn = rotation.BuildTransform4f();
    } else if (prim.mEulerRotation.get() != nullptr) {
      CVector3f angles = CVector3f::skZeroVector;
      prim.mEulerRotation->GetValue(ctx, time, angles);
      turn = CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(angles);
    } else {
      turn = prim.mConstantRotation.BuildTransform4f();
    }
    out = out * turn;
  }
  if (prim.x30_.get() != nullptr) {
    CVector3f scale = CVector3f::skZeroVector;
    prim.x30_->GetValue(ctx, time, scale);
    ScaleColumns(out, CVector3f(CMath::FastMax(scale.GetX(), 0.00390625f), CMath::FastMax(scale.GetY(), 0.00390625f),
                                CMath::FastMax(scale.GetZ(), 0.00390625f)));
  }
  if (prim.x40_.get() != nullptr) {
    CVector3f offset = CVector3f::skZeroVector;
    prim.x40_->GetValue(ctx, time, offset);
    out.SetTranslation(out * offset);
  }
  if (prim.x58_0_ && !prim.x58_5_) {
    // Its own rotation stays as it is.
    const CParticleDescription& description = **mDescription;
    const CVector3f& translation = GetVar< CVector3f >(description.mSystemTranslationVar);
    const CQuaternion& rotation = GetVar< CQuaternion >(description.mSystemRotationVar);
    out.LeftScaleSelfBy(GetVar< CVector3f >(description.mSystemScaleVar));
    out.SetTranslation(translation + rotation.TransformLocal(out.GetColumn(3)));
  } else {
    out = systemXf * out;
  }
}

// The game inlines this; the name is a guess.
static inline void GetTextureTransform(const IElement* transform, const NEvaluator::CVarContext& ctx,
                                       SUVTransform& out) {
  if (transform != nullptr) {
    transform->GetValue(ctx, 0, out);
  } else {
    out.mValid = false;
  }
}

void CElementGen::UpdateModelRenderState(NEvaluator::CVarContext& ctx, CParticleDynamicRenderState& state) {
  ctx.mParticle = mParticles.get();
  ctx.mVars[NEvaluator::kVC_Particle] = mParticleVars.get();
  const float* uv = mUVs.mUV;
  const float* indUV = mUVs.mIndUV;
  float* vars = nullptr;
  long varCount = 0;
  if (mGenDescription->mParticleVars.get() != nullptr) {
    vars = mParticleVars.get();
    varCount = mGenDescription->mParticleVars->GetVarCount();
  }
  const int count = mParticleCount;
  state.mModelCount = count;
  const CTransform4f systemXf = GetVar< CQuaternion >((*mDescription)->mSystemRotationVar)
                                    .BuildTransform4f(GetVar< CVector3f >((*mDescription)->mSystemTranslationVar),
                                                      GetVar< CVector3f >((*mDescription)->mSystemScaleVar));
  CBasics::FastZeroMemory(state.mModels.get(), long(count < 8 ? count : 8) * int(sizeof(SModelParticleRenderData)));
  const bool thresholding = mGenDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool colorIndexing = mGenDescription->GetColorIndexingDescriptionPtr() != nullptr;
  const bool opacityIndexing = mGenDescription->GetOpacityIndexingDescriptionPtr() != nullptr;

  for (long i = 0; i < count; ++i) {
    const NParticle::CParticle& particle = mParticles.get()[i];
    ctx.mParticle = &particle;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], mTime - particle.mStartTime - 1,
            particle.mEndTime - particle.mStartTime);
    ctx.mVars[NEvaluator::kVC_Particle] = vars;
    SModelParticleRenderData& model = state.mModels.get()[i];
    ctx.mRenderData = &model;
    model.mPosition = particle.mPos;
    model.mColor = particle.mColor;
    SolveParticleTransform(ctx, model.mTransform, particle, systemXf);
    const NEvaluator::SAddVarAddress& intensity = mGenDescription->mParticle.x38_;
    model.mIntensity = intensity.mHasId ? CMath::NeonMax(ctx.Var< float >(intensity), 0.f) : 1.f;
    model.mAlphaSlice =
        mGenDescription->HasAlphaArrayTexture() ? mGenDescription->GetAlphaArrayTextureSlice(ctx) : 0.f;
    if (mGenDescription->GetOpacityErosionAdditionalVariableAddress().mHasId) {
      model.mFadeIn = ctx.Var< float >(mGenDescription->GetOpacityErosionAdditionalVariableAddress());
    } else if (thresholding) {
      model.mFadeIn = ctx.Var< float >(
          mGenDescription->GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress());
      model.mFadeOut = ctx.Var< float >(
          mGenDescription->GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress());
    }
    if (colorIndexing) {
      model.mColorRow = ctx.Var< float >(mGenDescription->GetColorGradientRowValueAdditionalVariableAddress());
    }
    if (opacityIndexing) {
      model.mOpacityRow = ctx.Var< float >(mGenDescription->GetOpacityGradientRowValueAdditionalVariableAddress());
    }
    model.mStartTime = particle.mStartTime;
    mBoundsEval->AddParticle(ctx);

    const CGenDescription::SRender& render = mGenDescription->mParticle.mRender;
    if (mGenDescription->mParticle.x1c_5_) {
      model.mModel = 0;
      model.mUV = *reinterpret_cast< const SUVElementSet* >(uv);
      uv += mUVs.mUVStride;
      if (mGenDescription->IsIndirectTextured()) {
        model.mIndUV = *reinterpret_cast< const SUVElementSet* >(indUV);
        indUV += mUVs.mIndUVStride;
      }
      if (mGenDescription->HasDiffuseTexture()) {
        GetTextureTransform(render.mDiffuseTransform.get(), ctx, model.mDiffuseTransform);
        if (mGenDescription->HasAlphaTexture()) {
          GetTextureTransform(render.mAlphaTransform.get(), ctx, model.mAlphaTransform);
        }
        if (thresholding) {
          GetTextureTransform(render.mAnimatedThresholding->GetTransform(), ctx, model.mThresholdTransform);
        }
        if (colorIndexing) {
          GetTextureTransform(render.mColorIndexing->GetTransform(), ctx, model.mColorTransform);
        }
        if (opacityIndexing) {
          GetTextureTransform(render.mOpacityIndexing->GetTransform(), ctx, model.mOpacityTransform);
        }
      }
    } else {
      const CGenDescription::SModelPrim& prim = mGenDescription->mParticle.mModel;
      model.mModelLifetime = ctx.mVars[NEvaluator::kVC_Particle][prim.mLifetimeVar.mPlace];
      GetTextureTransform(render.mDiffuseTransform.get(), ctx, model.mDiffuseTransform);
      if (thresholding) {
        GetTextureTransform(render.mAnimatedThresholding->GetTransform(), ctx, model.mThresholdTransform);
      }
      if (colorIndexing) {
        GetTextureTransform(render.mColorIndexing->GetTransform(), ctx, model.mColorTransform);
      }
      if (opacityIndexing) {
        GetTextureTransform(render.mOpacityIndexing->GetTransform(), ctx, model.mOpacityTransform);
      }
      model.mModel = 0;
      if (prim.mModel->GetType() != NEvaluator::kET_ModelElementConstant) {
        SModelSelectionInfo selection;
        prim.mModel->GetValue(ctx, mTime - particle.mStartTime - 1, selection);
        model.mModel = short(selection.mIndex);
        if (model.mModel < 0 || model.mModel >= prim.mModelCount) {
          model.mModel = 0;
        }
      }
    }
    vars += varCount;
    // Eight at a time.
    const int left = count - 1 - int(i);
    if ((i & 7) == 7 && left != 0) {
      CBasics::FastZeroMemory(&model + 1, long(left < 8 ? left : 8) * int(sizeof(SModelParticleRenderData)));
    }
  }
  mBoundsEval->Finish(ctx);
  UpdateRenderStateEval(state, ctx);
}

// Whether each particle has its own.
static inline bool IsOfParticle(const NEvaluator::SAddVarAddress& address) {
  return address.mContext == NEvaluator::kVC_Particle;
}

void CElementGen::CopyPerSpriteDataToSpriteRenderData(SSpriteParticleRenderData& data,
                                                      NEvaluator::CVarContext& ctx) {
  data.mDiffuseTransforms.clear();
  data.mAlphaTransforms.clear();
  data.mThresholdTransforms.clear();
  data.mColorTransforms.clear();
  data.mOpacityTransforms.clear();
  data.mOffsets.clear();
  data.mIntensities.clear();
  data.mAlphaSlices.clear();
  data.mFades.clear();
  data.mColorRows.clear();
  data.mOpacityRows.clear();

  const CGenDescription::SParticle& particle = mGenDescription->mParticle;
  const IElement* const diffuse = particle.mRender.mDiffuseTransform.get();
  const IElement* const alpha = particle.mRender.mAlphaTransform.get();
  const bool threshold = mGenDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr &&
                         mGenDescription->HasThresholdTextureTransform();
  const bool color = mGenDescription->GetColorIndexingDescriptionPtr() != nullptr &&
                     mGenDescription->HasColorGradientTextureTransform();
  const bool opacity = mGenDescription->GetOpacityIndexingDescriptionPtr() != nullptr &&
                       mGenDescription->HasOpacityGradientTextureTransform();
  const bool offsets = particle.mSprite.x30_.mHasId && IsOfParticle(particle.mSprite.x30_);
  const bool intensities = particle.x38_.mHasId && IsOfParticle(particle.x38_);
  const bool alphaSlices = mGenDescription->HasPerParticleAlphaArrayTextureSlice();
  const bool erosion = mGenDescription->GetOpacityErosionAdditionalVariableAddress().mHasId &&
                       IsOfParticle(mGenDescription->GetOpacityErosionAdditionalVariableAddress());
  const bool fades =
      mGenDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr &&
      (IsOfParticle(mGenDescription->GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress()) ||
       IsOfParticle(mGenDescription->GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress()));
  const bool colorRows = mGenDescription->GetColorIndexingDescriptionPtr() != nullptr &&
                         IsOfParticle(mGenDescription->GetColorGradientRowValueAdditionalVariableAddress());
  const bool opacityRows = mGenDescription->GetOpacityIndexingDescriptionPtr() != nullptr &&
                           IsOfParticle(mGenDescription->GetOpacityGradientRowValueAdditionalVariableAddress());
  if (diffuse == nullptr && alpha == nullptr && !threshold && !color && !opacity && !offsets && !intensities &&
      !alphaSlices && !erosion && !fades && !colorRows && !opacityRows) {
    return;
  }

  float* vars = nullptr;
  long varCount = 0;
  if (mGenDescription->mParticleVars.get() != nullptr) {
    vars = mParticleVars.get();
    varCount = mGenDescription->mParticleVars->GetVarCount();
  }
  const int count = mParticleCount;
  if (diffuse != nullptr) {
    data.mDiffuseTransforms.resize_uninitialized(count);
  }
  if (alpha != nullptr) {
    data.mAlphaTransforms.resize_uninitialized(count);
  }
  if (threshold) {
    data.mThresholdTransforms.resize_uninitialized(count);
  }
  if (color) {
    data.mColorTransforms.resize_uninitialized(count);
  }
  if (opacity) {
    data.mOpacityTransforms.resize_uninitialized(count);
  }
  if (offsets) {
    data.mOffsets.resize_uninitialized(count);
  }
  if (intensities) {
    data.mIntensities.resize_uninitialized(count);
  }
  if (alphaSlices) {
    data.mAlphaSlices.resize_uninitialized(count);
  }
  if (erosion || fades) {
    data.mFades.resize_uninitialized(count);
  }
  if (colorRows) {
    data.mColorRows.resize_uninitialized(count);
  }
  if (opacityRows) {
    data.mOpacityRows.resize_uninitialized(count);
  }

  // The particle itself stays the first one in the context.
  for (int i = 0; i < count; ++i) {
    ctx.mVars[NEvaluator::kVC_Particle] = vars;
    const CGenDescription::SRender& render = mGenDescription->mParticle.mRender;
    if (diffuse != nullptr) {
      render.mDiffuseTransform->GetValue(ctx, 0, data.mDiffuseTransforms[i]);
    }
    if (alpha != nullptr) {
      render.mAlphaTransform->GetValue(ctx, 0, data.mAlphaTransforms[i]);
    }
    if (threshold) {
      render.mAnimatedThresholding->GetTransform()->GetValue(ctx, 0, data.mThresholdTransforms[i]);
    }
    if (color) {
      render.mColorIndexing->GetTransform()->GetValue(ctx, 0, data.mColorTransforms[i]);
    }
    if (opacity) {
      render.mOpacityIndexing->GetTransform()->GetValue(ctx, 0, data.mOpacityTransforms[i]);
    }
    if (offsets) {
      data.mOffsets[i] = ctx.Var< CVector3f >(mGenDescription->mParticle.mSprite.x30_);
    }
    if (intensities) {
      data.mIntensities[i] = CMath::NeonMax(ctx.Var< float >(mGenDescription->mParticle.x38_), 0.f);
    }
    if (alphaSlices) {
      data.mAlphaSlices[i] = mGenDescription->GetAlphaArrayTextureSlice(ctx);
    }
    if (erosion || fades) {
      if (erosion) {
        data.mFades[i].mFadeIn = ctx.Var< float >(mGenDescription->GetOpacityErosionAdditionalVariableAddress());
      } else if (fades) {
        data.mFades[i].mFadeIn = ctx.Var< float >(
            mGenDescription->GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress());
        data.mFades[i].mFadeOut = ctx.Var< float >(
            mGenDescription->GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress());
      }
    }
    if (colorRows) {
      data.mColorRows[i] =
          ctx.Var< float >(mGenDescription->GetColorGradientRowValueAdditionalVariableAddress());
    }
    vars += varCount;
    if (opacityRows) {
      data.mOpacityRows[i] =
          ctx.Var< float >(mGenDescription->GetOpacityGradientRowValueAdditionalVariableAddress());
    }
  }
}

void CElementGen::UpdateSpriteRenderState(NEvaluator::CVarContext& ctx, CParticleDynamicRenderState& state) {
  ctx.mParticle = mParticles.get();
  ctx.mVars[NEvaluator::kVC_Particle] = mParticleVars.get();
  state.mSprites->GatherData(mParticleCount, mParticles.get(), &mUVs);
  CopyPerSpriteDataToSpriteRenderData(*state.mSprites, ctx);
  const NEvaluator::SAddVarAddress& offset = mGenDescription->mParticle.mSprite.x30_;
  if (offset.mHasId && offset.mContext == NEvaluator::kVC_System) {
    state.mSprites->mOffset = ctx.Var< CVector3f >(offset);
  }
  const NEvaluator::SAddVarAddress& intensity = mGenDescription->mParticle.x38_;
  state.mSprites->mIntensity = intensity.mHasId && intensity.mContext == NEvaluator::kVC_System
                                   ? CMath::NeonMax(ctx.Var< float >(intensity), 0.f)
                                   : 1.f;
  state.mSprites->mAlphaSlice = mGenDescription->HasPerSystemAlphaArrayTextureSlice()
                                    ? mGenDescription->GetAlphaArrayTextureSlice(ctx)
                                    : 0.f;
  UpdateRenderStateEval(state, ctx);
}

void CElementGen::UpdateRenderStateEval(CParticleDynamicRenderState& state, NEvaluator::CVarContext& ctx) {
  if (mGenDescription->mSystem.x70_.mHasId) {
    state.mGlobalOffset = GetVar< CVector3f >(mGenDescription->mSystem.x70_);
  }
  const NEvaluator::SAddVarAddress& intensity = mGenDescription->mParticle.x38_;
  if (intensity.mHasId && intensity.mContext == NEvaluator::kVC_System) {
    state.mOpacity = CMath::NeonMax(ctx.Var< float >(intensity), 0.f);
  }
  if (mGenDescription->IsIndirectTextured() && mGenDescription->mParticle.mRender.x98_.get() != nullptr) {
    float value = 1.f;
    mGenDescription->mParticle.mRender.x98_->GetValue(ctx, mTime, value);
    state.xd8_ = value;
  }
}

// The game inlines these three; the names are guesses.
inline void CElementGen::UpdateGroupNode() {
  if (mUsesGroupNode && mGroupNode->mHasOwnNode) {
    mGroupNode->mNodes.Clear();
    AddChildSystemsToCollectionRecursive(mGroupNode);
    mGroupNode->mHasOwnNode = false;
  }
}
inline const CAABox& CElementGen::GetBoundsOrZero() const {
  return GetRenderBounds().valid() ? *GetRenderBounds() : CAABox::skZeroBox;
}
inline CParticleDynamicRenderState* CElementGen::MakeRenderState(NEvaluator::CVarContext& ctx) {
  CParticleDynamicRenderState* const state = AllocRenderState();
  state->mMaxParticles = mMaxParticles;
  state->mOrder = mSortedParticles;
  state->SetTransforms(*this);
  state->mUpdateTimeOffset = mUpdateTimeOffset;
  if (mGenDescription->mParticle.mRender.x94_.mHasId) {
    state->xdc_ = ctx.Var< float >(mGenDescription->mParticle.mRender.x94_);
  }
  state->SetSystemValues(*mGenDescription, ctx);
  if (mParticleCount > 0) {
    if (mGenDescription->mParticle.x1c_3_) {
      UpdateModelRenderState(ctx, *state);
    } else if (mGenDescription->mParticle.x1c_4_) {
      UpdateSpriteRenderState(ctx, *state);
    }
    if (state->mCustomMaterial.get() != nullptr) {
      state->mCustomMaterial->Update(ctx, mParticleCount, mParticleVars.get(),
                                     mGenDescription->mParticle.mRender.mSystemCustomMaterialData.get(),
                                     mGenDescription->mParticle.mRender.mParticleCustomMaterialData.get(),
                                     mGenDescription->mParticle.mRender.mTextureTransforms.get());
    }
  } else {
    if (state->mSprites.get() != nullptr) {
      state->mSprites->Clear();
    }
    state->mModelCount = 0;
    if (state->mCustomMaterial.get() != nullptr) {
      state->mCustomMaterial->Clear();
    }
  }
  return state;
}

void CElementGen::UpdateRenderState_Shell(NEvaluator::CVarContext& ctx) {
  UpdateGroupNode();
  mGroupNode->mBounds = GetBoundsOrZero();
}

void CElementGen::UpdateRenderState_Node(NEvaluator::CVarContext& ctx) {
  CParticleDynamicRenderState* const state = MakeRenderState(ctx);
  state->mBounds = GetBoundsOrZero();
  mNode->SetDynamicRenderState(state);
}

void CElementGen::UpdateRenderState_Complete(NEvaluator::CVarContext& ctx) {
  UpdateGroupNode();
  CParticleDynamicRenderState* const state = MakeRenderState(ctx);
  const CAABox& bounds = GetBoundsOrZero();
  if (mUsesGroupNode) {
    mGroupNode->mBounds = bounds;
  }
  state->mBounds = bounds;
  if (mNode.get() != nullptr) {
    mNode->SetDynamicRenderState(state);
  }
}

namespace NParticle {

SUVDataRaw::SUVDataRaw() : mUV(nullptr), mIndUV(nullptr) {}

SUVData::SUVData()
: mUV(CParticleValues::skDefaultUVs), mIndUV(CParticleValues::skDefaultUVs), mUVStride(0), mIndUVStride(0) {}

void SUVData::SetDynamicUV(const float* uv, int stride) {
  mUV = uv;
  mUVStride = stride;
}

void SUVData::SetDynamicIndUV(const float* uv, int stride) {
  mIndUV = uv;
  mIndUVStride = stride;
}

} // namespace NParticle
