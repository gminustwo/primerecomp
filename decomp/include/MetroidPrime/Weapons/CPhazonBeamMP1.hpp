#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CGenDescription;

// The phazon beam, without a charge: many shots at once.
class CPhazonBeamMP1 : public CGunWeaponMP1 {
public:
  CPhazonBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type, IMP1EntityBaseGOC& owner,
                 EMaterialTypesMP1 playerMaterial, const CVector3f& scale);
  ~CPhazonBeamMP1() override;

  void PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) override;
  void UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                   const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
            CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr, CEntityMP1& entity,
            TUniqueId homingTarget, float scale) override;
  void Draw(const CStateManager& mgr, const CTransform4f& xf, const CModelFlagsMPT& flags,
            TDrawFlags drawFlags) const override;
  void DrawMuzzleFx(const CStateManager& mgr) const override;
  void Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) override;
  void Load(CStateManager& mgr, EDefaultAnim anim) override;
  void Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  bool IsLoaded() const override;

  void ReInitVariables(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool IsFiring(const CStateManager& mgr) const;
  void CreateBeam(const rstl::ncrc_ptr< CSceneProxy >& scene, CStateManager& mgr, IMP1EntityBaseGOC& owner);
  void UpdateBeam(float dt, const CTransform4f& targetXf, const CTransform4f& localXf, CStateManager& mgr);
  void StopBeam(CStateManager& mgr, bool b);
  void DeleteBeam(CStateManager& mgr);
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);

  // The game inlines this; the name is a guess.
  inline void StartWipe() {
    mWipeIn = false;
    mWipe = 0.f;
  }

private:
  TCachedToken< CGenDescription > mPhazon2nd1;
  rstl::single_ptr< CElementGen > mPhazon2ndGen;
  float mWipe; // how much of the beam is there; these two names are guesses
  int mWipeNode;
  bool mBeamLoaded : 1;
  bool mWipeIn : 1;
  float mTimeSinceShot;
};
CHECK_SIZEOF(CPhazonBeamMP1, 0x720);
