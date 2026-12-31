#pragma once
#include "Collision/CCollidableSphere.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "types.h"

class CSpacePirateMP1;

class CMetroidMP1 : public CPatternedMP1 {
public:
  enum EAIState {
    kAiState_Invalid = -1,
    kAiState_Zero,
    kAiState_One,
    kAiState_Two,
    kAiState_Over,
  };
  enum EAttackState {
    kAttackState_None,
    kAttackState_Attached,
    kAttackState_Draining,
    kAttackState_Over,
  };

  CMetroidMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor, const CTransform4f& xf,
              const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
              const CActorParametersMP1& aParms, const CMetroidDataMP1& metroidData, TUniqueId uid);
  ~CMetroidMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& mode,
                                                         int p5) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  bool IsListening() const override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float dt) override;
  void WallHang(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool PatternShagged(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool AttackOver(CStateManager& mgr, float arg) override;
  bool Inside(CStateManager& mgr, float arg) override;
  bool ShouldDodge(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool ShouldWallHang(CStateManager& mgr, float arg) override;
  bool LostInterest(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  void UpdateTouchBounds();
  void SwarmAdd(CStateManager& mgr);
  void UpdateAILogicTimers(float dt, CStateManager& mgr);
  void SuckEnergyFromTarget(float dt, CStateManager& mgr);
  void PreventWorldCollisions(float dt, CStateManager& mgr);
  void RestoreSolidCollision(CStateManager& mgr);
  void CommitSuicideIfOutsideArea(CStateManager& mgr);
  bool RetreatFromPlayer(const CStateManager& mgr, float dt);
  void UpdateSoundVolume();
  void SwarmRemove(CStateManager& mgr);
  void ApplyGrowth(float damage, CStateManager& mgr);
  float GetGrowthStage() const;
  bool IsSuckingEnergy() const;
  float GetDamageMultiplier() const;
  bool ShouldSpawnGammaMetroid() const;
  CVector3f GetAttackTargetPos(const CStateManager& mgr) const;
  bool IsPlayerInFluid(const CStateManager& mgr) const;
  bool CanStartAttack(CStateManager& mgr) const;
  bool IsPirateValidTarget(const CSpacePirateMP1& pirate, const CStateManager& mgr) const;
  void ApplySeparationBehavior(CStateManager& mgr, float distance);
  void SpawnGammaMetroid(CStateManager& mgr);
  void ApplySplitGammas(CStateManager& mgr, float dt);
  void SetUpPathFindBehavior(CStateManager& mgr);
  void ApplyForwardSteering(CStateManager& mgr, const CVector3f& destination);
  bool AttachToTarget(CStateManager& mgr);
  void DisableSolidCollision(CStateManager& mgr, CMetroidMP1& target);
  void DetachFromTarget(CStateManager& mgr);
  bool ShouldReleaseFromTarget(CStateManager& mgr);
  bool PreDamageSpacePirate(CStateManager& mgr);
  void SetupExitFaceHugDirection(CActorMP1* actor, CStateManager& mgr, const CVector3f& direction,
                                 const CTransform4f& xf);
  bool IsBetaMetroidAttackingPlayer(const CStateManager& mgr) const;
  void InterpolateToPosRot(CStateManager& mgr, float dt);
  void UpdateEnergyAbsorptionState(float dt);
  void ComputeSuckTargetPosRot(CStateManager& mgr, CVector3f& pos, CQuaternion& rot) const;
  CMetroidDataMP1::EGammaFlavor PickRandomGammaFlavor(CStateManager& mgr,
                                                      CMetroidDataMP1::EGammaFlavor previous);
  void ComputeSuckPlayerPosRot(CStateManager& mgr, CVector3f& pos, CQuaternion& rot) const;
  void ComputeSuckPiratePosRot(CStateManager& mgr, CVector3f& pos, CQuaternion& rot) const;
  float ComputeMorphingPlayerSuckUpPos(const CPlayerMP1& player) const;
  bool IsTargetGettingSucked(const CStateManager& mgr) const;
  void DetachAndCommitSuicide(CStateManager& mgr);

  static const CDamageVulnerabilityMP1 skGammaRedDamageVulnerability;
  static const CDamageVulnerabilityMP1 skGammaWhiteDamageVulnerability;
  static const CDamageVulnerabilityMP1 skGammaPurpleDamageVulnerability;
  static const CDamageVulnerabilityMP1 skGammaYellowDamageVulnerability;
  static const CDamageVulnerabilityMP1 skStandingFaceHugVulnerability;
  static const CColor4f skGammaRedColorMod;
  static const CColor4f skGammaWhiteColorMod;
  static const CColor4f skGammaPurpleColorMod;
  static const CColor4f skGammaYellowColorMod;
  static const CColor4f skRS14_EnergyAbsorptionColor;
  static const char* const skJointNameList[17];
  static const char* const skMetroidCenterJoint;
  static const char* const skPirateSuckJoint;
  static const char* skPirateSuckRot;
  static const float skpGammaMetroidHP[5];
  static const float skRS14_EnergyAbsorptionPingPongRate;
  static const float skRS14_EnergyAbsorptionFastFallOffRate;

public:
  bool IsAttacking() const { return mIsAttacking; }
  TUniqueId GetAttackTargetId() const { return mAttackTarget; }

private:
  EAIState mState;
  CMetroidDataMP1 mMetroidData;
  TUniqueId mTeamAiManagerId;
  rstl::ncrc_ptr< CCollidableSphere > mCollisionPrimitive;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  CVector3f mAttackPosition; // where it wants to attack from
  TUniqueId mAttackTarget;
  float mAttackChance;
  float mTelegraphAttackTime;
  float mEnergyDrained;
  float mEnergyDrainTime;
  float mCollisionRestoreTime;
  EAttackState mAttackState;
  CMetroidDataMP1::EGammaFlavor mGammaType;
  float mScale1;
  float mScale2;
  float mScale3;
  float mGrowthDuration;
  float mGrowthEnergy;
  float mLastGrowthEnergy;
  float mSeekTime;
  float mMaxSeekTime;
  float mLoopAttackDistance;
  CVector3f mDetachPos;
  pas::EStepDirection mDodgeDirection;
  CPatternedInfoMP1 mPatternedInfo;
  CActorParametersMP1 mActorParameters;
  TUniqueId mParent;
  uchar mSpawnCount;
  bool mAlert : 1;
  bool mGrowing : 1;
  bool mShotAt : 1;
  bool mSkipsSelectTarget : 1; // guess
  bool mAttackPositionBlocked : 1; // guess
  bool mIsAttacking : 1;
  bool mRestoreSolidCollision : 1;
  bool mRestoreCharacterCollision : 1;
  bool mIsEnergyDrainVulnerable : 1;
  bool mAbsorptionRising;
  float mAbsorption; // for the color while it absorbs energy
  float mRetreatCheckTime;
  float mRetreatTime;
  char xe24_[0x1c]; // the constructor leaves it as it is
};
CHECK_SIZEOF(CMetroidMP1, 0xe40);
