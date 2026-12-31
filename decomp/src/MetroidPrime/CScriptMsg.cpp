#include "MetroidPrime/CScriptMsg.hpp"

#include "MetroidPrime/InvalidIds.hpp"

CScriptMsg::CScriptMsg(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
                       const NScriptMsg::SOriginator& originator,
                       const rstl::rc_ptr< const SLdrActionPayload >& payload, NScriptMsg::EScriptEvent event)
: mSender(sender), mTarget(target), mOriginator(originator), mAction(action), mEvent(event), mPayload(payload) {}

CScriptMsg::~CScriptMsg() {}

CScriptMsg CScriptMsg::Invalid() {
  return CScriptMsg(NScriptMsg::EScriptAction{0}, kInvalidUniqueId, kInvalidUniqueId,
                    NScriptMsg::SOriginator(kInvalidUniqueId), rstl::rc_ptr< const SLdrActionPayload >(),
                    NScriptMsg::EScriptEvent{0});
}

CScriptMsg CScriptMsg::Create(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
                              const rstl::rc_ptr< const SLdrActionPayload >& payload,
                              NScriptMsg::EScriptEvent event) {
  return CScriptMsg(action, sender, target, NScriptMsg::SOriginator(sender), payload, event);
}

CScriptMsg CScriptMsg::CreateWithOriginator(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId target,
                                            const NScriptMsg::SOriginator& originator,
                                            const rstl::rc_ptr< const SLdrActionPayload >& payload,
                                            NScriptMsg::EScriptEvent event) {
  return CScriptMsg(action, sender, target, originator, payload, event);
}
