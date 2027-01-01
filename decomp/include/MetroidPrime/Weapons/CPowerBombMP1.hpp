#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameArea;
class CObjectId;

class CPowerBombMP1 : public CWeaponMP1 {
public:
  // `texture` is what the flash over the screen looks like.
  CPowerBombMP1(CStateManager& mgr, const CEntityInfoMP1& info, TToken< CGenDescription > particle,
                const CColor4f& color, const CObjectId& texture, CGameArea& area, TUniqueId owner,
                const CTransform4f& xf, const CDamageInfoMP1& damage, TUniqueId explosion);
  ~CPowerBombMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  void ApplyDynamicDamage(const CVector3f& pos, CStateManager& mgr);
  void UpdateDynamicResolutionScaling(CStateManager& mgr);
  void UpdateBakedLightingColorModulation(CStateManager& mgr);
  void RS14_UpdateAudioHandle(CStateManager& mgr, float dt);
  bool IsEnding() const;
  inline TUniqueId GetExplosionId() const { return mExplosion; }

private:
  // The names from mCanStartFilter to mParticle and mRadius are the GameCube game's, the others are guesses.
  bool mCanStartFilter : 1;
  bool mFilterEnabled : 1;
  bool mLowerResolution : 1;
  bool mResolutionLowered : 1;
  bool mLightingModulated : 1;
  bool mNoDamage : 1;
  float mCurTime;
  float mCurRadius;
  float mRadiusIncrement;
  rstl::single_ptr< CElementGen > mParticle;
  TUniqueId mExplosion; // guess: a platform takes it along like the bomb
  float mRadius;
  CColor4f mFadeColor;
  rstl::optional_object< CToken > mFadeTexture;
  rstl::single_ptr< SPerformanceHint > mResolutionHint;
  CAudioHandle mSfx;

  static inline void CheckOffsets();
};
CHECK_SIZEOF(CPowerBombMP1, 0x3c0);

inline void CPowerBombMP1::CheckOffsets() {
  CHECK_OFFSETOF(CPowerBombMP1, mCurTime, 0x34c);
  CHECK_OFFSETOF(CPowerBombMP1, mParticle, 0x358);
  CHECK_OFFSETOF(CPowerBombMP1, mFadeColor, 0x368);
  CHECK_OFFSETOF(CPowerBombMP1, mFadeTexture, 0x378);
  CHECK_OFFSETOF(CPowerBombMP1, mResolutionHint, 0x390);
  CHECK_OFFSETOF(CPowerBombMP1, mSfx, 0x398);
}
