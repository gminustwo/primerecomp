#include "MetroidPrime/CGameDrawState.hpp"

CGameDrawState::CGameDrawState(EDrawTarget target, const CAABox2i& bounds)
: mDrawTarget(target), mHardwareMode(NHardwareContext::EMode(-1)), mContextBounds(bounds) {}

CGameDrawState::EDrawTarget CGameDrawState::GetDrawTarget() const { return mDrawTarget; }

const CAABox2i& CGameDrawState::GetContextBounds() const { return mContextBounds; }

void CGameDrawState::SetContextBounds(const CAABox2i& bounds) { mContextBounds = bounds; }

void CGameDrawState::SetHardwareMode(NHardwareContext::EMode mode) { mHardwareMode = mode; }

NHardwareContext::EMode CGameDrawState::GetHardwareMode() const { return mHardwareMode; }
