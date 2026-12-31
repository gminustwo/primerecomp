#pragma once
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "types.h"

class CScriptDamageableTriggerMP1 final : public CActorMP1 {
public:
  enum ECanOrbit {
    kCO_NoOrbit,
    kCO_Orbit,
  };

  CScriptDamageableTriggerMP1(const CEntityInfoMP1& info, const CVector3f& position,
                              const CVector3f& extent, const CHealthInfoMP1& hInfo,
                              const CDamageVulnerabilityMP1& dVuln, uint faceFlag,
                              ECanOrbit canOrbit,
                              const CVisorParametersMP1& vParams, bool b);
  ~CScriptDamageableTriggerMP1() override = default;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& p1, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b,
                         const CDamageInfoMP1& info, float damage, bool c, const CVector3f& d,
                         const CVector3f& e) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& weapon,
                                                         int p5) const override;

  void SetLinkedObjectAlpha(float alpha, CStateManager& mgr);
  float GetPuddleAlphaScale() const; // the GameCube game drew a liquid; Remastered only fades its model

private:
  CFrustumPlanes mFrustum;
  CAABox mBounds;
  CHealthInfoMP1 mOrigHInfo;
  CHealthInfoMP1 mHInfo;
  CDamageVulnerabilityMP1 mDVuln;
  uint mFaceFlag;
  float mAlpha;
  CTransform4f mFaceDir;
  CTransform4f mFaceDirInv;
  CVector3f mFaceTranslate;
  float mAlphaTimer;
  bool mNotOccluded : 1;
  bool mAlphaOut : 1;
  bool mOutOfFrustum : 1;
  bool mInvulnerable : 1;
  bool mCanOrbit : 1;
  bool x3c4_5_ : 1; // what shots that hurt it do
  const CFrustumPlanes& GetFrustumPlanes() const { return mFrustum; }

  friend struct SScriptDamageableTriggerMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptDamageableTriggerMP1Layout {
  CHECK_OFFSETOF(CScriptDamageableTriggerMP1, mFrustum, 0x1e8);
  CHECK_OFFSETOF(CScriptDamageableTriggerMP1, mOrigHInfo, 0x2cc);
  CHECK_OFFSETOF(CScriptDamageableTriggerMP1, mDVuln, 0x2e4);
  CHECK_OFFSETOF(CScriptDamageableTriggerMP1, mFaceDir, 0x354);
  CHECK_OFFSETOF(CScriptDamageableTriggerMP1, mAlphaTimer, 0x3c0);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptDamageableTriggerMP1, 0x400);
