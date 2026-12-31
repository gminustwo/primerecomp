#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// A place a creature can aim at.
class CScriptTargetingPointMP1 : public CActorMP1 {
public:
  CScriptTargetingPointMP1(const CEntityInfoMP1& info, const CTransform4f& xf);
  ~CScriptTargetingPointMP1() override = default;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

  bool GetLocked() const;
  bool GetInUse(TUniqueId id) const;
  void SetInUse(bool inUse);

private:
  bool mInUse : 1;
  TUniqueId mOccupant;
  float mTimeRemaining;

  friend struct SScriptTargetingPointMP1Layout;
};
CHECK_SIZEOF(CScriptTargetingPointMP1, 0x200);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptTargetingPointMP1Layout {
  CHECK_OFFSETOF(CScriptTargetingPointMP1, mOccupant, 0x1ec);
  CHECK_OFFSETOF(CScriptTargetingPointMP1, mTimeRemaining, 0x1f0);
};
#pragma clang diagnostic pop
