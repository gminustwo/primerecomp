#include "MetroidPrime/Components/CFlaahgraPlantsMP1RuntimeGOC.hpp"

#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraPlantsMP1Runtime.hpp"

MP1GOC_PROPERTIES(CFlaahgraPlantsMP1RuntimeGOC, SLdrFlaahgraPlantsMP1Runtime);

COMPONENT_CASTS_SOURCE(CFlaahgraPlantsMP1RuntimeGOC, 0xd2806770)

CFlaahgraPlantsMP1RuntimeGOC::CFlaahgraPlantsMP1RuntimeGOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mDesc(static_cast< CGenDescription* >(nullptr))
, mOwnerId(kInvalidUniqueId)
, mExtents(CVector3f::skOneVector) {}

CFlaahgraPlantsMP1RuntimeGOC::~CFlaahgraPlantsMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CFlaahgraPlantsMP1RuntimeGOC, 0xd2806770)

void CFlaahgraPlantsMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CFlaahgraPlantsMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                       bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CFlaahgraPlantsMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                  bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CFlaahgraPlantsMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CFlaahgraPlantsMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CFlaahgraPlantsMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CFlaahgraPlantsMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), mDesc, mActorParameters, mOwnerId,
                  EntityGOC()->Placement().mTransform, mDamage, mExtents);
}

TUniqueId CFlaahgraPlantsMP1RuntimeGOC::CreateFlaahgraPlantsMP1GameObject(
    bool active, CStateManager& mgr, TToken< CGenDescription > desc, const CActorParametersMP1& actor, TUniqueId owner,
    TAreaId areaId, const CTransform4f& xf, const CDamageInfoMP1& damage, const CVector3f& extents) {
  CFlaahgraPlantsMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CFlaahgraPlantsMP1RuntimeGOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  component->mDesc = desc;
  component->mActorParameters = actor;
  component->mOwnerId = owner;
  component->mDamage = damage;
  component->mExtents = extents;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

void CFlaahgraPlantsMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CFlaahgraPlantsMP1RuntimeGOC)
COMPONENT_SIZE(CFlaahgraPlantsMP1RuntimeGOC)
