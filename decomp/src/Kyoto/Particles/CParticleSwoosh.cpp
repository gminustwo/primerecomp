#include "Kyoto/Particles/CParticleSwoosh.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBoundsEval.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/SSwooshParticleRenderData.hpp"
#include "rstl/new.hpp"

static const int skForever = 0x1000000; // the name is a guess

int CParticleSwoosh::sSwooshAliveCount;

// The game inlines these; the names are guesses.
static inline void SetTime(NEvaluator::CVarContextTime& time, int now, int lifetime) {
  time.mTime = now;
  time.mLifetime = lifetime;
  time.mLifetimeReal = float(lifetime);
  time.UpdateLifetimeTweenValues(now);
}

static inline CBoundsEval* MakeBounds(const CSwooshDescription& description) {
  if (description.mNodeOffsets.get() != nullptr) {
    return new CBoundsSwooshWithOffsetsEval;
  }
  return new CBoundsSwooshEval;
}

static inline SSwooshData MakeEmptyNode() {
  SSwooshData node;
  node.mActive = false;
  node.mLeftRadius = 0.f;
  node.mRightRadius = 0.f;
  node.mTranslation = CVector3f::skZeroVector;
  node.mOffset = CVector3f::skZeroVector;
  node.mUseOffset = CVector3f::skZeroVector;
  node.mOrientation = CQuaternion::sNoRotation;
  node.mScale = CVector3f::skOneVector;
  node.mTime = 0;
  node.mColor = CColor4f16(0.f, 0.f, 0.f, 0.f);
  node.mStartTime = 0;
  node.mVelocity = CVector3f::skZeroVector;
  return node;
}

// The memory there is stays.
static inline void ResetNodes(TParticlePooledBuffer< SSwooshData >& nodes, int count) {
  nodes.clear();
  const SSwooshData empty = MakeEmptyNode();
  if (nodes.get() == nullptr) {
    nodes.Alloc(count, false);
  }
  for (int i = 0; i < count; ++i) {
    nodes.get()[i] = empty;
  }
}

inline bool CParticleSwoosh::UsesOwnTransforms() const {
  return mSwooshDescription->mTransformMode == NParticle::kTM_Separate;
}

inline int CParticleSwoosh::GetNodeVarCount() const {
  return mSwooshDescription->mParticleVars.get() != nullptr ? mSwooshDescription->mParticleVars->GetVarCount() : 0;
}

// Those made for an electric effect or beforehand don't get older by themselves.
inline bool CParticleSwoosh::DoNodesAge() const {
  return (!mIsForElectric && !mIsPreGenerating) || (mIsPreGenerating && mForceTick);
}

CParticleSwoosh::CParticleSwoosh(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                 const TLockedToken< CSwooshDescription >& description,
                                 const CParticleSystemParms& parms, int maxNodes)
: CParticleGen(scene, TLockedToken< CParticleDescription >(description), CSwooshDescription::ResType(), parms)
, mSwooshDescription(*description)
, mLifetime(0)
, mCurrentNode(-1)
, mExternalVelocity(CVector3f::skZeroVector)
, mAliveCount(0)
, mLastNode(-1)
, mTotalNodesCreated(0)
, mMaxNodes(128)
, mSleepDistanceSq(description->mSleepDistanceSq)
, mNodesDontAge(false)
, mForceTick(false)
, mAllowGaps(false)
, mCanSleep(mSleepDistanceSq > 0.f && !mNoGroupNode)
, mAwake(true)
, mIsForElectric(false)
, mIsPreGenerating(false) {
  InitBounds(parms);
  mDrawFlags = mSwooshDescription->mDrawFlags;
  __atomic_add_fetch(&sSwooshAliveCount, 1, __ATOMIC_ACQ_REL);
  if (mSwooshDescription->mSeed != 0) {
    mRandom.SetSeed(mSwooshDescription->mSeed);
  }

  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  if (mSwooshDescription->mLifetime.get() != nullptr) {
    mSwooshDescription->mLifetime->GetValue(ctx, 0, mLifetime);
    mLifetime = mLifetime < skForever ? mLifetime : skForever;
  } else {
    mLifetime = skForever;
  }
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  if (UsesOwnTransforms()) {
    GetVar< CQuaternion >(mSwooshDescription->mSystemRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mSwooshDescription->mSystemScaleVar) = CVector3f::skOneVector;
    GetVar< CVector3f >(mSwooshDescription->mSystemTranslationVar) = CVector3f::skZeroVector;
    GetVar< CQuaternion >(mSwooshDescription->mEmitterRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mSwooshDescription->mChildTranslation) = CVector3f::skZeroVector;
  }

  if (maxNodes >= 1) {
    mMaxNodes = maxNodes;
  } else if (mSwooshDescription->mNodeCount.get() != nullptr) {
    mSwooshDescription->mNodeCount->GetValue(ctx, 0, mMaxNodes);
  }
  if (!IsValid()) {
    return;
  }
  mSwooshDescription->mSystemVars->Init(ctx, mVars.get());
  ResetNodes(mNodes, mMaxNodes);
  InitAdditionalEval();
  if (mHasParticleVars) {
    mNodeVars.Alloc(mMaxNodes * mSwooshDescription->mParticleVars->GetVarCount());
  }
}

void CParticleSwoosh::InitBounds(const CParticleSystemParms&) {
  mBoundsEval.reset(MakeBounds(*mSwooshDescription));
}

bool CParticleSwoosh::IsValid() const { return mMaxNodes >= 2 && mSwooshDescription->mSides >= 2; }

CParticleSwoosh::~CParticleSwoosh() {
  __atomic_sub_fetch(&sSwooshAliveCount, 1, __ATOMIC_ACQ_REL);
}

static inline float MaxComponent(float max, const CVector3f& v) {
  max = CMath::FastMax(max, v.GetX());
  max = CMath::FastMax(max, v.GetY());
  return CMath::FastMax(max, v.GetZ());
}

float CParticleSwoosh::GetMaxSplineNodeOffset() const {
  const int stride = GetNodeVarCount();
  float max = 0.f;
  for (const NEvaluator::SAddVarAddress& address : *mSwooshDescription->mNodeOffsets) {
    if (address.mContext == NEvaluator::kVC_System) {
      max = MaxComponent(max, GetVar< CVector3f >(address));
    } else {
      for (int i = 0; i != mNodes.size(); ++i) {
        if (GetNode(i).mActive) {
          max = MaxComponent(max, *reinterpret_cast< const CVector3f* >(
                                      mNodeVars.get() + long(i) * stride + address.mPlace));
        }
      }
    }
  }
  return max;
}

CAABox CParticleSwoosh::GetTransformedSleepBounds() const {
  return mSwooshDescription->mSleepBounds->GetTransformedAABox(BuildCombinedSystemEmitterTransform());
}

bool CParticleSwoosh::GetSystemEnabled() const { return mEnabled && mAwake; }

bool CParticleSwoosh::EnableSystem(bool enable) {
  if (mEnabled == enable) {
    return false;
  }
  mEnabled = enable;
  CParticleGen::EnableSystem(enable);
  return true;
}

void CParticleSwoosh::EnableSystemDueToSleepDistance(bool enable) {
  if (mAwake != enable) {
    mAwake = enable;
    CParticleGen::EnableSystemDueToSleepDistance(enable);
  }
}

void CParticleSwoosh::CreateNewParticle(NEvaluator::CVarContext& ctx) {
  const int index = (mCurrentNode + 1) % mNodes.size();
  mCurrentNode = index;
  mLastNode = index;
  ActivateNode(GetNode(index));
  SSwooshData& node = GetNode(index);
  const int time = mIsForElectric ? mAliveCount - 1 : 0;
  ctx.mParticle = reinterpret_cast< const NParticle::CParticle* >(&node);
  SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], time, mMaxNodes - 1);
  if (mSwooshDescription->mUsesSwooshTime) {
    ctx.mSwooshTime->UpdateSwooshNodeLifetimeTweenValues(time);
  }
  node.mStartTime = mTime;
  node.mTime = time;
  const CAddVarSystem* const nodeVars = mSwooshDescription->mParticleVars.get();
  if (nodeVars != nullptr) {
    float* const vars = mNodeVars.get() + mCurrentNode * nodeVars->GetVarCount();
    ctx.mVars[NEvaluator::kVC_Particle] = vars;
    nodeVars->_Init_Particle(ctx, 0, vars);
  }

  node.mTranslation = GetVar< CVector3f >(mDescription->mEmitterTranslationVar);
  node.mOrientation = GetVar< CQuaternion >(mDescription->mEmitterRotationVar);
  if (mSwooshDescription->mOrientation.get() != nullptr) {
    mSwooshDescription->mOrientation->GetValue(ctx, 0, node.mOrientation);
  }
  if (mSwooshDescription->mScale.get() != nullptr) {
    mSwooshDescription->mScale->GetValue(ctx, 0, node.mScale);
  }
  if (mSwooshDescription->mVelocity.get() != nullptr) {
    mSwooshDescription->mVelocity->GetValue(ctx, 0, node.mVelocity);
    node.mVelocity =
        GetVar< CQuaternion >(mDescription->mEmitterRotationVar).Transform(node.mVelocity);
  } else {
    node.mVelocity = CVector3f::skZeroVector;
  }
  if (mSwooshDescription->mOffset.get() != nullptr) {
    mSwooshDescription->mOffset->GetValue(ctx, mTime, node.mOffset);
  }
  node.mUseOffset = node.mOffset;
  if (mSwooshDescription->mNodeOffset.get() != nullptr) {
    CVector3f offset;
    mSwooshDescription->mNodeOffset->GetValue(ctx, 0, offset);
    node.mUseOffset = node.mOffset + offset;
  }
  if (mSwooshDescription->mLeftRadius.get() != nullptr) {
    mSwooshDescription->mLeftRadius->GetValue(ctx, 0, node.mLeftRadius);
    node.mRightRadius = node.mLeftRadius;
  }
  if (mSwooshDescription->mRightRadius.get() != nullptr) {
    mSwooshDescription->mRightRadius->GetValue(ctx, 0, node.mRightRadius);
  }
  if (mSwooshDescription->mColor.get() != nullptr) {
    mSwooshDescription->mColor->GetValue(ctx, 0, node.mColor);
  } else {
    node.mColor = CColor4f16::White();
  }
  ++mTotalNodesCreated;
}

void CParticleSwoosh::InitialUpdate(NEvaluator::CVarContext& ctx) {
  mSwooshDescription->mSystemVars->Init(ctx, mVars.get());
  if (mSwooshDescription->mWarmupTicks != 0) {
    InternalUpdate(double(mSwooshDescription->mWarmupTicks) * (1.0 / 60.0), ctx);
  }
  mNeedsInit = false;
}

bool CParticleSwoosh::InternalUpdate(double dt, NEvaluator::CVarContext& ctx) {
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  double ticks = CalculateUpdateTicksRequired(ctx, dt, mSwooshDescription->mTimeScale);
  double now = double(mTime);
  if (mSwooshDescription->mUsesSwooshTime) {
    ctx.mSwooshTime = new (__builtin_alloca(sizeof(NEvaluator::CVarContextSwooshTime)))
        NEvaluator::CVarContextSwooshTime;
  }
  do {
    const double step = __builtin_elementwise_minimum(ticks, 1.0);
    if (mForceTick || (mTimeLeft - now) + step >= 1.0) { // not with a NaN
      SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
      mSwooshDescription->mSystemVars->Update(ctx, mVars.get());
      if (mSwooshDescription->mUsesSwooshTime) {
        int first = 0;
        const int count = GetPredictedAliveCount(first);
        ctx.mSwooshTime->mFirstNode = first;
        ctx.mSwooshTime->mNodeCount = float(count);
      }
      UpdateExisting(ctx);
      if (mTime >= mLifetime) {
        mEmit = false;
      }
      if (mEmit) {
        CreateNewParticle(ctx);
      }
      ++mTime;
      ++ctx.mTimes[NEvaluator::kVCT_System].mTime;
      UpdateCountdownTimerForShutdown();
      now += 1.0;
      mForceTick = false;
    }
    mTimeLeft += step;
    ticks -= step;
  } while (ticks != 0.0);
  return false;
}

int CParticleSwoosh::GetPredictedAliveCount(int& first) const {
  int count = mAliveCount;
  int expired = -1;
  int youngest = 0x7fffffff;
  if (mAliveCount > 0) {
    for (int i = 0; i != mNodes.size(); ++i) {
      const SSwooshData& node = GetNode(i);
      if (!node.mActive || !DoNodesAge()) {
        continue;
      }
      const int age = mTime - node.mStartTime;
      if (mNodesDontAge || age < mNodes.size()) {
        youngest = youngest < age ? youngest : age;
      } else {
        --count;
        expired = i;
      }
    }
  }
  if (mEmit && mTime < mLifetime) {
    const int next = (mCurrentNode + 1) % mNodes.size();
    if (next == expired || !GetNode(next).mActive) {
      ++count;
      youngest = 0;
    }
  }
  if (youngest != 0x7fffffff) {
    first = youngest;
  }
  return count;
}

// In the space of the emitter if the modifier wants it.
inline void CParticleSwoosh::ApplyVelocityMod(const NEvaluator::CVarContext& ctx, const IElement* modifier,
                                              bool isLocal, SSwooshData& node) const {
  if (modifier == nullptr) {
    return;
  }
  if (!isLocal) {
    modifier->GetValue(ctx, node.mTime, node.mVelocity, node.mTranslation);
    return;
  }
  const CQuaternion& rotation = GetVar< CQuaternion >(mDescription->mEmitterRotationVar);
  const CVector3f& translation = GetVar< CVector3f >(mDescription->mEmitterTranslationVar);
  CVector3f velocity = rotation.TransformInv(node.mVelocity);
  CVector3f place = rotation.TransformInv(node.mTranslation - translation);
  modifier->GetValue(ctx, node.mTime, velocity, place);
  node.mVelocity = rotation.Transform(velocity);
  node.mTranslation = translation + rotation.Transform(place);
}

void CParticleSwoosh::UpdateExisting(NEvaluator::CVarContext& ctx) {
  if (mAliveCount < 1) {
    return;
  }
  for (int i = 0; i < mNodes.size(); ++i) {
    SSwooshData& node = GetNode(i);
    if (!node.mActive) {
      continue;
    }
    if (DoNodesAge()) {
      node.mTime = mTime - node.mStartTime;
      if (!mNodesDontAge && node.mTime >= mNodes.size()) {
        DeactivateNode(node);
        continue;
      }
    }
    mLastNode = i;
    ctx.mTimes[NEvaluator::kVCT_Particle].UpdateLifetimeTweenValues(node.mTime);
    if (mSwooshDescription->mUsesSwooshTime) {
      ctx.mSwooshTime->UpdateSwooshNodeLifetimeTweenValues(node.mTime);
    }
    ctx.mParticle = reinterpret_cast< const NParticle::CParticle* >(&node);
    const CAddVarSystem* const nodeVars = mSwooshDescription->mParticleVars.get();
    if (nodeVars != nullptr) {
      float* const vars = mNodeVars.get() + nodeVars->GetVarCount() * i;
      ctx.mVars[NEvaluator::kVC_Particle] = vars;
      if (mHasParticleVarUpdates) {
        nodeVars->_Update_Particle(ctx, node.mTime, vars);
      }
    }
    if (mSwooshDescription->mOrientation.get() != nullptr) {
      mSwooshDescription->mOrientation->GetValue(ctx, node.mTime, node.mOrientation);
    }
    if (mSwooshDescription->mScale.get() != nullptr) {
      mSwooshDescription->mScale->GetValue(ctx, node.mTime, node.mScale);
    }
    ApplyVelocityMod(ctx, mSwooshDescription->mVelocityMod1.get(),
                     mSwooshDescription->mVelocityMod1IsLocal, node);
    ApplyVelocityMod(ctx, mSwooshDescription->mVelocityMod2.get(),
                     mSwooshDescription->mVelocityMod2IsLocal, node);
    if (node.mTime > 0) {
      node.mTranslation = node.mVelocity + mExternalVelocity + node.mTranslation;
    }
    if (mSwooshDescription->mNodeOffset.get() != nullptr) {
      CVector3f offset;
      mSwooshDescription->mNodeOffset->GetValue(ctx, node.mTime, offset);
      node.mUseOffset = node.mOffset + offset;
    }
    if (mSwooshDescription->mColor.get() != nullptr) {
      mSwooshDescription->mColor->GetValue(ctx, node.mTime, node.mColor);
    }
    if (mSwooshDescription->mLeftRadius.get() != nullptr) {
      mSwooshDescription->mLeftRadius->GetValue(ctx, node.mTime, node.mLeftRadius);
      node.mRightRadius = node.mLeftRadius;
    }
    if (mSwooshDescription->mRightRadius.get() != nullptr) {
      mSwooshDescription->mRightRadius->GetValue(ctx, node.mTime, node.mRightRadius);
    }
  }
}

CParticleDynamicRenderState* CParticleSwoosh::AllocRenderState() {
  CParticleDynamicRenderState* state = mRenderStates.FindAvail();
  if (state == nullptr) {
    state = new CParticleDynamicRenderState;
    SSwooshParticleRenderData* const swoosh = new SSwooshParticleRenderData;
    state->mSwoosh.reset(swoosh);
    swoosh->mNodes.Reserve(mMaxNodes);
    swoosh->mNodeOffsets.Reserve(mMaxNodes);
    if (mSwooshDescription->mStaticRenderState->HasCustomMaterial()) {
      state->mCustomMaterial.reset(new SParticleDynamicCustomMaterialData);
    }
    mRenderStates.push_back_non_atomic(state);
  }
  return state;
}

bool CParticleSwoosh::Update(double dt, NParticle::TUpdateFlags flags) {
  if (!IsValid()) {
    return false;
  }
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  ctx.mParticle = nullptr;
  SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], 0, mMaxNodes - 1);
  if (mNeedsInit) {
    InitialUpdate(ctx);
  } else if (mCanSleep) {
    EnableSystemDueToSleepDistance(GetDistanceSquaredToCamera(ctx) < mSleepDistanceSq);
    if (!mAwake) {
      return false;
    }
  }
  InternalUpdate(dt, ctx);
  mBoundsEval->Solve(ctx);
  if (flags.Has(NParticle::kUF_Default)) {
    UpdateRenderState(ctx);
  }
  if (mSwooshDescription->mEndsSystem.get() != nullptr) {
    bool ends = false;
    mSwooshDescription->mEndsSystem->GetValue(ctx, mTime, ends);
    if (ends) {
      xa0_0_ = true;
    }
  }
  mDeletable = IsSystemDeletable();
  return false;
}

static inline void GetTextureTransform(const NEvaluator::CVarContext& ctx, const IElement* element,
                                       SUVTransform& out) {
  if (element != nullptr) {
    element->GetValue(ctx, 0, out);
  } else {
    out.mValid = false;
  }
}

inline void CParticleSwoosh::GetTextureSpan(const NEvaluator::CVarContext& ctx, int& span) const {
  if (mSwooshDescription->mTextureSpan.get() != nullptr) {
    mSwooshDescription->mTextureSpan->GetValue(ctx, mTime, span);
  } else {
    span = 0;
  }
}

void CParticleSwoosh::UpdateRenderState(NEvaluator::CVarContext& ctx) {
  CParticleDynamicRenderState* const state = AllocRenderState();
  if (!ShouldRender()) {
    state->mSwoosh->Clear();
    if (state->mCustomMaterial.get() != nullptr) {
      state->mCustomMaterial->Clear();
    }
    return;
  }
  const rstl::single_ptr< SSwooshParticleRenderData >& swoosh = state->mSwoosh;
  swoosh->mNodes.Resize(mNodes.size());
  CBasics::FastMemCopyAndStore(swoosh->mNodes.get(), mNodes.get(),
                               long(mNodes.size()) * long(sizeof(SSwooshData)));
  if (state->mCustomMaterial.get() != nullptr) {
    state->mCustomMaterial->Update(ctx, mNodes.size(), mNodeVars.get(),
                                   mSwooshDescription->mSystemCustomMaterialData.get(),
                                   mSwooshDescription->mParticleCustomMaterialData.get(),
                                   mSwooshDescription->mTextureTransforms.get());
  }
  if (mSwooshDescription->mNodeOffsets.get() != nullptr) {
    const int stride = GetNodeVarCount();
    swoosh->mNodeOffsets.Resize(mAliveCount);
    const CSwooshDescription::TNodeOffsets& addresses = *mSwooshDescription->mNodeOffsets;
    int alive = 0;
    for (int i = 0; i != mNodes.size(); ++i) {
      if (!GetNode(i).mActive) {
        continue;
      }
      SSwooshNodeOffsets& offsets = swoosh->mNodeOffsets[alive];
      offsets.mCount = addresses.size();
      for (int j = 0; j != addresses.size(); ++j) {
        const NEvaluator::SAddVarAddress& address = addresses[j];
        const float* const vars = address.mContext == NEvaluator::kVC_System
                                      ? mVars.get()
                                      : mNodeVars.get() + long(i) * stride;
        offsets.mOffsets[j] = *reinterpret_cast< const CVector3f* >(vars + address.mPlace);
      }
      ++alive;
    }
  }
  CopyPerSwooshPointDataToSwooshRenderData(*swoosh, ctx);

  const NEvaluator::SAddVarAddress& intensity = mSwooshDescription->mIntensityVar;
  swoosh->mIntensity = intensity.mHasId && intensity.mContext == NEvaluator::kVC_System
                           ? CMath::NeonMax(ctx.Var< float >(intensity), 0.f)
                           : 1.f;
  swoosh->mCurrentNode = mCurrentNode;
  swoosh->mAliveCount = mAliveCount;
  swoosh->mAllowGaps = mAllowGaps;
  swoosh->mModulationColor = mModulationColor;
  if (mSwooshDescription->mBoneTranslationVar.mHasId) {
    swoosh->mBone.assign(SSwooshBone(GetVar< CVector3f >(mSwooshDescription->mBoneTranslationVar),
                                     GetVar< CQuaternion >(mSwooshDescription->mBoneRotationVar)));
  } else {
    swoosh->mBone.clear();
  }

  if (mSwooshDescription->mStaticRenderState->HasCustomMaterial()) {
    GetTextureSpan(ctx, swoosh->mTextureSpan);
    swoosh->SetWholeTexture();
  }
  if (mSwooshDescription->HasDiffuseTexture()) {
    mSwooshDescription->mDiffuse->GetValue(ctx, mTime, swoosh->mUV);
    if (IElement::IsArrayTextureEvaluator(mSwooshDescription->mDiffuse.get())) {
      swoosh->mDiffuseSlice = swoosh->mUV.mSlice;
      swoosh->SetWholeTexture();
    }
    GetTextureTransform(ctx, mSwooshDescription->mDiffuseTransform.get(), swoosh->mDiffuseTransform);
    if (mSwooshDescription->HasAlphaTexture()) {
      if (mSwooshDescription->HasAlphaArrayTexture()) {
        SUVElementSet uv = SUVElementSet::Default();
        mSwooshDescription->mAlpha->GetValue(ctx, mTime, uv);
        swoosh->mAlphaSlice = uv.mSlice;
      }
      GetTextureTransform(ctx, mSwooshDescription->mAlphaTransform.get(), swoosh->mAlphaTransform);
    }
    if (mSwooshDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr) {
      if (mSwooshDescription->HasThresholdTextureTransform()) {
        mSwooshDescription->mAnimatedThresholding->GetTransform()->GetValue(ctx, 0,
                                                                            swoosh->mThresholdTransform);
      } else {
        swoosh->mThresholdTransform.mValid = false;
      }
    }
    if (mSwooshDescription->GetColorIndexingDescriptionPtr() != nullptr) {
      if (mSwooshDescription->HasColorGradientTextureTransform()) {
        mSwooshDescription->mColorIndexing->GetTransform()->GetValue(ctx, 0, swoosh->mColorTransform);
      } else {
        swoosh->mColorTransform.mValid = false;
      }
    }
    if (mSwooshDescription->GetOpacityIndexingDescriptionPtr() != nullptr) {
      if (mSwooshDescription->HasOpacityGradientTextureTransform()) {
        mSwooshDescription->mOpacityIndexing->GetTransform()->GetValue(ctx, 0, swoosh->mOpacityTransform);
      } else {
        swoosh->mOpacityTransform.mValid = false;
      }
    }
    GetTextureSpan(ctx, swoosh->mTextureSpan);
  }
  if (mSwooshDescription->mTXUP && mAliveCount > 0) {
    // The texture stays where it is while nodes come and go.
    int span = 0;
    if (mSwooshDescription->mTextureSpan.get() != nullptr) {
      mSwooshDescription->mTextureSpan->GetValue(ctx, mTime, span);
    }
    if (span <= 0) {
      span = mNodes.size() > 1 ? mNodes.size() - 1 : 1;
    }
    const float offset = float(mTotalNodesCreated % span) / float(span);
    swoosh->mUV.mMinX -= offset;
    swoosh->mUV.mMaxX -= offset;
  }

  state->mBounds = GetRenderBounds().valid() ? *GetRenderBounds() : CAABox::skZeroBox;
  state->SetTransforms(*this);
  state->mUpdateTimeOffset = mUpdateTimeOffset;
  if (mSwooshDescription->mSoftFadeVar.mHasId) {
    state->xdc_ = ctx.Var< float >(mSwooshDescription->mSoftFadeVar);
  }
  state->SetSystemValues(*mSwooshDescription, ctx);
  mNode->SetDynamicRenderState(state);
}

void CParticleSwoosh::HACK_PreGenerate(int count) {
  mIsPreGenerating = true;
  mTime = 0;
  mTimeLeft = 0.0;
  const int nodes = mNodes.size() > count ? count : mNodes.size();
  for (int i = 0; i < nodes; ++i) {
    mForceTick = true;
    Update(0.0, NParticle::TUpdateFlags());
  }
  mEmit = false;
  mTime = 0;
}

void CParticleSwoosh::HACK_EnableAgingForPreGeneratedNodes() {
  mIsPreGenerating = false;
  for (int i = 0; i != mNodes.size(); ++i) {
    SSwooshData& node = GetNode(i);
    if (node.mActive) {
      node.mStartTime = mTime - node.mTime;
    }
  }
}

void CParticleSwoosh::HACK_InitForElectric() {
  mIsForElectric = true;
  HACK_EnableParticleSceneNodeProxyForElectric(false);
  for (int i = mNodes.size(); i > 0; --i) {
    mForceTick = true;
    Update(0.0, NParticle::TUpdateFlags(1 << NParticle::kUF_Default));
  }
  mEmit = false;
  mForceTick = true;
  mTime = 0;
  Update(0.0, NParticle::TUpdateFlags(1 << NParticle::kUF_Default));
  mTime = 0;
}

bool CParticleSwoosh::HACK_EnableParticleSceneNodeProxyForElectric(bool enable) {
  if (mEnabled == enable) {
    return false;
  }
  mEnabled = enable;
  mNode->SetActive(enable);
  return true;
}

void CParticleSwoosh::HACK_ReInitForElectric() {
  mNeedsInit = true;
  mForceTick = true;
  mTime = 0;
  Update(0.0, NParticle::TUpdateFlags(1 << NParticle::kUF_Default));
  mTime = 0;
}

void CParticleSwoosh::HACK_FullUpdateForPreGenerated(double dt) {
  Update(dt, NParticle::TUpdateFlags(1 << NParticle::kUF_Default));
}

void CParticleSwoosh::HACK_FullUpdateForElectric(double dt) {
  Update(dt, NParticle::TUpdateFlags(1 << NParticle::kUF_Default));
}

void CParticleSwoosh::HACK_PartialUpdateForElectric() {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  if (mSwooshDescription->mOrientsToView && mSwooshDescription->mOrientation.get() != nullptr) {
    const IElement* const orientation = mSwooshDescription->mOrientation.get();
    SSwooshData* node = mNodes.get();
    for (SSwooshData* const end = node + mNodes.size(); node != end; ++node) {
      if (node->mActive) {
        ctx.mParticle = reinterpret_cast< const NParticle::CParticle* >(node);
        orientation->GetValue(ctx, node->mTime, node->mOrientation);
      }
    }
  }
  mBoundsEval->Solve(ctx);
  UpdateRenderState(ctx);
}

void CParticleSwoosh::CopyPerSwooshPointDataToSwooshRenderData(SSwooshParticleRenderData& data,
                                                               NEvaluator::CVarContext& ctx) {
  const CSwooshDescription& description = *mSwooshDescription;
  data.ClearNodeValues();
  const bool hasErosion =
      description.GetOpacityErosionAdditionalVariableAddress().mHasId &&
      description.GetOpacityErosionAdditionalVariableAddress().mContext == NEvaluator::kVC_Particle;
  const bool hasThresholds =
      description.GetAnimatedThresholdingDescriptionPtr() != nullptr &&
      (description.GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress().mContext ==
           NEvaluator::kVC_Particle ||
       description.GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress().mContext ==
           NEvaluator::kVC_Particle);
  const bool hasColorRows =
      description.GetColorIndexingDescriptionPtr() != nullptr &&
      description.GetColorGradientRowValueAdditionalVariableAddress().mContext == NEvaluator::kVC_Particle;
  const bool hasOpacityRows =
      description.GetOpacityIndexingDescriptionPtr() != nullptr &&
      description.GetOpacityGradientRowValueAdditionalVariableAddress().mContext == NEvaluator::kVC_Particle;
  const bool hasIntensities = description.mIntensityVar.mHasId &&
                              description.mIntensityVar.mContext == NEvaluator::kVC_Particle;
  if (!hasIntensities && !hasErosion && !hasThresholds && !hasColorRows && !hasOpacityRows) {
    return;
  }
  const int stride = GetNodeVarCount();
  float* vars = mSwooshDescription->mParticleVars.get() != nullptr ? mNodeVars.get() : nullptr;
  if (hasIntensities) {
    data.mNodeIntensities.Resize(mAliveCount);
  }
  if (hasErosion || hasThresholds) {
    data.mNodeThresholds.Resize(mAliveCount);
  }
  if (hasColorRows) {
    data.mNodeColorRows.Resize(mAliveCount);
  }
  if (hasOpacityRows) {
    data.mNodeOpacityRows.Resize(mAliveCount);
  }
  int alive = 0;
  for (int i = 0; i != mNodes.size(); ++i, vars += stride) {
    ctx.mVars[NEvaluator::kVC_Particle] = vars;
    if (!GetNode(i).mActive) {
      continue;
    }
    if (hasIntensities) {
      data.mNodeIntensities[alive] =
          CMath::NeonMax(ctx.Var< float >(mSwooshDescription->mIntensityVar), 0.f);
    }
    if (hasErosion) {
      data.mNodeThresholds[alive].mFadeIn =
          ctx.Var< float >(mSwooshDescription->GetOpacityErosionAdditionalVariableAddress());
    } else if (hasThresholds) {
      data.mNodeThresholds[alive].mFadeIn = ctx.Var< float >(
          mSwooshDescription
              ->GetAnimatedThresholdingFadeInTestReferenceValueAdditionalVariableAddress());
      data.mNodeThresholds[alive].mFadeOut = ctx.Var< float >(
          mSwooshDescription
              ->GetAnimatedThresholdingFadeOutTestReferenceValueAdditionalVariableAddress());
    }
    if (hasColorRows) {
      data.mNodeColorRows[alive] =
          ctx.Var< float >(mSwooshDescription->GetColorGradientRowValueAdditionalVariableAddress());
    }
    if (hasOpacityRows) {
      data.mNodeOpacityRows[alive] =
          ctx.Var< float >(mSwooshDescription->GetOpacityGradientRowValueAdditionalVariableAddress());
    }
    ++alive;
  }
}

void CParticleSwoosh::SetExternalVelocity(const CVector3f& velocity) { mExternalVelocity = velocity; }

bool CParticleSwoosh::HasAnyParticlesRecursive() const { return mAliveCount > 1; }

bool CParticleSwoosh::IsSystemDeletable() const {
  if (xa0_0_) {
    return true;
  }
  if (mAliveCount > 1) {
    return false;
  }
  if (mLifetime < mTime) {
    return true;
  }
  return !mEmit && mTime > 1;
}

void CParticleSwoosh::DestroyParticles(ERecursive) {
  ResetNodes(mNodes, 0);
  mCurrentNode = 0;
  mAliveCount = 0;
  mTotalNodesCreated = 0;
}

void CParticleSwoosh::SetMaxLifetime(int ticks) {
  if (mLifetime > ticks) {
    mLifetime = ticks;
  }
}

bool CParticleSwoosh::ShouldRender() const {
  return mMaxNodes >= 2 && mAliveCount >= 2 && PassDrawFlags();
}

int CParticleSwoosh::WrapSwooshIndex(int count, int index) {
  while (index < 0) {
    index += count;
  }
  while (index >= count) {
    index -= count;
  }
  return index;
}

double CParticleSwoosh::GetEmitterTimeSeconds() const { return mTimeLeft; }

int CParticleSwoosh::GetFirstAliveSegment() const {
  if (mLastNode >= mAliveCount) {
    return mLastNode - mAliveCount;
  }
  return mNodes.size() + (mLastNode - mAliveCount);
}

rstl::optional_object< int > CParticleSwoosh::GetPrevSwooshPointIndex(int index) const {
  const int previous = WrapSwooshIndex(mNodes.size(), index + 1);
  if (GetNode(previous).mActive && GetNode(previous).mStartTime - GetNode(index).mStartTime == 1) {
    return previous;
  }
  return rstl::optional_object< int >();
}

rstl::optional_object< int > CParticleSwoosh::GetNextSwooshPointIndex(int index) const {
  const int next = WrapSwooshIndex(mNodes.size(), index - 1);
  if (GetNode(next).mActive && GetNode(index).mStartTime - GetNode(next).mStartTime == 1) {
    return next;
  }
  return rstl::optional_object< int >();
}

void CParticleSwoosh::MPT_SetAllowGaps(bool allow) { mAllowGaps = allow; }

void CParticleSwoosh::MPT_SetOrientation(const CTransform4f& xf) { MPT_SetSwooshOrientation(xf, true); }

void CParticleSwoosh::MPT_SetTranslation(const CVector3f& translation) {
  MPT_SetSwooshTranslation(translation, true);
}

void CParticleSwoosh::MPT_SetGlobalOrientation(const CTransform4f& xf) {
  const CQuaternion rotation = CQuaternion::FromMatrix(xf);
  if (UsesOwnTransforms()) {
    GetVar< CQuaternion >(mSwooshDescription->mSystemRotationVar) = rotation;
  } else {
    SetExternalRotation(rotation);
  }
}

void CParticleSwoosh::MPT_SetGlobalTranslation(const CVector3f& translation) {
  if (UsesOwnTransforms()) {
    GetVar< CVector3f >(mSwooshDescription->mSystemTranslationVar) = translation;
  } else {
    SetExternalTranslation(translation);
  }
}

void CParticleSwoosh::MPT_SetGlobalScale(const CVector3f& scale) {
  if (UsesOwnTransforms()) {
    GetVar< CVector3f >(mSwooshDescription->mSystemScaleVar) = scale;
  } else {
    SetExternalScale(scale);
  }
}

void CParticleSwoosh::MPT_SetLocalScale(const CVector3f&) {}

CTransform4f CParticleSwoosh::MPT_GetOrientation() const {
  return GetVar< CQuaternion >(UsesOwnTransforms() ? mSwooshDescription->mEmitterRotationVar
                                                   : mSwooshDescription->mExternalRotation)
      .BuildTransform4f();
}

const CVector3f& CParticleSwoosh::MPT_GetTranslation() const {
  return GetVar< CVector3f >(UsesOwnTransforms() ? mSwooshDescription->mChildTranslation
                                                 : mSwooshDescription->mExternalTranslation);
}

CTransform4f CParticleSwoosh::MPT_GetGlobalOrientation() const {
  return GetVar< CQuaternion >(UsesOwnTransforms() ? mSwooshDescription->mSystemRotationVar
                                                   : mSwooshDescription->mExternalRotation)
      .BuildTransform4f();
}

const CVector3f& CParticleSwoosh::MPT_GetGlobalTranslation() const {
  return GetVar< CVector3f >(UsesOwnTransforms() ? mSwooshDescription->mSystemTranslationVar
                                                 : mSwooshDescription->mExternalTranslation);
}

const CVector3f& CParticleSwoosh::MPT_GetGlobalScale() const {
  return GetVar< CVector3f >(UsesOwnTransforms() ? mSwooshDescription->mSystemScaleVar
                                                 : mSwooshDescription->mExternalScale);
}

void CParticleSwoosh::MPT_SetSwooshTranslation(const CVector3f& translation, bool updateNode) {
  if (UsesOwnTransforms()) {
    GetVar< CVector3f >(mSwooshDescription->mChildTranslation) = translation;
    if (updateNode) {
      GetNode(mCurrentNode).mTranslation = translation;
    }
  } else {
    SetExternalTranslation(translation);
  }
}

void CParticleSwoosh::MPT_SetSwooshOrientation(const CTransform4f& xf, bool updateNode) {
  const CQuaternion rotation = CQuaternion::FromMatrix(xf);
  if (UsesOwnTransforms()) {
    GetVar< CQuaternion >(mSwooshDescription->mEmitterRotationVar) = rotation;
    if (updateNode) {
      GetNode(mCurrentNode).mOrientation = rotation;
    }
  } else {
    SetExternalRotation(rotation);
  }
}

bool CParticleSwoosh::SystemHasLight() const { return false; }

NParticle::EBlendMode CParticleSwoosh::GetBlendMode() const { return mSwooshDescription->mBlendMode; }
