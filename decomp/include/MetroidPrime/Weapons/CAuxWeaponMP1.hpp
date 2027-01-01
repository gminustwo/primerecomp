#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CEntityMP1;
class CParticleExternalData;
class CSceneProxy;
class CStateManager;
class CTransform4f;
class CVector3f;

// The missiles and the charge combos. The names are the GameCube game's where it has the field.
class CAuxWeaponMP1 {
public:
  explicit CAuxWeaponMP1(TUniqueId playerId);
  ~CAuxWeaponMP1();

  void Fire(float dt, bool underwater, int currentBeam, CPlayerStateMP1::EChargeStage chargeState,
            const CTransform4f& xf, CStateManager& mgr, const CEntityMP1& owner, EWeaponType type,
            const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::intrusive_ptr< CParticleExternalData >& data,
            TUniqueId homingId);
  void SetNewTarget(TUniqueId target, CStateManager& mgr);
  TUniqueId HasTarget(const CStateManager& mgr) const;
  void RenderMuzzleFx(const CStateManager& mgr) const;
  void RenderEffectModules(const CStateManager& mgr) const;
  bool IsMissileMuzzleFlashFinished() const;
  bool IsComboMuzzleFlashFinished() const;
  bool UpdateComboFx(float dt, const CVector3f& scale, const CVector3f& firePos, const CTransform4f& targetXf,
                     CStateManager& mgr);
  void StopComboFx(CStateManager& mgr, bool deactivate);
  void UpdateMissileMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale, const CTransform4f& xf);
  void UpdateComboMuzzleFlash(const CStateManager& mgr, float dt, const CVector3f& scale, const CTransform4f& xf);
  bool IsComboFxFiring(const CStateManager& mgr) const;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);
  void Load(int beam, CStateManager& mgr);
  void LoadIdle();

  inline bool IsLoaded() const { return mLoaded; }

private:
  void InitComboData();
  void LaunchMissile(float dt, bool underwater, bool charged, int currentBeam, uint attribs, const CTransform4f& xf,
                     TUniqueId target, CStateManager& mgr, const CEntityMP1& owner,
                     const rstl::intrusive_ptr< CParticleExternalData >& data);
  void CreateWaveBusterBeam(uint attribs, TUniqueId target, const CTransform4f& xf, CStateManager& mgr,
                            const rstl::ncrc_ptr< CSceneProxy >& scene,
                            const rstl::intrusive_ptr< CParticleExternalData >& data);
  void CreateFlameThrower(float dt, const CTransform4f& xf, CStateManager& mgr,
                          const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::intrusive_ptr< CParticleExternalData >& data);
  void FreeComboVoiceId();
  void DeleteWaveBusterBeam(CStateManager& mgr);
  void DeleteFlameThrower(CStateManager& mgr);

  TLockedToken< CWeaponDescription > mMissile;
  TLockedToken< CGenDescription > mMissileMuzzle;
  TLockedToken< CGenDescription > mFlameMuzzle;
  TLockedToken< CGenDescription > mBusterMuzzle;
  rstl::single_ptr< CElementGen > mMuzzleFxGen;
  rstl::single_ptr< CManagedEmitterEffectModule > mMissileMuzzleFlash;
  rstl::reserved_vector< TCachedToken< CWeaponDescription >, 5 > mCombos;
  rstl::reserved_vector< TCachedToken< CGenDescription >, 5 > mComboMuzzles;
  rstl::single_ptr< CManagedEmitterEffectModule > mComboMuzzleFlash;
  float mAmmoConsumeTimer;
  TUniqueId mPlayerId;
  TUniqueId mFlameThrowerId;
  TUniqueId mWaveBusterId;
  CPlayerStateMP1::EBeamId mFiringBeamId;
  int mLoadBeamId;
  CAudioHandle mComboSfx;
  bool mLoaded : 1;

  friend struct SAuxWeaponMP1Layout;
};
CHECK_SIZEOF(CAuxWeaponMP1, 0x198);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SAuxWeaponMP1Layout {
  CHECK_OFFSETOF(CAuxWeaponMP1, mMuzzleFxGen, 0x60);
  CHECK_OFFSETOF(CAuxWeaponMP1, mComboMuzzleFlash, 0x170);
  CHECK_OFFSETOF(CAuxWeaponMP1, mFiringBeamId, 0x188);
};
#pragma clang diagnostic pop
