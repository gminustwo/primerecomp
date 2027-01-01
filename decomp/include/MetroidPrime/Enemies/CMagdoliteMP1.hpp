#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMagdoliteMP1 : public CPatternedMP1 {
public:
  CMagdoliteMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
                float headTrackAngle, float losAngle, const CDamageInfoMP1& flameThrowerDamage,
                const CDamageInfoMP1& headContactDamage, const CDamageVulnerabilityMP1& headVuln,
                const CDamageVulnerabilityMP1& bodyVuln, CObjectId headlessModel,
                CObjectId headlessSkin, float minHp, float initialDelay, float minDelay,
                float maxDelay, const CFlameInfoMP1& flameInfo, float f1, float f2, float f3,
                bool b);
  ~CMagdoliteMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  bool ShouldUseCollisionActorOwnerForResponseType() const override;
  void FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water,
                    CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CTransform4f GetAudioEmitterTransform() const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& direction, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool HasAttackPattern(CStateManager& mgr, float arg) override;
  bool LineOfSight(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float arg) override;
  bool ShouldDeleteOnMassiveFrozenDeath() const override;
  CTransform4f GetIceXDamageParticlesTransform() const override;

  void SetFlameThrowerActive(CStateManager& mgr, bool fire);
  void UpdateCollisionManager(float p1, CStateManager& mgr);
  void CreateCollisionActors(CStateManager& mgr);
  void CreateFlameThrower(CStateManager& mgr);
  void DoContactDamage(TUniqueId uid, CStateManager& mgr);
  void DisableTargetAndOrbit(CStateManager& mgr);
  void SnapToFacePlayer(CStateManager& mgr);
  void EnableTargetAndOrbit(CStateManager& mgr);
  TUniqueId GetBestConnectedObject(CStateManager& mgr, EScriptObjectState state,
                                   EScriptObjectMessage msg);
  void UpdateCollisionActorMaterialFilter(TUniqueId p1, CStateManager& mgr, bool p3,
                                          const CAABox& p4);

private:
  float mInitialDelay;
  float mMinDelay;
  float mMaxDelay;
  float mMinHp;
  float mLosMaxDistance;
  float mHeadTrackAngle;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionManager;
  TUniqueId
      mTargetActorId; // new: the collision actor that is scanned and locked on to instead of it
  CLookTrackingMP1 mLookTracking;
  CDamageVulnerabilityMP1 mInstaKillVulnerability;
  CDamageVulnerabilityMP1 mNormalVulnerability;
  rstl::ncrc_ptr< CModelDataMP1 > x940_;
  CObjectId mHeadlessSkin;
  rstl::reserved_vector< TUniqueId, 3 > mHeadCollisionActors;
  TUniqueId mHeadActorId; // new
  CFlameInfoMP1 mFlameInfo;
  TUniqueId mFlameThrowerId;
  TToken< CWeaponDescription > mFlameThrowerDesc;
  CDamageInfoMP1 mFlameThrowerDamage;
  CDamageInfoMP1 mHeadContactDamage;
  float mCurHealth;
  CVector3f mAttackOffset;
  CVector3f mAttackTarget;
  CVector3f mCachedTarget;
  float xa60_;
  float xa64_;
  float xa68_;
  float xa6c_;
  float xa70_;
  float xa74_;
  float xa78_;
  uint mAiStage;
  bool mRetreat : 1;
  bool mUp : 1;
  bool mLostMyHead : 1;
  bool mFlameThrowerActive : 1;
  bool mAlert : 1;
  bool mUseDetectionRange : 1;
  bool mInProjectileAttack : 1;
  bool mIgnorePlayerInside : 1; // new; a guess
  float xa84_;

  friend struct SMagdoliteMP1Layout;
};
CHECK_SIZEOF(CMagdoliteMP1, 0xac0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMagdoliteMP1Layout {
  CHECK_OFFSETOF(CMagdoliteMP1, mInitialDelay, 0x7f0);
  CHECK_OFFSETOF(CMagdoliteMP1, mLookTracking, 0x818);
  CHECK_OFFSETOF(CMagdoliteMP1, mHeadlessSkin, 0x950);
  CHECK_OFFSETOF(CMagdoliteMP1, mFlameThrowerDesc, 0x9c8);
  CHECK_OFFSETOF(CMagdoliteMP1, mAiStage, 0xa7c);
  CHECK_OFFSETOF(CMagdoliteMP1, xa84_, 0xa84);
};
#pragma clang diagnostic pop
