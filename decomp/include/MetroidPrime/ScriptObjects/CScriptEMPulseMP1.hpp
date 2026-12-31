#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// A growing ball that disturbs the visor of whoever it reaches.
class CScriptEMPulseMP1 : public CActorMP1 {
public:
  CScriptEMPulseMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                    float initialRadius, float finalRadius, float duration, float interferenceDur,
                    float interferenceDurCenter, float interferenceMag, float interferenceMagCenter,
                    const CObjectId& particle);
  ~CScriptEMPulseMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

private:
  CAABox CalculateBoundingBox() const;

  NEffectUtils::SExternalDataHelper mExternalData;
  float mDuration;
  float mFinalRadius;
  float mCurrentRadius;
  float mInitialRadius;
  float mInterferenceDur;
  float mInterferenceDurCenter; // the names of this and the next but one are guesses
  float mInterferenceMag;
  float mInterferenceMagCenter;
  TLockedToken< CGenDescription > mParticleDesc;
  rstl::single_ptr< CElementGen > mParticle;
};
CHECK_SIZEOF(CScriptEMPulseMP1, 0x280);
