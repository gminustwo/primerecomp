#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/Enemies/CAiFuncMapMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "types.h"

class CStateMachineMP1;
class CTeamAiRoleMP1;

// Something with a mind: a state machine from a file calls its functions by name.
class CAiMP1 : public CPhysicsActorMP1 {
public:
  CAiMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
         const CAABox& box, float mass, const CHealthInfoMP1& health,
         const CDamageVulnerabilityMP1& vulnerability, const CMaterialListMP1& material,
         CObjectId stateMachine, const CActorParametersMP1& params, float stepUp, float stepDown);
  ~CAiMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId sender, const CVector3f& pos,
                                                        const CVector3f& dir,
                                                        const CDamageInfoMP1& info) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) override;
  bool IsPhysicsObjectActive(const CStateManager& mgr) const override;

  virtual void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) = 0;
  virtual void KnockBack(const CVector3f& backVec, CStateManager& mgr, const CDamageInfoMP1& info,
                         float magnitude, bool direct, bool inDeferred) = 0;
  virtual CDamageVulnerabilityMP1* DamageVulnerability();
  virtual void TakeDamage(const CVector3f& direction, float magnitude);
  virtual bool CanBeShot(const CStateManager& mgr, int);
  virtual bool IsListening() const;
  virtual bool Listen(const CVector3f& pos, EListenNoiseType type);
  virtual CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                       const CVector3f& aimPos);

  // States.
  virtual void Patrol(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void FollowPattern(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Dead(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void PathFind(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Start(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void SelectTarget(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void TargetPlayer(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void TargetCover(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Halt(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Walk(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Run(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Generate(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Deactivate(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Attack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void JumpBack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Shuffle(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void TurnAround(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Skid(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Active(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void InActive(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void CoverAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Crouch(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void FadeIn(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void FadeOut(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void GetUp(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Taunt(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Suck(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Flee(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Lurk(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Flinch(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Hurled(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Jump(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Explode(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Dodge(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Retreat(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Cover(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Approach(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void WallHang(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void WallDetach(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Enraged(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Growth(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Faint(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Land(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Bounce(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void PathFindEx(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Dizzy(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void CallForBackup(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void BulbAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void PodAttack(CStateManager& mgr, EStateMsg msg, float arg);
  virtual void Ambushing(CStateManager& mgr, EStateMsg msg, float arg);

  // Triggers.
  virtual bool InAttackPosition(CStateManager& mgr, float arg);
  virtual bool Leash(CStateManager& mgr, float arg);
  virtual bool OffLine(CStateManager& mgr, float arg);
  virtual bool Attacked(CStateManager& mgr, float arg);
  virtual bool PathShagged(CStateManager& mgr, float arg);
  virtual bool PathOver(CStateManager& mgr, float arg);
  virtual bool PathFound(CStateManager& mgr, float arg);
  virtual bool TooClose(CStateManager& mgr, float arg);
  virtual bool InRange(CStateManager& mgr, float arg);
  virtual bool InMaxRange(CStateManager& mgr, float arg);
  virtual bool InDetectionRange(CStateManager& mgr, float arg);
  virtual bool SpotPlayer(CStateManager& mgr, float arg);
  virtual bool PlayerSpot(CStateManager& mgr, float arg);
  virtual bool PatternOver(CStateManager& mgr, float arg);
  virtual bool PatternShagged(CStateManager& mgr, float arg);
  virtual bool HasAttackPattern(CStateManager& mgr, float arg);
  virtual bool HasPatrolPath(CStateManager& mgr, float arg);
  virtual bool HasRetreatPattern(CStateManager& mgr, float arg);
  virtual bool Delay(CStateManager& mgr, float arg);
  virtual bool RandomDelay(CStateManager& mgr, float arg);
  virtual bool FixedDelay(CStateManager& mgr, float arg);
  virtual bool Default(CStateManager& mgr, float arg);
  virtual bool AnimOver(CStateManager& mgr, float arg);
  virtual bool ShouldAttack(CStateManager& mgr, float arg);
  virtual bool ShouldDoubleSnap(CStateManager& mgr, float arg);
  virtual bool InPosition(CStateManager& mgr, float arg);
  virtual bool ShouldTurn(CStateManager& mgr, float arg);
  virtual bool HitSomething(CStateManager& mgr, float arg);
  virtual bool ShouldJumpBack(CStateManager& mgr, float arg);
  virtual bool Stuck(CStateManager& mgr, float arg);
  virtual bool NoPathNodes(CStateManager& mgr, float arg);
  virtual bool Landed(CStateManager& mgr, float arg);
  virtual bool HearShot(CStateManager& mgr, float arg);
  virtual bool HearPlayer(CStateManager& mgr, float arg);
  virtual bool CoverCheck(CStateManager& mgr, float arg);
  virtual bool CoverFind(CStateManager& mgr, float arg);
  virtual bool CoverBlown(CStateManager& mgr, float arg);
  virtual bool CoverNearlyBlown(CStateManager& mgr, float arg);
  virtual bool CoveringFire(CStateManager& mgr, float arg);
  virtual bool GotUp(CStateManager& mgr, float arg);
  virtual bool LineOfSight(CStateManager& mgr, float arg);
  virtual bool AggressionCheck(CStateManager& mgr, float arg);
  virtual bool AttackOver(CStateManager& mgr, float arg);
  virtual bool ShouldTaunt(CStateManager& mgr, float arg);
  virtual bool Inside(CStateManager& mgr, float arg);
  virtual bool ShouldFire(CStateManager& mgr, float arg);
  virtual bool ShouldFlinch(CStateManager& mgr, float arg);
  virtual bool PatrolPathOver(CStateManager& mgr, float arg);
  virtual bool ShouldDodge(CStateManager& mgr, float arg);
  virtual bool ShouldRetreat(CStateManager& mgr, float arg);
  virtual bool ShouldCrouch(CStateManager& mgr, float arg);
  virtual bool ShouldMove(CStateManager& mgr, float arg);
  virtual bool ShotAt(CStateManager& mgr, float arg);
  virtual bool HasTargetingPoint(CStateManager& mgr, float arg);
  virtual bool ShouldWallHang(CStateManager& mgr, float arg);
  virtual bool SetAIStage(CStateManager& mgr, float arg);
  virtual bool AIStage(CStateManager& mgr, float arg);
  virtual bool StartAttack(CStateManager& mgr, float arg);
  virtual bool BreakAttack(CStateManager& mgr, float arg);
  virtual bool ShouldStrafe(CStateManager& mgr, float arg);
  virtual bool ShouldSpecialAttack(CStateManager& mgr, float arg);
  virtual bool LostInterest(CStateManager& mgr, float arg);
  virtual bool CodeTrigger(CStateManager& mgr, float arg);
  virtual bool BounceFind(CStateManager& mgr, float arg);
  virtual bool Random(CStateManager& mgr, float arg);
  virtual bool FixedRandom(CStateManager& mgr, float arg);
  virtual bool IsDizzy(CStateManager& mgr, float arg);
  virtual bool ShouldCallForBackup(CStateManager& mgr, float arg);

  static void CreateFuncLookup(CAiFuncMapMP1* map);
  static CAiStateFuncMP1 GetStateFunc(const char* name);
  static CAiTriggerFuncMP1 GetTriggerFunc(const char* name);

  CStateMachineMP1* GetStateMachine(); // null until it is loaded
  bool ShouldUpdateAi(const CStateManager& mgr) const;

private:
  static CAiFuncMapMP1* sFuncMap;

  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  TCachedToken< CStateMachineMP1 > mStateMachine;

  friend struct SAiMP1Layout;
};
CHECK_SIZEOF(CAiMP1, 0x440);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SAiMP1Layout {
  CHECK_OFFSETOF(CAiMP1, mHealthInfo, 0x3b4);
  CHECK_OFFSETOF(CAiMP1, mStateMachine, 0x428);
};
#pragma clang diagnostic pop
