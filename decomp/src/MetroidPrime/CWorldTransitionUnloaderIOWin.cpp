#include "MetroidPrime/CWorldTransitionUnloaderIOWin.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"

CWorldTransitionUnloaderIOWin::CWorldTransitionUnloaderIOWin(const TStateManagers& mgrs)
: CIOWin(rstl::string_l("CWorldTransitionUnloaderIOWin")), mUnloader(mgrs) {}

CWorldTransitionUnloaderIOWin::~CWorldTransitionUnloaderIOWin() {
  while (!mUnloader.IsDone()) {
    mUnloader.TickShutdown(0.1f);
  }
}

CIOWin::EMessageResult CWorldTransitionUnloaderIOWin::OnMessage(const CArchitectureMessage& message,
                                                                CArchitectureQueue& queue, CIOWinUtils& utils) {
  const EMessageResult result = CIOWin::OnMessage(message, queue, utils);
  switch (message.GetType()) {
  case kAM_TimerTick:
    mUnloader.TickShutdown(NArchMsg::GetParm_TimerTick(message).mDeltaTime);
    return mUnloader.IsDone() ? kMR_RemoveIOWin : kMR_Normal;
  case kAM_PrepareForShutdown:
    return kMR_Normal;
  default:
    return result;
  }
}
