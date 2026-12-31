#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "types.h"

// Keeps wasps, parasites and the like away from a place.
class CRepulsorMP1 : public CActorMP1 {
public:
  CRepulsorMP1(const CEntityInfoMP1& info, const CVector3f& position, float radius);

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  inline float GetAffectRadius() const { return mAffectRadius; }

private:
  float mAffectRadius;
};
CHECK_SIZEOF(CRepulsorMP1, 0x200);
