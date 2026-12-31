#pragma once
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "types.h"

class CJellyZapMP1 : public CPatternedMP1 {
public:
  CJellyZapMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
               const CDamageInfoMP1& attackDamage, float attackRadius, float suitPull,
               float morphedPull, float gravitySuitPull, float attackDelay, float attackTime,
               float flinchTime, float driftSpeed, float priority, float repulseRadius,
               float attractRadius, float suckTime, bool drifts, const CPatternedInfoMP1& pInfo,
               const CActorParametersMP1& actParms);
  ~CJellyZapMP1() override = default;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& pos,
                                                        const CVector3f& dir,
                                                        const CDamageInfoMP1& info) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& p4,
                                                         int p5) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void KnockBack(const CVector3f& pos, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;

  void AddAttractor(CStateManager& mgr);
  void RemoveAllAttractors(CStateManager& mgr);
  bool ClosestToPlayer(CStateManager& mgr) const;
  bool HitShell(const CVector3f& p1) const;
  void AddRepulsor(CStateManager& mgr);
  void AddSelfToFishCloud(CStateManager& mgr, float radius, float priority, bool repulsor);
  void RemoveSelfFromFishCloud(CStateManager& mgr);

private:
  uint mShellOpen;
  CDamageInfoMP1 mAttackDamage;
  float mAttackRadius;
  float mSuitPull;
  float mGravitySuitPull;
  float mMorphedPull;
  float mDriftSpeed;
  float mPriority;
  float mRepulseRadius;
  float mAttractRadius;
  float mAttackDelay;
  float mAttackTime;
  float mFlinchTime;
  float mSuckTime;
  bool x854_0_ : 1;
  bool x854_1_ : 1;
  bool x854_2_ : 1;

  friend struct SJellyZapMP1Layout;
};
CHECK_SIZEOF(CJellyZapMP1, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SJellyZapMP1Layout {};
#pragma clang diagnostic pop
