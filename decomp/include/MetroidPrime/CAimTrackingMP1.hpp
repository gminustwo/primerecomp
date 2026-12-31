#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "types.h"

class CAnimDataMP1;
class CSpacePirateHeadAim;
class CStateManager;
class CStringHashedCase;

// Turns a space pirate's head toward what it looks at.
class CAimTrackingMP1 {
public:
  CAimTrackingMP1();
  ~CAimTrackingMP1();

  bool Init(CAnimDataMP1& anim, const CStringHashedCase& name);
  void SetActive(bool active);
  void SetTarget(TUniqueId target);
  void Update(float dt);
  void PreRender(const CStateManager& mgr, CAnimDataMP1& anim, bool canTrack);

private:
  rstl::intrusive_ptr< CSpacePirateHeadAim > mAim;
  TUniqueId mTarget;
  float mTime; // since the last PreRender, in frames; the name is a guess
  bool mActive : 1;
};
CHECK_SIZEOF(CAimTrackingMP1, 0x18);
