#pragma once

#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "types.h"

namespace NActorMP1 {
// The values' names are guesses.
enum EReceiveDecal : uchar { kRD_No, kRD_Yes };
enum EReceiveShadowDecal : uchar { kRSD_No, kRSD_Shadows, kRSD_DynamicShadows };
} // namespace NActorMP1

// An object of a room: scenery that may move, be destroyed or fade.
class CScriptActorMP1 : public CPhysicsActorMP1 {
public:
  CScriptActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model, const CAABox& box,
                  const CMaterialListMP1& material, float mass, float zMomentum, const CHealthInfoMP1& health,
                  const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& params, bool looping,
                  int shaderIdx, float xrayAlpha, bool noThermalHotZ, bool b17, bool b18, bool castsShadow,
                  NActorMP1::EReceiveShadowDecal shadowDecal, NActorMP1::EReceiveDecal decal,
                  bool scaleAdvancementDelta, bool materialFlag54, bool projectilePassthrough, float sortingScale,
                  bool useAnimationAdvancement);
  ~CScriptActorMP1() override = default;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir, const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  EDecalClassification GetDecalClassification() const override;

  void UpdateDecalFlags(bool b, NActorMP1::EReceiveShadowDecal shadowDecal);

  // The next two have no functions in the game; their names are guesses.
  inline void SetSetsTransformDirectly(bool set) { mSetsTransformDirectly = set; }
  inline bool IsPlayerActor() const { return x451_2_; } // Samus in a cinematic; the name is the GameCube game's
  inline void SetIsPlayerActor(bool is) { x451_2_ = is; }
  inline void SetSplineControl(TUniqueId id) { mSplineControl = id; }

private:
  CHealthInfoMP1 mInitialHealth;
  CHealthInfoMP1 mCurrentHealth;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  float mFadeInTime;
  float mFadeOutTime;
  float mXrayAlpha;
  TUniqueId mTriggerId;
  // From here on it is mostly new.
  float mSortingScale; // the sorting bounds are this much of the drawn ones
  float mZMomentum;
  TUniqueId mFade;
  bool mNoThermalHotZ : 1;
  bool x450_1_ : 1; // sets a flag of the model's that nobody knows
  bool mDead : 1;
  bool mAnimating : 1;
  bool mXrayAlphaEnabled : 1;
  bool mProcessModelFlags : 1;
  bool mSetsTransformDirectly : 1; // guess: instead of impulses, when an animation moves it
  bool mScaleAdvancementDelta : 1;
  bool mMaterialFlag54 : 1;
  bool mProjectilePassthrough : 1;
  bool x451_2_ : 1;
  bool mUseAnimationAdvancement : 1;
  bool mFadeWritesZBufferFirst : 1;
  NActorMP1::EReceiveDecal mReceiveDecal;
  TUniqueId mSplineControl; // its spline fades the actor instead of a color modulate

  friend struct SScriptActorMP1Layout;
};
CHECK_SIZEOF(CScriptActorMP1, 0x480);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptActorMP1Layout {
  CHECK_OFFSETOF(CScriptActorMP1, mInitialHealth, 0x3b4);
  CHECK_OFFSETOF(CScriptActorMP1, mCurrentHealth, 0x3c0);
  CHECK_OFFSETOF(CScriptActorMP1, mDamageVulnerability, 0x3cc);
  CHECK_OFFSETOF(CScriptActorMP1, mFadeInTime, 0x434);
  CHECK_OFFSETOF(CScriptActorMP1, mFade, 0x44c);
  CHECK_OFFSETOF(CScriptActorMP1, mSplineControl, 0x454);
};
#pragma clang diagnostic pop
