#include "MetroidPrime/Components/CCinematicSkipHandlerGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematicSkipHandler.hpp"

// The names are guesses.
constexpr NScriptMsg::EScriptEvent kSkipAsked = {0x2953f3c2};
constexpr NScriptMsg::EScriptEvent kSkipNotConfirmed = {0xa40a25d9};
constexpr NScriptMsg::EScriptEvent kSkipped = {0x1291af59};

COMPONENT_CASTS_SOURCE(CCinematicSkipHandlerGOC, 0x55f80cce)

CCinematicSkipHandlerGOC::CCinematicSkipHandlerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEnabled(false) {}

CCinematicSkipHandlerGOC::~CCinematicSkipHandlerGOC() {}

COMPONENT_TYPE_SOURCE(CCinematicSkipHandlerGOC, 0x55f80cce)

COMPONENT_INTERFACE_SOURCE(CCinematicSkipHandlerGOC, 0x55f80cce)

void CCinematicSkipHandlerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x4caff99:
    OnAction_Enable(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6be36942:
    OnAction_Disable(mgr, msg);
    break;
  }
}

void CCinematicSkipHandlerGOC::Enable(CStateManager& mgr) {
  typedef CStateManagerGameData::CCinematicSkipOptions TOptions;
  const SLdrCinematicSkipHandler& properties = Properties< SLdrCinematicSkipHandler >();
  mgr.GameData()->SetCinematicSkipObject(
      GetUniqueId(), TOptions(AsReal(properties.x8_), TOptions::EUseGraphicalTransition(properties.x10_),
                              TOptions::EDisplayPrompt(properties.x11_), properties.xc_, kSkipAsked, kSkipNotConfirmed,
                              kSkipped));
  mEnabled = true;
}

void CCinematicSkipHandlerGOC::Disable(CStateManager& mgr) {
  QueueScriptMsgs(kSkipNotConfirmed, mgr);
  CStateManagerGameData& data = *mgr.GameData();
  if (data.GetCinematicSkipObjectId() == GetUniqueId()) {
    data.ClearCinematicSkipObject();
  }
  mEnabled = false;
}

void CCinematicSkipHandlerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { Disable(mgr); }

void CCinematicSkipHandlerGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Enable(mgr);
  }
}

void CCinematicSkipHandlerGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Disable(mgr);
  }
}

void CCinematicSkipHandlerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mEnabled) {
      Enable(mgr);
    }
  } else {
    CStateManagerGameData& data = *mgr.GameData();
    if (data.GetCinematicSkipObjectId() == GetUniqueId()) {
      data.ClearCinematicSkipObject();
    }
  }
}

COMPONENT_CONSTRUCT(CCinematicSkipHandlerGOC)
COMPONENT_SIZE(CCinematicSkipHandlerGOC)
