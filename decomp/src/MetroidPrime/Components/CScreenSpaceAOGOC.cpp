#include "MetroidPrime/Components/CScreenSpaceAOGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScreenSpaceAO.hpp"

COMPONENT_CASTS_SOURCE(CScreenSpaceAOGOC, 0x8061e045)

CScreenSpaceAOGOC::CScreenSpaceAOGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CScreenSpaceAOGOC, 0x8061e045)

COMPONENT_INTERFACE_SOURCE(CScreenSpaceAOGOC, 0x8061e045)

void CScreenSpaceAOGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CScreenSpaceAOGOC::~CScreenSpaceAOGOC() {}

void CScreenSpaceAOGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mContextNode.reset(); }

void CScreenSpaceAOGOC::RebuildContextNode(CStateManager& mgr) {
  mContextNode.reset(CSSAOContextSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), "", IsReallyActive(), 3));
  mContextNode->Data().x0_ = Properties< SLdrScreenSpaceAO >().x8_;
  mContextNode->Data().x4_ = Properties< SLdrScreenSpaceAO >().xc_;
  mContextNode->Data().x8_ = Properties< SLdrScreenSpaceAO >().x10_;
  mContextNode->Data().xc_ = Properties< SLdrScreenSpaceAO >().x14_;
  mContextNode->Data().x10_ = Properties< SLdrScreenSpaceAO >().x18_;
}

void CScreenSpaceAOGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildContextNode(mgr);
}

void CScreenSpaceAOGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mContextNode.get() != nullptr) {
    mContextNode->SetActive(IsReallyActive());
  }
}

COMPONENT_CONSTRUCT(CScreenSpaceAOGOC)
COMPONENT_SIZE(CScreenSpaceAOGOC)
