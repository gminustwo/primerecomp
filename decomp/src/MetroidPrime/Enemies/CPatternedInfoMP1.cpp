#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "rstl/string.inl"

const uint CPatternedInfoMP1::kMinCorrectParameterCount = 35;
const uint CPatternedInfoMP1::kMaxCorrectParameterCount = 40;

// Sounds have ids now: the old numbers are read and forgotten.
static inline CObjectId SkipSfxId(CInputStream& in) {
  in.Get< int >();
  return CObjectId::Invalid();
}

CPatternedInfoMP1::CPatternedInfoMP1(CInputStream& in, uint pcount)
: mMass(in.Get< float >())
, mSpeed(in.Get< float >())
, mTurnSpeed(in.Get< float >())
, mDetectionRange(in.Get< float >())
, mDetectionHeightRange(in.Get< float >())
, mDetectionAngle(in.Get< float >())
, mMinAttackRange(in.Get< float >())
, mMaxAttackRange(in.Get< float >())
, mAverageAttackTime(in.Get< float >())
, mAttackTimeVariation(in.Get< float >())
, mLeashRadius(in.Get< float >())
, mPlayerLeashRadius(in.Get< float >())
, mPlayerLeashTime(in.Get< float >())
, mContactDamageInfo(in)
, mDamageWaitTime(in.Get< float >())
, mHealthInfo(in)
, mDamageVulnerability(in)
, mHalfExtent(in.Get< float >())
, mHeight(in.Get< float >())
, mBodyOrigin(in)
, mStepUpHeight(in.Get< float >())
, mXDamage(in.Get< float >())
, mFrozenXDamage(in.Get< float >())
, mXDamageDelay(in.Get< float >())
, mDeathSfx(SkipSfxId(in))
, mAnimParams(in)
, mActive(in.ReadBool())
, x151_(false)
, x152_(false)
, x153_(false)
, x154_(false)
, mStateMachineId(in)
, mIntoFreezeDur(in.Get< float >())
, mOutOfFreezeDur(in.Get< float >())
, mFreezeDur(in.Get< float >())
, mPathfindingIndex(in.Get< int >())
, mParticle1Scale(in)
, mParticle1(in)
, mElectric(in)
, mParticle2Scale(pcount >= 36 ? CVector3f(in) : CVector3f::skZeroVector)
, mParticle2(pcount >= 37 ? CObjectId(in) : gkInvalidAssetId)
, mIceShatterSfx(pcount >= 38 ? SkipSfxId(in) : CObjectId::Invalid())
, x1e8_(pcount >= 39 ? in.ReadBool() : true)
, x1e9_(pcount >= 40 ? in.ReadBool() : false)
, mShadowStrength(pcount >= 41 ? in.Get< float >() : NSimpleShadow::default_shadow_strength()) {}

CPatternedInfoMP1::CPatternedInfoMP1(
    float mass, float speed, float turnSpeed, float detectionRange, float detectionHeightRange,
    float detectionAngle, float minAttackRange, float maxAttackRange, float averageAttackTime,
    float attackTimeVariation, float leashRadius, float playerLeashRadius, float playerLeashTime,
    const CDamageInfoMP1& contactDamage, float damageWaitTime, const CHealthInfoMP1& health,
    const CDamageVulnerabilityMP1& vulnerability, float halfExtent, float height,
    const CVector3f& bodyOrigin, bool x151, float stepUpHeight, float xDamage, float frozenXDamage,
    float xDamageDelay, const CObjectId& deathSfx, const CObjectId& acs,
    const rstl::string& character, const rstl::string& defaultAnim, bool active,
    const CObjectId& stateMachine, float intoFreezeDur, float outOfFreezeDur, float freezeDur,
    int pathfindingIndex, const CVector3f& particle1Scale, const CObjectId& particle1,
    const CObjectId& electric, const CVector3f& particle2Scale, const CObjectId& particle2,
    const CObjectId& iceShatterSfx, const rstl::string& x1d0, bool x1e8, bool x1e9,
    float shadowStrength, bool x152, bool x153, bool x154)
: mMass(mass)
, mSpeed(speed)
, mTurnSpeed(turnSpeed)
, mDetectionRange(detectionRange)
, mDetectionHeightRange(detectionHeightRange)
, mDetectionAngle(detectionAngle)
, mMinAttackRange(minAttackRange)
, mMaxAttackRange(maxAttackRange)
, mAverageAttackTime(averageAttackTime)
, mAttackTimeVariation(attackTimeVariation)
, mLeashRadius(leashRadius)
, mPlayerLeashRadius(playerLeashRadius)
, mPlayerLeashTime(playerLeashTime)
, mContactDamageInfo(contactDamage)
, mDamageWaitTime(damageWaitTime)
, mHealthInfo(health)
, mDamageVulnerability(vulnerability)
, mHalfExtent(halfExtent)
, mHeight(height)
, mBodyOrigin(bodyOrigin)
, mStepUpHeight(stepUpHeight)
, mXDamage(xDamage)
, mFrozenXDamage(frozenXDamage)
, mXDamageDelay(xDamageDelay)
, mDeathSfx(deathSfx)
, mAnimParams(acs, character, defaultAnim)
, mActive(active)
, x151_(x151)
, x152_(x152)
, x153_(x153)
, x154_(x154)
, mStateMachineId(stateMachine)
, mIntoFreezeDur(intoFreezeDur)
, mOutOfFreezeDur(outOfFreezeDur)
, mFreezeDur(freezeDur)
, mPathfindingIndex(pathfindingIndex)
, mParticle1Scale(particle1Scale)
, mParticle1(particle1)
, mElectric(electric)
, mParticle2Scale(particle2Scale)
, mParticle2(particle2)
, mIceShatterSfx(iceShatterSfx)
, x1d0_(x1d0)
, x1e8_(x1e8)
, x1e9_(x1e9)
, mShadowStrength(shadowStrength) {}

CPatternedInfoMP1::CPatternedInfoMP1(const CHealthInfoMP1& health,
                                     const CDamageVulnerabilityMP1& vulnerability,
                                     CObjectId stateMachine)
: mMass(0.f)
, mSpeed(0.f)
, mTurnSpeed(0.f)
, mDetectionRange(0.f)
, mDetectionHeightRange(0.f)
, mDetectionAngle(0.f)
, mMinAttackRange(0.f)
, mMaxAttackRange(0.f)
, mAverageAttackTime(0.f)
, mAttackTimeVariation(0.f)
, mLeashRadius(0.f)
, mPlayerLeashRadius(0.f)
, mPlayerLeashTime(0.f)
, mDamageWaitTime(0.f)
, mHealthInfo(health)
, mDamageVulnerability(vulnerability)
, mHalfExtent(0.f)
, mHeight(0.f)
, mBodyOrigin(0.f, 0.f, 0.f)
, mStepUpHeight(0.f)
, mXDamage(0.f)
, mXDamageDelay(0.f)
, mDeathSfx(CObjectId::Invalid())
, mAnimParams(gkInvalidAssetId, CAnimResMPT::skInvalidCharacter.GetString(),
              CAnimResMPT::skInvalidAnimation.GetString())
, mActive(true)
, x151_(false)
, x152_(false)
, x153_(false)
, x154_(false)
, mStateMachineId(stateMachine)
, mIntoFreezeDur(0.f)
, mOutOfFreezeDur(0.f)
, mFreezeDur(0.f)
, mParticle1Scale(CVector3f::skZeroVector)
, mParticle1(gkInvalidAssetId)
, mElectric(gkInvalidAssetId)
, mParticle2Scale(CVector3f::skZeroVector)
, mParticle2(gkInvalidAssetId)
, mIceShatterSfx(CObjectId::Invalid())
, x1e8_(true)
, x1e9_(false)
, mShadowStrength(NSimpleShadow::default_shadow_strength()) {}

rstl::pair< bool, uint > CPatternedInfoMP1::HasCorrectParameterCount(CInputStream& in,
                                                                     const char*) {
  const uint pcount = in.Get< int >();
  return rstl::pair< bool, uint >(
      pcount >= kMinCorrectParameterCount && pcount <= kMaxCorrectParameterCount, pcount);
}
