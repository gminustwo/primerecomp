#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAtomicBetaMP1 : public CPatternedMP1 {
public:
  CAtomicBetaMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                 const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo,
                 CObjectId electricId, CObjectId weaponId, const CDamageInfoMP1& dInfo,
                 CObjectId particleId, float beamFadeSpeed, float beamRadius,
                 float beamDamageInterval, float moveSpeed,
                 const CDamageVulnerabilityMP1& frozenDVuln, float minSpeed, float maxSpeed,
                 float speedStep, CObjectId sfxId1, CObjectId sfxId2, CObjectId sfxId3);
  ~CAtomicBetaMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& wMode,
                                                         int p5) const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;

  void CreateBeams(CStateManager& mgr);
  void SetBeamState(CStateManager& mgr, bool fire);
  void StopLoopedSound(CAudioHandle& handle) const;
  void DestroyBeams(CStateManager& mgr);
  void PlayLoopedSound(CAudioHandle& handle, CObjectId sfxId, const CTransform4f& pos,
                       uchar vol) const;
  void SetCoreEffectScaleFactor(float scale);
  static bool IsCharging(CStateManager& mgr);

private:
  rstl::reserved_vector< TUniqueId, 3 > mProjectileIds;
  bool mBeamFired;
  float mMinSpeed;
  float mMaxSpeed;
  float mSpeedStep;
  float mCurrentSpeed;
  CDamageVulnerabilityMP1 mFrozenDamage;
  float mMoveSpeed;
  CVector3f mDirection;
  TToken< CElectricDescription > mElectricWeapon;
  TToken< CParticleElectric2Description > mElectric2Weapon; // one of the two
  TToken< CWeaponDescription > mWeaponDesc;
  CDamageInfoMP1 mProjectileDamage;
  CObjectId mBeamParticle;
  float mBeamFadeSpeed;
  float mBeamRadius;
  float mBeamDamageInterval;
  float x63c_;
  float x640_;
  CObjectId mSfxId1;
  CObjectId mSfxId2;
  CObjectId mSfxId3;
  CAudioHandle mSfxHandle1;
  CAudioHandle mSfxHandle2;
  CAudioHandle mSfxHandle3;

  friend struct SAtomicBetaMP1Layout;
};
CHECK_SIZEOF(CAtomicBetaMP1, 0x980);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SAtomicBetaMP1Layout {
  CHECK_OFFSETOF(CAtomicBetaMP1, mFrozenDamage, 0x814);
  CHECK_OFFSETOF(CAtomicBetaMP1, mElectricWeapon, 0x890);
  CHECK_OFFSETOF(CAtomicBetaMP1, mBeamParticle, 0x8f0);
  CHECK_OFFSETOF(CAtomicBetaMP1, mSfxHandle1, 0x944);
};
#pragma clang diagnostic pop
