#pragma once
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBeamInfoMP1;
class CElectricDescription;
struct CWeaponAssetInfoMP1;

namespace NPlasmaProjectileMP1 {
enum ERenderMotionBlurWithBeamOverride : bool {
  kRMB_No,
  kRMB_Yes
}; // the names of the values are guesses
}

// A beam that grows, lasts and fades out: the turrets', the pirates', the bosses'.
class CPlasmaProjectileMP1 : public CBeamProjectileMP1 {
public:
  enum EExpansionState { kES_Inactive, kES_Attack, kES_Sustain, kES_Release, kES_Done };

  CPlasmaProjectileMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                       const TToken< CWeaponDescription >& desc, CGameArea& area,
                       const CObjectId& areaId, const rstl::string& name, EWeaponType type,
                       const CBeamInfoMP1& beamInfo, const CTransform4f& xf,
                       EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                       TUniqueId owner, const CWeaponAssetInfoMP1& assetInfo,
                       CObjectId electricBeam, CGuid expansionVariable, bool growingBeam,
                       uint attribs,
                       NPlasmaProjectileMP1::ERenderMotionBlurWithBeamOverride motionBlur);
  ~CPlasmaProjectileMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) override;
  void ResetBeam(CStateManager& mgr, bool fullReset) override;
  void Fire(const CTransform4f& xf, CStateManager& mgr, bool xRayGhost) override;

  void CreateVisorEffect(
      const rstl::optional_object< TToken< CGenDescription > >& particle,
      const rstl::optional_object< TToken< CElectricDescription > >& electric,
      const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
      CStateManager& mgr);
  void PlayerResponse(float dt, CStateManager& mgr);
  float UpdateBeamState(float dt, CStateManager& mgr);
  void UpdateEnergyPulse(float dt);
  inline void ResetElectricBeam(); // guess: the game has it in two places
  void SetPlayerSustainedDamage(float duration, const CDamageInfoMP1& damage);
  void SetInitialDamage(float damage); // what the first contact does to the player
  void RenderBeam(const CStateManager& mgr, const CTransform4f& xf, int subdivs, float width,
                  const CColor4f& color, int flags) const;
  void RenderMotionBlur(const CStateManager& mgr) const;

  static const int kMaxPlasmaLights; // what is left of the GameCube game's
  static const float kPositionBias;
  static const float kContactFxDelayTime;
  static const float kEffectTimerDelay;

  inline bool IsFiring() const { return mFiring; }
  inline const CColor4f& GetInnerColor() const { return mInnerColor; }

private:
  rstl::vector< TUniqueId > x598_; // guess: the GameCube game's lights
  int mBeamAttributes;
  float mLifeTime;
  float mPulseSpeed;
  float mShutdownTime;
  float mExpansionSpeed;
  float x5bc_; // the length by 32
  CColor4f mInnerColor;
  CColor4f mOuterColor;
  CColor4f mInnerColorLinear;
  CColor4f mOuterColorLinear;
  CDamageInfoMP1 mSustainedDamage;
  EExpansionState mExpansionState;
  float mInitialDamage;
  float mBeamWidth;
  float mLifeTimer;
  float mExpansionT;
  float mExpansion;
  float mBeamAngle;
  float mEnergyPulseStart;
  float mShutdownTimer;
  float mContactPulseTimer;
  float mEnergyPulseTimer;
  float mPlayerEffectPulseTimer;
  float mPlayerDamageDuration;
  float mPlayerDamageTimer;
  rstl::optional_object< CToken > mTexture;
  rstl::optional_object< CToken > mGlowTexture;
  rstl::single_ptr< CStreamedGeometrySceneNodeProxy, NSceneNodeProxy::graveyard_traits > mGeometry;
  rstl::optional_object< TLockedToken< CGenDescription > > mContactFxDesc;
  rstl::optional_object< TLockedToken< CGenDescription > > mPulseFxDesc;
  rstl::single_ptr< CManagedEmitterEffectModule > mContactEffect;
  CTransform4f mContactXf;
  rstl::single_ptr< CElementGen > mPulseGen;
  rstl::single_ptr< CElementGen >
      x710_; // made from the weapon's description, never moved or drawn here
  rstl::optional_object< TToken< CElectricDescription > > mVisorElectricDesc;
  rstl::optional_object< TToken< CParticleElectric2Description > > mVisorElectric2Desc;
  rstl::optional_object< TToken< CGenDescription > > mVisorParticleDesc;
  CObjectId mElectricSfx;
  SPlayerFrozenStateDataShip1 mFrozenData;
  CObjectId mElectricBeamId;
  TLockedToken< CParticleElectric2Description > mElectricBeamDesc;
  rstl::single_ptr< CParticleElectric2 > mElectricBeam; // instead of the beam that Render draws
  SParticleVarRealHandle mExpansionVariable;
  bool mXRayGhost : 1; // guess
  bool mEnableEnergyPulse : 1;
  bool mFiring : 1;
  bool mDrawOwnerFirst : 1;
  bool mPlayerDamaged : 1;
  bool mHasInitialDamage : 1;
  bool mInitialDamagePending : 1;
  bool mMotionBlurWithBeam : 1;

  friend struct SPlasmaProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPlasmaProjectileMP1Layout {
  CHECK_OFFSETOF(CPlasmaProjectileMP1, x598_, 0x598);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mBeamAttributes, 0x5a8);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mSustainedDamage, 0x600);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mPlayerDamageTimer, 0x664);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mGeometry, 0x690);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mContactEffect, 0x6d0);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mPulseGen, 0x708);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mVisorParticleDesc, 0x740);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mFrozenData, 0x764);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mElectricBeamDesc, 0x7b8);
  CHECK_OFFSETOF(CPlasmaProjectileMP1, mExpansionVariable, 0x7d8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPlasmaProjectileMP1, 0x800);
