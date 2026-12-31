#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CGenDescription;
class CParticleElectric2Description;
class CParticleGen;
class CWeaponDescription;

// The wave beam: each shot is three projectiles around each other.
class CWaveBeamMP1 : public CGunWeaponMP1 {
public:
  CWaveBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
               EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  ~CWaveBeamMP1() override;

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
  TUniqueId CreateDormantEnergyProjectile(CStateManager& mgr);

  static const float kAngleStep; // degrees between the three

private:
  TCachedToken< CWeaponDescription > mWaveBeam;
  TCachedToken< CParticleElectric2Description > mWave2nd1;
  TCachedToken< CParticleElectric2Description > mWave2nd2;
  TCachedToken< CGenDescription > mWave2nd3;
  float mEffectTimer;
  rstl::single_ptr< CParticleGen > mChargeElec;
  rstl::single_ptr< CElementGen > mChargeFx;
  rstl::reserved_vector< TUniqueId, 3 > mDormantProjectiles; // the next shot's, made ahead
  bool mBeamLoaded : 1;
  bool mEffectTimerActive : 1;
};
CHECK_SIZEOF(CWaveBeamMP1, 0x780);
