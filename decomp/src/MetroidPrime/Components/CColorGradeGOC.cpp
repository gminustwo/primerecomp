#include "MetroidPrime/Components/CColorGradeGOC.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorGrade.hpp"

COMPONENT_CASTS_SOURCE(CColorGradeGOC, 0x6b091e44)

CColorGradeGOC::CColorGradeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CColorGradeGOC, 0x6b091e44)

COMPONENT_INTERFACE_SOURCE(CColorGradeGOC, 0x6b091e44)

void CColorGradeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CColorGradeGOC::~CColorGradeGOC() {}

void CColorGradeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mProxy.reset(); }

void CColorGradeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildColorGradeProxy(mgr);
}

void CColorGradeGOC::RebuildColorGradeProxy(CStateManager& mgr) {
  mProxy.reset();
  const SLdrColorGrade& properties = Properties< SLdrColorGrade >();
  if (properties.x8_ != gkInvalidAssetId) {
    const CToken texture =
        gpResourceStore->GetObj(NTextureFormat::build_texture_tag(properties.x8_, EntityGOC()->GetAreaAssetId()));
    const CColorGradeContextSceneNodeCreateData data("", texture, 0.f);
    mProxy.reset(
        CColorGradeContextSceneNodeProxy::Build(mgr.SceneManager()->GetMasterScene(), IsReallyActive(), data, 12));
  }
}

CColorGradeContextSceneNodeProxy* CColorGradeGOC::ColorGradeProxy() { return mProxy.get(); }

const CColorGradeContextSceneNodeProxy* CColorGradeGOC::GetColorGradeProxy() const { return mProxy.get(); }

void CColorGradeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mProxy.get() != nullptr) {
    mProxy->SetActive(IsReallyActive());
  }
}

COMPONENT_CONSTRUCT(CColorGradeGOC)
COMPONENT_SIZE(CColorGradeGOC)
