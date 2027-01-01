#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Tells others whether it is open or closed when it is asked.
class CScriptSwitchMP1 : public CEntityMP1 {
public:
  CScriptSwitchMP1(const CEntityInfoMP1& info, bool opened, bool closeOnOpened);
  ~CScriptSwitchMP1() override = default;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  bool mOpened;
  bool mCloseOnOpened;
};
CHECK_SIZEOF(CScriptSwitchMP1, 0x20);
