#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What the grapple beam can hold on to.
class CScriptGrapplePointMP1 : public CActorMP1 {
public:
  CScriptGrapplePointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                         const CGrappleParametersMP1& params);
  ~CScriptGrapplePointMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  float GetScanObjectIndicatorOffset(const CStateManager& mgr) const override;

  inline const CGrappleParametersMP1& GetGrappleParameters() const { return mParameters; }

private:
  CAABox mTouchBounds;
  CGrappleParametersMP1 mParameters;

  friend struct SScriptGrapplePointMP1Layout;
};
CHECK_SIZEOF(CScriptGrapplePointMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptGrapplePointMP1Layout {
  CHECK_OFFSETOF(CScriptGrapplePointMP1, mTouchBounds, 0x1e8);
  CHECK_OFFSETOF(CScriptGrapplePointMP1, mParameters, 0x200);
};
#pragma clang diagnostic pop
