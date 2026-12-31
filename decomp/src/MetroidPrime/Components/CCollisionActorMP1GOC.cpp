#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"

#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionActorMP1.hpp"

COMPONENT_CASTS_SOURCE(CCollisionActorMP1GOC, 0x7059aa54)

CCollisionActorMP1GOC::CCollisionActorMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mEntityAreaId(kInvalidAreaUniqueId)
, mActorOwnerId(kInvalidUniqueId)
, mMass(0.f)
, mShape(kS_None)
, mRadius(0.f)
, mBoxSize(0.f, 0.f, 0.f)
, mExtent(0.f, 0.f, 0.f)
, mCenter(0.f, 0.f, 0.f) {}

CCollisionActorMP1GOC::CCollisionActorMP1GOC(SGOComponentInfo& info, TAreaId area, TUniqueId owner, float mass)
: IMP1EntityBaseGOC(info)
, mEntityAreaId(area)
, mActorOwnerId(owner)
, mMass(mass)
, mShape(kS_None)
, mRadius(0.f)
, mBoxSize(0.f, 0.f, 0.f)
, mExtent(0.f, 0.f, 0.f)
, mCenter(0.f, 0.f, 0.f) {}

CCollisionActorMP1GOC::~CCollisionActorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCollisionActorMP1GOC, 0x7059aa54)

void CCollisionActorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  if (mShape == kS_OBBox) {
    mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), mActorOwnerId, mExtent, mCenter, mMass);
  } else if (mShape == kS_Sphere) {
    mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), mActorOwnerId, mRadius, mMass);
  } else {
    mEntity.emplace(CEntityInfoMP1(this, kSOT_Unknown), mActorOwnerId, mBoxSize, mMass);
  }
  if (mEntityAreaId != kInvalidAreaUniqueId) {
    GameLogicMP1(mgr).SetEntityAreaId(*mEntity, mEntityAreaId);
  }
}

void CCollisionActorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCollisionActorMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CCollisionActorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CCollisionActorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CCollisionActorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CCollisionActorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CCollisionActorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CCollisionActorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

CCollisionActorMP1GOC* CCollisionActorMP1GOC::CreateCollisionActorMP1GOC(bool active, CStateManager& mgr,
                                                                         TAreaId areaId, TUniqueId owner, float mass) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(areaId);
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::EActiveOnConstruction(active),
                        static_cast< NUtilMP1GOC::TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links),
                        rstl::auto_ptr< const SGOComponentProperties >(NEW SLdrCollisionActorMP1()));
  CCollisionActorMP1GOC* component = NEW CCollisionActorMP1GOC(info, areaId, owner, mass);
  mgr.ObjectManager().RegisterComponent(*component);
  return component;
}

TUniqueId CCollisionActorMP1GOC::CreateCollisionActorGameObject(bool active, CStateManager& mgr,
                                                                const CTransform4f& xf, TAreaId area, TUniqueId owner,
                                                                const CVector3f& extent, const CVector3f& center,
                                                                float mass) {
  CCollisionActorMP1GOC* const component = CreateCollisionActorMP1GOC(active, mgr, area, owner, mass);
  component->mShape = kS_OBBox;
  component->mExtent = extent;
  component->mCenter = center;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

TUniqueId CCollisionActorMP1GOC::CreateCollisionActorGameObject(bool active, CStateManager& mgr,
                                                                const CTransform4f& xf, TAreaId area, TUniqueId owner,
                                                                const CVector3f& boxSize, float mass) {
  CCollisionActorMP1GOC* const component = CreateCollisionActorMP1GOC(active, mgr, area, owner, mass);
  component->mShape = kS_AABox;
  component->mBoxSize = boxSize;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

TUniqueId CCollisionActorMP1GOC::CreateCollisionActorGameObject(bool active, CStateManager& mgr,
                                                                const CTransform4f& xf, TAreaId area, TUniqueId owner,
                                                                float radius, float mass) {
  CCollisionActorMP1GOC* const component = CreateCollisionActorMP1GOC(active, mgr, area, owner, mass);
  component->mShape = kS_Sphere;
  component->mRadius = radius;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CCollisionActorMP1GOC)
COMPONENT_SIZE(CCollisionActorMP1GOC)
