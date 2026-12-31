#include "MetroidPrime/ScriptObjects/CScriptSwitchMP1.hpp"

CScriptSwitchMP1::CScriptSwitchMP1(const CEntityInfoMP1& info, bool opened, bool closeOnOpened)
: CEntityMP1(info), mOpened(opened), mCloseOnOpened(closeOnOpened) {}

void CScriptSwitchMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                       CStateManager& mgr) {
  if (GetActive()) {
    switch (msg) {
    case kSM_Open:
      mOpened = true;
      break;
    case kSM_Close:
      mOpened = false;
      break;
    case kSM_SetToZero:
      if (mOpened) {
        SendScriptMsgs(kSS_Open, mgr, kSM_None);
        if (mCloseOnOpened) {
          mOpened = false;
        }
      } else {
        SendScriptMsgs(kSS_Closed, mgr, kSM_None);
      }
      break;
    default:
      break;
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}
