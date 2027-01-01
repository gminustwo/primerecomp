#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CGenDescription;

// The plasma beam: a charged shot darkens the area for a moment.
class CPlasmaBeamMP1 : public CGunWeaponMP1 {
public:
  CPlasmaBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
                 EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  ~CPlasmaBeamMP1() override;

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
  rstl::optional_object< int > GetProjectileRicochetCountOverride() const override;

  void ReInitVariables(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool IsFiring(const CStateManager& mgr) const;
  void SetWorldDarkening(CStateManager& mgr, TAreaId area, float target, float speed);
  void CreateBeam(CStateManager& mgr);
  void UpdateBeam(float dt, const CTransform4f& targetXf, const CTransform4f& localXf, CStateManager& mgr);
  void StopBeam(CStateManager& mgr, bool b);
  void DeleteBeam(CStateManager& mgr);
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);

private:
  TCachedToken< CGenDescription > mPlasma2nd1;
  rstl::single_ptr< CElementGen > mPlasma2ndGen;
  bool mBeamLoaded : 1;
  bool mWorldDarkened : 1;
  float mFireDelay; // until the next shot
  float x718_;      // above 0: firing
  float mLightingResetTimer;
  TAreaId mDarkenedArea;
};
CHECK_SIZEOF(CPlasmaBeamMP1, 0x728);
