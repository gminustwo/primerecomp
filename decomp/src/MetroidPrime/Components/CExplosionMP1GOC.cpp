#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"

#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

MP1GOC_PROPERTIES(CExplosionMP1GOC, SLdrExplosionMP1);

COMPONENT_CASTS_SOURCE(CExplosionMP1GOC, 0x50e62ae4)

CExplosionMP1GOC::CExplosionMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CExplosionMP1GOC::~CExplosionMP1GOC() {}

COMPONENT_TYPE_SOURCE(CExplosionMP1GOC, 0x50e62ae4)

void CExplosionMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CExplosionMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CExplosionMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CExplosionMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CExplosionMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CExplosionMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CExplosionMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CExplosionMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

TUniqueId CExplosionMP1GOC::CreateExplosionGameObject(CStateManager& mgr,
                                                      const TLockedToken< CGenDescription >& particle, CGameArea& area,
                                                      const rstl::string& name, const CTransform4f& xf, uint flags,
                                                      const CVector3f& scale, const CColor4f& color) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  const CObjectId areaAssetId = NGameArea::GetGlobalAreaAssetId(mgr.GetType());
  CExplosionMP1GOC* component = NUtilMP1GOC::CreateGlobalMP1GOC< CExplosionMP1GOC >(mgr, id, areaAssetId);
  component->mEntity.emplace(mgr, particle, area, CEntityInfoMP1(nullptr, kSOT_Unknown), xf, flags, scale, color);

  const TUniqueId objectId = mgr.ObjectManager().AllocateUniqueId();
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList links;
  NUtilMP1GOC::AddComponentLink(links, component->GetInstanceData().mEditorId, component->GetUniqueId());
  SGOComponentInfo info(objectId, kInvalidEditorId, areaAssetId, SGOComponentInfo::kAOC_Yes,
                        static_cast< NUtilMP1GOC::TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(xf, CVector3f::skOneVector);
  mgr.ObjectManager().AddGlobalEntity(mgr, *NEW CEntityGOC(info, objectInfo));
  if (particle->GetFaceReflectMode() != 0) {
    GameLogicMP1(mgr).GetVisorEffectManager()->AddExplosionEffect(mgr, xf.GetTranslation(), id);
  }
  return id;
}

TUniqueId CExplosionMP1GOC::CreateExplosionGameObject(CStateManager& mgr,
                                                      const TLockedToken< CElectricDescription >& electric,
                                                      CGameArea& area, const rstl::string& name, const CTransform4f& xf,
                                                      uint flags, const CVector3f& scale, const CColor4f& color) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  const CObjectId areaAssetId = NGameArea::GetGlobalAreaAssetId(mgr.GetType());
  CExplosionMP1GOC* component = NUtilMP1GOC::CreateGlobalMP1GOC< CExplosionMP1GOC >(mgr, id, areaAssetId);
  component->mEntity.emplace(mgr, electric, area, CEntityInfoMP1(nullptr, kSOT_Unknown), xf, flags, scale, color);

  const TUniqueId objectId = mgr.ObjectManager().AllocateUniqueId();
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList links;
  NUtilMP1GOC::AddComponentLink(links, component->GetInstanceData().mEditorId, component->GetUniqueId());
  SGOComponentInfo info(objectId, kInvalidEditorId, areaAssetId, SGOComponentInfo::kAOC_Yes,
                        static_cast< NUtilMP1GOC::TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(xf, CVector3f::skOneVector);
  mgr.ObjectManager().AddGlobalEntity(mgr, *NEW CEntityGOC(info, objectInfo));
  return id;
}

void* CExplosionMP1GOC::TypesMatch(int type) const {
  if (type == kTI_CExplosionMP1GOC) {
    return const_cast< CExplosionMP1GOC* >(this);
  }
  return IMP1EntityBaseGOC::TypesMatch(type);
}

void CExplosionMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  GameLogicMP1(mgr).GetVisorEffectManager()->RemoveExplosionEffect(GetUniqueId());
  SetEntityMP1(nullptr);
}

const rstl::optional_object< CExplosionMP1 >& CExplosionMP1GOC::GetOptExplosionMP1() const {
  return mEntity;
}

COMPONENT_CONSTRUCT(CExplosionMP1GOC)
COMPONENT_SIZE(CExplosionMP1GOC)
