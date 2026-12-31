#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBurrowerMP1 : public CPatternedMP1 {
public:
  CBurrowerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
               const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
               const CActorParametersMP1& actParms, const CObjectId& jumpParticle,
               const CObjectId& trailParticle, const CObjectId& projectile,
               const CDamageInfoMP1& projectileDamage, const CObjectId& visorParticle,
               CObjectId visorSfx, CObjectId deathExplosionParticle);
  ~CBurrowerMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool PathShagged(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  CProjectileInfoMP1* ProjectileInfo() override;
  const rstl::optional_object< TCachedToken< CGenDescription > >& GetGibParticles() const override;

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  CProjectileInfoMP1 mProjectileInfo;
  rstl::single_ptr< CElementGen > mJumpParticle;
  rstl::single_ptr< CElementGen > mTrailParticle;
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorParticle;
  rstl::optional_object< TCachedToken< CGenDescription > > mDeathExplosionParticle;
  float mAttackTime;
  float mLurkTimer;
  float mInvulnDamageTime;
  TUniqueId mLastDestObj;
  CObjectId mVisorSfx;
  bool mDoFacePlayer : 1;
  bool mInAir : 1;

  static const CDamageVulnerabilityMP1 skBombVulnerability;

  friend struct SBurrowerMP1Layout;
};
CHECK_SIZEOF(CBurrowerMP1, 0xa00);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBurrowerMP1Layout {};
#pragma clang diagnostic pop
