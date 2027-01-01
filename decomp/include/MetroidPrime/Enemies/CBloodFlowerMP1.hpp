#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CTargetableProjectileMP1;

class CTargetableProjectileMP1;

class CBloodFlowerMP1 : public CPatternedMP1 {
public:
  CBloodFlowerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                  const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                  CObjectId podEffectDescId, CObjectId projectileDescId,
                  const CActorParametersMP1& actParams, CObjectId wpscId2,
                  const CDamageInfoMP1& dInfo1, const CDamageInfoMP1& projectileDamage,
                  const CDamageInfoMP1& podDamage, CObjectId partId2, CObjectId partId3,
                  CObjectId partId4, float f1, CObjectId visorParticle, CObjectId visorSfx);
  ~CBloodFlowerMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Touch(CActorMP1& p1, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr,
                                                         const CVector3f& position,
                                                         const CVector3f& direction,
                                                         const CWeaponModeMP1& mode,
                                                         int attrib) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void BulbAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PodAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Leash(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void ResetShotTimer(CStateManager& mgr);
  void UpdateFire(CStateManager& mgr);
  void TriggerPodSteam(CStateManager& mgr, bool activate) const;
  void TurnEffectsOff(int effectIndex, CStateManager& mgr) const;
  void LaunchPollenProjectile(const CTransform4f& xf, CStateManager& mgr, float height,
                              int maxProjectiles);
  CTargetableProjectileMP1* CreateArcProjectile(CStateManager& mgr,
                                                const TToken< CWeaponDescription >& desc,
                                                const CTransform4f& xf,
                                                const CDamageInfoMP1& damage, TUniqueId uid);
  void TurnEffectsOn(int effectIndex, CStateManager& mgr) const;

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  TLockedToken< CGenDescription > mPodEffectDescription;
  rstl::single_ptr< CElementGen > mPodEffect;
  TCachedToken< CWeaponDescription > mProjectileDesc;
  float mCurAttackTime;
  float mProjectileOffset;
  int mProjectileState;
  CProjectileInfoMP1 mProjectileInfo;
  float x880_;
  float mProjectileDelay;
  float mLeashTime;
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorParticle;
  CObjectId mVisorSfx;
  int mEffectState;
  CDamageInfoMP1 mProjectileDamage;
  CDamageInfoMP1 mPodDamage;
  float x91c_;
  CObjectId x920_;
  CObjectId x930_;
  CObjectId x940_;

  friend struct SBloodFlowerMP1Layout;
};
CHECK_SIZEOF(CBloodFlowerMP1, 0x9c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBloodFlowerMP1Layout {};
#pragma clang diagnostic pop
