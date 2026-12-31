#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/algorithm.hpp"

const float CKnockBackMgrMP1::skMinKnockBackDist = 0.001f;
const float CKnockBackMgrMP1::skMinHurledDistance = 5.f;
const float CKnockBackMgrMP1::skDeltaPowerResistanceMult = 2.f;
const float CKnockBackMgrMP1::skKnockBackForceTime[2] = {0.1f, 0.3f};
const float CKnockBackMgrMP1::skKnockBackDistanceVariance = 0.2f;
const float CKnockBackMgrMP1::skReleaseKnockBackPower = 10.f;
const float CKnockBackMgrMP1::skComboReleaseTime = 0.05f;
const float CKnockBackMgrMP1::skHeavyHitKnockBackDist = 2.f;
const CKnockBackMgrMP1::SEffectInfo CKnockBackMgrMP1::skNoEffect = {kAR_None, kFU_None, 0.f, 0.f};

// By the size, the weapon (power, wave, ice and plasma, each also charged and as a combo; missile, bomb, power bomb,
// phazon) and the enemy's state: alive, dead, frozen alive, frozen dead.
const CKnockBackMgrMP1::SEffectInfo CKnockBackMgrMP1::skpKnockBackEffectInfo[3][19][4] = {
    {
        // small
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 1.f, 0.f}},
        {{kAR_Hurled, kFU_Shock, 2.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, 0.f}},
        {{kAR_None, kFU_Shock, 4.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 4.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 0.f, 0.f}},
        {{kAR_Hurled, kFU_Shock, 4.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_Shock, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 5.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 5.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 8.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 4.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_ExplodeDeath, 0.f, -1.f}, {kAR_Fall, kFU_ExplodeDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
    },
    {
        // medium
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 1.f, 0.f}},
        {{kAR_KnockBack, kFU_Shock, 2.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, 0.f}},
        {{kAR_None, kFU_Shock, 4.f, -1.f}, {kAR_Hurled, kFU_Shock, 4.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 0.f, 0.f}},
        {{kAR_Hurled, kFU_Shock, 4.f, -1.f}, {kAR_Hurled, kFU_Shock, 4.f, -1.f},
         {kAR_Hurled, kFU_Shock, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f}},
        {{kAR_None, kFU_Freeze, 5.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 5.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 8.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 8.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 4.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f},
         {kAR_None, kFU_Freeze, 4.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_Burn, 6.f, -1.f}, {kAR_Fall, kFU_BurnDeath, 6.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_BurnDeath, 6.f, -1.f}, {kAR_Fall, kFU_BurnDeath, 6.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Burn, 6.f, -1.f}, {kAR_Fall, kFU_BurnDeath, 0.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_KnockBack, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_LaggedBurnDeath, 0.f, -1.f}, {kAR_Fall, kFU_LaggedBurnDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_PhazeOut, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
    },
    {
        // large
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 1.f, 0.f}},
        {{kAR_Flinch, kFU_Shock, 2.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 2.f, 0.f}},
        {{kAR_None, kFU_Shock, 4.f, -1.f}, {kAR_Hurled, kFU_Shock, 4.f, -1.f},
         {kAR_None, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_Shock, 4.f, 0.f}},
        {{kAR_Hurled, kFU_Shock, 4.f, -1.f}, {kAR_Hurled, kFU_Shock, 4.f, -1.f},
         {kAR_Hurled, kFU_Shock, 4.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f},
         {kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f}},
        {{kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f},
         {kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f}},
        {{kAR_None, kFU_Freeze, 4.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f},
         {kAR_None, kFU_Freeze, 4.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_None, 0.f, 0.f},
         {kAR_None, kFU_Freeze, 2.5f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_Burn, 6.f, -1.f}, {kAR_Fall, kFU_Burn, 6.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_KnockBack, kFU_Burn, 6.f, -1.f}, {kAR_Fall, kFU_Burn, 6.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_None, kFU_Burn, 6.f, -1.f}, {kAR_Fall, kFU_BurnDeath, 0.f, -1.f},
         {kAR_KnockBack, kFU_Burn, 6.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Hurled, kFU_None, 0.f, -1.f},
         {kAR_KnockBack, kFU_IceDeath, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_None, 0.f, -1.f},
         {kAR_None, kFU_None, 0.f, 0.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Hurled, kFU_LaggedBurnDeath, 0.f, -1.f}, {kAR_Hurled, kFU_LaggedBurnDeath, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
        {{kAR_Flinch, kFU_None, 0.f, -1.f}, {kAR_Fall, kFU_PhazeOut, 0.f, -1.f},
         {kAR_Hurled, kFU_IceDeath, 0.f, -1.f}, {kAR_Fall, kFU_IceDeath, 0.f, -1.f}},
    },
};

CKnockBackMgrMP1::CKnockBackMgrMP1(ECreatureSize size)
: mSize(size)
, mActiveParms(skNoEffect)
, mDeferredWeaponType(kWT_None)
, mMinAnimReaction(kAR_None)
, mMaxAnimReaction(kAR_Fall)
, mPhysicsType(kPKB_Zero)
, mImpulseDir(CVector3f::skZeroVector)
, mImpulseMag(0.f)
, mImpulseRemTime(0.f)
, mFlinchRemTime(0.f)
, mDeferRemTime(0.f)
, x6c_(0)
, x70_(0)
, x74_(0)
, mSeverity(pas::kS_One)
, mAnimReactions(0)
, mEnablePhysics(true)
, mEnableFreeze(true)
, mEnableShock(false)
, mEnableBurn(true)
, mEnableBurnDeath(true)
, mEnableExplodeDeath(true)
, mEnableLaggedBurnDeath(true)
, x81_7_(true)
, x82_0_(true)
, mInDeferredKnockBack(false)
, mLocomotionDuringElectrocution(false) {
  for (int i = 0; i <= kAR_Fall; ++i) {
    mDistanceRanges.push_back(rstl::pair< float, float >(0.f, __FLT_MAX__));
    EnableAnimReaction(EAnimReaction(i), true);
  }
}

void CKnockBackMgrMP1::EnableAnimReaction(EAnimReaction reaction, bool enable) {
  const uchar mask = uchar(1 << reaction);
  if (enable) {
    mAnimReactions |= mask;
  } else {
    mAnimReactions &= ~mask;
  }
}

bool CKnockBackMgrMP1::IsAnimReactionEnabled(EAnimReaction reaction) const {
  return (mAnimReactions & uchar(1 << reaction)) != 0;
}

void CKnockBackMgrMP1::SetAnimReactionRange(EAnimReaction min, EAnimReaction max) {
  mMinAnimReaction = min;
  mMaxAnimReaction = max;
}

void CKnockBackMgrMP1::SetPhysicsKnockBackType(EPhysicsKnockBackType type) { mPhysicsType = type; }

void CKnockBackMgrMP1::EnableKnockBackPhysics(bool enable) {
  mEnablePhysics = enable;
  if (!enable) {
    mImpulseMag = 0.f;
    mImpulseRemTime = 0.f;
  }
}

void CKnockBackMgrMP1::ClampKnockBackDistance(EAnimReaction reaction, float min, float max) {
  if (reaction >= 0 && reaction <= kAR_Fall) {
    mDistanceRanges[reaction] = rstl::pair< float, float >(min, max);
  }
}

void CKnockBackMgrMP1::HitByComboWeapon(EWeaponType type) {
  mDeferredWeaponType = type;
  mDeferRemTime = skComboReleaseTime;
}

void CKnockBackMgrMP1::SetCreatureSize(ECreatureSize size) { mSize = size; }

void CKnockBackMgrMP1::ApplyKnockBack(const CVector3f& backVec, CStateManager& mgr, CPatternedMP1& owner,
                                      const CDamageInfoMP1& info, float magnitude, bool direct) {
  if (mInDeferredKnockBack) {
    return;
  }
  CVector3f back = CVector3f(backVec.GetX(), 0.f, backVec.GetZ()).AsNormalizedOrZero();
  if (!back.IsNormalizable()) {
    back = -owner.GetTransform().GetColumn(2);
  }
  ComputeKnockBackType(owner, info, info.GetWeaponMode().GetType(), direct);
  ApplyAnimReaction(back, mgr, owner, magnitude);
  AddKnockBackForce(owner, back, skHeavyHitKnockBackDist);
}

void CKnockBackMgrMP1::ComputeKnockBackType(CPatternedMP1& owner, const CDamageInfoMP1& info, EWeaponType type,
                                            bool direct) {
  mActiveParms = skNoEffect;
  const int weapon = ComputeWeaponDischargeType(info, type, direct);
  if (weapon != -1) {
    mActiveParms = skpKnockBackEffectInfo[mSize][weapon][ComputeKnockBackState(owner)];
    ClampKnockBackEffect(owner);
  }
}

void CKnockBackMgrMP1::ApplyAnimReaction(const CVector3f& backVec, CStateManager& mgr, CPatternedMP1& owner,
                                         float magnitude) {
  CBodyControllerMP1& body = *owner.BodyCtrl();
  switch (mActiveParms.mAnimReaction) {
  case kAR_Hurled: {
    float distance = skMinHurledDistance;
    if (const CHealthInfoMP1* const health = owner.HealthInfo(mgr)) {
      distance += ComputeKnockBackDistance(mgr, owner, magnitude, health->GetKnockBackResistance());
    }
    const float speed = CMath::SqrtF(distance * 0.5f * owner.GetGravityConstant());
    const CVector3f launch = backVec + CVector3f::skUpVector * backVec.Magnitude();
    if (launch.IsNormalizable()) {
      body.CommandMgr().DeliverCmd(CBCHurledCmdMP1(-backVec, launch.AsNormalized() * speed));
      owner.SetConstantForceWR(mgr, CVector3f(-0.f, -owner.GetMass(mgr) * owner.GetGravityConstant(), 0.f));
    }
    break;
  }
  case kAR_Fall:
    body.CommandMgr().DeliverCmd(CBCKnockDownCmdMP1(-backVec, mSeverity));
    break;
  case kAR_KnockBack:
    body.CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(-backVec, mSeverity));
    break;
  case kAR_Flinch: {
    const CPASSearchResult best =
        body.FindBestAnimation(CPASAnimParmData(pas::kAS_AdditiveFlinch), owner.Area()->Random());
    if (best.first > 0.f) {
      owner.AnimationData()->AddAdditiveAnimation(best.second, 1.f, false, true);
      mFlinchRemTime =
          rstl::max_val(mFlinchRemTime, owner.GetAnimationData()->GetAnimationDuration(best.second));
    }
    break;
  }
  default:
    break;
  }
}

void CKnockBackMgrMP1::AddKnockBackForce(CPatternedMP1& owner, const CVector3f& backVec, float magnitude) {
  if (mEnablePhysics && mActiveParms.mAnimReaction == kAR_KnockBack && mActiveParms.mFollowUp != kFU_Freeze) {
    mImpulseDir = backVec.IsNormalizable() ? backVec.AsNormalized() : -owner.GetTransform().GetColumn(2);
    if (mImpulseRemTime <= 0.f) {
      mImpulseMag = magnitude;
    } else {
      mImpulseMag += (1.f - mImpulseRemTime / skKnockBackForceTime[mPhysicsType]) * magnitude;
    }
    mImpulseRemTime = skKnockBackForceTime[mPhysicsType];
  }
}

void CKnockBackMgrMP1::Update(float dt, CStateManager& mgr, CPatternedMP1& owner) {
  ApplyKnockBackForce(mgr, owner, dt);
  mFlinchRemTime -= dt;
  if (CheckReleaseFromEffect(dt)) {
    ApplyKnockbackFromRelease(mgr, owner);
  }
  if (mLocomotionDuringElectrocution && owner.GetBodyCtrl()->IsElectrocuting()) {
    owner.BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_Locomotion));
  }
}

void CKnockBackMgrMP1::ApplyKnockBackForce(CStateManager& mgr, CPhysicsActorMP1& owner, float dt) {
  mImpulseRemTime = CMath::FastMax(0.f, mImpulseRemTime - dt);
  if (!owner.GetMaterialList().HasMaterial(kMT_Immovable) && mImpulseRemTime > 0.f) {
    float scale = 1.f;
    if (mPhysicsType == kPKB_One) {
      scale = mImpulseRemTime / skKnockBackForceTime[mPhysicsType];
    }
    const CVector3f velocity = mImpulseDir * (mImpulseMag * scale);
    const CVector3f move = velocity * dt * (1.f / skKnockBackForceTime[mPhysicsType]);
    owner.MoveInOneFrameWR(mgr, owner.GetTranslation() + move, dt);
  }
}

bool CKnockBackMgrMP1::CheckReleaseFromEffect(float dt) {
  mDeferRemTime -= dt;
  return mDeferredWeaponType != kWT_None && mDeferRemTime <= 0.f;
}

void CKnockBackMgrMP1::ApplyKnockbackFromRelease(CStateManager& mgr, CPatternedMP1& owner) {
  if (mDeferredWeaponType == kWT_Wave) {
    const int kWaveComboed = 7;
    mActiveParms = skpKnockBackEffectInfo[mSize][kWaveComboed][ComputeKnockBackState(owner)];
    ClampKnockBackEffect(owner);
    if (owner.HealthInfo(mgr) != nullptr) {
      const CVector3f backVec = -owner.GetTransform().GetColumn(2);
      ApplyAnimReaction(backVec, mgr, owner, skReleaseKnockBackPower);
      AddKnockBackForce(owner, backVec, skHeavyHitKnockBackDist);
      const CDamageInfoMP1 info(CWeaponModeMP1(mDeferredWeaponType, false, true, false), 0.f, 0.f,
                                skReleaseKnockBackPower, CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
      mInDeferredKnockBack = true;
      owner.KnockBack(backVec, mgr, info, skReleaseKnockBackPower, true, mInDeferredKnockBack);
      mInDeferredKnockBack = false;
    }
  }
  mDeferRemTime = 0.f;
  mActiveParms = skNoEffect;
  mDeferredWeaponType = kWT_None;
}

int CKnockBackMgrMP1::ComputeWeaponDischargeType(const CDamageInfoMP1& info, EWeaponType type, bool direct) const {
  int charge = 0;
  if (info.GetWeaponMode().IsCharged()) {
    charge = 1;
  } else if (info.GetWeaponMode().IsComboed()) {
    charge = 2;
  }
  switch (type) {
  case kWT_Power:
    return direct ? charge : charge + 1;
  case kWT_Ice:
    return direct ? charge + 8 : charge + 9;
  case kWT_Wave:
    return charge + 4;
  case kWT_Plasma:
    return charge + 12;
  case kWT_Bomb:
    return 16;
  case kWT_PowerBomb:
    return 17;
  case kWT_Missile:
    return 15;
  case kWT_Phazon:
    return 18;
  default:
    return -1;
  }
}

CKnockBackMgrMP1::ECharacterState CKnockBackMgrMP1::ComputeKnockBackState(CPatternedMP1& owner) const {
  if (owner.GetBodyCtrl()->IsFrozen()) {
    return owner.IsAlive() ? kKBCS_FrozenAlive : kKBCS_FrozenDead;
  }
  return owner.IsAlive() ? kKBCS_Alive : kKBCS_Dead;
}

void CKnockBackMgrMP1::ClampKnockBackEffect(CPatternedMP1& owner) {
  if (mActiveParms.mAnimReaction < mMinAnimReaction) {
    mActiveParms.mAnimReaction = mMinAnimReaction;
  } else if (mActiveParms.mAnimReaction > mMaxAnimReaction) {
    mActiveParms.mAnimReaction = mMaxAnimReaction;
  }
  EAnimReaction reaction = kAR_None;
  const CBodyControllerMP1& body = *owner.BodyCtrl();
  if (owner.IsAlive()) {
    if (body.HasBodyState(pas::kAS_Hurled) && IsAnimReactionEnabled(kAR_Hurled) &&
        mActiveParms.mAnimReaction >= kAR_Hurled) {
      reaction = kAR_Hurled;
    } else if (body.HasBodyState(pas::kAS_KnockBack) && IsAnimReactionEnabled(kAR_KnockBack) &&
               mActiveParms.mAnimReaction >= kAR_KnockBack) {
      reaction = kAR_KnockBack;
    } else if (body.HasBodyState(pas::kAS_AdditiveFlinch) && IsAnimReactionEnabled(kAR_Flinch) &&
               mActiveParms.mAnimReaction >= kAR_Flinch) {
      reaction = kAR_Flinch;
    }
  } else if (body.HasBodyState(pas::kAS_Fall) && IsAnimReactionEnabled(kAR_Fall) &&
             (mActiveParms.mAnimReaction >= kAR_Fall ||
              (!body.HasBodyState(pas::kAS_Hurled) && mActiveParms.mAnimReaction >= kAR_Hurled))) {
    reaction = kAR_Fall;
  } else if (body.HasBodyState(pas::kAS_Hurled) && IsAnimReactionEnabled(kAR_Hurled) &&
             mActiveParms.mAnimReaction >= kAR_Hurled) {
    reaction = kAR_Hurled;
  }
  mActiveParms.mAnimReaction = reaction;
  bool enabled = true;
  switch (mActiveParms.mFollowUp) {
  case kFU_Freeze:
    enabled = mEnableFreeze;
    break;
  case kFU_Shock:
    enabled = mEnableShock;
    break;
  case kFU_Burn:
    enabled = mEnableBurn;
    break;
  case kFU_ExplodeDeath:
  case kFU_IceDeath:
    enabled = mEnableExplodeDeath;
    break;
  case kFU_BurnDeath:
    enabled = mEnableBurnDeath;
    break;
  case kFU_LaggedBurnDeath:
    enabled = mEnableLaggedBurnDeath;
    break;
  default:
    break;
  }
  if (!enabled) {
    mActiveParms.mFollowUp = kFU_None;
    mActiveParms.mFollowUpDuration = 0.f;
  }
}

float CKnockBackMgrMP1::ComputeKnockBackDistance(CStateManager&, CEntityMP1& owner, float magnitude,
                                                 float resistance) const {
  float distance = 0.f;
  if (magnitude > resistance) {
    const float variance = 1.1f - skKnockBackDistanceVariance * owner.Area()->Random().Float();
    distance = skDeltaPowerResistanceMult * variance * (magnitude - resistance);
  }
  return distance;
}
