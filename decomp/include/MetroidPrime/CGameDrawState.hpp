#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "types.h"

class CGameDrawState {
public:
  enum EDrawTarget { kDT_Unknown0 };

  CGameDrawState(EDrawTarget target, const CAABox2i& bounds);

  EDrawTarget GetDrawTarget() const;
  const CAABox2i& GetContextBounds() const;
  void SetContextBounds(const CAABox2i& bounds);
  void SetHardwareMode(NHardwareContext::EMode mode);
  NHardwareContext::EMode GetHardwareMode() const;

private:
  EDrawTarget mDrawTarget;
  NHardwareContext::EMode mHardwareMode; // -1 until it is set
  CAABox2i mContextBounds;
};
CHECK_SIZEOF(CGameDrawState, 0x18);
