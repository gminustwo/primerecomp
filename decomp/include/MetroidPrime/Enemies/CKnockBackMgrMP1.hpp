#pragma once

#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CDamageInfoMP1;
class CEntityMP1;
class CPatternedMP1;
class CPhysicsActorMP1;
class CStateManager;

// What a hit does to an enemy, by its size, the weapon and how it is: the animation, the push and
// what comes after them.
class CKnockBackMgrMP1 {
public:
  // The values' names are the GameCube game's.
  enum ECreatureSize { kCS_Small, kCS_Medium, kCS_Large };
  enum EAnimReaction {
    kAR_Invalid = -1,
    kAR_None,
    kAR_Flinch,
    kAR_KnockBack,
    kAR_Hurled,
    kAR_Fall
  };
  enum EPhysicsKnockBackType { kPKB_Zero, kPKB_One }; // an index of the push's times
  enum EFollowUp {
    kFU_Invalid = -1,
    kFU_None,
    kFU_Freeze,
    kFU_Shock,
    kFU_Burn,
    kFU_PhazeOut,
    kFU_Death,
    kFU_ExplodeDeath,
    kFU_IceDeath,
    kFU_BurnDeath,
    kFU_LaggedBurnDeath
  };
  enum ECharacterState { kKBCS_Alive, kKBCS_Dead, kKBCS_FrozenAlive, kKBCS_FrozenDead };
  struct SEffectInfo {
    EAnimReaction mAnimReaction;
    EFollowUp mFollowUp;
    float mFollowUpDuration;
    float mIntoFreezeDur;
  };

  CKnockBackMgrMP1(ECreatureSize size);

  void EnableAnimReaction(EAnimReaction reaction, bool enable);
  bool IsAnimReactionEnabled(EAnimReaction reaction) const;
  void SetAnimReactionRange(EAnimReaction min, EAnimReaction max);
  void SetPhysicsKnockBackType(EPhysicsKnockBackType type);
  void EnableKnockBackPhysics(bool enable);
  void ClampKnockBackDistance(EAnimReaction reaction, float min, float max);
  void HitByComboWeapon(EWeaponType type);
  void SetCreatureSize(ECreatureSize size);
  void ApplyKnockBack(const CVector3f& backVec, CStateManager& mgr, CPatternedMP1& owner,
                      const CDamageInfoMP1& info, float magnitude, bool direct);
  void Update(float dt, CStateManager& mgr, CPatternedMP1& owner);

  // The names are the GameCube game's.
  inline ECreatureSize GetCreatureSize() const { return mSize; }
  inline const SEffectInfo& GetActiveParms() const { return mActiveParms; }
  inline float GetFlinchRemTime() const { return mFlinchRemTime; }
  inline void SetSeverity(pas::ESeverity severity) { mSeverity = severity; }
  inline bool GetEnableFreeze() const { return mEnableFreeze; }
  inline void SetEnableFreeze(bool enable) { mEnableFreeze = enable; }
  inline bool GetEnableShock() const { return mEnableShock; }
  inline void SetEnableShock(bool enable) { mEnableShock = enable; }
  inline bool GetEnableBurn() const { return mEnableBurn; }
  inline void SetEnableBurn(bool enable) { mEnableBurn = enable; }
  inline void SetEnableBurnDeath(bool enable) { mEnableBurnDeath = enable; }
  inline void SetEnableExplodeDeath(bool enable) { mEnableExplodeDeath = enable; }
  inline void SetEnableLaggedBurnDeath(bool enable) { mEnableLaggedBurnDeath = enable; }
  inline void Set_x81_7(bool set) { x81_7_ = set; }
  inline void Set_x82_0(bool set) { x82_0_ = set; }
  inline void SetLocomotionDuringElectrocution(bool set) { mLocomotionDuringElectrocution = set; }

private:
  void ComputeKnockBackType(CPatternedMP1& owner, const CDamageInfoMP1& info, EWeaponType type,
                            bool direct);
  void ApplyAnimReaction(const CVector3f& backVec, CStateManager& mgr, CPatternedMP1& owner,
                         float magnitude);
  void AddKnockBackForce(CPatternedMP1& owner, const CVector3f& backVec, float magnitude);
  void ApplyKnockBackForce(CStateManager& mgr, CPhysicsActorMP1& owner, float dt);
  bool CheckReleaseFromEffect(float dt);
  void ApplyKnockbackFromRelease(CStateManager& mgr, CPatternedMP1& owner);
  // A row of the table of effects, or -1.
  int ComputeWeaponDischargeType(const CDamageInfoMP1& info, EWeaponType type, bool direct) const;
  ECharacterState ComputeKnockBackState(CPatternedMP1& owner) const;
  void ClampKnockBackEffect(CPatternedMP1& owner);
  float ComputeKnockBackDistance(CStateManager& mgr, CEntityMP1& owner, float magnitude,
                                 float resistance) const;

  static const float skMinKnockBackDist;
  static const float skMinHurledDistance;
  static const float skDeltaPowerResistanceMult;
  static const float skKnockBackForceTime[2];
  static const float skKnockBackDistanceVariance;
  static const float skReleaseKnockBackPower;
  static const float skComboReleaseTime;
  static const float skHeavyHitKnockBackDist;
  static const SEffectInfo skNoEffect;
  static const SEffectInfo skpKnockBackEffectInfo[3][19][4];

  ECreatureSize mSize;
  SEffectInfo mActiveParms;
  EWeaponType mDeferredWeaponType;
  EAnimReaction mMinAnimReaction;
  EAnimReaction mMaxAnimReaction;
  EPhysicsKnockBackType mPhysicsType;
  rstl::reserved_vector< rstl::pair< float, float >, 5 > mDistanceRanges;
  CVector3f mImpulseDir;
  float mImpulseMag;
  float mImpulseRemTime;
  float mFlinchRemTime;
  float mDeferRemTime;
  uint x6c_;
  uint x70_;
  uint x74_;
  uint x78_; // never set
  pas::ESeverity mSeverity;
  uchar mAnimReactions; // a bit for each
  bool mEnablePhysics : 1;
  bool mEnableFreeze : 1;
  bool mEnableShock : 1;
  bool mEnableBurn : 1;
  bool mEnableBurnDeath : 1;
  bool mEnableExplodeDeath : 1;
  bool mEnableLaggedBurnDeath : 1;
  bool x81_7_ : 1;
  bool x82_0_ : 1;
  bool mInDeferredKnockBack : 1;
  bool mLocomotionDuringElectrocution : 1;

  friend struct SKnockBackMgrMP1Layout;
};
CHECK_SIZEOF(CKnockBackMgrMP1, 0x84);

struct SKnockBackMgrMP1Layout {
  CHECK_OFFSETOF(CKnockBackMgrMP1, mDeferredWeaponType, 0x14);
  CHECK_OFFSETOF(CKnockBackMgrMP1, mDistanceRanges, 0x24);
  CHECK_OFFSETOF(CKnockBackMgrMP1, mImpulseDir, 0x50);
  CHECK_OFFSETOF(CKnockBackMgrMP1, mFlinchRemTime, 0x64);
  CHECK_OFFSETOF(CKnockBackMgrMP1, mSeverity, 0x7c);
  CHECK_OFFSETOF(CKnockBackMgrMP1, mAnimReactions, 0x80);
};
