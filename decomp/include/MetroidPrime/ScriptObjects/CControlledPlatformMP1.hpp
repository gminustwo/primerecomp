#pragma once

#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "types.h"

// A platform that a creature moves (the GameCube game's CRipperControlledPlatform).
class CControlledPlatformMP1 : public CScriptPlatformMP1 {
public:
  CControlledPlatformMP1(const CEntityInfoMP1& info, TUniqueId owner, const CTransform4f& xf, const CAABox& box,
                         const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& collision);
  ~CControlledPlatformMP1() override = default;

  void* TypesMatch(int type) const override;
  CQuaternion MovePlatform(float dt, CStateManager& mgr, CVector3f& moved) override;

private:
  TUniqueId mOwnerId; // the creature

  friend struct SControlledPlatformMP1Layout;
};
CHECK_SIZEOF(CControlledPlatformMP1, 0x500);

struct SControlledPlatformMP1Layout {
  CHECK_OFFSETOF(CControlledPlatformMP1, mOwnerId, 0x4ec);
};
