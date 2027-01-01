#include "MetroidPrime/Components/CEnumToRealMapGOC.hpp"

#include "MetroidPrime/Components/Payload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnumToRealMap.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

static const NScriptMsg::EScriptEvent skRealOutput = {0x2399032}; // the name is a guess

COMPONENT_CASTS_SOURCE(CEnumToRealMapGOC, 0x69504acb)

CEnumToRealMapGOC::CEnumToRealMapGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CEnumToRealMapGOC::~CEnumToRealMapGOC() {}

COMPONENT_TYPE_SOURCE(CEnumToRealMapGOC, 0x69504acb)

COMPONENT_INTERFACE_SOURCE(CEnumToRealMapGOC, 0x69504acb)

void CEnumToRealMapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x7f0f9fd:
    OnAction_EnumInput(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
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

void CEnumToRealMapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnumToRealMapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CEnumToRealMapGOC::OnAction_EnumInput(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const rstl::ncrc_ptr< SLdrRealActionPayload > output = rstl::make_ncrc_ptr< SLdrRealActionPayload >();
    output->mValue = Properties< SLdrEnumToRealMap >().x30_;
    for (const SLdrEnumToRealMapping& mapping : Properties< SLdrEnumToRealMap >().x8_) {
      if (mapping.x0_ == payload.mValue) {
        output->mValue = mapping.x4_;
      }
    }
    QueueScriptMsgs(skRealOutput, mgr, msg.GetOriginator(), AsPayload(output));
  }
}

COMPONENT_CONSTRUCT(CEnumToRealMapGOC)
COMPONENT_SIZE(CEnumToRealMapGOC)
