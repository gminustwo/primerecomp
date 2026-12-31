#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CBeetleMP1 : public CPatternedMP1 {
public:
  enum EEntranceType {
    kET_FacePlayer = 0,
    kET_UseOrientation = 1,
  };

  CBeetleMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
             const CPatternedInfoMP1& pInfo, CPatternedMP1::EFlavorType flavor,
             CBeetleMP1::EEntranceType entranceType, float initialAttackDelay, float retreatTime,
             const CDamageInfoMP1& touchDamage, const CDamageVulnerabilityMP1& platingVuln,
             const CVector3f& tailAimReference, float f3, const CDamageVulnerabilityMP1& tailVuln,
             bool b, const CActorParametersMP1& actorParams,
             const rstl::optional_object< CStaticResMPT >& tailModel);
  ~CBeetleMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1*
  GetDamageVulnerability(TUniqueId id, const CVector3f& position, const CVector3f& direction,
                         const CDamageInfoMP1& damage) const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr,
                                                         const CVector3f& position,
                                                         const CVector3f& direction,
                                                         const CWeaponModeMP1& mode,
                                                         int attrib) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  TShadowSources ResolveShadowSources() override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void TakeDamage(const CVector3f& direction, float magnitude) override;
  bool IsListening() const override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void FollowPattern(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Skid(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool PathShagged(CStateManager& mgr, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool PatternOver(CStateManager& mgr, float arg) override;
  bool HasAttackPattern(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldDoubleSnap(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float arg) override;
  bool ShouldJumpBack(CStateManager& mgr, float arg) override;
  bool Stuck(CStateManager& mgr, float arg) override;
  bool NoPathNodes(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  void Burn(CStateManager& mgr, float duration, float damage) override;
  void Shock(CStateManager& mgr, float duration, float damage) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  float GetGravityConstant() const override;

  void SquadAdd(CStateManager& mgr);
  void SquadRemove(CStateManager& mgr);
  void InitDigUpPoints(CStateManager& mgr);
  void EnableBurrowPhysics(CStateManager& mgr);
  void DisableBurrowPhysics(CStateManager& mgr);
  bool ShouldDegenerateFromPlayerInWater(const CStateManager& mgr) const;
  bool IsStuckOnPlayer(const CStateManager& mgr) const;
  void GetPathDestination(CStateManager& mgr, CVector3f& dest) const;
  void ApplySeparationBehavior(CStateManager& mgr);
  int PickRandomDigUpPointIndex(CStateManager& mgr);

private:
  int mStateProg;
  EEntranceType mEntranceType;
  TUniqueId mAiMgr;
  CVector3f mTailAimReference;
  float mF3;
  CDamageInfoMP1 mTouchDamage;
  float mHeadbuttDist;
  float mJumpBackwardDist;
  float mAnimTimeRem;
  rstl::optional_object< CModelDataMP1 > mTailModel;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  rstl::reserved_vector< CVector3f, 8 > mRetreatPoints;
  CDamageVulnerabilityMP1 mPlatingVuln;
  CDamageVulnerabilityMP1 mTailVuln;
  float mAttackDelayTimer;
  float mStateFinishTimer;
  float mSpeedBackup;
  uint mPosDeviationCounter;
  CVector3f mPredictPos;
  float mIntoGroundFactor;
  float mRetreatTime;
  bool mHitSomething : 1;
  bool mBurrowing : 1;
  bool mCanSkid : 1;
  bool xb78_3_ : 1; // new: set by message 10
  bool xb78_4_ : 1; // new: the constructor's bool
};
CHECK_SIZEOF(CBeetleMP1, 0xb80);
