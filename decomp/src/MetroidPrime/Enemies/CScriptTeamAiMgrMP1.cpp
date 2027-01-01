#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"

const uint CScriptTeamAiMgrMP1::skMaxTeamSize = 30;
const float CScriptTeamAiMgrMP1::skUpdateRoleInterval = 1.5f;
const float CScriptTeamAiMgrMP1::skFormMinRingSeparation = 4.5f;
const int CScriptTeamAiMgrMP1::skFormNumRing1Members = 3;

// The names of the kinds are guesses.
class CRoleSorter {
public:
  enum ESortType { kST_Owner, kST_Distance, kST_Role };

  inline CRoleSorter(const CVector3f& position, ESortType type) : mPosition(position), mType(type) {}

  bool operator()(const CTeamAiRoleMP1& a, const CTeamAiRoleMP1& b) const;

private:
  CVector3f mPosition;
  ESortType mType;
};

bool CRoleSorter::operator()(const CTeamAiRoleMP1& a, const CTeamAiRoleMP1& b) const {
  const float distanceA = (mPosition - a.GetTeamPosition()).MagSquared();
  const float distanceB = (mPosition - b.GetTeamPosition()).MagSquared();
  switch (mType) {
  case kST_Owner:
    return a.GetOwnerId().Value() < b.GetOwnerId().Value();
  case kST_Distance:
    return distanceA < distanceB;
  case kST_Role:
  default:
    if (a.GetTeamAiRole() == b.GetTeamAiRole()) {
      return distanceA < distanceB;
    }
    return a.GetTeamAiRole() < b.GetTeamAiRole();
  }
}

template < typename V, typename T >
static inline auto Find(V& items, const T& item) -> decltype(items.begin()) {
  return rstl::binary_find(items.begin(), items.end(), item, rstl::less< T >());
}

template < typename T >
static inline void InsertSorted(rstl::vector< T >& items, const T& item) {
  items.insert_into(rstl::lower_bound(items.begin(), items.end(), item, rstl::less< T >()), 1,
                    rstl::const_counting_iterator< T >(&item, 0));
}

CScriptTeamAiMgrMP1::CScriptTeamAiMgrMP1(const CEntityInfoMP1& info, const CScriptTeamAiMgrDataMP1& data)
: CEntityMP1(info)
, mData(data)
, mTimeDirty(0.f)
, mTeamCaptainId(kInvalidUniqueId)
, mTimeSinceMelee(data.mMeleeInterval)
, mTimeSinceProjectile(data.mProjectileInterval) {
  if (mData.mAiCount != 0) {
    mRoles.reserve(mData.mAiCount);
  }
  if (mData.mMeleeCount != 0) {
    mMeleeAttackers.reserve(mData.mMeleeCount);
  }
  if (mData.mProjectileCount != 0) {
    mProjectileAttackers.reserve(mData.mProjectileCount);
  }
}

CScriptTeamAiMgrMP1::~CScriptTeamAiMgrMP1() {}

void* CScriptTeamAiMgrMP1::TypesMatch(int type) const {
  return type == kTI_CScriptTeamAiMgrMP1 ? const_cast< CScriptTeamAiMgrMP1* >(this) : CEntityMP1::TypesMatch(type);
}

TUniqueId CScriptTeamAiMgrMP1::GetAssociatedTeamId(const CAiMP1& ai, CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = ai.GetConnectionList().begin(); it != ai.GetConnectionList().end(); ++it) {
    if (!ai.IsMP1Connection(mgr, *it, kSS_Active, kSM_Play, true)) {
      continue;
    }
    if (const CScriptTeamAiMgrMP1* const team =
            TCastToConstPtr< CScriptTeamAiMgrMP1 >(logic.GetObjectById(mgr.GetObjectManager().GetUniqueIdForConnection(it->GetTarget())))) {
      return team->GetUniqueId();
    }
  }
  return kInvalidUniqueId;
}

const CTeamAiRoleMP1* CScriptTeamAiMgrMP1::GetTeamAiRole(const CStateManager& mgr, TUniqueId team, TUniqueId ai) {
  if (const CScriptTeamAiMgrMP1* const manager =
          TCastToConstPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).GetObjectById(team))) {
    return manager->GetRole(ai);
  }
  return nullptr;
}

const CTeamAiRoleMP1* CScriptTeamAiMgrMP1::GetRole(TUniqueId id) const {
  const auto it = Find(mRoles, CTeamAiRoleMP1(id));
  return it != mRoles.end() ? &*it : nullptr;
}

bool CScriptTeamAiMgrMP1::CanStartAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai) {
  if (CScriptTeamAiMgrMP1* const manager = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(team))) {
    if (manager->HasTeamAiRole(ai)) {
      if (type == kAT_Melee) {
        return manager->CanStartMeleeAttack(ai);
      }
      if (type == kAT_Projectile) {
        return manager->CanStartRangedAttack(ai);
      }
    }
  }
  return false;
}

bool CScriptTeamAiMgrMP1::HasTeamAiRole(TUniqueId id) const {
  const auto it = Find(mRoles, CTeamAiRoleMP1(id));
  return it != mRoles.end() && it->HasTeamAiRole();
}

bool CScriptTeamAiMgrMP1::CanStartMeleeAttack(TUniqueId id) const {
  if (mTimeSinceMelee >= mData.mMeleeInterval && uint(mMeleeAttackers.size()) < mData.mMaxMeleeAttackers) {
    return true;
  }
  return Find(mMeleeAttackers, id) != mMeleeAttackers.end();
}

bool CScriptTeamAiMgrMP1::CanStartRangedAttack(TUniqueId id) const {
  if (mTimeSinceProjectile >= mData.mProjectileInterval &&
      uint(mProjectileAttackers.size()) < mData.mMaxProjectileAttackers) {
    return true;
  }
  return Find(mProjectileAttackers, id) != mProjectileAttackers.end();
}

bool CScriptTeamAiMgrMP1::StartAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai) {
  if (CScriptTeamAiMgrMP1* const manager = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(team))) {
    if (manager->HasTeamAiRole(ai)) {
      if (type == kAT_Melee) {
        return manager->StartMeleeAttack(ai);
      }
      if (type == kAT_Projectile) {
        return manager->StartRangedAttack(ai);
      }
    }
  }
  return false;
}

bool CScriptTeamAiMgrMP1::StartMeleeAttack(TUniqueId id) {
  if (mTimeSinceMelee >= mData.mMeleeInterval && uint(mMeleeAttackers.size()) < mData.mMaxMeleeAttackers &&
      HasTeamAiRole(id)) {
    if (Find(mMeleeAttackers, id) == mMeleeAttackers.end()) {
      mMeleeAttackers.reserve(mMeleeAttackers.size() + 1);
      InsertSorted(mMeleeAttackers, id);
      mTimeSinceMelee = 0.f;
    }
    return true;
  }
  return false;
}

bool CScriptTeamAiMgrMP1::StartRangedAttack(TUniqueId id) {
  if (mTimeSinceProjectile >= mData.mProjectileInterval &&
      uint(mProjectileAttackers.size()) < mData.mMaxProjectileAttackers && HasTeamAiRole(id)) {
    if (Find(mProjectileAttackers, id) == mProjectileAttackers.end()) {
      mProjectileAttackers.reserve(mProjectileAttackers.size() + 1);
      InsertSorted(mProjectileAttackers, id);
      mTimeSinceProjectile = 0.f;
    }
    return true;
  }
  return false;
}

void CScriptTeamAiMgrMP1::EndAttack(EAttackType type, CStateManager& mgr, TUniqueId team, TUniqueId ai,
                                    bool clearRole) {
  if (CScriptTeamAiMgrMP1* const manager = TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(team))) {
    if (manager->HasTeamAiRole(ai)) {
      if (type == kAT_Melee) {
        if (manager->IsMeleeAttacking(ai)) {
          manager->EndMeleeAttack(ai);
        }
      } else if (type == kAT_Projectile) {
        if (manager->IsRangedAttacking(ai)) {
          manager->EndRangedAttack(ai);
        }
      }
      if (clearRole) {
        manager->ClearRole(ai);
      }
    }
  }
}

bool CScriptTeamAiMgrMP1::IsMeleeAttacking(TUniqueId id) const {
  return Find(mMeleeAttackers, id) != mMeleeAttackers.end();
}

void CScriptTeamAiMgrMP1::EndMeleeAttack(TUniqueId id) {
  const auto it = Find(mMeleeAttackers, id);
  if (it != mMeleeAttackers.end()) {
    mMeleeAttackers.erase(it);
  }
}

bool CScriptTeamAiMgrMP1::IsRangedAttacking(TUniqueId id) const {
  return Find(mProjectileAttackers, id) != mProjectileAttackers.end();
}

void CScriptTeamAiMgrMP1::EndRangedAttack(TUniqueId id) {
  const auto it = Find(mProjectileAttackers, id);
  if (it != mProjectileAttackers.end()) {
    mProjectileAttackers.erase(it);
  }
}

void CScriptTeamAiMgrMP1::ClearRole(TUniqueId id) {
  const auto it = Find(mRoles, CTeamAiRoleMP1(id));
  if (it != mRoles.end()) {
    it->SetTeamAiRole(CTeamAiRoleMP1::kTAR_Initial);
  }
}

void CScriptTeamAiMgrMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptTeamAiMgrMP1::Think(float dt, CStateManager& mgr) {
  CEntityMP1::Think(dt, mgr);
  if (ShouldUpdateRoles(dt)) {
    UpdateRoles(mgr);
  }
  UpdateTeamPositions(mgr);
  mTimeSinceMelee += dt;
  mTimeSinceProjectile += dt;
}

bool CScriptTeamAiMgrMP1::ShouldUpdateRoles(float dt) {
  if (mRoles.size() > 0) {
    mTimeDirty += dt;
    if (mTimeDirty >= skUpdateRoleInterval) {
      return true;
    }
    for (const CTeamAiRoleMP1& role : mRoles) {
      if (!role.HasTeamAiRole()) {
        return true;
      }
    }
  }
  return false;
}

void CScriptTeamAiMgrMP1::UpdateRoles(CStateManager& mgr) {
  ClearAllRoles(mgr);
  const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  rstl::sort(mRoles.begin(), mRoles.end(), CRoleSorter(target, CRoleSorter::kST_Distance));
  AssignDistanceBasedRoles(CTeamAiRoleMP1::kTAR_Melee, mData.mMeleeCount);
  AssignDistanceBasedRoles(CTeamAiRoleMP1::kTAR_Projectile, mData.mProjectileCount);
  AssignDistanceBasedRoles(CTeamAiRoleMP1::kTAR_Unknown, mData.mUnknownCount);
  for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
    if (!it->HasTeamAiRole()) {
      it->SetTeamAiRole(CTeamAiRoleMP1::kTAR_Unassigned);
    }
  }
  rstl::sort(mRoles.begin(), mRoles.end(), CRoleSorter(target, CRoleSorter::kST_Owner));
  mTimeDirty = 0.f;
}

void CScriptTeamAiMgrMP1::UpdateTeamPositions(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVector3f target = logic.GetPlayer()->GetAimPosition(mgr, 0.f);
  if (int(mData.mFormation) == 1) {
    UpdateConcentricGroundRingsTeamPos(mgr, target);
  } else {
    for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
      if (CPatternedMP1* const ai = TCastToPtr< CPatternedMP1 >(logic.ObjectById(it->GetOwnerId()))) {
        it->SetTeamPosition(ai->UpdateTeamPosition(mgr, *it, target));
      }
    }
  }
}

bool CScriptTeamAiMgrMP1::JoinTeam(const CAiMP1& ai, CTeamAiRoleMP1::ETeamAiRole roleA,
                                   CTeamAiRoleMP1::ETeamAiRole roleB, CTeamAiRoleMP1::ETeamAiRole roleC) {
  const CTeamAiRoleMP1 role(ai.GetUniqueId(), roleA, roleB, roleC);
  const auto it = Find(mRoles, role);
  if (it == mRoles.end()) {
    if (mRoles.size() >= mRoles.capacity()) {
      return false;
    }
    InsertSorted(mRoles, role);
  } else {
    *it = role;
  }
  UpdateTeamCaptain();
  return true;
}

void CScriptTeamAiMgrMP1::UpdateTeamCaptain() {
  int priority = int(0x80000000);
  mTeamCaptainId = kInvalidUniqueId;
  for (const CTeamAiRoleMP1& role : mRoles) {
    if (role.mCaptainPriority > priority) {
      priority = role.mCaptainPriority;
      mTeamCaptainId = role.mOwnerId;
    }
  }
}

void CScriptTeamAiMgrMP1::QuitTeam(TUniqueId id) {
  if (IsMeleeAttacking(id)) {
    EndMeleeAttack(id);
  }
  if (IsRangedAttacking(id)) {
    EndRangedAttack(id);
  }
  mRoles.erase(Find(mRoles, CTeamAiRoleMP1(id)));
  UpdateTeamCaptain();
}

int CScriptTeamAiMgrMP1::GetNumAssignedRoles() const {
  int count = 0;
  for (const CTeamAiRoleMP1& role : mRoles) {
    if (role.HasTeamAiRole()) {
      ++count;
    }
  }
  return count;
}

int CScriptTeamAiMgrMP1::GetNumRoles(CTeamAiRoleMP1::ETeamAiRole role) const {
  int count = 0;
  for (const CTeamAiRoleMP1& member : mRoles) {
    if (member.GetTeamAiRole() == role) {
      ++count;
    }
  }
  return count;
}

const CTeamAiRoleMP1* CScriptTeamAiMgrMP1::FindTeamAiRole(CTeamAiRoleMP1::ETeamAiRole role, int index) const {
  for (const CTeamAiRoleMP1& member : mRoles) {
    if (member.GetTeamAiRole() == role && member.GetRoleIndex() == index) {
      return &member;
    }
  }
  return nullptr;
}

bool CScriptTeamAiMgrMP1::IsPartOfTeam(TUniqueId id) const { return Find(mRoles, CTeamAiRoleMP1(id)) != mRoles.end(); }

void CScriptTeamAiMgrMP1::ClearAllRoles(CStateManager& mgr) {
  for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
    it->SetTeamAiRole(CTeamAiRoleMP1::kTAR_Initial);
    it->SetRoleIndex(0);
    if (const CActorMP1* const ai = static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(it->GetOwnerId()))) {
      it->SetTeamPosition(ai->GetTranslation());
    }
  }
}

void CScriptTeamAiMgrMP1::AssignDistanceBasedRoles(CTeamAiRoleMP1::ETeamAiRole role, uint count) {
  if (count == 0) {
    return;
  }
  uint index = 0;
  for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
    if (it->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Initial && it->AllowsRole(role)) {
      it->SetTeamAiRole(role);
      it->SetRoleIndex(int(index));
      ++index;
      if (index == count) {
        return;
      }
    }
  }
}

// The nearest ones in the first ring, one more in each ring behind it.
void CScriptTeamAiMgrMP1::UpdateConcentricGroundRingsTeamPos(CStateManager& mgr, const CVector3f& pos) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  rstl::sort(mRoles.begin(), mRoles.end(), CRoleSorter(pos, CRoleSorter::kST_Role));

  float separation = skFormMinRingSeparation;
  for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
    if (const CPatternedMP1* const ai = TCastToPtr< CPatternedMP1 >(logic.ObjectById(it->GetOwnerId()))) {
      const CAABox& box = ai->GetBaseBoundingBox();
      const float length = (box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ()) * 1.5f;
      if (length > separation) {
        separation = length;
      }
    }
  }

  float radius = separation;
  int members = 0;
  int ringMembers = skFormNumRing1Members;
  for (auto it = mRoles.begin(); it != mRoles.end(); ++it) {
    if (const CPatternedMP1* const ai = TCastToPtr< CPatternedMP1 >(logic.ObjectById(it->GetOwnerId()))) {
      CVector3f delta = ai->GetTranslation() - pos;
      delta.SetY(0.f);
      CVector3f place = delta.IsNormalizable() ? pos + radius * delta.AsNormalized()
                                               : pos + radius * ai->GetTransform().GetColumn(2);
      place.SetY(ai->GetTranslation().GetY());
      it->SetTeamPosition(place);
      ++members;
      if (members > ringMembers) {
        radius += separation;
        members = 0;
        ++ringMembers;
      }
    }
  }
  rstl::sort(mRoles.begin(), mRoles.end(), CRoleSorter(pos, CRoleSorter::kST_Owner));
}

CScriptTeamAiMgrDataMP1::CScriptTeamAiMgrDataMP1(uint aiCount, uint meleeCount, uint projectileCount, uint unknownCount,
                                                 uint maxMeleeAttackers, uint maxProjectileAttackers,
                                                 ETeamFormation formation, float meleeInterval,
                                                 float projectileInterval)
: mAiCount(aiCount)
, mMeleeCount(meleeCount)
, mProjectileCount(projectileCount)
, mUnknownCount(unknownCount)
, mMaxMeleeAttackers(maxMeleeAttackers)
, mMaxProjectileAttackers(maxProjectileAttackers)
, mFormation(formation)
, mMeleeInterval(meleeInterval)
, mProjectileInterval(projectileInterval) {}
