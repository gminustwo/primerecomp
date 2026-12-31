#include "Kyoto/Particles/CParticleElectric.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBoundsEval.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NParticleUtils.hpp"
#include "rstl/new.hpp"

static const int skForever = 0x1000000; // the name is a guess
static const double skTick = 1.0 / 60.0;

// The game inlines these; the names are guesses.
static inline void SetTime(NEvaluator::CVarContextTime& time, int now, int lifetime) {
  time.mTime = now;
  time.mLifetime = lifetime;
  time.mLifetimeReal = float(lifetime);
  time.UpdateLifetimeTweenValues(now);
}

static inline CColor4i ToColor4i(const CColor4f16& color) {
  return CColor4i(CMath::NeonMin(color.GetRed(), 1.f), CMath::NeonMin(color.GetGreen(), 1.f),
                  CMath::NeonMin(color.GetBlue(), 1.f), CMath::NeonMin(color.GetAlpha(), 1.f));
}

static inline void PlaceNodes(CParticleSwoosh& swoosh, const rstl::vector< CVector3f >& points) {
  int node = swoosh.GetCurrentNode();
  for (int i = 0; i < swoosh.GetNodeCount(); ++i) {
    node = (node + 1) % swoosh.GetNodeCount();
    swoosh.GetNode(node).mTranslation = points[i];
  }
}

static inline void SetNodeRadius(CParticleSwoosh& swoosh, float width, float scale) {
  const float radius = width * 0.5f * scale;
  for (int i = 0; i != swoosh.GetNodeCount(); ++i) {
    swoosh.GetNode(i).mLeftRadius = radius;
    swoosh.GetNode(i).mRightRadius = radius;
  }
}

inline void CParticleElectric::SetupChildParms(CParticleSystemParms& parms, const CToken& description) {
  parms.mExternalData = mExternalData;
  parms.mSeed = GenerateRandomSeedForChildSystem(description);
  parms.mShutdownMode = mElectricDescription->mPassOnShutdownMode ? mShutdownMode : NParticle::kSM_Default;
  parms.mParent = this;
  parms.mNoGroupNode = true;
}

inline void CParticleElectric::MakeSystems(TSystems& systems, const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const TToken< CGenDescription >& description) {
  systems.reserve(mMaxArcs);
  for (int i = 0; i < mMaxArcs; ++i) {
    CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
    SetupChildParms(parms, description);
    systems.push_back(rstl::auto_ptr< CElementGen >(
        new CElementGen(scene, TLockedToken< CGenDescription >(description), parms)));
    systems.back()->SetParticleEmission(false, kR_Yes);
  }
}

inline void CParticleElectric::MakeLineSwooshes(TSwooshes& swooshes, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  for (int i = 0; i < mMaxArcs; ++i) {
    swooshes.push_back(rstl::auto_ptr< CParticleSwoosh >(CreateSwooshForLineApproximation(scene)));
  }
}

inline void CParticleElectric::InitBounds() { mBoundsEval.reset(new CBoundsElectricEval); }

CParticleElectric::CParticleElectric(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const TLockedToken< CElectricDescription >& description,
                                     const CParticleSystemParms& parms)
: CParticleGen(scene, TLockedToken< CParticleDescription >(description), CElectricDescription::ResType(), parms)
, mElectricDescription(*description)
, mLifetime(0)
, mEmitterTime(0.0)
, mTranslation(CVector3f::skZeroVector)
, mOrientation(CTransform4f::skIdentity)
, mOrientationInverse(CTransform4f::skIdentity)
, mGlobalTranslation(CVector3f::skZeroVector)
, mGlobalOrientation(CTransform4f::skIdentity)
, mGlobalScale(1.f, 1.f, 1.f)
, mLocalScale(1.f, 1.f, 1.f)
, mCachedTransform(CTransform4f::skIdentity)
, x240_(0.f)
, mRenderTime(0.f)
, x248_(CVector3f::skZeroVector)
, x254_(CVector3f::skZeroVector)
, x260_(0.f)
, mSegmentCount(8)
, mMaxArcs(1)
, x26c_(0)
, mGeneratorRemainder(0.f)
, mSleepDistanceSq(description->mSleepDistanceSq)
, mModulation(uchar(255), uchar(255), uchar(255), uchar(255))
, mUsed(kMaxArcs, false)
, mEmitting(parms.mEmit)
, mHasStartSystems(false)
, mHasEndSystems(false)
, mHasSwooshes(false)
, mHasLines(false)
, mTransformChanged(true)
, mCanSleep(mSleepDistanceSq > 0.f && !mNoGroupNode)
, mAwake(true) {
  InitBounds();

  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  if (mElectricDescription->mTransformMode == NParticle::kTM_Separate) {
    GetVar< CQuaternion >(mElectricDescription->mSystemRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mElectricDescription->mSystemScaleVar) = CVector3f::skOneVector;
    GetVar< CVector3f >(mElectricDescription->mSystemTranslationVar) = CVector3f::skZeroVector;
    GetVar< CQuaternion >(mElectricDescription->mEmitterRotationVar) = CQuaternion::sNoRotation;
    GetVar< CVector3f >(mElectricDescription->mChildTranslation) = CVector3f::skZeroVector;
  }
  if (mElectricDescription->mLifetime.get() != nullptr) {
    mElectricDescription->mLifetime->GetValue(ctx, 0, mLifetime);
    mLifetime = mLifetime < skForever ? mLifetime : skForever;
  } else {
    mLifetime = skForever;
  }
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  mElectricDescription->mSystemVars->Init(ctx, mVars.get());
  if (mElectricDescription->mSegmentCount.get() != nullptr) {
    mElectricDescription->mSegmentCount->GetValue(ctx, mTime, mSegmentCount);
  }
  if (mElectricDescription->mLineCount.get() != nullptr) {
    mElectricDescription->mLineCount->GetValue(ctx, mTime, mMaxArcs);
  }
  if (mMaxArcs > kMaxArcs) {
    mMaxArcs = kMaxArcs;
  }

  if (mElectricDescription->mSwoosh.valid()) {
    mHasSwooshes = true;
    for (int i = 0; i < mMaxArcs; ++i) {
      CParticleSystemParms swooshParms(CParticleSystemParms::kSI_Default);
      SetupChildParms(swooshParms, *mElectricDescription->mSwoosh);
      mSwooshes.push_back(rstl::auto_ptr< CParticleSwoosh >(
          new CParticleSwoosh(scene, TLockedToken< CSwooshDescription >(*mElectricDescription->mSwoosh),
                              swooshParms, mSegmentCount + 1)));
      mSwooshes.back()->HACK_InitForElectric();
    }
  }
  ++mSegmentCount;
  mPoints = rstl::vector< CVector3f >(mSegmentCount, CVector3f::skZeroVector);
  mFractalVectors = rstl::vector< CVector3f >(mSegmentCount, CVector3f::skZeroVector);
  mFractalOffsets = rstl::vector< float >(mSegmentCount, 0.f);
  if (mElectricDescription->mStartParticles.valid()) {
    mHasStartSystems = true;
    MakeSystems(mStartSystems, scene, *mElectricDescription->mStartParticles);
  }
  if (mElectricDescription->mEndParticles.valid()) {
    mHasEndSystems = true;
    MakeSystems(mEndSystems, scene, *mElectricDescription->mEndParticles);
  }
  if (mElectricDescription->mLineWidth1.get() != nullptr || mElectricDescription->mLineWidth2.get() != nullptr ||
      mElectricDescription->mLineWidth3.get() != nullptr) {
    mHasLines = true;
    for (int i = 0; i < mMaxArcs; ++i) {
      mLines.push_back(rstl::auto_ptr< CLineManager >(NEW CLineManager));
    }
    if (mElectricDescription->mLineWidth1.get() != nullptr) {
      MakeLineSwooshes(mLineSwooshes1, scene);
    }
    if (mElectricDescription->mLineWidth2.get() != nullptr) {
      MakeLineSwooshes(mLineSwooshes2, scene);
    }
    if (mElectricDescription->mLineWidth3.get() != nullptr) {
      MakeLineSwooshes(mLineSwooshes3, scene);
    }
  }
}

uint CParticleElectric::GenerateRandomSeedForChildSystem(const CToken& description) const {
  return NParticle::generate_random_seed_for_child_system(mSeed, description.GetObjectTag().GetId(), mTime,
                                                          GetDirectChildSystemCount());
}

CParticleSwoosh* CParticleElectric::CreateSwooshForLineApproximation(const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupChildParms(parms, *mElectricDescription->mLineSwoosh);
  const TLockedToken< CSwooshDescription > description(*mElectricDescription->mLineSwoosh);
  CParticleSwoosh* const swoosh = new CParticleSwoosh(scene, description, parms, mSegmentCount);
  swoosh->HACK_InitForElectric();
  return swoosh;
}

CParticleElectric::~CParticleElectric() {}

void CParticleElectric::CalculatePoints(NEvaluator::CVarContext& ctx) {
  rstl::reserved_vector< CVector3f, 4 > points;
  CVector3f start = CVector3f::skZeroVector;
  CVector3f startVelocity = CVector3f::skZeroVector;
  if (mElectricDescription->mStartEmitter.get() != nullptr) {
    mElectricDescription->mStartEmitter->GetValue(ctx, mTime, start, startVelocity);
  }
  if (mStartLocation.valid()) {
    start = *mStartLocation;
  }
  if (mStartVelocity.valid()) {
    startVelocity = *mStartVelocity;
  }
  points.push_back(start);
  if (startVelocity.IsNonZero()) {
    points.push_back(start + startVelocity);
    points.push_back(start + startVelocity * 2.f);
  }

  CVector3f end(-0.f, 0.f, 1.f);
  CVector3f endVelocity = CVector3f::skZeroVector;
  if (mElectricDescription->mEndEmitter.get() != nullptr) {
    mElectricDescription->mEndEmitter->GetValue(ctx, mTime, end, endVelocity);
  }
  if (mEndLocation.valid()) {
    end = *mEndLocation;
  }
  if (mEndVelocity.valid()) {
    endVelocity = *mEndVelocity;
  }
  if (endVelocity.IsNonZero()) {
    if (points.size() == 3) {
      points[2] = end + endVelocity;
    } else {
      points.push_back(end + endVelocity * 2.f);
      points.push_back(end + endVelocity);
    }
  }
  points.push_back(end);

  if (points.size() == 4) {
    const int segments = mSegmentCount - 1;
    mPoints[0] = points[0];
    const float step = 1.f / float(segments);
    float at = step;
    for (int i = 1; i < segments; ++i) {
      mPoints[i] = CMath::GetBezierPoint(points[0], points[1], points[2], points[3],
                                         at + step * mRandom.RangeF(-0.45f, 0.45f));
      at += step;
    }
    mPoints[segments] = points[3];
  } else {
    mPoints[0] = start;
    const int segments = mSegmentCount - 1;
    const CVector3f step = (end - start) / float(segments);
    CVector3f at = mPoints[0]; // the first two lie close together
    for (int i = 1; i < segments; ++i) {
      mPoints[i] = at + step * mRandom.RangeF(-0.45f, 0.45f);
      at += step;
    }
    mPoints[segments] = end;
  }

  for (int i = 0; i < mSegmentCount; ++i) {
    mFractalOffsets[i] = 0.f;
  }
  float amplitude = 1.f;
  if (mElectricDescription->mAmplitude.get() != nullptr) {
    mElectricDescription->mAmplitude->GetValue(ctx, mTime, amplitude);
    amplitude *= 2.f;
  }
  float amplitudeDelta = 0.f;
  if (mElectricDescription->mAmplitudeDelta.get() != nullptr) {
    mElectricDescription->mAmplitudeDelta->GetValue(ctx, mTime, amplitudeDelta);
  }
  CalculateFractal(0, mPoints.size() - 1, amplitude, amplitudeDelta);

  CVector3f toStart = mPoints[0] - mPoints[1];
  CVector3f toEnd = mPoints[mPoints.size() - 1] - mPoints[1];
  CVector3f up = CVector3f::skUpVector;
  bool turns = false;
  if (toStart.IsNormalizable() && toEnd.IsNormalizable()) {
    toStart.Normalize();
    toEnd.Normalize();
    const float dot = CVector3f::Dot(toStart, toEnd);
    if (__builtin_fabsf((dot < 0.f ? -dot : dot) - 1.f) < 1e-5f) {
      turns = true;
    } else {
      up = CVector3f::Cross(toStart, toEnd).AsNormalized();
    }
  } else {
    turns = !(mPoints[0] == mPoints[1]);
  }
  if (turns) {
    up = CTransform4f::LookAt(mPoints[0], mPoints[1], CVector3f::skUpVector, 1.9073486e-06f).GetColumn(1);
  }

  const float angle = mRandom.RangeF(0.f, 360.f);
  for (int i = 1; i < mPoints.size() - 1; ++i) {
    const CVector3f delta = mPoints[i] - mPoints[i - 1];
    if (delta.IsNonZero()) {
      const float most = mFractalOffsets[i] / amplitude * 16.f;
      const float more = mRandom.RangeF(-1.f, 1.f) * most;
      const CQuaternion rotation =
          CQuaternion::AxisAngle(CUnitVector3f(delta), CRelAngle::FromDegrees(angle + more));
      mFractalVectors[i] = rotation.Transform(up * mFractalOffsets[i]);
    }
  }
  for (int i = 1; i < mPoints.size() - 1; ++i) {
    mPoints[i] += mFractalVectors[i];
  }
  if (mElectricDescription->mZERY) {
    for (int i = 0; i < mPoints.size(); ++i) {
      mPoints[i].SetZ(0.f);
    }
  }
}

void CParticleElectric::CalculateFractal(int first, int last, float amplitude, float scale) {
  const int middle = (first + last) / 2;
  const float range = float(last - first) / float(mFractalOffsets.size()) * amplitude;
  const float average = (mFractalOffsets[first] + mFractalOffsets[last]) * 0.5f;
  const float offset = average + mRandom.Float() * range - range * 0.5f;
  mFractalOffsets[middle] = offset + (mRandom.Float() * scale - scale * 0.5f);
  if ((first + last) % 2 == 1) {
    mFractalOffsets[last - 1] = mFractalOffsets[last];
  }
  if (middle - first > 1) {
    CalculateFractal(first, middle, amplitude, scale);
  }
  if (last - middle > 1) {
    CalculateFractal(middle, last, amplitude, scale);
  }
}

// Calls it for the swooshes that draw an arc's lines.
template < typename F >
inline void CParticleElectric::ForLineSwooshes(int index, F function) const {
  if (mElectricDescription->mLineWidth1.get() != nullptr) {
    function(*mLineSwooshes1[index]);
  }
  if (mElectricDescription->mLineWidth2.get() != nullptr) {
    function(*mLineSwooshes2[index]);
  }
  if (mElectricDescription->mLineWidth3.get() != nullptr) {
    function(*mLineSwooshes3[index]);
  }
}

void CParticleElectric::DoShutdownBehavior(NParticle::EShutdownMode mode) {
  CParticleGen::DoShutdownBehavior(mode);
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      mSwooshes[arc.mIndex]->DoShutdownBehavior(mode);
    }
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex, [=](CParticleSwoosh& swoosh) { swoosh.DoShutdownBehavior(mode); });
    }
  }
  if (mHasStartSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
      system->DoShutdownBehavior(mode);
    }
  }
  if (mHasEndSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
      system->DoShutdownBehavior(mode);
    }
  }
}

static inline void Place(CParticleGen& system, const CVector3f& translation, const CTransform4f& orientation,
                         const CVector3f& scale) {
  system.MPT_SetGlobalTranslation(translation);
  system.MPT_SetGlobalOrientation(orientation);
  system.MPT_SetGlobalScale(scale);
}

inline void CParticleElectric::UpdateSystems(TSystems& systems, NParticle::TUpdateFlags flags) {
  if (mTime >= mLifetime) {
    for (int i = 0; i < mMaxArcs; ++i) {
      systems[i]->MPT_EndLifetime();
    }
  }
  for (int i = 0; i < mMaxArcs; ++i) {
    systems[i]->Update(skTick, flags);
  }
}

bool CParticleElectric::Update(double dt, NParticle::TUpdateFlags flags) {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  if (mCanSleep && mTime > 0) {
    EnableSystemDueToSleepDistance(GetDistanceSquaredToCamera(ctx) < mSleepDistanceSq);
    if (!mAwake) {
      return false;
    }
  }
  mElectricDescription->mSystemVars->Update(ctx, mVars.get());
  const bool emits = mEmitting && mTime < mLifetime;
  double now = double(mTime) * skTick;
  mEmitterTime += dt;
  bool changed = false;
  if (mTransformChanged) {
    UpdateCachedTransform();
    const CTransform4f orientation = mCachedTransform.GetRotation();
    const CVector3f translation(mCachedTransform.Get(0, 3), mCachedTransform.Get(1, 3), mCachedTransform.Get(2, 3));
    if (mHasSwooshes) {
      for (const CParticleElectricManager& arc : mArcs) {
        Place(*mSwooshes[arc.mIndex], translation, orientation, mGlobalScale);
      }
    }
    if (mHasLines) {
      if (mElectricDescription->mLineWidth1.get() != nullptr) {
        for (const CParticleElectricManager& arc : mArcs) {
          Place(*mLineSwooshes1[arc.mIndex], translation, orientation, mGlobalScale);
        }
      }
      if (mElectricDescription->mLineWidth2.get() != nullptr) {
        for (const CParticleElectricManager& arc : mArcs) {
          Place(*mLineSwooshes2[arc.mIndex], translation, orientation, mGlobalScale);
        }
      }
      if (mElectricDescription->mLineWidth3.get() != nullptr) {
        for (const CParticleElectricManager& arc : mArcs) {
          Place(*mLineSwooshes3[arc.mIndex], translation, orientation, mGlobalScale);
        }
      }
    }
    if (mHasStartSystems) {
      for (int i = 0; i < mMaxArcs; ++i) {
        Place(*mStartSystems[i], translation, orientation, mGlobalScale);
      }
    }
    if (mHasEndSystems) {
      for (int i = 0; i < mMaxArcs; ++i) {
        Place(*mEndSystems[i], translation, orientation, mGlobalScale);
      }
    }
    changed = true;
  }

  while (now < mEmitterTime) {
    SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
    UpdateElectricalEffects(ctx);
    if (emits) {
      AddElectricalEffects(ctx);
    }
    if (mHasStartSystems) {
      UpdateSystems(mStartSystems, flags);
    }
    if (mHasEndSystems) {
      UpdateSystems(mEndSystems, flags);
    }
    changed = true;
    now += skTick;
    ++mTime;
  }

  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      mSwooshes[arc.mIndex]->HACK_FullUpdateForElectric(dt);
    }
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex, [](CParticleSwoosh& swoosh) { swoosh.HACK_PartialUpdateForElectric(); });
    }
  }
  if (changed) {
    BuildBounds();
    mBoundsEval->Solve(ctx);
  }
  if (mUsesGroupNode) {
    if (mGroupNode->mHasOwnNode) {
      mGroupNode->mNodes.Clear();
      AddChildSystemsToCollectionRecursive(mGroupNode);
      mGroupNode->mHasOwnNode = false;
    }
    const CAABoxOptional bounds = GetBounds();
    mGroupNode->mBounds = bounds.valid() ? *bounds.get() : CAABox::skZeroBox;
  }
  mDeletable = IsSystemDeletable();
  return changed;
}

void CParticleElectric::UpdateCachedTransform() {
  mCachedTransform = CTransform4f::Translate(mGlobalTranslation) * mGlobalOrientation *
                     CTransform4f::Translate(mTranslation) * mOrientation;
  mTransformChanged = false;
}

inline void CParticleElectric::EnableSwooshNode(CParticleSwoosh& swoosh, bool enable) {
  swoosh.HACK_EnableParticleSceneNodeProxyForElectric(enable);
  mGroupNode->mHasOwnNode = true;
}

inline void CParticleElectric::SetSwooshColor(NEvaluator::CVarContext& ctx, CParticleSwoosh& swoosh, int time) {
  CColor4f16 color = CColor4f16::White();
  if (mElectricDescription->mColor.get() != nullptr) {
    mElectricDescription->mColor->GetValue(ctx, time, color);
  }
  swoosh.SetModulationColor(CParticleMath::ColorModulate(ToColor4i(color), mModulation), true);
}

void CParticleElectric::UpdateElectricalEffects(NEvaluator::CVarContext& ctx) {
  for (rstl::list< CParticleElectricManager >::iterator it = mArcs.begin(); it != mArcs.end();) {
    CParticleElectricManager& arc = *it;
    if (arc.mLifetime <= 1) {
      mUsed[arc.mIndex] = false;
      if (arc.mStartSystem != -1) {
        mStartSystems[arc.mStartSystem]->SetParticleEmission(false, kR_Yes);
      }
      if (arc.mEndSystem != -1) {
        mEndSystems[arc.mEndSystem]->SetParticleEmission(false, kR_Yes);
      }
      if (mHasSwooshes) {
        EnableSwooshNode(*mSwooshes[arc.mIndex], false);
      }
      if (mHasLines) {
        ForLineSwooshes(arc.mIndex, [this](CParticleSwoosh& swoosh) { EnableSwooshNode(swoosh, false); });
      }
      it = mArcs.erase(it);
      continue;
    }
    const int time = mTime - arc.mStartTime;
    ctx.mParticle = nullptr;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], time, arc.mEndTime - arc.mStartTime);
    if (mHasSwooshes) {
      SetSwooshColor(ctx, *mSwooshes[arc.mIndex], time);
    }
    if (mHasLines) {
      UpdateLine(ctx, arc.mIndex, time);
    }
    --arc.mLifetime;
    ++it;
  }
}

void CParticleElectric::AddElectricalEffects(NEvaluator::CVarContext& ctx) {
  float rate = 0.f;
  if (mElectricDescription->mRate.get() != nullptr) {
    if (!mElectricDescription->mRate->GetValue(ctx, mTime, rate)) {
      mArcs.clear();
      for (int i = 0; i < mUsed.size(); ++i) {
        mUsed[i] = false;
      }
      return;
    }
    rate = CMath::NeonMax(rate, 0.f);
  }
  mGeneratorRemainder += rate;
  const int count = int(__builtin_floorf(mGeneratorRemainder));
  mGeneratorRemainder -= float(count);
  CreateNewParticles(ctx, count);
}

static inline void AddBounds(CAABoxOptional& bounds, const CParticleGen& system) {
  if (system.GetRenderBounds().valid()) {
    bounds.Accumulate(CAABox(*system.GetRenderBounds()));
  }
}

void CParticleElectric::BuildBounds() {
  const bool hasParticles = HasAnyParticlesRecursive();
  mBounds.Clear();
  if (!hasParticles) {
    return;
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      AddBounds(mBounds, *mSwooshes[arc.mIndex]);
    }
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex, [this](CParticleSwoosh& swoosh) {
        const CAABox* const box = swoosh.GetRenderBounds().get();
        if (box != nullptr) {
          mBounds.Accumulate(*box);
        }
      });
    }
  }
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      AddBounds(mBounds, *mStartSystems[i]);
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      AddBounds(mBounds, *mEndSystems[i]);
    }
  }
}

CAABoxOptional CParticleElectric::GetBounds() const {
  if (!HasAnyParticlesRecursive()) {
    return CAABoxOptional();
  }
  return mBounds;
}

void CParticleElectric::Render(const NEvaluator::CVarContext& ctx) {
  const float start = CStopwatch::GetGlobalTime();
  if (!mArcs.empty()) {
    if (mTransformChanged) {
      UpdateCachedTransform();
    }
    if (mHasSwooshes) {
      RenderSwooshes();
    }
    if (mHasLines) {
      RenderLines(ctx);
    }
  }
  mRenderTime = CStopwatch::GetGlobalTime() - start;
}

// The scene nodes draw them.
void CParticleElectric::RenderSwooshes() {
  for (const CParticleElectricManager& arc : mArcs) {
    (void)arc;
  }
}

void CParticleElectric::RenderLines(const NEvaluator::CVarContext& ctx) {
  const CTransform4f xf = CTransform4f::Translate(mGlobalTranslation) * mGlobalOrientation *
                          CTransform4f::Translate(mTranslation) * mOrientation *
                          CTransform4f::Scale(mGlobalScale) * CTransform4f::Scale(mLocalScale);
  for (const CParticleElectricManager& arc : mArcs) {
    const CLineManager& line = *mLines[arc.mIndex];
    if (mElectricDescription->mLineWidth1.get() != nullptr) {
      DrawLineStrip(ctx, xf, line.mPoints, line.mWidth1, line.mColor1);
    }
    if (mElectricDescription->mLineWidth2.get() != nullptr) {
      DrawLineStrip(ctx, xf, line.mPoints, line.mWidth2, line.mColor2);
    }
    if (mElectricDescription->mLineWidth3.get() != nullptr) {
      DrawLineStrip(ctx, xf, line.mPoints, line.mWidth3, line.mColor3);
    }
  }
}

void CParticleElectric::DrawLineStrip(const NEvaluator::CVarContext& ctx, const CTransform4f& xf,
                                      const rstl::vector< CVector3f >& points, float width,
                                      const CColor4f16& color) {}

void CParticleElectric::SetupLineGXMaterial() {}

inline void CParticleElectric::StartSwoosh(CParticleSwoosh& swoosh, const CVector3f& translation,
                                           const CTransform4f& orientation) {
  swoosh.HACK_ReInitForElectric();
  Place(swoosh, translation, orientation, mGlobalScale);
}

// The first that isn't running starts at the point.
inline void CParticleElectric::StartSystem(TSystems& systems, const CVector3f& point, int& index) {
  for (int i = 0; i < mMaxArcs; ++i) {
    if (!systems[i]->GetParticleEmission()) {
      systems[i]->MPT_SetTranslation(CTransform4f::Scale(mGlobalScale) * CTransform4f::Scale(mLocalScale) * point);
      systems[i]->SetParticleEmission(true, kR_Yes);
      index = i;
      break;
    }
  }
}

void CParticleElectric::CreateNewParticles(NEvaluator::CVarContext& ctx, int count) {
  int index = 0;
  for (int i = 0; i < count; ++i) {
    if (mArcs.size() >= mMaxArcs) {
      return;
    }
    const CTransform4f orientation = mCachedTransform.GetRotation();
    const CVector3f translation(mCachedTransform.Get(0, 3), mCachedTransform.Get(1, 3), mCachedTransform.Get(2, 3));
    for (; index < mUsed.size(); ++index) {
      if (mUsed[index]) {
        continue;
      }
      mUsed[index] = true;
      int lifetime = 1;
      if (mElectricDescription->mSystemLifetime.get() != nullptr) {
        mElectricDescription->mSystemLifetime->GetValue(ctx, mTime, lifetime);
      }
      mArcs.push_back(CParticleElectricManager(index, lifetime, mTime));
      CParticleElectricManager& arc = mArcs.back();
      const int time = mTime - arc.mStartTime;
      ctx.mParticle = nullptr;
      SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], time, arc.mEndTime - arc.mStartTime);
      CalculatePoints(ctx);
      if (mHasSwooshes) {
        CParticleSwoosh& swoosh = *mSwooshes[index];
        StartSwoosh(swoosh, translation, orientation);
        SetSwooshColor(ctx, swoosh, time);
        PlaceNodes(swoosh, mPoints);
        EnableSwooshNode(swoosh, true);
      }
      if (mHasLines) {
        ForLineSwooshes(index, [&](CParticleSwoosh& swoosh) {
          StartSwoosh(swoosh, translation, orientation);
          PlaceNodes(swoosh, mPoints);
          EnableSwooshNode(swoosh, true);
        });
      }
      if (mHasLines) {
        mLines[index]->mPoints = mPoints;
        UpdateLine(ctx, index, 0);
      }
      if (mHasStartSystems) {
        StartSystem(mStartSystems, mPoints.front(), arc.mStartSystem);
      }
      if (mHasEndSystems) {
        StartSystem(mEndSystems, mPoints.back(), arc.mEndSystem);
      }
      break;
    }
  }
}

void CParticleElectric::UpdateLine(NEvaluator::CVarContext& ctx, int index, int time) {
  CLineManager& line = *mLines[index];
  if (mElectricDescription->mLineColor1.get() != nullptr) {
    mElectricDescription->mLineColor1->GetValue(ctx, time, line.mColor1);
    if (mElectricDescription->mLineWidth1.get() != nullptr) {
      mLineSwooshes1[index]->SetModulationColor(ToColor4i(line.mColor1), true);
    }
  }
  if (mElectricDescription->mLineColor2.get() != nullptr) {
    mElectricDescription->mLineColor2->GetValue(ctx, time, line.mColor2);
    if (mElectricDescription->mLineWidth2.get() != nullptr) {
      mLineSwooshes2[index]->SetModulationColor(ToColor4i(line.mColor2), true);
    }
  }
  if (mElectricDescription->mLineColor3.get() != nullptr) {
    mElectricDescription->mLineColor3->GetValue(ctx, time, line.mColor3);
    if (mElectricDescription->mLineWidth3.get() != nullptr) {
      mLineSwooshes3[index]->SetModulationColor(ToColor4i(line.mColor3), true);
    }
  }
  float scale = 0.02f;
  if (mElectricDescription->x148_.get() != nullptr) {
    mElectricDescription->x148_->GetValue(ctx, mTime, scale);
  }
  if (mElectricDescription->mLineWidth1.get() != nullptr) {
    mElectricDescription->mLineWidth1->GetValue(ctx, time, line.mWidth1);
    SetNodeRadius(*mLineSwooshes1[index], line.mWidth1, scale);
  }
  if (mElectricDescription->mLineWidth2.get() != nullptr) {
    mElectricDescription->mLineWidth2->GetValue(ctx, time, line.mWidth2);
    SetNodeRadius(*mLineSwooshes2[index], line.mWidth2, scale);
  }
  if (mElectricDescription->mLineWidth3.get() != nullptr) {
    mElectricDescription->mLineWidth3->GetValue(ctx, time, line.mWidth3);
    SetNodeRadius(*mLineSwooshes3[index], line.mWidth3, scale);
  }
}

double CParticleElectric::GetEmitterTimeSeconds() const { return mEmitterTime; }

int CParticleElectric::GetEmitterTimeTicks() const { return mTime; }

bool CParticleElectric::SetModulationColor(const CColor4i& color, bool) {
  mModulation = color;
  return true;
}

void CParticleElectric::ResetSystemTimeRecursive() {
  CParticleGen::ResetSystemTimeRecursive();
  mEmitterTime = 0.0;
  if (mHasSwooshes) {
    for (const rstl::auto_ptr< CParticleSwoosh >& swoosh : mSwooshes) {
      swoosh->ResetSystemTimeRecursive();
    }
  }
  if (mHasLines) {
    if (mElectricDescription->mLineWidth1.get() != nullptr) {
      for (const rstl::auto_ptr< CParticleSwoosh >& swoosh : mLineSwooshes1) {
        swoosh->ResetSystemTimeRecursive();
      }
    }
    if (mElectricDescription->mLineWidth2.get() != nullptr) {
      for (const rstl::auto_ptr< CParticleSwoosh >& swoosh : mLineSwooshes2) {
        swoosh->ResetSystemTimeRecursive();
      }
    }
    if (mElectricDescription->mLineWidth3.get() != nullptr) {
      for (const rstl::auto_ptr< CParticleSwoosh >& swoosh : mLineSwooshes3) {
        swoosh->ResetSystemTimeRecursive();
      }
    }
  }
  if (mHasStartSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
      system->ResetSystemTimeRecursive();
    }
  }
  if (mHasEndSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
      system->ResetSystemTimeRecursive();
    }
  }
}

bool CParticleElectric::IsSystemDeletable() const {
  if (mEmitting && mTime < mLifetime) {
    return false;
  }
  if (!mArcs.empty()) {
    return false;
  }
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      if (!mStartSystems[i]->IsSystemDeletable()) {
        return false;
      }
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      if (!mEndSystems[i]->IsSystemDeletable()) {
        return false;
      }
    }
  }
  return true;
}

bool CParticleElectric::HasAnyParticlesRecursive() const {
  if (!mArcs.empty()) {
    return true;
  }
  if (mHasStartSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
      if (system->HasAnyParticlesRecursive()) {
        return true;
      }
    }
  }
  if (mHasEndSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
      if (system->HasAnyParticlesRecursive()) {
        return true;
      }
    }
  }
  return false;
}

int CParticleElectric::GetSystemCount() const {
  int count = mArcs.size();
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      count += mStartSystems[i]->GetSystemCount();
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      count += mEndSystems[i]->GetSystemCount();
    }
  }
  return count;
}

bool CParticleElectric::ForceParticleCreation(int count, bool) {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, skForever);
  CreateNewParticles(ctx, count);
  return true;
}

void CParticleElectric::SetTranslation(const CVector3f& translation) {
  mTranslation = translation;
  mTransformChanged = true;
}

void CParticleElectric::SetOrientation(const CTransform4f& xf) {
  mOrientation = xf;
  mOrientationInverse = mOrientation.GetQuickInverse();
  mTransformChanged = true;
}

// Calls it for the swooshes and effects in use.
template < typename F >
inline void CParticleElectric::ForChildren(F function) const {
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      function(*mSwooshes[arc.mIndex]);
    }
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex, function);
    }
  }
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      function(*mStartSystems[i]);
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxArcs; ++i) {
      function(*mEndSystems[i]);
    }
  }
}

void CParticleElectric::SetGlobalTranslation(const CVector3f& translation) {
  mGlobalTranslation = translation;
  mTransformChanged = true;
  ForChildren([this](CParticleGen& child) { child.MPT_SetGlobalTranslation(mGlobalTranslation); });
}

void CParticleElectric::SetGlobalOrientation(const CTransform4f& xf) {
  mGlobalOrientation = xf.GetRotation();
  mTransformChanged = true;
  ForChildren([this](CParticleGen& child) { child.MPT_SetGlobalOrientation(mGlobalOrientation); });
}

void CParticleElectric::SetGlobalScale(const CVector3f& scale) {
  mGlobalScale = scale;
  mTransformChanged = true;
}

void CParticleElectric::SetLocalScale(const CVector3f&) {}

CVector3f CParticleElectric::GetStartLocation() const {
  return mStartLocation.valid() ? *mStartLocation : CVector3f::skZeroVector;
}

CVector3f CParticleElectric::GetStartVelocity() const {
  return mStartVelocity.valid() ? *mStartVelocity : CVector3f::skZeroVector;
}

CVector3f CParticleElectric::GetEndLocation() const {
  return mEndLocation.valid() ? *mEndLocation : CVector3f::skZeroVector;
}

CVector3f CParticleElectric::GetEndVelocity() const {
  return mEndVelocity.valid() ? *mEndVelocity : CVector3f::skZeroVector;
}

// Moves one end of a single arc of two nodes.
inline void CParticleElectric::MoveNode(int offset, const CVector3f& location) {
  if (mArcs.empty() || mArcs.size() != 1 || !mHasSwooshes) {
    return;
  }
  CParticleSwoosh& swoosh = *mSwooshes[(*mArcs.begin()).mIndex];
  if (swoosh.GetNodeCount() == 2) {
    swoosh.GetNode((swoosh.GetCurrentNode() + offset) % 2).mTranslation = location;
  }
}

void CParticleElectric::SetStartLocationAndUpdateExistingParticle(const CVector3f& location) {
  mStartLocation = location;
  MoveNode(1, location);
}

void CParticleElectric::SetEndLocationAndUpdateExistingParticle(const CVector3f& location) {
  mEndLocation = location;
  MoveNode(2, location);
}

bool CParticleElectric::SystemHasLight() const {
  if (mHasStartSystems) {
    return mStartSystems[0]->SystemHasLight();
  }
  if (mHasEndSystems) {
    return mEndSystems[0]->SystemHasLight();
  }
  return false;
}

bool CParticleElectric::GetSystemEnabled() const { return mEnabled && mAwake; }

bool CParticleElectric::EnableSystem(bool enable) {
  if (mEnabled == enable) {
    return false;
  }
  mEnabled = enable;
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      mSwooshes[arc.mIndex]->EnableSystem(enable);
    }
  }
  for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
    system->EnableSystem(enable);
  }
  for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
    system->EnableSystem(enable);
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex, [=](CParticleSwoosh& swoosh) { swoosh.EnableSystem(enable); });
    }
  }
  return true;
}

void CParticleElectric::EnableSystemDueToSleepDistance(bool enable) {
  if (mAwake == enable) {
    return;
  }
  mAwake = enable;
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      mSwooshes[arc.mIndex]->EnableSystemDueToSleepDistance(enable);
    }
  }
  for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
    system->EnableSystemDueToSleepDistance(enable);
  }
  for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
    system->EnableSystemDueToSleepDistance(enable);
  }
  if (mHasLines) {
    for (const CParticleElectricManager& arc : mArcs) {
      ForLineSwooshes(arc.mIndex,
                      [=](CParticleSwoosh& swoosh) { swoosh.EnableSystemDueToSleepDistance(enable); });
    }
  }
}

bool CParticleElectric::SetParticleEmission(bool emit, ERecursive) {
  mEmitting = emit;
  return true;
}

uint CParticleElectric::StaticResType() { return CElectricDescription::ResType(); }

void CParticleElectric::AddChildSystemsToCollectionRecursive(
    const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const {
  if (mHasSwooshes) {
    for (const CParticleElectricManager& arc : mArcs) {
      mSwooshes[arc.mIndex]->AddChildSystemsToCollectionRecursive(group);
    }
  }
  if (mHasLines) {
    if (mElectricDescription->mLineWidth1.get() != nullptr) {
      for (const CParticleElectricManager& arc : mArcs) {
        mLineSwooshes1[arc.mIndex]->AddChildSystemsToCollectionRecursive(group);
      }
    }
    if (mElectricDescription->mLineWidth2.get() != nullptr) {
      for (const CParticleElectricManager& arc : mArcs) {
        mLineSwooshes2[arc.mIndex]->AddChildSystemsToCollectionRecursive(group);
      }
    }
    if (mElectricDescription->mLineWidth3.get() != nullptr) {
      for (const CParticleElectricManager& arc : mArcs) {
        mLineSwooshes3[arc.mIndex]->AddChildSystemsToCollectionRecursive(group);
      }
    }
  }
  if (mHasStartSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
      system->AddChildSystemsToCollectionRecursive(group);
    }
  }
  if (mHasEndSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
      system->AddChildSystemsToCollectionRecursive(group);
    }
  }
}

int CParticleElectric::GetDirectChildSystemCount() const {
  return mStartSystems.size() + mSwooshes.size() + mEndSystems.size() + mLineSwooshes1.size() +
         mLineSwooshes2.size() + mLineSwooshes3.size();
}

void CParticleElectric::SetExternalDataSet(const CVector3f& translation, const CQuaternion& rotation,
                                           const CVector3f& scale, const CColor4f16&, float) {
  SetGlobalOrientation(rotation.BuildTransform4f());
  SetGlobalScale(scale);
  SetGlobalTranslation(translation);
}

void CParticleElectric::SetExternalCoords(const CCoords& coords) {
  SetGlobalOrientation(coords.mRotation.BuildTransform4f());
  SetGlobalScale(coords.mScale);
  SetGlobalTranslation(coords.mTranslation);
}

void CParticleElectric::SetExternalTranslation(const CVector3f& translation) { SetGlobalTranslation(translation); }

void CParticleElectric::SetExternalRotation(const CQuaternion& rotation) {
  SetGlobalOrientation(rotation.BuildTransform4f());
}

void CParticleElectric::SetExternalScale(const CVector3f& scale) { SetGlobalScale(scale); }

CCoords CParticleElectric::GetExternalCoords() const {
  CCoords coords = CCoords::sIdentity;
  coords.mRotation = CQuaternion::FromMatrix(mGlobalOrientation);
  coords.mScale = mGlobalScale;
  coords.mTranslation = mGlobalTranslation;
  return coords;
}

bool CParticleElectric::GetParticleEmission() const { return mEmitting; }

const CColor4i& CParticleElectric::GetModulationColor() const { return mModulation; }

void CParticleElectric::MPT_SetOrientation(const CTransform4f& xf) { SetOrientation(xf); }

void CParticleElectric::MPT_SetTranslation(const CVector3f& translation) { SetTranslation(translation); }

void CParticleElectric::MPT_SetGlobalOrientation(const CTransform4f& xf) { SetGlobalOrientation(xf); }

void CParticleElectric::MPT_SetGlobalTranslation(const CVector3f& translation) {
  SetGlobalTranslation(translation);
}

void CParticleElectric::MPT_SetGlobalScale(const CVector3f& scale) { SetGlobalScale(scale); }

void CParticleElectric::MPT_SetLocalScale(const CVector3f& scale) { SetLocalScale(scale); }

CTransform4f CParticleElectric::MPT_GetOrientation() const { return mOrientation; }

const CVector3f& CParticleElectric::MPT_GetTranslation() const { return mTranslation; }

CTransform4f CParticleElectric::MPT_GetGlobalOrientation() const { return mGlobalOrientation; }

const CVector3f& CParticleElectric::MPT_GetGlobalTranslation() const { return mGlobalTranslation; }

const CVector3f& CParticleElectric::MPT_GetGlobalScale() const { return mGlobalScale; }

void CParticleElectric::DestroyParticles(ERecursive) {}
