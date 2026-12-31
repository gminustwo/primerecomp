#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CEntityGOC;
class CFSMControllerGOC;
class CStateManager;
struct SFSMStateConnection;

// Another state machine for all sub flows of a name. The names of the members are guesses.
class CFSMHotSwapInfo {
public:
  // The game inlines it.
  inline CFSMHotSwapInfo(const rstl::string& subFlow, const CObjectId& machine, const CObjectId& area,
                         const SFSMStateConnection* states = nullptr, uint numStates = 0)
  : mMachine('FSMC', machine, area, nullptr)
  , mSubFlow(subFlow)
  , mSwapped(false)
  , mStates(states)
  , mNumStates(numStates) {}

  void LockFSMTokens();
  bool AreFSMTokensLoaded() const;
  // These say whether it has been done; without Force it is done once.
  bool HotSwapSubflow(CStateManager& mgr, CFSMControllerGOC& controller);
  bool ForceHotSwapSubflow(CStateManager& mgr, CFSMControllerGOC& controller);
  bool ForceHotSwapSubflow(CStateManager& mgr, CEntityGOC& entity);
  inline void SetSubFlow(const rstl::string& subFlow) { mSubFlow = subFlow; }

private:
  CObjectTag mMachine;
  rstl::string mSubFlow;
  rstl::optional_object< CToken > mToken;
  bool mSwapped;
  const SFSMStateConnection* mStates; // connected to the new machine, too
  uint mNumStates;

  friend struct SFSMHotSwapInfoLayout;
};
CHECK_SIZEOF(CFSMHotSwapInfo, 0x70);

struct SFSMHotSwapInfoLayout {
  CHECK_OFFSETOF(CFSMHotSwapInfo, mSubFlow, 0x30);
  CHECK_OFFSETOF(CFSMHotSwapInfo, mToken, 0x48);
  CHECK_OFFSETOF(CFSMHotSwapInfo, mSwapped, 0x5c);
  CHECK_OFFSETOF(CFSMHotSwapInfo, mStates, 0x60);
};
