#include "MetroidPrime/Components/CRelayChoreographyGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/Payload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographyColorEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographyColorPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Action = {0x12fed81d};
static const NScriptMsg::EScriptEvent skSE_Color = {0x4b5bbfe9};
static const ETypedefInterfaceType skColorCriteria = ETypedefInterfaceType(0x8419534c);

COMPONENT_CASTS_SOURCE(CRelayChoreographyGOC, 0xd7c7e6f9)

CRelayChoreographyGOC::CRelayChoreographyGOC(SGOComponentInfo& info)
: IChoreographyResponderGOC(info) {}

COMPONENT_TYPE_SOURCE(CRelayChoreographyGOC, 0xd7c7e6f9)

void CRelayChoreographyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9fec6bbd:
    OnAction_Action(mgr, msg);
    break;
  case 0xbb39ab62:
    OnAction_ActionByColor(mgr, msg, PayloadOf< SLdrChoreographyColorPayload >(msg));
    break;
  }
}

void CRelayChoreographyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayChoreographyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayChoreographyGOC::~CRelayChoreographyGOC() {}

void CRelayChoreographyGOC::OnAction_ActionByColor(CStateManager& mgr, const CScriptMsg& msg,
                                                   const SLdrChoreographyColorPayload& payload) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Action, mgr);
    ProcessConnectionRange(mgr, NChoreography::EColor(payload.mChoreographyColor), msg.GetOriginator(),
                           GetConnectionRange(msg.GetEvent(), skColorCriteria));
  }
}

void CRelayChoreographyGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Action, mgr);
  }
}

void CRelayChoreographyGOC::ProcessConnectionRange(CStateManager& mgr, NChoreography::EColor color,
                                                   const NScriptMsg::SOriginator& originator,
                                                   const SConnectionRange& connections) {
  for (const SConnection& connection : connections) {
    const SLdrChoreographyColorEventCriteria* const criteria =
        static_cast< const SLdrChoreographyColorEventCriteria* >(connection.mCriteria.get());
    if (criteria != nullptr && NChoreography::EColor(criteria->mChoreographyColor) == color) {
      QueueScriptMessagesForConnection(mgr, connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CRelayChoreographyGOC::Action(CStateManager& mgr, NChoreography::EColor color) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Action, mgr);
    ProcessConnectionRange(mgr, color, NScriptMsg::SOriginator(GetUniqueId()),
                           GetConnectionRange(skSE_Color, skColorCriteria));
  }
}

COMPONENT_CONSTRUCT(CRelayChoreographyGOC)
COMPONENT_SIZE(CRelayChoreographyGOC)
