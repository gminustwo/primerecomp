#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimDataMP1;
class CEntityMP1;
class CStateManager;

// The arm cannon's or the left arm's animation for a fidget. The GameCube game loaded it when it was needed.
class CGSFidgetMP1 {
public:
  CGSFidgetMP1();
  bool Update(CAnimDataMP1& anim, float dt, CStateManager& mgr);
  int SetAnim(CAnimDataMP1& anim, int type, int gunId, int animSet, CStateManager& mgr, CEntityMP1& entity);
  void UnLoadAnim();
  void LoadAnimAsync(CAnimDataMP1& anim, int type, int gunId, int animSet, CStateManager& mgr);
  bool IsAnimLoaded() const;

private:
  rstl::vector< CToken > mAnims;
  int mType;
  int mGunId;
  int mAnimSet;
};
CHECK_SIZEOF(CGSFidgetMP1, 0x20);
