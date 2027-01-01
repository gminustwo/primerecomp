#include "MetroidPrime/Components/CLightShaftsGOC.hpp"

#include "Kyoto/Graphics/CLightShaftsContextSceneNodeProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightShafts.hpp"

COMPONENT_CASTS_SOURCE(CLightShaftsGOC, 0x37e758da)

CLightShaftsGOC::CLightShaftsGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CLightShaftsGOC, 0x37e758da)

COMPONENT_INTERFACE_SOURCE(CLightShaftsGOC, 0x37e758da)

void CLightShaftsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CLightShaftsGOC::~CLightShaftsGOC() {}

void CLightShaftsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
}

void CLightShaftsGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildSceneNode(mgr, Properties< SLdrLightShafts >());
}

void CLightShaftsGOC::RebuildSceneNode(CStateManager& mgr, const SLdrLightShafts& from) {
  mSceneNode.reset();
  const CEntityGOC* entity = EntityGOC();
  const SLdrLightShaftsCameraFollowParams& follow = from.mLightShaftsCameraFollowParams;
  const CVector2f size =
      follow.x8_ ? CVector2f(follow.x0_, follow.x0_)
                 : CVector2f(entity->Placement().mScale.GetX() * 0.5f, entity->Placement().mScale.GetY() * 0.5f);
  const CContextSceneNodeCreateData base("");
  const CLightShaftsContextSceneNodeCreateData data(
      base, size, follow.x4_, entity->Placement().mTranslation, follow.x8_, from.x38_, from.x3c_, from.x40_,
      CColor4f::ScaleRGB(from.x14_, from.x34_), gpResourceStore->GetStoreId(), entity->GetAreaAssetId(), from.x24_);
  mSceneNode.reset(CLightShaftsContextSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), IsReallyActive(), 7, data));
}

void CLightShaftsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(IsReallyActive());
  }
}

COMPONENT_CONSTRUCT(CLightShaftsGOC)
COMPONENT_SIZE(CLightShaftsGOC)
