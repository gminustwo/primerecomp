#include "MetroidPrime/Components/CReloadSetLoaderGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReloadSetLoader.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Loaded = {0xaa4842f1};
static const NScriptMsg::EScriptEvent skSE_Unloaded = {0x72b72e48};

COMPONENT_CASTS_SOURCE(CReloadSetLoaderGOC, 0x16702f15)

// Looks for a set without an id, but does nothing about it.
CReloadSetLoaderGOC::CReloadSetLoaderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {
  for (const CGuid& id : Properties< SLdrReloadSetLoader >().x8_) {
    if (id == CGuid::skInvalidGuidBase) {
      break;
    }
  }
}

CReloadSetLoaderGOC::~CReloadSetLoaderGOC() {}

COMPONENT_TYPE_SOURCE(CReloadSetLoaderGOC, 0x16702f15)

COMPONENT_INTERFACE_SOURCE(CReloadSetLoaderGOC, 0x16702f15)

void CReloadSetLoaderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x66df3731:
    OnAction_Unload(mgr, msg);
    break;
  case 0x68c4ec2a:
    OnAction_Load(mgr, msg);
    break;
  }
}

void CReloadSetLoaderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CReloadSetLoaderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

// The constructor is left out: it looks for a set without an id and does nothing about it, a check surely left out of the
// final version, and today's compiler drops the loop.

void CReloadSetLoaderGOC::OnAction_Load(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->LoadReloadSets(mgr, Properties< SLdrReloadSetLoader >().x8_);
    QueueScriptMsgs(skSE_Loaded, mgr);
  }
}

void CReloadSetLoaderGOC::OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->UnloadReloadSets(mgr, Properties< SLdrReloadSetLoader >().x8_);
    QueueScriptMsgs(skSE_Unloaded, mgr);
  }
}

COMPONENT_CONSTRUCT(CReloadSetLoaderGOC)
COMPONENT_SIZE(CReloadSetLoaderGOC)
