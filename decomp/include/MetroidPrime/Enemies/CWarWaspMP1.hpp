#pragma once
#include "Collision/CCollidableSphereMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CWarWaspMP1 : public CPatternedMP1 {
public:
  CWarWaspMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
              const CPatternedInfoMP1& pInfo, CPatternedMP1::EFlavorType flavor,
              CPatternedMP1::EColliderType collider, const CDamageInfoMP1& dInfo,
              const CActorParametersMP1& actParms, CObjectId projectileWeapon,
              const CDamageInfoMP1& p10, CObjectId projectileVisorParticle, CObjectId p12);
  ~CWarWaspMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  bool IsListening() const override;
  bool Listen(const CVector3f& pos, EListenNoiseType type) override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void FollowPattern(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float dt) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool PathShagged(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool HearShot(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShouldDodge(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void SwarmRemove(CStateManager& mgr);
  void SetUpCircleBurstPoint(const CStateManager& mgr);
  void UpdateTouchBounds(CStateManager& mgr);
  void ApplyDamage(CStateManager& mgr);
  CVector3f GetAttackTargetPos(const CStateManager& mgr, float zBias) const;
  CVector3f GetIdealTeamPosition(const CStateManager& mgr, const CVector3f& aimPos) const;
  bool AreCircleBurstWaspsInAttackPosition(CStateManager& mgr, int team) const;
  TUniqueId GetRingCaptain(const CStateManager& mgr, int team) const;
  float ComputeNextAttackTime(CStateManager& mgr);
  void SetUpPathFindBehavior(CStateManager& mgr);
  void ApplyNormalSteering(CStateManager& mgr);
  void ApplySeparationBehavior(CStateManager& mgr, float sep);
  CVector3f GetFlockPos(const CStateManager& mgr) const;
  bool SteerToDeactivatePos(CStateManager& mgr, EStateMsg msg, float dt);
  void SwarmAdd(CStateManager& mgr);
  void InitializeCircleBurstRing(CStateManager& mgr);
  void UpdateCircleBurstRing(CStateManager& mgr);
  float GetRingHeightOffset(int team) const;
  float ComputeCircleBurstFlightSpeed(const CStateManager& mgr) const;
  void UpdateBurstRunSpeed(const CStateManager& mgr);
  float ComputeNextCircleBurstAttackAngle(CStateManager& mgr);
  void SetBurstRingIndex(int unit, CStateManager& mgr);
  int GetNumWaspsInRing(const CStateManager& mgr, int team) const;
  bool PathToHiveIsClear(CStateManager& mgr);
  float GetFlockHeight(const CStateManager& mgr) const;
  bool IsRingCapacityFull(const CStateManager& mgr, int p2) const;

private:
  int mStateProg;
  CPathFindSearchAdapterMP1 mPfSearch;
  TUniqueId mAiMgr;
  CVector3f mTargetPos;
  CDamageInfoMP1 mContactDamage;
  CQuaternion mInitialRot;
  CVector3f mCircleBurstPos;
  CVector3f mCircleBurstDir;
  CVector3f mCircleBurstRight;
  CProjectileInfoMP1 mProjectileInfo;
  float mInitialSpeed;
  float mAttackRemTime;
  pas::EStepDirection mDodgeDir;
  int mCircleAttackTeam;
  int mInitialCircleAttackTeam;
  int mInitialCircleAttackTeamUnit;
  float mCircleTelegraphSeekHeight;
  float mCircleBurstOffTotemAngle;
  rstl::optional_object< TLockedToken< CGenDescription > > mProjectileVisorParticle;
  CObjectId mProjectileVisorSfx;
  bool mJumpBackRepeat : 1;
  bool mCanApplyDamage : 1;
  bool mInitiallyInactive : 1;
  bool mTeamMatesMelee : 1;
  bool mInProjectileAttack : 1;
  bool mPathObstructed : 1;
  bool mIsRetreating : 1;
  bool mHeardNoise : 1;

  friend struct SWarWaspMP1Layout;
};
CHECK_SIZEOF(CWarWaspMP1, 0xa40);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWarWaspMP1Layout {
  CHECK_OFFSETOF(CWarWaspMP1, mPfSearch, 0x7f8);
  CHECK_OFFSETOF(CWarWaspMP1, mContactDamage, 0x910);
  CHECK_OFFSETOF(CWarWaspMP1, mProjectileInfo, 0x978);
  CHECK_OFFSETOF(CWarWaspMP1, mProjectileVisorSfx, 0x9fc);
};
#pragma clang diagnostic pop
