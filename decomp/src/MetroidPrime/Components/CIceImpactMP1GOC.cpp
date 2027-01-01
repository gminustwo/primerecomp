#include "MetroidPrime/Components/CIceImpactMP1GOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceImpactMP1.hpp"


COMPONENT_CASTS_SOURCE(CIceImpactMP1GOC, 0xcac82b67)

COMPONENT_TYPE_SOURCE(CIceImpactMP1GOC, 0xcac82b67)

void CIceImpactMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CIceImpactMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CIceImpactMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CIceImpactMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CIceImpactMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CIceImpactMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CIceImpactMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CIceImpactMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CIceImpactMP1GOC::CreateIceImpactGameObject(CStateManager& mgr,
                                                      const TLockedToken< CGenDescription >& ground,
                                                      const TLockedToken< CGenDescription >& wall,
                                                      const TLockedToken< CGenDescription >& ceiling,
                                                      const rstl::string& name, const CTransform4f& xf, uint flags,
                                                      const CVector3f& scale, const CColor4f& color) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  CIceImpactMP1GOC* component;
  {
    NUtilMP1GOC::TConnections connections;
    SScriptLinkList links;
    const SGOComponentProperties* properties = NEW SLdrIceImpactMP1();
    SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                          SGOComponentInfo::kAOC_Yes, static_cast< NUtilMP1GOC::TConnections&& >(connections),
                          static_cast< SScriptLinkList&& >(links),
                          rstl::auto_ptr< const SGOComponentProperties >(properties));
    component = NEW CIceImpactMP1GOC(info, ground, wall, ceiling, xf, flags, scale, color);
    mgr.ObjectManager().RegisterComponent(*component);
  }

  const TUniqueId objectId = mgr.ObjectManager().AllocateUniqueId();
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList links;
  NUtilMP1GOC::AddComponentLink(links, component->GetInstanceData().mEditorId, component->GetUniqueId());
  SGOComponentInfo info(objectId, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()), SGOComponentInfo::kAOC_Yes,
                        static_cast< NUtilMP1GOC::TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(xf, CVector3f::skOneVector);
  mgr.ObjectManager().AddGlobalEntity(mgr, *NEW CEntityGOC(info, objectInfo));
  return id;
}

CIceImpactMP1GOC::CIceImpactMP1GOC(SGOComponentInfo& info, const TLockedToken< CGenDescription >& ground,
                                   const TLockedToken< CGenDescription >& wall,
                                   const TLockedToken< CGenDescription >& ceiling, const CTransform4f& xf, uint flags,
                                   const CVector3f& scale, const CColor4f& color)
: IMP1EntityBaseGOC(info)
, mGround(ground)
, mWall(wall)
, mCeiling(ceiling)
, mTransform(xf)
, mFlags(flags)
, mScale(scale)
, mColor(color) {}

CIceImpactMP1GOC::~CIceImpactMP1GOC() {}

void CIceImpactMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const rstl::ncrc_ptr< const CGameArea > area =
      mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), mGround, mWall, mCeiling, area->GetSceneProxy(), mTransform,
                  mFlags, mScale, mColor);
}
