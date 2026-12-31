#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Remembers that it was activated: its messages wait in the world's mailbox for their areas.
class CScriptMemoryRelayMP1 : public CEntityMP1 {
public:
  CScriptMemoryRelayMP1(const CEntityInfoMP1& info, bool sendOnce, bool skipSendActive,
                        bool ignoreMessages);
  ~CScriptMemoryRelayMP1() override = default;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  bool mSendOnce : 1; // the GameCube game had "active by default" here
  bool mSkipSendActive : 1;
  bool mIgnoreMessages : 1;
};
CHECK_SIZEOF(CScriptMemoryRelayMP1, 0x20);
