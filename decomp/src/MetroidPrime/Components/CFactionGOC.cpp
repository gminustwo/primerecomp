#include "MetroidPrime/Components/CFactionGOC.hpp"

#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NScriptData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFaction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionResponsePayload.hpp"
#include "rstl/reserve_by_doubling.hpp"

COMPONENT_CASTS_SOURCE(CFactionGOC, 0xafd50f72)

COMPONENT_TYPE_SOURCE(CFactionGOC, 0xafd50f72)

COMPONENT_INTERFACE_SOURCE(CFactionGOC, 0xafd50f72)

void CFactionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2de273a6:
    OnAction_SetFaction(mgr, msg, PayloadOf< SLdrFactionPayload >(msg));
    break;
  case 0x3e9832cf:
    OnAction_AddFaction(mgr, msg, PayloadOf< SLdrFactionPayload >(msg));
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
  case 0x7cebb9a2:
    OnAction_Reset(mgr, msg);
    break;
  case 0xcd7f5531:
    OnAction_SetFactionResponse(mgr, msg, PayloadOf< SLdrFactionResponsePayload >(msg));
    break;
  }
}

void CFactionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CFactionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CFactionGOC::CFactionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mFactions(Properties< SLdrFaction >().x8_) {
  RestoreDefaultFactionResponses();
}

CFactionGOC::~CFactionGOC() {}

void CFactionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ConnectFunctors(mgr);
}

void CFactionGOC::ConnectFunctors(CStateManager& mgr) {
  CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), 0x8f6c4769);
  if (controller != nullptr) {
    controller->ConnectConnectFSM(CFSMControllerGOC::TConnectFSMCallback(this, &CFactionGOC::ConnectFSM),
                                  CFSMControllerGOC::kCFP_Normal);
  }
}

NGeneration::EResetResult CFactionGOC::ResetForGeneration(CStateManager& mgr,
                                                          const NGeneration::SGenerateOptions& options) {
  RestoreDefaultFaction();
  RestoreDefaultFactionResponses();
  return NGeneration::EResetResult(0);
}

void CFactionGOC::RestoreDefaultFaction() {
  mFactions = Properties< SLdrFaction >().x8_;
}

void CFactionGOC::RestoreDefaultFactionResponses() {
  NScriptData::VectorCopyHelper(Properties< SLdrFaction >().x70_, mResponses);
}

NFaction::EResponse CFactionGOC::GetResponseToFaction(CDataEnumValue faction) const {
  for (const SLdrFactionResponse& response : mResponses) {
    if (response.x0_ == faction) {
      return NFaction::EResponse(response.mResponse);
    }
  }
  return NFaction::EResponse(2);
}

void CFactionGOC::SetFaction(const CDataEnumValue& faction) {
  mFactions.Clear();
  mFactions.TrySetBitValue(faction, true);
}

void CFactionGOC::AddFaction(const CDataEnumValue& faction) {
  mFactions.TrySetBitValue(faction, true);
}

void CFactionGOC::SetFactionResponse(const CDataEnumValue& faction, NFaction::EResponse response) {
  for (SLdrFactionResponse& old : mResponses) {
    if (old.x0_ == faction) {
      old.mResponse = ELdrResponse(response);
      return;
    }
  }
  rstl::reserve_by_doubling(mResponses, ulong(mResponses.size()) + 1, 1);
  SLdrFactionResponse added;
  added.x0_ = faction;
  added.mResponse = ELdrResponse(response);
  mResponses.push_back(static_cast< SLdrFactionResponse&& >(added));
}

void CFactionGOC::OnAction_SetFaction(CStateManager& mgr, const CScriptMsg& msg, const SLdrFactionPayload& payload) {
  if (payload.x8_.IsValid()) {
    SetFaction(payload.x8_);
  }
}

void CFactionGOC::OnAction_AddFaction(CStateManager& mgr, const CScriptMsg& msg, const SLdrFactionPayload& payload) {
  if (payload.x8_.IsValid()) {
    AddFaction(payload.x8_);
  }
}

void CFactionGOC::OnAction_SetFactionResponse(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrFactionResponsePayload& payload) {
  const SLdrFactionResponse& response = payload.mFactionResponse;
  if (response.x0_.IsValid()) {
    SetFactionResponse(response.x0_, NFaction::EResponse(response.mResponse));
  }
}

void CFactionGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  RestoreDefaultFaction();
  RestoreDefaultFactionResponses();
}

void CFactionGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsTargetFaction"), SFSMTriggerConnection::TCallback(this, &CFactionGOC::IsTargetFaction)},
      {FSM_NAME("IsMyFaction"), SFSMTriggerConnection::TCallback(this, &CFactionGOC::IsMyFaction)},
      {FSM_NAME("IsResponseToTargetFaction"),
       SFSMTriggerConnection::TCallback(this, &CFactionGOC::IsResponseToTargetFaction)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
}

// The answers of this one and the next are always no: what they compared is gone.
bool CFactionGOC::IsTargetFaction(CStateManager& mgr, const CFSMProperties& properties) const {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, *EntityGOC(), 0x2095a979);
  if (targeting != nullptr && targeting->GetXc79()) {
    const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
    if (data != nullptr && uint(data->mParameter.GetValue()) <= 8) {
      targeting->GetTargetEntityGOC(mgr);
    }
  }
  return false;
}

bool CFactionGOC::IsMyFaction(CStateManager& mgr, const CFSMProperties& properties) const {
  SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  return false;
}

bool CFactionGOC::IsResponseToTargetFaction(CStateManager& mgr, const CFSMProperties& properties) const {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, *EntityGOC(), 0x2095a979);
  if (targeting != nullptr) {
    const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
    if (data != nullptr && uint(data->mParameter.GetValue()) <= 5) {
      return targeting->HasFactionResponseToTarget(mgr, NFaction::EResponse(data->mParameter.GetValue()));
    }
  }
  return false;
}

COMPONENT_CONSTRUCT(CFactionGOC)
COMPONENT_SIZE(CFactionGOC)
