#include "MetroidPrime/Components/CMIDIResponderPatternMatcherGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPatternMatcherGOC.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Matcher = {0x694da5d6};
static const EComponentInterfaceType skPatternMatcherInterface = EComponentInterfaceType(0xdf279c9b);

COMPONENT_CASTS_SOURCE(CMIDIResponderPatternMatcherGOC, 0x11f81321)

CMIDIResponderPatternMatcherGOC::CMIDIResponderPatternMatcherGOC(SGOComponentInfo& info)
: IMIDIResponderGOC(info) {}

COMPONENT_TYPE_SOURCE(CMIDIResponderPatternMatcherGOC, 0x11f81321)

void CMIDIResponderPatternMatcherGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  }
}

void CMIDIResponderPatternMatcherGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDIResponderPatternMatcherGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CMIDIResponderPatternMatcherGOC::~CMIDIResponderPatternMatcherGOC() {}

void CMIDIResponderPatternMatcherGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Matcher, skPatternMatcherInterface, mMatchers);
}

void CMIDIResponderPatternMatcherGOC::ProcessChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (IsReallyActive()) {
    SendChannelEventToLinkedGOCs(mgr, id, event);
  }
}

void CMIDIResponderPatternMatcherGOC::SendChannelEventToLinkedGOCs(CStateManager& mgr, TUniqueId id,
                                                                   const CMIDIEvent& event) const {
  for (const TUniqueId matcherId : mMatchers) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(matcherId)) {
      if (CPatternMatcherGOC* matcher = CPatternMatcherGOC::CastToPtr(*component)) {
        matcher->AcceptMIDIEvent(mgr, event, id);
      }
    }
  }
}

void CMIDIResponderPatternMatcherGOC::ProcessSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (IsReallyActive()) {
    SendSystemEventToLinkedGOCs(mgr, id, event);
  }
}

void CMIDIResponderPatternMatcherGOC::SendSystemEventToLinkedGOCs(CStateManager& mgr, TUniqueId id,
                                                                  const CMIDIEvent& event) const {
  for (const TUniqueId matcherId : mMatchers) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(matcherId)) {
      if (CPatternMatcherGOC* matcher = CPatternMatcherGOC::CastToPtr(*component)) {
        matcher->AcceptMIDIEvent(mgr, event, id);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CMIDIResponderPatternMatcherGOC)
COMPONENT_SIZE(CMIDIResponderPatternMatcherGOC)
