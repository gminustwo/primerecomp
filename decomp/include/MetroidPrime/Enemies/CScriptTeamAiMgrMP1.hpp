#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAiMP1;

// One member of a team. The GameCube game's CTeamAiRole.
class CTeamAiRoleMP1 {
public:
  enum ETeamAiRole {
    kTAR_Invalid = -1,
    kTAR_Initial,
    kTAR_Melee,
    kTAR_Projectile,
    kTAR_Unknown,
    kTAR_Unassigned
  };

  inline CTeamAiRoleMP1(TUniqueId ownerId)
  : mOwnerId(ownerId)
  , mRoleA(kTAR_Invalid)
  , mRoleB(kTAR_Invalid)
  , mRoleC(kTAR_Invalid)
  , mCurRole(kTAR_Invalid)
  , mRoleIndex(-1)
  , mCaptainPriority(0)
  , mPosition(0.f, 0.f, 0.f) {}
  inline CTeamAiRoleMP1(TUniqueId ownerId, ETeamAiRole roleA, ETeamAiRole roleB, ETeamAiRole roleC)
  : mOwnerId(ownerId)
  , mRoleA(roleA)
  , mRoleB(roleB)
  , mRoleC(roleC)
  , mCurRole(kTAR_Invalid)
  , mRoleIndex(-1)
  , mCaptainPriority(0)
  , mPosition(0.f, 0.f, 0.f) {}

  inline bool AllowsRole(ETeamAiRole role) const {
    return mRoleA == role || mRoleB == role || mRoleC == role;
  }
  inline bool operator<(const CTeamAiRoleMP1& other) const {
    return mOwnerId.Value() < other.mOwnerId.Value();
  }

  inline TUniqueId GetOwnerId() const { return mOwnerId; }
  inline ETeamAiRole GetTeamAiRole() const { return mCurRole; }
  inline void SetTeamAiRole(ETeamAiRole role) { mCurRole = role; }
  inline bool HasTeamAiRole() const {
    return mCurRole != kTAR_Initial && mCurRole >= kTAR_Initial && mCurRole <= kTAR_Unassigned;
  }
  inline int GetRoleIndex() const { return mRoleIndex; }
  inline void SetRoleIndex(int idx) { mRoleIndex = idx; }
  inline const CVector3f& GetTeamPosition() const { return mPosition; }
  inline void SetTeamPosition(const CVector3f& pos) { mPosition = pos; }

private:
  TUniqueId mOwnerId;
  ETeamAiRole mRoleA;
  ETeamAiRole mRoleB;
  ETeamAiRole mRoleC;
  ETeamAiRole mCurRole;
  int mRoleIndex;
  int mCaptainPriority;
  CVector3f mPosition;

  friend class CScriptTeamAiMgrMP1;
};
CHECK_SIZEOF(CTeamAiRoleMP1, 0x28);

// How many of a group may attack at once, and how often.
class CScriptTeamAiMgrDataMP1 {
public:
  enum ETeamFormation : int;

  CScriptTeamAiMgrDataMP1(uint aiCount, uint meleeCount, uint projectileCount, uint unknownCount,
                          uint maxMeleeAttackers, uint maxProjectileAttackers,
                          ETeamFormation formation, float meleeInterval, float projectileInterval);

private:
  uint mAiCount;
  uint mMeleeCount;
  uint mProjectileCount;
  uint mUnknownCount;
  uint mMaxMeleeAttackers;
  uint mMaxProjectileAttackers;
  ETeamFormation mFormation;
  float mMeleeInterval;
  float mProjectileInterval;

  friend class CScriptTeamAiMgrMP1;
};
CHECK_SIZEOF(CScriptTeamAiMgrDataMP1, 0x24);

// The GameCube game's CTeamAiMgr; its functions have other names here.
class CScriptTeamAiMgrMP1 : public CEntityMP1 {
public:
  enum EAttackType { kAT_Melee, kAT_Projectile };

  static const uint skMaxTeamSize;
  static const float skUpdateRoleInterval; // in seconds
  static const float skFormMinRingSeparation;
  static const int skFormNumRing1Members;

  CScriptTeamAiMgrMP1(const CEntityInfoMP1& info, const CScriptTeamAiMgrDataMP1& data);
  ~CScriptTeamAiMgrMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  static TUniqueId GetAssociatedTeamId(const CAiMP1& ai, CStateManager& mgr);
  static const CTeamAiRoleMP1* GetTeamAiRole(const CStateManager& mgr, TUniqueId team,
                                             TUniqueId ai);
  static bool CanStartAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai);
  static bool StartAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai);
  static void EndAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai,
                        bool clearRole);

  const CTeamAiRoleMP1* GetRole(TUniqueId id) const;
  bool HasTeamAiRole(TUniqueId id) const;
  bool IsPartOfTeam(TUniqueId id) const;
  bool CanStartMeleeAttack(TUniqueId id) const;
  bool CanStartRangedAttack(TUniqueId id) const;
  bool StartMeleeAttack(TUniqueId id);
  bool StartRangedAttack(TUniqueId id);
  bool IsMeleeAttacking(TUniqueId id) const;
  bool IsRangedAttacking(TUniqueId id) const;
  void EndMeleeAttack(TUniqueId id);
  void EndRangedAttack(TUniqueId id);
  void ClearRole(TUniqueId id);
  void ClearAllRoles(CStateManager& mgr);
  bool ShouldUpdateRoles(float dt);
  void UpdateRoles(CStateManager& mgr);
  void AssignDistanceBasedRoles(CTeamAiRoleMP1::ETeamAiRole role, uint count);
  void UpdateTeamPositions(CStateManager& mgr);
  void UpdateConcentricGroundRingsTeamPos(CStateManager& mgr, const CVector3f& pos);
  bool JoinTeam(const CAiMP1& ai, CTeamAiRoleMP1::ETeamAiRole roleA,
                CTeamAiRoleMP1::ETeamAiRole roleB, CTeamAiRoleMP1::ETeamAiRole roleC);
  void QuitTeam(TUniqueId id);
  void UpdateTeamCaptain();
  int GetNumAssignedRoles() const;
  int GetNumRoles(CTeamAiRoleMP1::ETeamAiRole role) const;
  const CTeamAiRoleMP1* FindTeamAiRole(CTeamAiRoleMP1::ETeamAiRole role, int index) const;

  // The names are the GameCube game's.
  inline uint GetProjectileRoleCount() const { return mData.mProjectileCount; }
  inline uint GetMaxMeleeAttackerCount() const { return mData.mMaxMeleeAttackers; }
  inline uint GetMaxProjectileAttackerCount() const { return mData.mMaxProjectileAttackers; }
  inline bool HasMeleeAttackers() const { return mMeleeAttackers.size() != 0; }
  inline bool HasProjectileAttackers() const { return mProjectileAttackers.size() != 0; }
  inline const rstl::vector< TUniqueId >& GetProjectileAttackers() const {
    return mProjectileAttackers;
  }
  inline rstl::vector< CTeamAiRoleMP1 >& GetTeamAiRoles() { return mRoles; }
  inline const rstl::vector< CTeamAiRoleMP1 >& GetTeamAiRoles() const { return mRoles; }

private:
  CScriptTeamAiMgrDataMP1 mData;
  rstl::vector< CTeamAiRoleMP1 > mRoles;
  rstl::vector< TUniqueId > mMeleeAttackers;
  rstl::vector< TUniqueId > mProjectileAttackers;
  float mTimeDirty;
  TUniqueId mTeamCaptainId;
  float mTimeSinceMelee;
  float mTimeSinceProjectile;

  friend struct SScriptTeamAiMgrMP1Layout;
};
CHECK_SIZEOF(CScriptTeamAiMgrMP1, 0x80);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptTeamAiMgrMP1Layout {
  CHECK_OFFSETOF(CScriptTeamAiMgrMP1, mData, 0x1c);
  CHECK_OFFSETOF(CScriptTeamAiMgrMP1, mRoles, 0x40);
  CHECK_OFFSETOF(CScriptTeamAiMgrMP1, mTimeDirty, 0x70);
};
#pragma clang diagnostic pop
