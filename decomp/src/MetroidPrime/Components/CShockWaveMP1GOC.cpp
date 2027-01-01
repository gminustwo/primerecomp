#include "MetroidPrime/Components/CShockWaveMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShockWaveMP1.hpp"

MP1GOC_PROPERTIES(CShockWaveMP1GOC, SLdrShockWaveMP1);

COMPONENT_CASTS_SOURCE(CShockWaveMP1GOC, 0x2cb074d1)

CShockWaveMP1GOC::CShockWaveMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
, mParentId(kInvalidUniqueId)
, mMinActiveTime(0.f)
, mKnockBack(0.f)
, x1504_(CObjectId::Invalid())
, x1514_(CObjectId::Invalid()) {}

CShockWaveMP1GOC::~CShockWaveMP1GOC() {}

COMPONENT_TYPE_SOURCE(CShockWaveMP1GOC, 0x2cb074d1)

void CShockWaveMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CShockWaveMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CShockWaveMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CShockWaveMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CShockWaveMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CShockWaveMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CShockWaveMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CShockWaveMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CShockWaveMP1GOC::CreateShockWaveGameObject(
    bool active, CStateManager& mgr, TAreaId areaId, const rstl::string& name, const CTransform4f& xf,
    TUniqueId parentId, const CShockWaveInfoMP1& info, float minActiveTime, float knockBack,
    CObjectId id1, CObjectId id2) {
  CShockWaveMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CShockWaveMP1GOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  component->mParentId = parentId;
  component->mInfo = info;
  component->mMinActiveTime = minActiveTime;
  component->mKnockBack = knockBack;
  component->x1504_ = id1;
  component->x1514_ = id2;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(),
                               areaId, active, xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

void CShockWaveMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), EntityGOC()->Placement().mTransform, mParentId, mInfo,
                  mMinActiveTime, mKnockBack, x1504_, x1514_);
}

COMPONENT_CONSTRUCT(CShockWaveMP1GOC)
COMPONENT_SIZE(CShockWaveMP1GOC)
