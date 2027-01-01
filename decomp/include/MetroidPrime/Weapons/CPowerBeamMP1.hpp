#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CGenDescription;

// The power beam: its muzzle smokes after many shots.
class CPowerBeamMP1 : public CGunWeaponMP1 {
public:
  CPowerBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
                EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  ~CPowerBeamMP1() override;

  void PreRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) override;
  void PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) override;
  void UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                   const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
            CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr, CEntityMP1& entity,
            TUniqueId homingTarget, float scale) override;
  void EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                         const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) override;
  void Load(CStateManager& mgr, EDefaultAnim anim) override;
  void Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  bool IsLoaded() const override;

  void ReInitVariables(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);

private:
  enum ESmokeState { kSS_Inactive, kSS_Active, kSS_Done };

  TCachedToken< CGenDescription > mShotSmoke;
  TCachedToken< CGenDescription > mPower2nd1;
  rstl::single_ptr< CElementGen > mShotSmokeGen;
  rstl::single_ptr< CElementGen > mPower2ndGen;
  float mSmokeTimer;
  ESmokeState mSmokeState;
  bool x738_0_ : 1;
  bool mBeamLoaded : 1;
};
CHECK_SIZEOF(CPowerBeamMP1, 0x740);
