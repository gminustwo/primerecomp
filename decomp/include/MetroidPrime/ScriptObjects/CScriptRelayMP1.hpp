#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Passes what it is told on, in the same frame: the game keeps those that have something to send in
// a list, by the ids of the next.
class CScriptRelayMP1 : public CEntityMP1 {
public:
  CScriptRelayMP1(const CEntityInfoMP1& info);
  ~CScriptRelayMP1() override = default;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void RemoveFromPendingList(CStateManager& mgr);

private:
  TUniqueId mNextRelay;
  int mSendCount;
};
CHECK_SIZEOF(CScriptRelayMP1, 0x28);
