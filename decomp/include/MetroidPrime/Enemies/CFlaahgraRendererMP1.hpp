#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CActorMP1.hpp"

// In the GameCube game it drew Flaahgra a second time; here it does nothing any more.
class CFlaahgraRendererMP1 : public CActorMP1 {
public:
  CFlaahgraRendererMP1(const CEntityInfoMP1& info, TUniqueId owner, const CTransform4f& xf);
  ~CFlaahgraRendererMP1() override = default;

  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

private:
  TUniqueId mFlaahgraId;
};
CHECK_SIZEOF(CFlaahgraRendererMP1, 0x200);
