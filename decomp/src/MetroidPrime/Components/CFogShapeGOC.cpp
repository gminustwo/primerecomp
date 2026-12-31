#include "MetroidPrime/Components/CFogShapeGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFogShape.hpp"

COMPONENT_CASTS_SOURCE(CFogShapeGOC, 0x92561a4a)

CFogShapeGOC::CFogShapeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CFogShapeGOC::UpdateRenderState) {}

COMPONENT_TYPE_SOURCE(CFogShapeGOC, 0x92561a4a)

COMPONENT_INTERFACE_SOURCE(CFogShapeGOC, 0x92561a4a)

void CFogShapeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CFogShapeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CFogShapeGOC::~CFogShapeGOC() {}

void CFogShapeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  mSceneNode.reset();
}

void CFogShapeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildSceneNode();
}

void CFogShapeGOC::UpdateRenderState(const CStateManager& mgr) {
  const float y = EntityGOC()->Placement().mTranslation.GetY();
  const float otherY = y + EntityGOC()->Placement().mScale.GetY();
  float bottom = y;
  float top = otherY;
  if (close_enough(y, otherY)) {
    top = otherY + 0.001f;
  } else if (otherY < y) {
    bottom = otherY;
    top = y;
  }
  mSceneNode->SetHeightRange(CVector2f(bottom, top));
}

void CFogShapeGOC::RebuildSceneNode() {
  const SLdrFogShape& properties = Properties< SLdrFogShape >();
  const CColor4f color = CColor4f::ScaleRGB(properties.x8_, properties.x13c_);
  const CFogShapeSceneNodeCreateData data(CRenderSceneNodeCreateData(""), NFogShape::EMode(properties.mFogShapeMode),
                                          color, properties.mSpline, properties.mColorGradient);
  mSceneNode.reset(CFogShapeSceneNodeProxy::Build(EntityGOC()->GetArea()->GetSceneProxy(), data,
                                                  CTransform4f::skIdentity, IsReallyActive()));
}

void CFogShapeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mUpdateRenderStateSlot.SetActive(active);
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
}

COMPONENT_CONSTRUCT(CFogShapeGOC)
COMPONENT_SIZE(CFogShapeGOC)
