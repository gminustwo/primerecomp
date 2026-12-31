#include "MetroidPrime/ScriptObjects/CScriptMemoryRelayMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CScriptMailboxMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"

// What Remastered's scripts call kSS_Active of a memory relay.
static const NScriptMsg::EScriptEvent skActivated = {0xe425a59e};

CScriptMemoryRelayMP1::CScriptMemoryRelayMP1(const CEntityInfoMP1& info, bool sendOnce,
                                             bool skipSendActive, bool ignoreMessages)
: CEntityMP1(info)
, mSendOnce(sendOnce)
, mSkipSendActive(skipSendActive)
, mIgnoreMessages(ignoreMessages) {}

void CScriptMemoryRelayMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                            CStateManager& mgr) {
  if (mIgnoreMessages) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Activate: {
    const SConnectionList& connections = GetOwnerGOC()->GetConnections();
    for (auto it = connections.begin(); it != connections.end(); ++it) {
      if (it->mEvent == skActivated) {
        const SMemoryRelayMailMessageMP1 message(GetOwnerGOC()->GetInstanceData().mEditorId,
                                                 it->GetTarget().mEditorId, CObjectId::Invalid(),
                                                 it->mAction, mSendOnce, kSM_None);
        logic.ScriptMailbox()->AddMemoryRelayMessage(message);
      }
    }
    if (!mSkipSendActive) {
      SendScriptMsgs(kSS_Active, mgr, kSM_None);
    }
    break;
  }
  case kSM_Deactivate:
    logic.ScriptMailbox()->RemoveMemoryRelayMessage(GetOwnerGOC()->GetInstanceData().mEditorId);
    break;
  default:
    CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
    break;
  }
}
