#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAnimDataMP1;

enum ESteeringBlendMode { kSBM_Normal, kSBM_FullSpeed, kSBM_Clamped };

// Asks a creature's body for something. Body states look for the ones they know.
class CBodyStateCmdMP1 {
public:
  inline CBodyStateCmdMP1(EBodyStateCmd cmd, bool xc = true) : mCmd(cmd), xc_(xc) {}
  virtual ~CBodyStateCmdMP1() {}

  inline EBodyStateCmd GetCommandId() const { return mCmd; }
  inline bool Get_xc() const { return xc_; }
  inline void Set_xc(bool b) { xc_ = b; }

private:
  EBodyStateCmd mCmd;
  bool xc_; // new in Remastered
};
CHECK_SIZEOF(CBodyStateCmdMP1, 0x10);

class CBCAdditiveFlinchCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCAdditiveFlinchCmdMP1(float weight) : CBodyStateCmdMP1(kBSC_AdditiveFlinch), mWeight(weight) {}

  float GetWeight() const { return mWeight; }

private:
  float mWeight;
};
CHECK_SIZEOF(CBCAdditiveFlinchCmdMP1, 0x18);

class CBCGenerateCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCGenerateCmdMP1(pas::EGenerateType type, int animId)
  : CBodyStateCmdMP1(kBSC_Generate)
  , mType(type)
  , mTargetPos(CVector3f::skZeroVector)
  , mAnimId(animId)
  , mTargetTransform(false)
  , mOverrideAnim(animId != -1)
  , x25_(false) {}

  CBCGenerateCmdMP1(const pas::EGenerateType type, const CVector3f& vec,
                 const bool targetTransform = false, const bool p4 = false)
  : CBodyStateCmdMP1(kBSC_Generate)
  , mType(type)
  , mTargetPos(vec)
  , mAnimId(-1)
  , mTargetTransform(targetTransform)
  , mOverrideAnim(false)
  , x25_(p4) {}

  pas::EGenerateType GetGenerateType() const { return mType; }
  const CVector3f& GetExitTargetPos() const { return mTargetPos; }
  int GetSpecialAnimId() const { return mAnimId; }
  bool HasExitTargetPos() const { return mTargetTransform; }
  bool UseSpecialAnimId() const { return mOverrideAnim; }
  bool Get_x25() const { return x25_; }

private:
  pas::EGenerateType mType;
  CVector3f mTargetPos;
  int mAnimId;
  bool mTargetTransform : 1;
  bool mOverrideAnim : 1;
  bool x25_; // new in Remastered; CBSGenerateMP1::Start() reads it
};
CHECK_SIZEOF(CBCGenerateCmdMP1, 0x28);

class CBCScriptedCmdMP1 : public CBodyStateCmdMP1 {
public:
  inline CBCScriptedCmdMP1(int animId, bool isLooped, bool useLoopDuration, float loopDuration)
  : CBodyStateCmdMP1(kBSC_Scripted)
  , mAnimId(animId)
  , mIsLooped(isLooped)
  , mUseLoopDuration(useLoopDuration)
  , mLoopDuration(loopDuration) {}
  inline CBCScriptedCmdMP1(const rstl::string& anim, bool isLooped, bool useLoopDuration,
                           float loopDuration)
  : CBodyStateCmdMP1(kBSC_Scripted)
  , mAnimName(anim)
  , mIsLooped(isLooped)
  , mUseLoopDuration(useLoopDuration)
  , mLoopDuration(loopDuration) {}

  // Looks the name up the first time.
  int GetAnimId(const CAnimDataMP1& anim);
  inline bool IsLooped() const { return mIsLooped; }
  inline bool GetUseLoopDuration() const { return mUseLoopDuration; }
  inline float GetLoopDuration() const { return mLoopDuration; }

private:
  rstl::string mAnimName;
  rstl::optional_object< int > mAnimId;
  bool mIsLooped : 1;
  bool mUseLoopDuration : 1;
  float mLoopDuration;
};
CHECK_SIZEOF(CBCScriptedCmdMP1, 0x38);

class CBCStepCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCStepCmdMP1(pas::EStepDirection dir, pas::EStepType type, bool xc = true)
  : CBodyStateCmdMP1(kBSC_Step, xc), mDir(dir), mType(type) {}

  pas::EStepDirection GetStepDirection() const { return mDir; }
  pas::EStepType GetStepType() const { return mType; }

private:
  pas::EStepDirection mDir;
  pas::EStepType mType;
};
CHECK_SIZEOF(CBCStepCmdMP1, 0x18);

class CBCTauntCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCTauntCmdMP1(pas::ETauntType type) : CBodyStateCmdMP1(kBSC_Taunt), mType(type) {}

  pas::ETauntType GetTauntType() const { return mType; }

private:
  pas::ETauntType mType;
};
CHECK_SIZEOF(CBCTauntCmdMP1, 0x18);

class CBCGetupCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCGetupCmdMP1(pas::EGetupType type) : CBodyStateCmdMP1(kBSC_Getup), mType(type) {}

  pas::EGetupType GetGetupType() const { return mType; }

private:
  pas::EGetupType mType;
};
CHECK_SIZEOF(CBCGetupCmdMP1, 0x18);

class CBCAdditiveReactionCmdMP1 : public CBodyStateCmdMP1 {
public:
  inline CBCAdditiveReactionCmdMP1(pas::EAdditiveReactionType type, float weight, bool active,
                                   bool b = false)
  : CBodyStateCmdMP1(kBSC_AdditiveReaction), mWeight(weight), mType(type), mActive(active), x19_(b) {}

  inline pas::EAdditiveReactionType GetType() const { return mType; }
  inline float GetWeight() const { return mWeight; }
  inline bool GetIsActive() const { return mActive; }
  inline bool Get_x19() const { return x19_; }

private:
  float mWeight;
  pas::EAdditiveReactionType mType;
  bool mActive;
  bool x19_; // new in Remastered
};
CHECK_SIZEOF(CBCAdditiveReactionCmdMP1, 0x20);

class CBCSlideCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCSlideCmdMP1(pas::ESlideType type, CVector3f dir)
  : CBodyStateCmdMP1(kBSC_Slide), mType(type), mDir(dir) {}

  pas::ESlideType GetSlideType() const { return mType; }
  const CVector3f& GetSlideDirection() const { return mDir; }

private:
  pas::ESlideType mType;
  CVector3f mDir;
};
CHECK_SIZEOF(CBCSlideCmdMP1, 0x20);

class CBCKnockDownCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCKnockDownCmdMP1(const CVector3f& vec, pas::ESeverity severity)
  : CBodyStateCmdMP1(kBSC_KnockDown), mDir(vec), mSeverity(severity) {}

  const CVector3f& GetHitDirection() const { return mDir; }
  pas::ESeverity GetHitSeverity() const { return mSeverity; }

private:
  CVector3f mDir;
  pas::ESeverity mSeverity;
};
CHECK_SIZEOF(CBCKnockDownCmdMP1, 0x20);

class CBCKnockBackCmdMP1 : public CBodyStateCmdMP1 {
public:
  inline CBCKnockBackCmdMP1(const CVector3f& dir, pas::ESeverity severity, bool b = false, bool xc = true)
  : CBodyStateCmdMP1(kBSC_KnockBack, xc), mDir(dir), mSeverity(severity), x20_(b) {}

  inline const CVector3f& GetHitDirection() const { return mDir; }
  inline pas::ESeverity GetHitSeverity() const { return mSeverity; }
  inline bool Get_x20() const { return x20_; }

private:
  CVector3f mDir;
  pas::ESeverity mSeverity;
  bool x20_; // new in Remastered
};
CHECK_SIZEOF(CBCKnockBackCmdMP1, 0x28);

class CBCMeleeAttackCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCMeleeAttackCmdMP1(pas::ESeverity severity)
  : CBodyStateCmdMP1(kBSC_MeleeAttack)
  , mSeverity(severity)
  , mTargetPos(CVector3f::skZeroVector)
  , mHasTargetPos(false) {}

  CBCMeleeAttackCmdMP1(pas::ESeverity severity, const CVector3f& target)
  : CBodyStateCmdMP1(kBSC_MeleeAttack)
  , mSeverity(severity)
  , mTargetPos(target)
  , mHasTargetPos(true) {}

  pas::ESeverity GetAttackSeverity() const { return mSeverity; }
  bool HasAttackTargetPos() const { return mHasTargetPos; }
  const CVector3f& GetAttackTargetPos() const { return mTargetPos; }

private:
  pas::ESeverity mSeverity;
  CVector3f mTargetPos;
  bool mHasTargetPos;
};
CHECK_SIZEOF(CBCMeleeAttackCmdMP1, 0x28);

class CBCProjectileAttackCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCProjectileAttackCmdMP1(pas::ESeverity severity, const CVector3f& vec, bool b)
  : CBodyStateCmdMP1(kBSC_ProjectileAttack)
  , mSeverity(severity)
  , mTarget(vec)
  , mBlendAnims(b) {}

  pas::ESeverity GetAttackSeverity() const { return mSeverity; }
  const CVector3f& GetTargetPosition() const { return mTarget; }
  bool BlendTwoClosest() const { return mBlendAnims; }

private:
  pas::ESeverity mSeverity;
  CVector3f mTarget;
  bool mBlendAnims;
};
CHECK_SIZEOF(CBCProjectileAttackCmdMP1, 0x28);

class CBCLoopAttackCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCLoopAttackCmdMP1(pas::ELoopAttackType type, bool waitForAnimOver = false)
  : CBodyStateCmdMP1(kBSC_LoopAttack), mType(type), mWaitForAnimOver(waitForAnimOver) {}

  pas::ELoopAttackType GetAttackType() const { return mType; }
  int WaitForAnimOver() const { return mWaitForAnimOver; }

private:
  pas::ELoopAttackType mType;
  int mWaitForAnimOver;
};
CHECK_SIZEOF(CBCLoopAttackCmdMP1, 0x18);

class CBCLoopReactionCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCLoopReactionCmdMP1(pas::EReactionType type) : CBodyStateCmdMP1(kBSC_LoopReaction), mType(type) {}

  pas::EReactionType GetReactionType() const { return mType; }

private:
  pas::EReactionType mType;
};
CHECK_SIZEOF(CBCLoopReactionCmdMP1, 0x18);

class CBCLoopHitReactionCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCLoopHitReactionCmdMP1(pas::EReactionType type)
  : CBodyStateCmdMP1(kBSC_LoopHitReaction), mType(type) {}

  pas::EReactionType GetReactionType() const { return mType; }

private:
  pas::EReactionType mType;
};
CHECK_SIZEOF(CBCLoopHitReactionCmdMP1, 0x18);

class CBCHurledCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCHurledCmdMP1(const CVector3f& dir, const CVector3f& launchVel, bool startInLoop = false)
  : CBodyStateCmdMP1(kBSC_Hurled)
  , mDirection(dir)
  , mLaunchVel(launchVel)
  , mStartInKnockLoop(startInLoop) {}

  const CVector3f& GetHitDirection() const { return mDirection; }
  const CVector3f& GetLaunchVelocity() const { return mLaunchVel; }
  bool GetSkipLaunchState() const { return mStartInKnockLoop; }
  void SetSkipLaunchState(bool s) { mStartInKnockLoop = s; }

private:
  CVector3f mDirection;
  CVector3f mLaunchVel;
  bool mStartInKnockLoop;
};
CHECK_SIZEOF(CBCHurledCmdMP1, 0x30);

class CBCJumpCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCJumpCmdMP1(const CVector3f& wp1, pas::EJumpType type, bool faceTarget = false,
                bool startInLoop = false)
  : CBodyStateCmdMP1(kBSC_Jump)
  , mType(type)
  , mWaypoint1(wp1)
  , mWaypoint2(CVector3f::skZeroVector)
  , mWallJump(false)
  , mStartInJumpLoop(startInLoop)
  , mFaceTarget(faceTarget) {}

  CBCJumpCmdMP1(const CVector3f& wp1, const CVector3f& wp2, pas::EJumpType type)
  : CBodyStateCmdMP1(kBSC_Jump)
  , mType(type)
  , mWaypoint1(wp1)
  , mWaypoint2(wp2)
  , mWallJump(true)
  , mStartInJumpLoop(false)
  , mFaceTarget(false) {}

  pas::EJumpType GetJumpType() const { return mType; }
  const CVector3f& GetJumpTarget() const { return mWaypoint1; }
  const CVector3f& GetSecondJumpTarget() const { return mWaypoint2; }
  bool IsWallJump() const { return mWallJump; }
  bool StartInJumpLoop() const { return mStartInJumpLoop; }
  bool GetFaceTarget() const { return mFaceTarget; }

private:
  pas::EJumpType mType;
  CVector3f mWaypoint1;
  CVector3f mWaypoint2;
  bool mWallJump : 1;
  bool mStartInJumpLoop : 1;
  bool mFaceTarget : 1; // new in Remastered: turns to the target before it jumps
};
CHECK_SIZEOF(CBCJumpCmdMP1, 0x30);

class CBCCoverCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCCoverCmdMP1(pas::ECoverDirection dir, const CVector3f& v1, const CVector3f& v2)
  : CBodyStateCmdMP1(kBSC_Cover)
  , mDir(dir)
  , mTargetPos(v1)
  , mAlignDir(v2) {}

  pas::ECoverDirection GetDirection() const { return mDir; }
  const CVector3f& GetTarget() const { return mTargetPos; }
  const CUnitVector3f GetAlignDirection() const {
    return CUnitVector3f(mAlignDir.GetX(), mAlignDir.GetY(), mAlignDir.GetZ());
  }

private:
  pas::ECoverDirection mDir;
  CVector3f mTargetPos;
  CVector3f mAlignDir;
};
CHECK_SIZEOF(CBCCoverCmdMP1, 0x30);

class CBCWallHangCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCWallHangCmdMP1(TUniqueId uid) : CBodyStateCmdMP1(kBSC_WallHang), mWpId(uid) {}

  TUniqueId GetTarget() const { return mWpId; }

private:
  TUniqueId mWpId;
};
CHECK_SIZEOF(CBCWallHangCmdMP1, 0x18);

class CBCAdditiveAimCmdMP1 : public CBodyStateCmdMP1 {
public:
  CBCAdditiveAimCmdMP1() : CBodyStateCmdMP1(kBSC_AdditiveAim) {}
};
CHECK_SIZEOF(CBCAdditiveAimCmdMP1, 0x10);


// Where to go and look. Several are blended by their weights.
class CBCLocomotionCmdMP1 {
public:
  inline CBCLocomotionCmdMP1(const CVector3f& move, const CVector3f& face, float weight)
  : mMove(move), mFace(face), mWeight(weight) {}

  inline const CVector3f& GetMoveVector() const { return mMove; }
  inline const CVector3f& GetFaceVector() const { return mFace; }
  inline float GetWeight() const { return mWeight; }

private:
  CVector3f mMove;
  CVector3f mFace;
  float mWeight;
};
CHECK_SIZEOF(CBCLocomotionCmdMP1, 0x1c);

// One command of each kind, and which of them were given in this frame.
class CBodyStateCmdMgrMP1 {
public:
  CBodyStateCmdMgrMP1();
  ~CBodyStateCmdMgrMP1();

  void Reset();
  void SetSteeringSpeedRange(float min, float max);
  void DeliverCmd(const CBodyStateCmdMP1& cmd);
  void DeliverCmd(EBodyStateCmd cmd);
  void DeliverCmd(const CBCLocomotionCmdMP1& cmd);
  inline void DeliverCmd(const CBCGetupCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mGetup = cmd;
  }
  inline void DeliverCmd(const CBCStepCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mStep = cmd;
  }
  inline void DeliverCmd(const CBCKnockDownCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mKnockDown = cmd;
  }
  inline void DeliverCmd(const CBCKnockBackCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mKnockBack = cmd;
  }
  inline void DeliverCmd(const CBCMeleeAttackCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mMeleeAttack = cmd;
  }
  inline void DeliverCmd(const CBCProjectileAttackCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mProjectileAttack = cmd;
  }
  inline void DeliverCmd(const CBCLoopAttackCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mLoopAttack = cmd;
  }
  inline void DeliverCmd(const CBCLoopReactionCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mLoopReaction = cmd;
  }
  inline void DeliverCmd(const CBCLoopHitReactionCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mLoopHitReaction = cmd;
  }
  inline void DeliverCmd(const CBCGenerateCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mGenerate = cmd;
  }
  inline void DeliverCmd(const CBCHurledCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mHurled = cmd;
  }
  inline void DeliverCmd(const CBCJumpCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mJump = cmd;
  }
  inline void DeliverCmd(const CBCSlideCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mSlide = cmd;
  }
  inline void DeliverCmd(const CBCTauntCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mTaunt = cmd;
  }
  inline void DeliverCmd(const CBCScriptedCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mScripted = cmd;
  }
  inline void DeliverCmd(const CBCCoverCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mCover = cmd;
  }
  inline void DeliverCmd(const CBCWallHangCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mWallHang = cmd;
  }
  inline void DeliverCmd(const CBCAdditiveAimCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mAdditiveAim = cmd;
  }
  inline void DeliverCmd(const CBCAdditiveFlinchCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mAdditiveFlinch = cmd;
  }
  inline void DeliverCmd(const CBCAdditiveReactionCmdMP1& cmd) {
    DeliverCmd(cmd.GetCommandId());
    mAdditiveReaction = cmd;
  }
  void BlendSteeringCmds();
  void ClearLocomotionCmds();
  // Null when it wasn't given.
  CBodyStateCmdMP1* Cmd(EBodyStateCmd cmd);
  const CBodyStateCmdMP1* GetCmd(EBodyStateCmd cmd) const;
  void ClearCmd(EBodyStateCmd cmd);

  inline void DeliverTargetVector(const CVector3f& target) { mTarget = target; }
  inline void DeliverAdditiveTargetVector(const CVector3f& target) { mAdditiveTarget = target; }
  inline void SetSteeringBlendMode(ESteeringBlendMode mode) { mSteeringMode = mode; }
  inline void SetAdditiveAimSolver(int name) { x30_ = name; }
  inline int GetAdditiveAimSolver() const { return x30_; }
  inline const CVector3f& GetMoveVector() const { return mMove; }
  inline CVector3f& MoveVector() { return mMove; }
  inline const CVector3f& GetFaceVector() const { return mFace; }
  inline const CVector3f& GetTargetVector() const { return mTarget; }
  inline const CVector3f& GetAdditiveTargetVector() const { return mAdditiveTarget; }

private:
  CVector3f mMove;
  CVector3f mFace;
  CVector3f mTarget;
  CVector3f mAdditiveTarget;
  int x30_; // the hash of the solver's name that aims; a guess
  ESteeringBlendMode mSteeringMode;
  float mSteeringSpeedMin;
  float mSteeringSpeedMax;
  float mSteeringSpeed; // the sum of the weights
  rstl::reserved_vector< CBodyStateCmdMP1*, 28 > mCommandTable;
  uint mDeliveredCmdMask;
  CBCGetupCmdMP1 mGetup;
  CBCStepCmdMP1 mStep;
  CBodyStateCmdMP1 mDie;
  CBCKnockDownCmdMP1 mKnockDown;
  CBCKnockBackCmdMP1 mKnockBack;
  CBCMeleeAttackCmdMP1 mMeleeAttack;
  CBCProjectileAttackCmdMP1 mProjectileAttack;
  CBCLoopAttackCmdMP1 mLoopAttack;
  CBCLoopReactionCmdMP1 mLoopReaction;
  CBCLoopHitReactionCmdMP1 mLoopHitReaction;
  CBodyStateCmdMP1 mExitState;
  CBodyStateCmdMP1 mLeanFromCover;
  CBodyStateCmdMP1 mNextState;
  CBodyStateCmdMP1 mMaintainVelocity;
  CBCGenerateCmdMP1 mGenerate;
  CBCHurledCmdMP1 mHurled;
  CBCJumpCmdMP1 mJump;
  CBCSlideCmdMP1 mSlide;
  CBCTauntCmdMP1 mTaunt;
  CBCScriptedCmdMP1 mScripted;
  CBCCoverCmdMP1 mCover;
  CBCWallHangCmdMP1 mWallHang;
  CBodyStateCmdMP1 mLocomotion;
  CBodyStateCmdMP1 mAdditiveIdle;
  CBCAdditiveAimCmdMP1 mAdditiveAim;
  CBCAdditiveFlinchCmdMP1 mAdditiveFlinch;
  CBCAdditiveReactionCmdMP1 mAdditiveReaction;
  CBodyStateCmdMP1 mStopReaction;

  friend struct SBodyStateCmdMgrMP1Layout;
};
CHECK_SIZEOF(CBodyStateCmdMgrMP1, 0x450);

struct SBodyStateCmdMgrMP1Layout {
  CHECK_OFFSETOF(CBodyStateCmdMgrMP1, mCommandTable, 0x48);
  CHECK_OFFSETOF(CBodyStateCmdMgrMP1, mDeliveredCmdMask, 0x130);
  CHECK_OFFSETOF(CBodyStateCmdMgrMP1, mGenerate, 0x298);
  CHECK_OFFSETOF(CBodyStateCmdMgrMP1, mAdditiveReaction, 0x420);
};
