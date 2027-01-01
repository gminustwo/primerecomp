#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameArea;
class CGenDescription;

// A cloud or fire that hurts whoever stands in it. Prime 1's CFire, whose names these are.
class CDamageEffectMP1 : public CActorMP1 {
public:
  CDamageEffectMP1(CStateManager& mgr, const TToken< CGenDescription >& effect, const CMayaSpline& spline,
                   CGameArea& area, const CEntityInfoMP1& info, TUniqueId owner, const CTransform4f& xf,
                   const CDamageInfoMP1& damage, const CAABox& box, float timeScale, const CVector3f& scale,
                   bool visorSteam, float visorAlpha, CObjectId visorEffect, float visorFadeIn, float visorFadeOut,
                   bool inCombat, bool inThermal, bool inXRay);
  ~CDamageEffectMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

private:
  NEffectUtils::SExternalDataHelper mExternalData;
  rstl::single_ptr< CElementGen > mGen;
  CMayaSpline mSpline; // how much it hurts, over time
  TUniqueId mCreator;  // it doesn't hurt this one
  CDamageInfoMP1 mDamage;
  CDamageInfoMP1 mFrameDamage;
  rstl::optional_object< CAABox > mTouchBounds;
  float mTimeScale;
  bool mInCombat : 1;
  bool mInThermal : 1;
  bool mInXRay : 1;
  bool mInAllVisors : 1;
  bool x2e4_4_ : 1;
  bool mVisorSteam : 1;
  float mVisorAlpha;
  CObjectId mVisorEffect;
  float mVisorFadeIn; // the names of these two are guesses
  float mVisorFadeOut;
  float mTime;
  float mSplineTime;
  rstl::optional_object< TToken< CGenDescription > > mVisorEffectDesc;

  friend struct SDamageEffectMP1Layout;
};
CHECK_SIZEOF(CDamageEffectMP1, 0x340);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SDamageEffectMP1Layout {
  CHECK_OFFSETOF(CDamageEffectMP1, mGen, 0x220);
  CHECK_OFFSETOF(CDamageEffectMP1, mSpline, 0x228);
  CHECK_OFFSETOF(CDamageEffectMP1, mCreator, 0x260);
  CHECK_OFFSETOF(CDamageEffectMP1, mFrameDamage, 0x294);
  CHECK_OFFSETOF(CDamageEffectMP1, mTouchBounds, 0x2c4);
  CHECK_OFFSETOF(CDamageEffectMP1, mVisorEffect, 0x2ec);
  CHECK_OFFSETOF(CDamageEffectMP1, mSplineTime, 0x308);
  CHECK_OFFSETOF(CDamageEffectMP1, mVisorEffectDesc, 0x30c);
};
#pragma clang diagnostic pop
