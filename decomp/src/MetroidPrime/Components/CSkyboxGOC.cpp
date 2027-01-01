#include "MetroidPrime/Components/CSkyboxGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSkybox.hpp"

COMPONENT_CASTS_SOURCE(CSkyboxGOC, 0x5112a065)

CSkyboxGOC::CSkyboxGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CSkyboxGOC::UpdateRenderState)
, mColorEffect(1.f, 1.f, 1.f, 1.f) {}

COMPONENT_TYPE_SOURCE(CSkyboxGOC, 0x5112a065)

COMPONENT_INTERFACE_SOURCE(CSkyboxGOC, 0x5112a065)

void CSkyboxGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSkyboxGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CSkyboxGOC::~CSkyboxGOC() {}

void CSkyboxGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
  mUpdateRenderStateSlot.Disconnect();
}

void CSkyboxGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetTransform(EntityGOC()->Placement().mTransform.WithTranslation(CVector3f::skZeroVector));
  }
}

void CSkyboxGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildSceneNode();
}

void CSkyboxGOC::RebuildSceneNode() {
  mSceneNode.reset();
  const SLdrSkybox& properties = Properties< SLdrSkybox >();
  if (properties.x8_ != CObjectId::Invalid()) {
    const CEntityGOC* entity = EntityGOC();
    const CSkyboxSceneNodeCreateData data(CRenderSceneNodeCreateData(""), gpResourceStore, properties.x8_,
                                          entity->GetAreaAssetId());
    mSceneNode.reset(CSkyboxSceneNodeProxy::Build(EntityGOC()->GetArea()->GetSceneProxy(), data,
                                                  entity->Placement().mTransform, IsReallyActive()));
    mSceneNode->Set92(9);
  }
  UpdateColorModulate();
}

void CSkyboxGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(IsReallyActive());
  }
}

void CSkyboxGOC::SetColorEffect(IRenderMethod::EColorEffect effect, const CColor4f& color) {
  if (effect == IRenderMethod::kCE_Effect3) {
    mColorEffect = color;
    UpdateColorModulate();
  }
}

void CSkyboxGOC::UpdateColorModulate() {
  if (mSceneNode.get() != nullptr) {
    const SLdrSkybox& properties = Properties< SLdrSkybox >();
    mSceneNode->SetColorModulate(
        CColor4f::Modulate(mColorEffect, CColor4f::ScaleRGB(properties.x18_, properties.x28_)));
  }
}

COMPONENT_CONSTRUCT(CSkyboxGOC)
COMPONENT_SIZE(CSkyboxGOC)
