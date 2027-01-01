#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "types.h"

class CRipperMP1 : public CPatternedMP1 {
public:
  CRipperMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType type,
             const CTransform4f& transform, const CModelDataMP1& modelData,
             const CPatternedInfoMP1& patternedInfo, const CActorParametersMP1& actorParams,
             const CGrappleParametersMP1& grappleParams, const CAABox& platformBounds);
  ~CRipperMP1() override = default;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr,
                                                         const CVector3f& position,
                                                         const CVector3f& direction,
                                                         const CWeaponModeMP1& mode,
                                                         int projectileAtrib) const override;
  void KnockBack(const CVector3f& direction, CStateManager& mgr, const CDamageInfoMP1& damage,
                 float mag, bool direct, bool inDeferred) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool PathOver(CStateManager& mgr, float arg) override;

  void ProcessGrapplePoint(CStateManager& mgr);
  void AddGrapplePoint(CStateManager& mgr);
  void CreatePlatform(CStateManager& mgr);
  void RemoveGrapplePoint(CStateManager& mgr);
  void RemovePlatform(CStateManager& mgr);

private:
  CAABox mPlatformBounds;
  CGrappleParametersMP1 mGrappleParams;
  TUniqueId mGrapplePoint;
  TUniqueId mPlatform;
  bool mMuted : 1;

  friend struct SRipperMP1Layout;
};
CHECK_SIZEOF(CRipperMP1, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SRipperMP1Layout {
  CHECK_OFFSETOF(CRipperMP1, mPlatformBounds, 0x7f0);
  CHECK_OFFSETOF(CRipperMP1, mGrappleParams, 0x808);
  CHECK_OFFSETOF(CRipperMP1, mGrapplePoint, 0x838);
};
#pragma clang diagnostic pop
