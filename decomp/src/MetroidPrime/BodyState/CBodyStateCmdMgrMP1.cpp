#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityMP1.hpp"

CBodyStateCmdMgrMP1::CBodyStateCmdMgrMP1()
: mMove(CVector3f::skZeroVector)
, mFace(CVector3f::skZeroVector)
, mTarget(CVector3f::skZeroVector)
, mAdditiveTarget(CVector3f::skZeroVector)
, x30_(0)
, mSteeringMode(kSBM_Normal)
, mSteeringSpeedMin(0.f)
, mSteeringSpeedMax(1.f)
, mSteeringSpeed(0.f)
, mCommandTable(28)
, mDeliveredCmdMask(0)
, mGetup(pas::kGetup_Invalid)
, mStep(pas::kSD_Invalid, pas::kStep_Normal)
, mDie(kBSC_Die)
, mKnockDown(CVector3f::skZeroVector, pas::kS_Invalid)
, mKnockBack(CVector3f::skZeroVector, pas::kS_Invalid)
, mMeleeAttack(pas::kS_Invalid)
, mProjectileAttack(pas::kS_Invalid, CVector3f::skZeroVector, false)
, mLoopAttack(pas::kLAT_Invalid)
, mLoopReaction(pas::kRT_Invalid)
, mLoopHitReaction(pas::kRT_Invalid)
, mExitState(kBSC_ExitState)
, mLeanFromCover(kBSC_LeanFromCover)
, mNextState(kBSC_NextState)
, mMaintainVelocity(kBSC_MaintainVelocity)
, mGenerate(pas::kGType_Invalid, CVector3f::skZeroVector)
, mHurled(CVector3f::skZeroVector, CVector3f::skZeroVector)
, mJump(CVector3f::skZeroVector, pas::kJT_Normal)
, mSlide(pas::kSlide_Invalid, CVector3f::skZeroVector)
, mTaunt(pas::kTT_Invalid)
, mScripted(-1, false, false, 0.f)
, mCover(pas::kCD_Invalid, CVector3f::skZeroVector, CVector3f::skForwardVector)
, mWallHang(kInvalidUniqueId)
, mLocomotion(kBSC_Locomotion)
, mAdditiveIdle(kBSC_AdditiveIdle)
, mAdditiveFlinch(1.f)
, mAdditiveReaction(pas::kART_Invalid, 0.f, false)
, mStopReaction(kBSC_StopReaction) {
  mCommandTable[kBSC_Getup] = &mGetup;
  mCommandTable[kBSC_Step] = &mStep;
  mCommandTable[kBSC_Die] = &mDie;
  mCommandTable[kBSC_KnockDown] = &mKnockDown;
  mCommandTable[kBSC_KnockBack] = &mKnockBack;
  mCommandTable[kBSC_MeleeAttack] = &mMeleeAttack;
  mCommandTable[kBSC_ProjectileAttack] = &mProjectileAttack;
  mCommandTable[kBSC_LoopAttack] = &mLoopAttack;
  mCommandTable[kBSC_LoopReaction] = &mLoopReaction;
  mCommandTable[kBSC_LoopHitReaction] = &mLoopHitReaction;
  mCommandTable[kBSC_ExitState] = &mExitState;
  mCommandTable[kBSC_LeanFromCover] = &mLeanFromCover;
  mCommandTable[kBSC_NextState] = &mNextState;
  mCommandTable[kBSC_MaintainVelocity] = &mMaintainVelocity;
  mCommandTable[kBSC_Generate] = &mGenerate;
  mCommandTable[kBSC_Hurled] = &mHurled;
  mCommandTable[kBSC_Jump] = &mJump;
  mCommandTable[kBSC_Slide] = &mSlide;
  mCommandTable[kBSC_Taunt] = &mTaunt;
  mCommandTable[kBSC_Scripted] = &mScripted;
  mCommandTable[kBSC_Cover] = &mCover;
  mCommandTable[kBSC_WallHang] = &mWallHang;
  mCommandTable[kBSC_Locomotion] = &mLocomotion;
  mCommandTable[kBSC_AdditiveIdle] = &mAdditiveIdle;
  mCommandTable[kBSC_AdditiveAim] = &mAdditiveAim;
  mCommandTable[kBSC_AdditiveFlinch] = &mAdditiveFlinch;
  mCommandTable[kBSC_AdditiveReaction] = &mAdditiveReaction;
  mCommandTable[kBSC_StopReaction] = &mStopReaction;
}

CBodyStateCmdMgrMP1::~CBodyStateCmdMgrMP1() { Reset(); }

void CBodyStateCmdMgrMP1::Reset() {
  mMove = CVector3f::skZeroVector;
  mFace = CVector3f::skZeroVector;
  mTarget = CVector3f::skZeroVector;
  mSteeringSpeed = 0.f;
  mDeliveredCmdMask = 0;
}

void CBodyStateCmdMgrMP1::SetSteeringSpeedRange(float min, float max) {
  mSteeringSpeedMin = min;
  mSteeringSpeedMax = max;
}

void CBodyStateCmdMgrMP1::DeliverCmd(const CBodyStateCmdMP1& cmd) {
  mDeliveredCmdMask |= 1 << cmd.GetCommandId();
  *mCommandTable[cmd.GetCommandId()] = cmd;
}

void CBodyStateCmdMgrMP1::DeliverCmd(EBodyStateCmd cmd) { mDeliveredCmdMask |= 1 << cmd; }

void CBodyStateCmdMgrMP1::DeliverCmd(const CBCLocomotionCmdMP1& cmd) {
  if (cmd.GetWeight() > __FLT_EPSILON__) {
    mSteeringSpeed += cmd.GetWeight();
    mMove = mMove + cmd.GetMoveVector() * cmd.GetWeight();
    mFace = mFace + cmd.GetFaceVector() * cmd.GetWeight();
  }
}

void CBodyStateCmdMgrMP1::BlendSteeringCmds() {
  if (mSteeringSpeed > __FLT_EPSILON__) {
    const float scale = 1.f / mSteeringSpeed;
    mFace = mFace * scale;
    switch (mSteeringMode) {
    case kSBM_Normal:
      mMove = mMove * scale;
      break;
    case kSBM_FullSpeed:
      if (!close_enough(mMove, CVector3f::skZeroVector, 0.0001f)) {
        mMove.Normalize();
        mMove = mMove * mSteeringSpeedMax;
      }
      break;
    case kSBM_Clamped:
      mMove = mMove * scale;
      if (!close_enough(mMove, CVector3f::skZeroVector, 0.0001f)) {
        const float speed = mMove.Magnitude();
        if (speed < mSteeringSpeedMin) {
          mMove = mMove.AsNormalized() * mSteeringSpeedMin;
        } else if (speed > mSteeringSpeedMax) {
          mMove = mMove.AsNormalized() * mSteeringSpeedMax;
        }
      }
      break;
    }
  }
}

void CBodyStateCmdMgrMP1::ClearLocomotionCmds() {
  mMove = CVector3f::skZeroVector;
  mFace = CVector3f::skZeroVector;
  mSteeringSpeed = 0.f;
}

CBodyStateCmdMP1* CBodyStateCmdMgrMP1::Cmd(EBodyStateCmd cmd) {
  return (mDeliveredCmdMask >> cmd) & 1 ? mCommandTable[cmd] : nullptr;
}

const CBodyStateCmdMP1* CBodyStateCmdMgrMP1::GetCmd(EBodyStateCmd cmd) const {
  return (mDeliveredCmdMask >> cmd) & 1 ? mCommandTable[cmd] : nullptr;
}

void CBodyStateCmdMgrMP1::ClearCmd(EBodyStateCmd cmd) { mDeliveredCmdMask &= ~(1 << cmd); }
