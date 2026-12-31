#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffect;
class CElementGen;
class CGenDescription;

// The ice beam.
class CIceBeamMP1 : public CGunWeaponMP1 {
public:
  CIceBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
              EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  ~CIceBeamMP1() override;

  void PreRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) override;
  void PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) override;
  void UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                   const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
            CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr, CEntityMP1& entity,
            TUniqueId homingTarget, float scale) override;
  void EnableFx(bool enable) override;
  void EnableSecondaryFx(CStateManager& mgr, ESecondaryFxType type,
                         const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) override;
  void Load(CStateManager& mgr, EDefaultAnim anim) override;
  void Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  bool IsLoaded() const override;

  void ReInitVariables(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);

private:
  TCachedToken< CGenDescription > mIceSmoke;
  TCachedToken< CGenDescription > mIce2nd1;
  TCachedToken< CGenDescription > mIce2nd2;
  rstl::single_ptr< CElementGen > mSmokeGen;
  rstl::single_ptr< CElementGen > mChargeFx;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mEndFxSound;
  CAudioHandle mEndFxHandle;
  float mShellPulse;     // up and down between 0 and 0.5; what follows it is the ice shell's look
  bool mShellPulseRises; // guess
  bool mBeamLoaded : 1;
  bool mInEndFx : 1;
};
CHECK_SIZEOF(CIceBeamMP1, 0x770);
