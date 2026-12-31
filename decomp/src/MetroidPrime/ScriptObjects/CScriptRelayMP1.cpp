#include "MetroidPrime/ScriptObjects/CScriptRelayMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"

CScriptRelayMP1::CScriptRelayMP1(const CEntityInfoMP1& info)
: CEntityMP1(info), mNextRelay(kInvalidUniqueId), mSendCount(0) {}

void CScriptRelayMP1::RemoveFromPendingList(CStateManager& mgr) {
  TUniqueId* id = GameLogicMP1(mgr).GetLastRelayIdPtr();
  while (*id != kInvalidUniqueId) {
    if (*id == GetUniqueId()) {
      *id = mNextRelay;
      return;
    }
    CScriptRelayMP1* relay = static_cast< CScriptRelayMP1* >(GameLogicMP1(mgr).ObjectById(*id));
    if (relay == nullptr) {
      return;
    }
    id = &relay->mNextRelay;
  }
}

void CScriptRelayMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                      CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_SetToZero: {
    if (!GetActive()) {
      return;
    }
    ++mSendCount;
    TUniqueId id = GameLogicMP1(mgr).GetLastRelayId();
    while (id != GetUniqueId() && id != kInvalidUniqueId) {
      const CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(id);
      if (entity == nullptr) {
        id = kInvalidUniqueId;
        break;
      }
      id = static_cast< const CScriptRelayMP1* >(entity)->mNextRelay;
    }
    if (id == kInvalidUniqueId) {
      mNextRelay = GameLogicMP1(mgr).GetLastRelayId();
      GameLogicMP1(mgr).SetLastRelayId(GetUniqueId());
    }
    break;
  }
  case kSM_Deleted:
    RemoveFromPendingList(mgr);
    break;
  default:
    break;
  }
}

void CScriptRelayMP1::Think(float dt, CStateManager& mgr) {
  if (mSendCount != 0) {
    do {
      --mSendCount;
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    } while (mSendCount != 0);
    RemoveFromPendingList(mgr);
  }
}
