#include "MetroidPrime/Components/CInputMacroPlayerGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInputMacroPlayer.hpp"

static const NScriptMsg::EScriptEvent skSE_Stopped = {0x89222085}; // the name is a guess

COMPONENT_CASTS_SOURCE(CInputMacroPlayerGOC, 0x6467b289)

CInputMacroPlayerGOC::CInputMacroPlayerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mStopped(false)
, mThinkSlot(*this, &CInputMacroPlayerGOC::Think) {}

COMPONENT_TYPE_SOURCE(CInputMacroPlayerGOC, 0x6467b289)

COMPONENT_INTERFACE_SOURCE(CInputMacroPlayerGOC, 0x6467b289)

void CInputMacroPlayerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {}

void CInputMacroPlayerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CInputMacroPlayerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroPlayerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CInputMacroPlayerGOC::OnAction_UnpauseMacro(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroPlayerGOC::OnAction_PauseMacro(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroPlayerGOC::OnAction_StopMacro(CStateManager& mgr, const CScriptMsg& msg) {}

void CInputMacroPlayerGOC::OnAction_PlayMacro(CStateManager& mgr, const CScriptMsg& msg) {}

CInputMacroPlayerGOC::~CInputMacroPlayerGOC() {}

void CInputMacroPlayerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPlaybackSlot.reset();
  mThinkSlot.Disconnect();
}

void CInputMacroPlayerGOC::Think(CStateManager& mgr, float dt) {
  if (mStopped) {
    mStopped = false;
    QueueScriptMsgs(skSE_Stopped, mgr);
  }
  mThinkSlot.SetActive(false);
}

float CInputMacroPlayerGOC::GetInputMacroDuration() const {
  return 0.f;
}

void CInputMacroPlayerGOC::UpdateInputMacroToken() {
  const CObjectId& macro = Properties< SLdrInputMacroPlayer >().x8_;
  if (mMacro.valid()) {
    if (mMacro->GetObjectTag().GetId() == macro) {
      return;
    }
  }
  mMacro.clear();
  if (macro != CObjectId::Invalid()) {
    mMacro = TLockedToken< CInputMacro >(
        gpResourceStore->GetObj(CObjectTag('INPM', macro, EntityGOC()->GetArea()->GetAssetId(), nullptr)));
  }
}

void CInputMacroPlayerGOC::OnMacroPlaybackStopped(const CObjectId& macro) {
  if (IsReallyActive() && Properties< SLdrInputMacroPlayer >().x8_ == macro) {
    mThinkSlot.SetActive(true);
    mStopped = true;
  }
}

COMPONENT_CONSTRUCT(CInputMacroPlayerGOC)
COMPONENT_SIZE(CInputMacroPlayerGOC)
