#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Passes what it is told on to some of those it is connected with, by chance.
class CScriptRandomRelayMP1 : public CEntityMP1 {
public:
  CScriptRandomRelayMP1(const CEntityInfoMP1& info, int sendSetSize, int sendSetVariance,
                        bool percentSize);
  ~CScriptRandomRelayMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void SendLocalScriptMsgs(EScriptObjectState state, CStateManager& mgr);

private:
  int mSendSetSize;
  int mSendSetVariance;
  bool mPercentSize;
};
CHECK_SIZEOF(CScriptRandomRelayMP1, 0x28);
