#define MPR_GUID_TEXT
#include "Kyoto/Particles/CParticleElectric2.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CBoundsEval.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NParticleUtils.hpp"
#include "Kyoto/Particles/SVisorEffectData_MP1.hpp"
#include "rstl/new.hpp"

static const int skForever = 0x1000000; // the name is a guess
static const double skTick = 1.0 / 60.0;

// It keeps its own bounds.
class CParticleElectric2BoundsEval : public CBoundsOwnedEval {
public:
  inline CParticleElectric2BoundsEval() : CBoundsOwnedEval(&CParticleElectric2BoundsEval::SolveFunc) {}

  const CAABoxOptional& SolveFunc(NEvaluator::CVarContext& ctx);
};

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

static inline bool IsWhite(const CColor4i& color) { return reinterpret_cast< const int& >(color) == -1; }

static inline bool IsSame(const CColor4f16& a, const CColor4f16& b) {
  const ushort* const x = reinterpret_cast< const ushort* >(&a);
  const ushort* const y = reinterpret_cast< const ushort* >(&b);
  return x[0] == y[0] && x[1] == y[1] && x[2] == y[2] && x[3] == y[3];
}

static inline void AddBounds(CAABoxOptional& bounds, const CParticleGen& system) {
  if (system.GetRenderBounds().valid()) {
    bounds.Accumulate(CAABox(*system.GetRenderBounds()));
  }
}

CParticleElectric2::CLineManager::CLineManager(int nodeCount) : mColor(CColor4f16::White()) {
  mNodes.resize_uninitialized(long(nodeCount));
  for (SElectric2NodeData& node : mNodes) {
    node.mRadiusScale = 1.f;
    node.mColor = CColor4f16::White();
    node.mLeftRadius = 0.1f;
    node.mRightRadius = 0.1f;
    node.x30_ = 0.f;
    node.x34_ = 0.f;
    node.mActive = true;
  }
}

inline void CParticleElectric2::InitLifetime(NEvaluator::CVarContext& ctx) {
  if (mElectricDescription->mLifetime.get() != nullptr) {
    mElectricDescription->mLifetime->GetValue(ctx, 0, mLifetime);
    mLifetime = mLifetime < skForever ? mLifetime : skForever;
  } else {
    mLifetime = skForever;
  }
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  mElectricDescription->mSystemVars->Init(ctx, mVars.get());
}

inline void CParticleElectric2::SetupChildParms(CParticleSystemParms& parms, const CToken& description) {
  parms.mExternalData = mExternalData;
  parms.mSeed = GenerateRandomSeedForChildSystem(description);
  parms.mShutdownMode = mElectricDescription->mPassOnShutdownMode ? mShutdownMode : NParticle::kSM_Default;
  parms.mParent = this;
  parms.mNoGroupNode = true;
}

inline void CParticleElectric2::MakeSystems(TSystems& systems, const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const TToken< CGenDescription >& description) {
  systems.reserve(mMaxBolts);
  for (int i = 0; i < mMaxBolts; ++i) {
    CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
    SetupChildParms(parms, description);
    systems.push_back(rstl::auto_ptr< CElementGen >(
        new CElementGen(scene, TLockedToken< CGenDescription >(description), parms)));
    systems.back()->SetParticleEmission(false, kR_Yes);
    systems.back()->EnableSystemNonParticleRenderComponents(false);
  }
}

CParticleElectric2::CParticleElectric2(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const TLockedToken< CParticleElectric2Description >& description,
                                       const CParticleSystemParms& parms, bool noStartSystems)
: CParticleGen(scene, TLockedToken< CParticleDescription >(description), CParticleElectric2Description::ResType(),
               parms)
, mElectricDescription(*description)
, mLifetime(0)
, mEmitterTime(0.0)
, x150_(0)
, mSegmentCount(8)
, mSideCount(2)
, mMaxBolts(1)
, x164_(0)
, mTotalParticlesCreated(0)
, mGeneratorRemainder(0.f)
, mSleepDistanceSq(description->mSleepDistanceSq)
, mUsed(kMaxBolts, false)
, mEmitting(parms.mEmit)
, mHasStartSystems(false)
, mHasEndSystems(false)
, mHasSwooshes(false)
, mCanSleep(mSleepDistanceSq > 0.f && !mNoGroupNode)
, mAwake(true)
, mSystemsShutDown(false)
, mPlacesChildren(true)
, mStaysForLifetime(parms.x0_7_) {
  mBoundsEval.reset(new CParticleElectric2BoundsEval);

  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  InitLifetime(ctx);
  if (mElectricDescription->mBoltCount.get() != nullptr) {
    mElectricDescription->mBoltCount->GetValue(ctx, mTime, mMaxBolts);
  }
  if (mMaxBolts > kMaxBolts) {
    mMaxBolts = kMaxBolts;
  }
  InitAdditionalEval();
  if (mHasParticleVars) {
    mBoltVars.Alloc(mMaxBolts * mElectricDescription->mParticleVars->GetVarCount());
  }
  if (mElectricDescription->mSegmentCount.get() != nullptr) {
    mElectricDescription->mSegmentCount->GetValue(ctx, mTime, mSegmentCount);
    mSegmentCount = mSegmentCount > 1 ? mSegmentCount : 1;
  }
  if (mElectricDescription->mSides.get() != nullptr) {
    mElectricDescription->mSides->GetValue(ctx, mTime, mSideCount);
    mSideCount = mSideCount > 2 ? mSideCount : 2;
  }
  mBolts.reserve(mMaxBolts);
  if (mElectricDescription->mSubParticleVars.get() != nullptr) {
    mNodeVars.Alloc(mMaxBolts * mElectricDescription->mSubParticleVars->GetVarCount() * (mSegmentCount + 1));
  }
  if (mElectricDescription->mSwoosh.valid()) {
    mHasSwooshes = true;
    for (int i = 0; i < mMaxBolts; ++i) {
      CParticleSystemParms swooshParms(CParticleSystemParms::kSI_Default);
      SetupChildParms(swooshParms, *mElectricDescription->mSwoosh);
      mSwooshes.push_back(rstl::auto_ptr< CParticleSwoosh >(
          new CParticleSwoosh(scene, TLockedToken< CSwooshDescription >(*mElectricDescription->mSwoosh),
                              swooshParms, mSegmentCount + 1)));
      mSwooshes.back()->HACK_InitForElectric();
    }
  }
  ++mSegmentCount;
  mPoints = TPoints(mSegmentCount, CVector3f::skZeroVector);
  mFractalVectors = TPoints(mSegmentCount, CVector3f::skZeroVector);
  mFractalOffsets = rstl::vector< float >(mSegmentCount, 0.f);
  if (mElectricDescription->mStartParticles.valid() && !noStartSystems) {
    mHasStartSystems = true;
    MakeSystems(mStartSystems, scene, *mElectricDescription->mStartParticles);
  }
  if (mElectricDescription->mEndParticles.valid()) {
    mHasEndSystems = true;
    MakeSystems(mEndSystems, scene, *mElectricDescription->mEndParticles);
  }
  for (int i = 0; i < mMaxBolts; ++i) {
    mLines.push_back(rstl::auto_ptr< CLineManager >(NEW CLineManager(mSegmentCount)));
  }
}

uint CParticleElectric2::GenerateRandomSeedForChildSystem(const CToken& description) const {
  return NParticle::generate_random_seed_for_child_system(mSeed, description.GetObjectTag().GetId(), mTime,
                                                          GetDirectChildSystemCount());
}

CParticleElectric2::~CParticleElectric2() {}

void CParticleElectric2::CalculatePointsForPrimaryBolt(NEvaluator::CVarContext& ctx, float amplitude, float scale) {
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
  CalculatePointsForBolt(ctx, start, end, startVelocity, endVelocity, mPoints, amplitude, scale);
}

void CParticleElectric2::CalculatePointsForBolt(NEvaluator::CVarContext& ctx, const CVector3f& start,
                                                const CVector3f& end, const CVector3f& startVelocity,
                                                const CVector3f& endVelocity, TPoints& points, float amplitude,
                                                float scale) {
  float irregularity = 1.f;
  if (mElectricDescription->mSLFV.get() != nullptr) {
    mElectricDescription->mSLFV->GetValue(ctx, mTime, irregularity);
    irregularity = CMath::Clamp(0.f, irregularity, 1.f);
  }
  rstl::reserved_vector< CVector3f, 4 > controls;
  controls.push_back(start);
  if (startVelocity.IsNonZero()) {
    controls.push_back(start + startVelocity);
    controls.push_back(start + startVelocity * 2.f);
  }
  if (endVelocity.IsNonZero()) {
    if (controls.size() == 3) {
      controls[2] = end + endVelocity;
    } else {
      controls.push_back(end + endVelocity * 2.f);
      controls.push_back(end + endVelocity);
    }
  }
  controls.push_back(end);

  const float jitter = irregularity * 0.45f;
  const int segments = mSegmentCount - 1;
  if (controls.size() == 4) {
    points[0] = controls[0];
    const float step = 1.f / float(segments);
    float at = step;
    for (int i = 1; i < segments; ++i) {
      points[i] = CMath::GetBezierPoint(controls[0], controls[1], controls[2], controls[3],
                                        at + step * mRandom.RangeF(-jitter, jitter));
      at += step;
    }
    points[segments] = controls[3];
  } else {
    points[0] = start;
    const CVector3f step = (end - start) / float(segments);
    CVector3f at = points[0] + step;
    for (int i = 1; i < segments; ++i) {
      points[i] = at + step * mRandom.RangeF(-jitter, jitter);
      at += step;
    }
    points[segments] = end;
  }

  if (amplitude != 0.f) {
    for (int i = 0; i < mSegmentCount; ++i) {
      mFractalOffsets[i] = 0.f;
    }
    CalculateFractal(0, points.size() - 1, amplitude, scale);

    CVector3f toStart = points[0] - points[1];
    CVector3f toEnd = points[points.size() - 1] - points[1];
    CVector3f up = CVector3f::skUpVector;
    float turn = 0.f; // the less a corner faces the camera, the more
    if (toStart.IsNormalizable() && toEnd.IsNormalizable()) {
      toStart.Normalize();
      toEnd.Normalize();
      const bool hasScale = !(GetVar< CVector3f >(mElectricDescription->mSystemScaleVar) == CVector3f::skOneVector);
      const CTransform4f camera =
          !hasScale && mElectricDescription->mTransformMode == NParticle::kTM_EmitterOnly
              ? GetCameraTransform(ctx)
              : GetVar< CQuaternion >(mElectricDescription->mSystemRotationVar)
                        .BuildTransform4f(GetVar< CVector3f >(mElectricDescription->mSystemTranslationVar),
                                          GetVar< CVector3f >(mElectricDescription->mSystemScaleVar))
                        .GetInverse() *
                    GetCameraTransform(ctx);
      CVector3f forward = camera.GetColumn(2);
      if (hasScale) {
        forward = forward.AsNormalized();
      }
      const float dot = CVector3f::Dot(toStart, toEnd);
      if (__builtin_fabsf((dot < 0.f ? -dot : dot) - 1.f) < 1e-5f) {
        if (__builtin_fabsf(CVector3f::Dot(forward, toStart)) <= CParticleValues::skMaxCosineAngleForCrossProduct) {
          up = CVector3f::Cross(toStart, forward).AsNormalized();
        } else {
          up = camera.GetColumn(0);
          if (hasScale) {
            up = up.AsNormalized();
          }
        }
      } else {
        up = CVector3f::Cross(toStart, toEnd).AsNormalized();
        turn = __builtin_fabsf(CVector3f::Dot(forward, up)) * 90.f;
      }
    } else if (!(points[0] == points[1])) {
      up = CTransform4f::LookAt(points[0], points[1], CVector3f::skUpVector, 1.9073486e-06f).GetColumn(1);
    }

    float flatness = 1.f;
    if (mElectricDescription->mBCFF.get() != nullptr) {
      mElectricDescription->mBCFF->GetValue(ctx, mTime, flatness);
      flatness = CMath::Clamp(0.f, flatness, 1.f);
    }
    const float spread = mRandom.RangeF(0.f, (1.f - flatness) * 90.f);
    const float angle = turn + (mRandom.RangeI(0, 1) == 0 ? spread : 180.f - spread);
    for (int i = 1; i < points.size() - 1; ++i) {
      const CVector3f delta = points[i] - points[i - 1];
      if (delta.IsNonZero()) {
        float more = 0.f;
        if (!mElectricDescription->mFPLB) {
          const float most = mFractalOffsets[i] / amplitude * 16.f;
          more = mRandom.RangeF(-1.f, 1.f) * most;
        }
        const CQuaternion rotation =
            CQuaternion::AxisAngle(CUnitVector3f(delta), CRelAngle::FromDegrees(angle + more));
        mFractalVectors[i] = rotation.Transform(up * mFractalOffsets[i]);
      }
    }
    for (int i = 1; i < points.size() - 1; ++i) {
      points[i] += mFractalVectors[i];
    }
  }
  if (mElectricDescription->mZERY) {
    for (int i = 0; i < points.size(); ++i) {
      points[i].SetZ(0.f);
    }
  }
}

void CParticleElectric2::CalculatePointsForBoltBranches(NEvaluator::CVarContext& ctx, float amplitude, float falloff,
                                                        float delta, float length, int depth, int level,
                                                        const TPoints& points) {
  int index;
  if (mElectricDescription->mBranchNodeIndex.get() != nullptr) {
    mElectricDescription->mBranchNodeIndex->GetValue(ctx, mTime, index);
  } else {
    index = mRandom.RangeI(4, 7);
  }
  const int last = points.size() - 2;
  index = index < 0 ? 0 : (last < index ? last : index);
  float stepFactor = 0.5f;
  if (mElectricDescription->mBIDF.get() != nullptr) {
    mElectricDescription->mBIDF->GetValue(ctx, mTime, stepFactor);
  }
  float lengthFactor = 0.5f;
  if (mElectricDescription->mBranchLengthDifference.get() != nullptr) {
    mElectricDescription->mBranchLengthDifference->GetValue(ctx, mTime, lengthFactor);
  }

  float at = float(index);
  float step = at;
  if (index == -1) {
    return;
  }
  while (index < points.size() - 1) {
    float branchLength;
    if (mElectricDescription->mBranchLength.get() != nullptr) {
      mElectricDescription->mBranchLength->GetValue(ctx, mTime, branchLength);
    } else {
      branchLength = mRandom.RangeF(3.f, 6.f);
    }
    branchLength *= length;
    const float factor = lengthFactor;
    float angle;
    if (mElectricDescription->mBranchAngle.get() != nullptr) {
      mElectricDescription->mBranchAngle->GetValue(ctx, mTime, angle);
    } else {
      angle = mRandom.RangeF(15.f, 30.f);
    }
    if (mRandom.RangeI(0, 1) != 0) {
      angle = -angle;
    }
    const CVector3f direction = (points[index + 1] - points[index]).AsNormalized();
    const CVector3f axis =
        CTransform4f::LookAt(points[index], points[index + 1], CVector3f::skUpVector, 1.9073486e-06f).GetColumn(1);
    const CQuaternion rotation = CQuaternion::AxisAngle(CUnitVector3f(axis), CRelAngle::FromDegrees(angle));
    const CVector3f end = points[index] + rotation.Transform(direction * branchLength);
    if (mBranches.size() < level) {
      mBranches.reserve(long(mBranches.size()) + 1);
      mBranches.push_back(rstl::vector< TPoints >());
    }
    rstl::vector< TPoints >& branches = mBranches[level - 1];
    branches.reserve(long(branches.size()) + 1);
    branches.push_back(TPoints(mSegmentCount, CVector3f::skZeroVector));
    length *= factor;
    CalculatePointsForBolt(ctx, points[index], end, CVector3f::skZeroVector, CVector3f::skZeroVector,
                           branches.back(), amplitude, delta);
    if (level < depth) {
      CalculatePointsForBoltBranches(ctx, amplitude * falloff, falloff, delta, length, depth, level + 1,
                                     mBranches[level - 1].back());
    }
    step *= stepFactor;
    at += step;
    const int next = int(at);
    if (next == index) {
      return;
    }
    index = next;
  }
}

void CParticleElectric2::CalculateFractal(int first, int last, float amplitude, float scale) {
  const int middle = (first + last) / 2;
  const float range = float(last - first) / float(mFractalOffsets.size()) * amplitude;
  const float average = (mFractalOffsets[first] + mFractalOffsets[last]) * 0.5f;
  const float offset = average + mRandom.Float() * range - range * 0.5f;
  mFractalOffsets[middle] = mRandom.Float() * scale + offset - scale * 0.5f;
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

void CParticleElectric2::DoShutdownBehavior(NParticle::EShutdownMode mode) {
  CParticleGen::DoShutdownBehavior(mode);
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->DoShutdownBehavior(mode);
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

inline CVector3f CParticleElectric2::GetChildPosition(const CVector3f& point) const {
  return GetVar< CVector3f >(mElectricDescription->mChildTranslation) +
         GetVar< CQuaternion >(mElectricDescription->mChildRotation)
             .Transform(CVector3f::ByElementMultiply(GetVar< CVector3f >(mElectricDescription->mChildScale), point));
}

inline void CParticleElectric2::PlaceSystem(CElementGen& system, const CVector3f& point) {
  system.SetExternalDataSet(GetChildPosition(point), GetVar< CQuaternion >(mElectricDescription->mChildRotation),
                            GetVar< CVector3f >(mElectricDescription->mChildScale),
                            GetVar< CColor4f16 >(mElectricDescription->mExternalColor), mUpdateTimeOffset);
}

inline void CParticleElectric2::PlaceSwoosh(CParticleSwoosh& swoosh) {
  swoosh.SetExternalDataSet(GetVar< CVector3f >(mElectricDescription->mChildTranslation),
                            GetVar< CQuaternion >(mElectricDescription->mChildRotation),
                            GetVar< CVector3f >(mElectricDescription->mChildScale),
                            GetVar< CColor4f16 >(mElectricDescription->mExternalColor), mUpdateTimeOffset);
}

inline void CParticleElectric2::UpdateSystems(TSystems& systems, NParticle::TUpdateFlags flags) {
  if (!mSystemsShutDown && mTime >= mLifetime) {
    for (const rstl::auto_ptr< CElementGen >& system : systems) {
      system->ShutdownEffect();
      system->EnableSystemNonParticleRenderComponents(false);
    }
  }
  for (const rstl::auto_ptr< CElementGen >& system : systems) {
    system->Update(skTick, flags);
  }
}

bool CParticleElectric2::Update(double dt, NParticle::TUpdateFlags flags) {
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
  if (mPlacesChildren) {
    if (mHasSwooshes) {
      for (const CParticleElectricManager& bolt : mBolts) {
        PlaceSwoosh(*mSwooshes[bolt.mIndex]);
      }
    }
    if (mHasStartSystems) {
      for (const CParticleElectricManager& bolt : mBolts) {
        if (bolt.mStartSystem != -1) {
          PlaceSystem(*mStartSystems[bolt.mStartSystem], mLines[bolt.mIndex]->mStart);
        }
      }
    }
    if (mHasEndSystems) {
      for (const CParticleElectricManager& bolt : mBolts) {
        if (bolt.mEndSystem != -1) {
          PlaceSystem(*mEndSystems[bolt.mEndSystem], mLines[bolt.mIndex]->mEnd);
        }
      }
    }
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
    if (mTime >= mLifetime && !mSystemsShutDown) {
      mSystemsShutDown = true;
    }
    now += skTick;
    ++mTime;
  }

  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->HACK_FullUpdateForElectric(dt);
    }
  }
  BuildBounds();
  mBoundsEval->Solve(ctx);
  if (mUsesGroupNode) {
    if (mGroupNode->mHasOwnNode) {
      mGroupNode->mNodes.Clear();
      AddChildSystemsToCollectionRecursive(mGroupNode);
      mGroupNode->mHasOwnNode = false;
    }
    const CAABoxOptional bounds = GetBounds();
    mGroupNode->mBounds = bounds.valid() ? *bounds.get() : CAABox::skZeroBox;
  }
  if (flags.Has(NParticle::kUF_Default)) {
    UpdateRenderState(ctx);
  }
  mDeletable = IsSystemDeletable();
  return false;
}

inline void CParticleElectric2::EnableSwooshNode(CParticleSwoosh& swoosh, bool enable) {
  swoosh.HACK_EnableParticleSceneNodeProxyForElectric(enable);
  mGroupNode->mHasOwnNode = true;
}

inline void CParticleElectric2::SetSwooshColor(NEvaluator::CVarContext& ctx, CParticleSwoosh& swoosh,
                                               CLineManager& line, int time) {
  if (mElectricDescription->mColor.get() != nullptr) {
    mElectricDescription->mColor->GetValue(ctx, time, line.mColor);
  }
  swoosh.SetModulationColor(CParticleMath::ColorModulate(ToColor4i(line.mColor), mModulationColor), true);
}

void CParticleElectric2::UpdateElectricalEffects(NEvaluator::CVarContext& ctx) {
  for (auto it = mBolts.begin(); it != mBolts.end();) {
    CParticleElectricManager& bolt = *it;
    if (bolt.mLifetime <= 1) {
      mUsed[bolt.mIndex] = false;
      if (bolt.mStartSystem != -1) {
        mStartSystems[bolt.mStartSystem]->ShutdownEffect();
        mStartSystems[bolt.mStartSystem]->EnableSystemNonParticleRenderComponents(false);
      }
      if (bolt.mEndSystem != -1) {
        mEndSystems[bolt.mEndSystem]->ShutdownEffect();
        mEndSystems[bolt.mEndSystem]->EnableSystemNonParticleRenderComponents(false);
      }
      if (mHasSwooshes) {
        EnableSwooshNode(*mSwooshes[bolt.mIndex], false);
      }
      it = mBolts.erase(it);
      continue;
    }
    const int time = mTime - bolt.mStartTime;
    ctx.mParticle = nullptr;
    SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], time, bolt.mEndTime - bolt.mStartTime);
    if (mHasParticleVars) {
      const CAddVarSystem& vars = *mElectricDescription->mParticleVars;
      ctx.mVars[NEvaluator::kVC_Particle] = mBoltVars.get() + bolt.mIndex * vars.GetVarCount();
      if (mHasParticleVarUpdates) {
        vars._Update_Particle(ctx, time, ctx.mVars[NEvaluator::kVC_Particle]);
      }
    }
    if (mSideCount == 2) {
      InitBoltNodeOrientation(ctx, *mLines[bolt.mIndex]);
    }
    UpdateBolt(ctx, bolt, false);
    if (mHasSwooshes) {
      SetSwooshColor(ctx, *mSwooshes[bolt.mIndex], *mLines[bolt.mIndex], time);
    }
    --bolt.mLifetime;
    ++it;
  }
}

void CParticleElectric2::AddElectricalEffects(NEvaluator::CVarContext& ctx) {
  float rate = 0.f;
  if (mElectricDescription->mRate.get() != nullptr) {
    if (!mElectricDescription->mRate->GetValue(ctx, mTime, rate)) {
      mBolts.clear();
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

void CParticleElectric2::BuildBounds() {
  const bool hasParticles = HasAnyParticlesRecursive();
  mBounds.Clear();
  if (!hasParticles) {
    return;
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      AddBounds(mBounds, *mSwooshes[bolt.mIndex]);
    }
  }
  CAABoxOptional box;
  float radius = 0.f;
  for (const CParticleElectricManager& bolt : mBolts) {
    const CLineManager& line = *mLines[bolt.mIndex];
    for (const SElectric2NodeData& node : line.mNodes) {
      box.Accumulate(node.mTranslation);
      radius = CMath::FastMax(CMath::FastMax(radius, node.mLeftRadius), node.mRightRadius);
    }
    for (const rstl::vector< TPoints >& branches : line.mBranches) {
      for (const TPoints& points : branches) {
        for (const CVector3f& point : points) {
          box.Accumulate(point);
          radius = CMath::FastMax(CMath::FastMax(radius, 0.1f), 0.1f);
        }
      }
    }
  }
  if (box.valid()) {
    const CTransform4f xf =
        GetVar< CQuaternion >(mElectricDescription->mSystemRotationVar)
            .BuildTransform4f(GetVar< CVector3f >(mElectricDescription->mSystemTranslationVar),
                              GetVar< CVector3f >(mElectricDescription->mSystemScaleVar));
    const CVector3f more(radius, radius, radius);
    mBounds.Accumulate(CAABox((*box).GetMinPoint() - more, (*box).GetMaxPoint() + more).GetTransformedAABox(xf));
  }
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxBolts; ++i) {
      AddBounds(mBounds, *mStartSystems[i]);
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxBolts; ++i) {
      AddBounds(mBounds, *mEndSystems[i]);
    }
  }
}

CAABoxOptional CParticleElectric2::GetBounds() const {
  if (!HasAnyParticlesRecursive()) {
    return CAABoxOptional();
  }
  return mBounds;
}

void CParticleElectric2::UpdateRenderState(NEvaluator::CVarContext& ctx) {
  CParticleDynamicRenderState* const state = AllocRenderState();
  if (state->mCustomMaterial.get() != nullptr) {
    uint* const bolts = static_cast< uint* >(__builtin_alloca(size_t(long(mBolts.size())) * sizeof(uint)));
    for (int i = 0; i < mBolts.size(); ++i) {
      bolts[i] = mBolts[i].mIndex;
    }
    const CAddVarSystem* const nodeVars = mElectricDescription->mSubParticleVars.get();
    state->mCustomMaterial->Update_Electric2(ctx, bolts, mBolts.size(), mSegmentCount, mBoltVars.get(),
                                             mNodeVars.get(), nodeVars != nullptr ? nodeVars->GetVarCount() : 0,
                                             mElectricDescription->mSystemCustomMaterialData.get(),
                                             mElectricDescription->mParticleCustomMaterialData.get(),
                                             mElectricDescription->mTextureTransforms.get());
  }
  const rstl::single_ptr< SElectric2RenderData >& data = state->mElectric2;
  data->mRunning.clear();
  data->mSegmentCount = 0;
  for (const CParticleElectricManager& bolt : mBolts) {
    data->mRunning.push_back(bolt.mIndex);
    const CLineManager& line = *mLines[bolt.mIndex];
    data->CopyBoltSimulationData(bolt.mIndex, line.mNodes, line.mBranches);
    if (!mHasSwooshes && (!IsWhite(mModulationColor) || !IsSame(line.mColor, CColor4f16::White()))) {
      const CColor4f16 color = CColor4f16::Modulate(CColor4f16::FromColor4i(mModulationColor), line.mColor);
      for (SElectric2NodeData& node : data->mBolts[bolt.mIndex]->mNodes) {
        node.mColor = CColor4f16::Modulate(node.mColor, color);
      }
    }
  }
  data->GatherAddlVarData(ctx);
  if (mElectricDescription->mStaticRenderState->HasCustomMaterial()) {
    if (mElectricDescription->mTextureSpan.get() != nullptr) {
      mElectricDescription->mTextureSpan->GetValue(ctx, mTime, data->mTextureSpan);
    } else {
      data->mTextureSpan = 0;
    }
    data->mUV.mMinX = 0.f;
    data->mUV.mMinY = 0.f;
    data->mUV.mMaxX = 1.f;
    data->mUV.mMaxY = 1.f;
  }
  if (mElectricDescription->HasDiffuseTexture()) {
    data->mTextureTransform.mValid = false;
    data->mTextureSpan = 0;
  }
  const CAABoxOptional bounds = GetBounds();
  state->mBounds = bounds.valid() ? *bounds.get() : CAABox::skZeroBox;
  state->SetTransforms(*this);
  state->mUpdateTimeOffset = mUpdateTimeOffset;
  mNode->SetDynamicRenderState(state);
}

// The first that doesn't run starts at the point.
inline void CParticleElectric2::StartSystem(TSystems& systems, const CVector3f& point, int& index) {
  for (int i = 0; i < mMaxBolts; ++i) {
    CElementGen& system = *systems[i];
    if (system.IsEmitting() || (system.GetGenDescription()->mParticle.mHasNoParticles && system.mEmit)) {
      continue;
    }
    PlaceSystem(system, point);
    systems[i]->SetParticleEmission(true, kR_Yes);
    systems[i]->EnableSystemNonParticleRenderComponents(true);
    index = i;
    break;
  }
}

void CParticleElectric2::CreateNewParticles(NEvaluator::CVarContext& ctx, int count) {
  int index = 0;
  for (int i = 0; i < count; ++i) {
    if (mBolts.size() >= mMaxBolts) {
      return;
    }
    for (; index < mUsed.size(); ++index) {
      if (mUsed[index]) {
        continue;
      }
      mUsed[index] = true;
      int lifetime = 1;
      if (mElectricDescription->mSystemLifetime.get() != nullptr) {
        mElectricDescription->mSystemLifetime->GetValue(ctx, mTime, lifetime);
      }
      mBolts.push_back(CParticleElectricManager(index, lifetime, mTime));
      CParticleElectricManager& bolt = mBolts.back();
      const int boltLifetime = bolt.mLifetime;
      ctx.mParticle = nullptr;
      SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], 0, boltLifetime);
      if (mHasParticleVars) {
        const CAddVarSystem& vars = *mElectricDescription->mParticleVars;
        ctx.mVars[NEvaluator::kVC_Particle] = mBoltVars.get() + bolt.mIndex * vars.GetVarCount();
        vars._Init_Particle(ctx, 0, ctx.mVars[NEvaluator::kVC_Particle]);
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
      CalculatePointsForPrimaryBolt(ctx, amplitude, amplitudeDelta);
      mBranches.clear();
      int depth = 0;
      if (mElectricDescription->mBranchDepth.get() != nullptr) {
        mElectricDescription->mBranchDepth->GetValue(ctx, mTime, depth);
        if (depth > 0) {
          float falloff = 0.5f;
          if (mElectricDescription->mAmplitudeFalloff.get() != nullptr) {
            mElectricDescription->mAmplitudeFalloff->GetValue(ctx, mTime, falloff);
          }
          CalculatePointsForBoltBranches(ctx, amplitude * falloff, falloff, amplitudeDelta, 1.f, depth, 1, mPoints);
        }
      }
      CLineManager& line = *mLines[index];
      line.mBranches = mBranches;
      InitBoltNodePosition(line);
      InitBoltNodeOrientation(ctx, line);
      UpdateBolt(ctx, bolt, true);
      mTotalParticlesCreated = mTotalParticlesCreated < -1 ? 0 : mTotalParticlesCreated + 1;
      if (mHasSwooshes) {
        CParticleSwoosh& swoosh = *mSwooshes[index];
        swoosh.HACK_ReInitForElectric();
        PlaceSwoosh(swoosh);
        SetSwooshColor(ctx, swoosh, line, boltLifetime);
        int node = swoosh.GetCurrentNode();
        for (int k = 0; k < swoosh.GetNodeCount(); ++k) {
          node = (node + 1) % swoosh.GetNodeCount();
          swoosh.GetNode(node).mTranslation = mPoints[k];
        }
        EnableSwooshNode(swoosh, true);
      }
      if (mHasStartSystems) {
        StartSystem(mStartSystems, mPoints.front(), bolt.mStartSystem);
      }
      if (mHasEndSystems) {
        StartSystem(mEndSystems, mPoints.back(), bolt.mEndSystem);
      }
      break;
    }
  }
}

void CParticleElectric2::InitBoltNodePosition(CLineManager& bolt) {
  bolt.mStart = mPoints.front();
  bolt.mEnd = mPoints.back();
  for (int i = 0; i < mPoints.size(); ++i) {
    CVector3f& translation = bolt.mNodes[i].mTranslation;
    translation = mPoints[i];
    translation = GetVar< CVector3f >(mElectricDescription->mEmitterTranslationVar) +
                  GetVar< CQuaternion >(mElectricDescription->mEmitterRotationVar)
                      .TransformLocal(CVector3f::ByElementMultiply(CVector3f::skOneVector, translation));
  }
}

void CParticleElectric2::InitBoltNodeOrientation(const NEvaluator::CVarContext& ctx, CLineManager& bolt) {
  CVector3f up = CVector3f::skUpVector;
  if (mSideCount == 2) {
    // The camera's direction in the effect's space.
    const CTransform4f& camera = GetCameraTransform(ctx);
    const CParticleGen& system = *ctx.mSystem;
    const CParticleDescription& description = **system.mDescription;
    const CVector3f& scale = system.GetVar< CVector3f >(description.mSystemScaleVar);
    up = CVector3f::ByElementMultiply(
        system.GetVar< CQuaternion >(description.mSystemRotationVar).TransformInvLocal(-camera.GetColumn(2)),
        CVector3f(FastReciprocalF(scale.GetX()), FastReciprocalF(scale.GetY()), FastReciprocalF(scale.GetZ())));
  }
  SElectric2NodeData* node = &bolt.mNodes[0];
  const uchar format = mElectricDescription->mNormalFormat;
  CVector3f whole;
  if (format == 0) {
    whole = node[bolt.mNodes.size() - 1].mTranslation - node->mTranslation;
  }
  if (bolt.mNodes.size() > 1) {
    for (int i = 0; i < bolt.mNodes.size() - 1; ++i, ++node) {
      CVector3f direction = format == 1 ? node[1].mTranslation - node->mTranslation : whole;
      const float magSq = direction.MagSquared();
      if (magSq < CParticleValues::skMinNormalizableMagSqd) {
        direction = i == 0 ? CVector3f::skForwardVector : node[-1].mOrientation.GetForwardVector();
      } else {
        direction = CMath::InvSqrtF(magSq) * direction;
      }
      CMatrix3f matrix;
      CVector3f* const rows = reinterpret_cast< CVector3f* >(&matrix);
      rows[1] = up;
      rows[2] = direction;
      if (!CParticleMath::CrossIntoMatrixRow(&matrix, 3, 6, 0)) {
        rows[1] = mSideCount == 2 ? CVector3f::skUpVector : CVector3f::skBackVector;
        CParticleMath::CrossIntoMatrixRow(&matrix, 3, 6, 0);
      }
      CParticleMath::CrossIntoMatrixRow(&matrix, 6, 0, 3);
      const CQuaternion orientation = CQuaternion::FromMatrix(matrix);
      node->mOrientation = CQuaternion(orientation.GetScalar(), -orientation.GetVector());
    }
  }
  node->mOrientation = node[-1].mOrientation;
}

void CParticleElectric2::UpdateBolt(NEvaluator::CVarContext& ctx, const CParticleElectricManager& bolt, bool isNew) {
  CLineManager& line = *mLines[bolt.mIndex];
  const int time = mTime - bolt.mStartTime;
  ctx.mParticle = nullptr;
  SetTime(ctx.mTimes[NEvaluator::kVCT_Particle], time, bolt.mEndTime - bolt.mStartTime);
  if (!mHasSwooshes && mElectricDescription->mColor.get() != nullptr) {
    mElectricDescription->mColor->GetValue(ctx, time, line.mColor);
  }
  NEvaluator::CVarContextTime& along = ctx.mTimes[NEvaluator::kVCT_Line];
  SetTime(along, 0, line.mNodes.size() - 1);

  float* vars = nullptr;
  int varCount = 0;
  if (mElectricDescription->mSubParticleVars.get() != nullptr) {
    const CAddVarSystem& system = *mElectricDescription->mSubParticleVars;
    vars = mNodeVars.get() + mSegmentCount * system.GetVarCount() * bolt.mIndex;
    float* nodeVars = vars;
    for (int i = 0; i < line.mNodes.size(); ++i) {
      along.UpdateLifetimeTweenValues(i);
      ctx.mVars[NEvaluator::kVC_SubParticle] = nodeVars;
      if (isNew) {
        system._Init_SubParticle(ctx, time, nodeVars);
      } else {
        system._Update_SubParticle(ctx, time, nodeVars);
      }
      nodeVars += system.GetVarCount();
    }
    varCount = system.GetVarCount();
  }
  for (int i = 0; i < line.mNodes.size(); ++i) {
    SElectric2NodeData& node = line.mNodes[i];
    along.UpdateLifetimeTweenValues(i);
    ctx.mVars[NEvaluator::kVC_SubParticle] = vars;
    if (mElectricDescription->mLeftRadius.get() != nullptr) {
      mElectricDescription->mLeftRadius->GetValue(ctx, time, node.mLeftRadius);
      if (mElectricDescription->mLinksRadii) {
        node.mRightRadius = node.mLeftRadius;
      }
    }
    if (mElectricDescription->mRightRadius.get() != nullptr) {
      mElectricDescription->mRightRadius->GetValue(ctx, time, node.mRightRadius);
    }
    if (mElectricDescription->mRadiusScale.get() != nullptr) {
      mElectricDescription->mRadiusScale->GetValue(ctx, time, node.mRadiusScale);
    }
    if (mElectricDescription->mNodeColor.get() != nullptr) {
      mElectricDescription->mNodeColor->GetValue(ctx, time, node.mColor);
    }
    vars += varCount;
  }
}

double CParticleElectric2::GetEmitterTimeSeconds() const { return mEmitterTime; }

int CParticleElectric2::GetEmitterTimeTicks() const { return mTime; }

bool CParticleElectric2::SetModulationColor(const CColor4i& color, bool) {
  mModulationColor = color;
  return true;
}

void CParticleElectric2::ResetSystemTimeRecursive() {
  CParticleGen::ResetSystemTimeRecursive();
  mEmitterTime = 0.0;
  if (mHasSwooshes) {
    for (const rstl::auto_ptr< CParticleSwoosh >& swoosh : mSwooshes) {
      swoosh->ResetSystemTimeRecursive();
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

inline bool CParticleElectric2::AreDeletable(const TSystems& systems) const {
  for (int i = 0; i < mMaxBolts; ++i) {
    if (!systems[i]->IsSystemDeletable() && (!mSystemsShutDown || systems[i]->HasAnyParticlesRecursive())) {
      return false;
    }
  }
  return true;
}

bool CParticleElectric2::IsSystemDeletable() const {
  if ((mEmitting || mStaysForLifetime) && mTime < mLifetime) {
    return false;
  }
  if (!mBolts.empty()) {
    return false;
  }
  if (mHasStartSystems && !AreDeletable(mStartSystems)) {
    return false;
  }
  if (mHasEndSystems && !AreDeletable(mEndSystems)) {
    return false;
  }
  return true;
}

bool CParticleElectric2::HasAnyParticlesRecursive() const {
  if (!mBolts.empty()) {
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

int CParticleElectric2::GetSystemCount() const {
  int count = mBolts.size();
  if (mHasStartSystems) {
    for (int i = 0; i < mMaxBolts; ++i) {
      count += mStartSystems[i]->GetSystemCount();
    }
  }
  if (mHasEndSystems) {
    for (int i = 0; i < mMaxBolts; ++i) {
      count += mEndSystems[i]->GetSystemCount();
    }
  }
  return count;
}

bool CParticleElectric2::ForceParticleCreation(int count, bool) {
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
  CreateNewParticles(ctx, count);
  return true;
}

CVector3f CParticleElectric2::GetStartLocation() const {
  return mStartLocation.valid() ? *mStartLocation : CVector3f::skZeroVector;
}

CVector3f CParticleElectric2::GetStartVelocity() const {
  return mStartVelocity.valid() ? *mStartVelocity : CVector3f::skZeroVector;
}

CVector3f CParticleElectric2::GetEndLocation() const {
  return mEndLocation.valid() ? *mEndLocation : CVector3f::skZeroVector;
}

CVector3f CParticleElectric2::GetEndVelocity() const {
  return mEndVelocity.valid() ? *mEndVelocity : CVector3f::skZeroVector;
}

int CParticleElectric2::GetSystemLifetimeTicks() const { return mLifetime; }

void CParticleElectric2::AddToSystemLifetimeTicks(int ticks) {
  const int lifetime = mLifetime + ticks;
  mLifetime = lifetime < skForever ? lifetime : skForever;
  mSystemsShutDown = false;
  mDeletable = IsSystemDeletable();
}

void CParticleElectric2::Beam_SetStartLocationAndUpdateExistingParticle(const CVector3f& start) {
  mPlacesChildren = false;
  mStartLocation = start;
  if (mBolts.size() == 1) {
    _Beam_SetStartLocationAndUpdateExistingParticle(mBolts.front(), start);
    _Beam_UpdateStartAndEndPointParticleSystemOrientation(mBolts.front());
  }
}

void CParticleElectric2::_Beam_SetStartLocationAndUpdateExistingParticle(const CParticleElectricManager& bolt,
                                                                         const CVector3f& start) {
  if (mHasSwooshes) {
    CParticleSwoosh& swoosh = *mSwooshes[bolt.mIndex];
    if (swoosh.GetNodeCount() == 2) {
      swoosh.GetNode((swoosh.GetCurrentNode() + 1) % 2).mTranslation = start;
    }
  } else {
    CLineManager& line = *mLines[bolt.mIndex];
    if (line.mNodes.size() == 2) {
      line.mNodes[0].mTranslation = start;
    }
  }
  if (mHasStartSystems && bolt.mStartSystem != -1) {
    mStartSystems[bolt.mStartSystem]->SetExternalTranslation(GetChildPosition(start));
  }
}

void CParticleElectric2::_Beam_UpdateStartAndEndPointParticleSystemOrientation(const CParticleElectricManager& bolt) {
  const bool hasStart = mHasStartSystems && bolt.mStartSystem != -1;
  const bool hasEnd = mHasEndSystems && bolt.mEndSystem != -1;
  if (!hasStart && !hasEnd) {
    return;
  }
  const CUnitVector3f& forward = static_cast< const CUnitVector3f& >(CVector3f::skForwardVector);
  const CUnitVector3f direction(*mEndLocation - *mStartLocation);
  if (hasStart) {
    mStartSystems[bolt.mStartSystem]->SetExternalRotation(
        CQuaternion::LookAt(forward, direction, CRelAngle::FromRadians(6.2831855f)));
  }
  if (hasEnd) {
    mEndSystems[bolt.mEndSystem]->SetExternalRotation(
        CQuaternion::LookAt(forward, -direction, CRelAngle::FromRadians(6.2831855f)));
  }
}

void CParticleElectric2::Beam_SetEndLocationAndUpdateExistingParticle(const CVector3f& end) {
  mPlacesChildren = false;
  mEndLocation = end;
  if (mBolts.size() == 1) {
    _Beam_SetEndLocationAndUpdateExistingParticle(mBolts.front(), end);
    _Beam_UpdateStartAndEndPointParticleSystemOrientation(mBolts.front());
  }
}

void CParticleElectric2::_Beam_SetEndLocationAndUpdateExistingParticle(const CParticleElectricManager& bolt,
                                                                       const CVector3f& end) {
  if (mHasSwooshes) {
    CParticleSwoosh& swoosh = *mSwooshes[bolt.mIndex];
    if (swoosh.GetNodeCount() == 2) {
      swoosh.GetNode((swoosh.GetCurrentNode() + 2) % 2).mTranslation = end;
    }
  } else {
    CLineManager& line = *mLines[bolt.mIndex];
    if (line.mNodes.size() == 2) {
      line.mNodes[1].mTranslation = end;
    }
  }
  if (mHasEndSystems && bolt.mEndSystem != -1) {
    mEndSystems[bolt.mEndSystem]->SetExternalTranslation(GetChildPosition(end));
  }
}

void CParticleElectric2::Beam_SetStartAndEndLocationAndUpdateExistingParticle(const CVector3f& start,
                                                                              const CVector3f& end) {
  mPlacesChildren = false;
  mStartLocation = start;
  mEndLocation = end;
  if (mBolts.size() == 1) {
    const CParticleElectricManager& bolt = mBolts.front();
    _Beam_SetStartLocationAndUpdateExistingParticle(bolt, start);
    _Beam_SetEndLocationAndUpdateExistingParticle(bolt, end);
    _Beam_UpdateStartAndEndPointParticleSystemOrientation(bolt);
    _HACK_Beam_SetEndLocationForStartPointSystem(bolt, end);
  }
}

void CParticleElectric2::_HACK_Beam_SetEndLocationForStartPointSystem(const CParticleElectricManager& bolt,
                                                                      const CVector3f& end) {
  static const CGuid sEndLocation(CGuid::FromString(rstl::string_l("a59607ba-4ebe-4d9c-a634-d2f347c2c16d")));
  if (!mHasStartSystems || bolt.mStartSystem == -1) {
    return;
  }
  CParticleVariables& variables = mStartSystems[bolt.mStartSystem]->mParticleVariables;
  if (variables.GetDescription() == nullptr) {
    return;
  }
  const SParticleVarVector3Handle handle = variables.GetDescription()->GetVector3Handle(sEndLocation);
  if (CParticleVariablesDescription::IsHandleValidInternal(handle.mIdx)) {
    variables.BindVector3(handle, end);
  }
}

void CParticleElectric2::Beam_Reset() {
  mTimeLeft = 0.0;
  mLifetime = 0;
  mEmitterTime = 0.0;
  mGeneratorRemainder = 0.f;
  mTime = 0;
  xa0_1_ = false;
  mDeletable = false;
  mEmit = true;
  mEnabled = true;
  mNeedsInit = true;
  mEmitting = true;
  for (int i = 0; i < mUsed.size(); ++i) {
    mUsed[i] = false;
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->HACK_EnableParticleSceneNodeProxyForElectric(false);
    }
    mBolts.clear();
    mGroupNode->mNodes.Clear();
    AddChildSystemsToCollectionRecursive(mGroupNode);
    mGroupNode->mHasOwnNode = false;
  }
  if (mHasStartSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
      system->ShutdownEffectInstantlyWithRecursiveOverride(NParticle::kSM_DestroyParticles);
      system->EnableSystemNonParticleRenderComponents(false);
      system->ResetSystemTimeRecursive();
    }
  }
  if (mHasEndSystems) {
    for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
      system->ShutdownEffectInstantlyWithRecursiveOverride(NParticle::kSM_DestroyParticles);
      system->EnableSystemNonParticleRenderComponents(false);
      system->ResetSystemTimeRecursive();
    }
  }
  mBolts.clear();
  NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
  InitLifetime(ctx);
}

bool CParticleElectric2::Beam_AllowEmission() { return mTime == 0; }

void CParticleElectric2::Nodule_SetStartAndEndLocationAndUpdateExistingParticle(const CVector3f& start,
                                                                                const CVector3f& end) {
  mPlacesChildren = false;
  mStartLocation = start;
  mEndLocation = end;
  for (const CParticleElectricManager& bolt : mBolts) {
    _Beam_SetStartLocationAndUpdateExistingParticle(bolt, start);
    _Beam_SetEndLocationAndUpdateExistingParticle(bolt, end);
    _Beam_UpdateStartAndEndPointParticleSystemOrientation(bolt);
  }
}

bool CParticleElectric2::SystemHasLight() const {
  if (mHasStartSystems) {
    return mStartSystems[0]->SystemHasLight();
  }
  if (mHasEndSystems) {
    return mEndSystems[0]->SystemHasLight();
  }
  return false;
}

bool CParticleElectric2::GetSystemEnabled() const { return mEnabled && mAwake; }

bool CParticleElectric2::EnableSystem(bool enable) {
  if (mEnabled == enable) {
    return false;
  }
  mEnabled = enable;
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->EnableSystem(enable);
    }
  }
  for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
    system->EnableSystem(enable);
  }
  for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
    system->EnableSystem(enable);
  }
  return true;
}

void CParticleElectric2::EnableSystemDueToSleepDistance(bool enable) {
  if (mAwake == enable) {
    return;
  }
  mAwake = enable;
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->EnableSystemDueToSleepDistance(enable);
    }
  }
  for (const rstl::auto_ptr< CElementGen >& system : mStartSystems) {
    system->EnableSystemDueToSleepDistance(enable);
  }
  for (const rstl::auto_ptr< CElementGen >& system : mEndSystems) {
    system->EnableSystemDueToSleepDistance(enable);
  }
}

bool CParticleElectric2::SetParticleEmission(bool emit, ERecursive) {
  mEmitting = emit;
  return true;
}

uint CParticleElectric2::StaticResType() { return CParticleElectric2Description::ResType(); }

void CParticleElectric2::AddChildSystemsToCollectionRecursive(
    const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const {
  if (mHasSwooshes) {
    for (const CParticleElectricManager& bolt : mBolts) {
      mSwooshes[bolt.mIndex]->AddChildSystemsToCollectionRecursive(group);
    }
  } else if (mNode.get() != nullptr && mNode->GetNode().get() != nullptr) {
    group->mNodes.AddNodeHandle(mNode->GetNode());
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

int CParticleElectric2::GetDirectChildSystemCount() const {
  return mStartSystems.size() + mSwooshes.size() + mEndSystems.size();
}

CParticleDynamicRenderState* CParticleElectric2::AllocRenderState() {
  CParticleDynamicRenderState* state = mRenderStates.FindAvail();
  if (state == nullptr) {
    state = new CParticleDynamicRenderState;
    const CAddVarSystem* const boltVars = mElectricDescription->mParticleVars.get();
    const CAddVarSystem* const nodeVars = mElectricDescription->mSubParticleVars.get();
    state->mElectric2.reset(SElectric2RenderData::New(
        mMaxBolts, mSegmentCount, mSideCount, mBoltVars.get(), mNodeVars.get(),
        boltVars != nullptr ? boltVars->GetVarCount() : 0, nodeVars != nullptr ? nodeVars->GetVarCount() : 0,
        &mElectricDescription->mIntensityVar, SElectric2RenderData::kMaxVars));
    if (mElectricDescription->mStaticRenderState->HasCustomMaterial()) {
      state->mCustomMaterial.reset(new SParticleDynamicCustomMaterialData);
    }
    mRenderStates.push_back_non_atomic(state);
  }
  return state;
}

SVisorEffectDataResult CParticleElectric2::MPT_GetVisorEffectData() {
  SVisorEffectDataResult result;
  if (mElectricDescription->mVisorEffect.mIsUsed) {
    NEvaluator::CVarContext ctx(this, mVars.get(), mExternalData.get(), mRandom);
    SetTime(ctx.mTimes[NEvaluator::kVCT_System], mTime, mLifetime);
    SVisorEffectData_MP1::ExtractCurrentData(ctx, mTime, mElectricDescription->mVisorEffect, result);
  }
  return result;
}

int CParticleElectric2::GetTotalParticlesCreated() const { return mTotalParticlesCreated; }

bool CParticleElectric2::GetParticleEmission() const { return mEmitting; }

void CParticleElectric2::MPT_SetOrientation(const CTransform4f&) {}
void CParticleElectric2::MPT_SetTranslation(const CVector3f&) {}
void CParticleElectric2::MPT_SetGlobalOrientation(const CTransform4f&) {}
void CParticleElectric2::MPT_SetGlobalTranslation(const CVector3f&) {}
void CParticleElectric2::MPT_SetGlobalScale(const CVector3f&) {}
void CParticleElectric2::MPT_SetLocalScale(const CVector3f&) {}

CTransform4f CParticleElectric2::MPT_GetOrientation() const { return CTransform4f::skIdentity; }
const CVector3f& CParticleElectric2::MPT_GetTranslation() const { return CVector3f::skZeroVector; }
CTransform4f CParticleElectric2::MPT_GetGlobalOrientation() const { return CTransform4f::skIdentity; }
const CVector3f& CParticleElectric2::MPT_GetGlobalTranslation() const { return CVector3f::skZeroVector; }
const CVector3f& CParticleElectric2::MPT_GetGlobalScale() const { return CVector3f::skOneVector; }

void CParticleElectric2::DestroyParticles(ERecursive) {}

const CAABoxOptional& CParticleElectric2BoundsEval::SolveFunc(NEvaluator::CVarContext& ctx) {
  const CAABoxOptional bounds = static_cast< const CParticleElectric2* >(ctx.mSystem)->GetBounds();
  mBox.Clear();
  if (bounds.valid()) {
    mBox.Set(*bounds);
  }
  return mBox;
}

// CParticleGen only knows these effects by this function.
static CParticleGen* const ConstructElectric2(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                              const TLockedToken< CParticleDescription >& desc,
                                              const CParticleSystemParms& parms) {
  return NEW CParticleElectric2(scene, reinterpret_cast< const TLockedToken< CParticleElectric2Description >& >(desc), parms, false);
}

static const bool skIsRegistered = (CParticleGen::SetConstructElectric2Func(ConstructElectric2), true);
