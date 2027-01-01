#pragma once

#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "types.h"

// A small creature that only plays animations: one until the player comes near, another then.
class CScriptAmbientAIMP1 : public CPhysicsActorMP1 {
public:
  CScriptAmbientAIMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model, const CAABox& box,
                      const CMaterialListMP1& materials, float mass, const CHealthInfoMP1& health,
                      const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& actor, float alertRange,
                      float impactRange, int alertAnim, int impactAnim);

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

private:
  enum EAnimationState { kAS_Ready, kAS_Alert, kAS_Impact };

  void RandomizePlayback(CStateManager& mgr);
  void SendDeadScriptMsgs(CStateManager& mgr);
  bool CanActivateDeathEffects(const CStateManager& mgr) const;

  CHealthInfoMP1 mInitialHealth;
  CHealthInfoMP1 mHealth;
  CDamageVulnerabilityMP1 mVulnerability;
  EAnimationState mAnimState;
  float mAlertRange;
  float mImpactRange;
  int mCurrentAnim;
  int mAlertAnim;
  int mImpactAnim;
  bool mDead : 1;
  bool mAnimating : 1;

  friend struct SScriptAmbientAIMP1Layout;
};
struct SScriptAmbientAIMP1Layout {
  CHECK_OFFSETOF(CScriptAmbientAIMP1, mInitialHealth, 0x3b4);
  CHECK_OFFSETOF(CScriptAmbientAIMP1, mVulnerability, 0x3cc);
  CHECK_OFFSETOF(CScriptAmbientAIMP1, mImpactAnim, 0x448);
};
CHECK_SIZEOF(CScriptAmbientAIMP1, 0x480);
