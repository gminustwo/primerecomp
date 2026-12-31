#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

class CScannableParametersMP1;

// Something to scan where there is nothing to see.
class CScriptPointOfInterestMP1 : public CActorMP1 {
public:
  CScriptPointOfInterestMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                            const CScannableParametersMP1& scannable, float pointSize);
  ~CScriptPointOfInterestMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

private:
  float mPointSize;

  friend struct SScriptPointOfInterestMP1Layout;
};
CHECK_SIZEOF(CScriptPointOfInterestMP1, 0x200);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptPointOfInterestMP1Layout {
  CHECK_OFFSETOF(CScriptPointOfInterestMP1, mPointSize, 0x1e8);
};
#pragma clang diagnostic pop
