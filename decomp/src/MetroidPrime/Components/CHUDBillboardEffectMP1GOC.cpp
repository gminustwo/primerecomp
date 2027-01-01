#include "MetroidPrime/Components/CHUDBillboardEffectMP1GOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHUDBillboardEffectMP1.hpp"

COMPONENT_CASTS_SOURCE(CHUDBillboardEffectMP1GOC, 0xacce3b30)

COMPONENT_TYPE_SOURCE(CHUDBillboardEffectMP1GOC, 0xacce3b30)

void CHUDBillboardEffectMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CHUDBillboardEffectMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                    bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CHUDBillboardEffectMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                               bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CHUDBillboardEffectMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CHUDBillboardEffectMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CHUDBillboardEffectMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CHUDBillboardEffectMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

CHUDBillboardEffectMP1GOC::CHUDBillboardEffectMP1GOC(
    SGOComponentInfo& info, const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2, const CColor4f& color,
    CHUDBillboardEffectMP1::EScaleType scaleType)
: IMP1EntityBaseGOC(info)
, mParticle(particle)
, mElectric(electric)
, mElectric2(electric2)
, mColor(color)
, mScaleType(scaleType) {}

CHUDBillboardEffectMP1GOC::~CHUDBillboardEffectMP1GOC() {}

void CHUDBillboardEffectMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CVector3f scale(1.f, 1.f, 1.f);
  const CVector3f translation(0.f, 0.f, 0.f);
  mEntity.emplace(mgr, CEntityInfoMP1(this, kSOT_Unknown), mParticle, mElectric, mElectric2, mColor, scale, translation,
                  mScaleType);
}

TUniqueId CHUDBillboardEffectMP1GOC::CreateHUDBillboardEffect(
    CStateManager& mgr, const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2, const CColor4f& color,
    CHUDBillboardEffectMP1::EScaleType scaleType) {
  const rstl::ncrc_ptr< const CGameArea > area =
      mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  CHUDBillboardEffectMP1GOC* component;
  {
    NUtilMP1GOC::TConnections connections;
    SScriptLinkList links;
    SGOComponentInfo info(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::kAOC_Yes,
                          static_cast< NUtilMP1GOC::TConnections&& >(connections),
                          static_cast< SScriptLinkList&& >(links),
                          rstl::auto_ptr< const SGOComponentProperties >(NEW SLdrHUDBillboardEffectMP1()));
    component = NEW CHUDBillboardEffectMP1GOC(info, particle, electric, electric2, color, scaleType);
    mgr.ObjectManager().RegisterComponent(*component);
  }
  const CTransform4f xf = CTransform4f::skIdentity;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area->GetId(),
                               true, xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}
