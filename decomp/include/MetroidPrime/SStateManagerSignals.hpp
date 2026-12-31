#pragma once

#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CEntityGOC;
class CGameInstanceState;
class CStateManager;
namespace NUIRelayGOC {
struct SUIProxyEventData;
} // namespace NUIRelayGOC

// What the state manager tells whoever asked for it. The names of the fields are guesses.
struct SStateManagerSignals {
  SStateManagerSignals();
  ~SStateManagerSignals();

  TSignalR< void, CStateManager& > mInitialized;
  TSignalR< void, CStateManager&, const float > mBeginFrame;
  TSignalR< void, CStateManager&, const float > mAfterTimeDilation;
  TSignalR< void, CStateManager&, CGameInstanceState& > mEndFrame;
  TSignalR< void, CStateManager&, const float > mFrameEnded;
  TSignalR< void, CStateManager&, const float > mDisplayUpdated;
  TSignalR< void, CStateManager&, CEntityGOC& > mObjectCreated;
  TSignalR< void, CStateManager&, CEntityGOC& > mObjectDeleted;
  TSignalR< void, CStateManager&, CEntityGOC& > mObjectActivationChanged;
  TSignalR< void, CStateManager& > x168_; // what it gives besides the manager isn't known
  TSignalR< void, CStateManager&, const NUIRelayGOC::SUIProxyEventData& > mUIProxyEvent;
  TSignalR< void, CStateManager&, const NGameFlow::EGameFlowEvents > mGameFlowEvent;
  TSignalR< void, CStateManager&, const NGameFlow::EGameFlowMessages > mGameFlowMessage;
};
CHECK_OFFSETOF(SStateManagerSignals, mObjectCreated, 0xf0);
CHECK_OFFSETOF(SStateManagerSignals, mUIProxyEvent, 0x190);
CHECK_OFFSETOF(SStateManagerSignals, mGameFlowEvent, 0x1b8);
CHECK_SIZEOF(SStateManagerSignals, 0x208);
