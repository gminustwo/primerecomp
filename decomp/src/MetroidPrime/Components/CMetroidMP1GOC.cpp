#include "MetroidPrime/Components/CMetroidMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioBusDriverGOC.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriver.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CMetroidMP1GOC, SLdrMetroidMP1);

COMPONENT_CASTS_SOURCE(CMetroidMP1GOC, 0x7fc7debc)

CMetroidMP1GOC::CMetroidMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info)
{}

CMetroidMP1GOC::~CMetroidMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMetroidMP1GOC, 0x7fc7debc)

void CMetroidMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x9fbf038:
    OnAction_Alert(mgr, msg);
    break;
  case 0x4088077e:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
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
  case 0x77426e24:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x935aa833:
    OnAction_Start(mgr, msg);
    break;
  case 0xb2d8b2e2:
    OnAction_Play(mgr, msg);
    break;
  case 0xd0f43ce7:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMetroidMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x77426e24};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x4088077e};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x935aa833};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xd0f43ce7};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xb2d8b2e2};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x9fbf038};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMetroidMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x9fbf038:
    return kSM_Alert;
  case 0x4088077e:
    return kSM_Deactivate;
  case 0x77426e24:
    return kSM_Activate;
  case 0x935aa833:
    return kSM_Start;
  case 0xb2d8b2e2:
    return kSM_Play;
  case 0xd0f43ce7:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMetroidMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x66e3bc1e};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x62905f26};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x2ba5e986};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x5b40a8cf};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xfaba84b2};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xf7e3553f};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0xe7e28784};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xa4a52cda};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xfb51c971};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x92ef8b35};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0xfc7b88f1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMetroidMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2ba5e986:
    return kSS_MaxReached;
  case 0x5b40a8cf:
    return kSS_Attack;
  case 0x62905f26:
    return kSS_Inactive;
  case 0x66e3bc1e:
    return kSS_Active;
  case 0x92ef8b35:
    return kSS_AboutToMassivelyDie;
  case 0xa4a52cda:
    return kSS_MassiveDeath;
  case 0xe7e28784:
    return kSS_DeactivateState;
  case 0xf7e3553f:
    return kSS_Dead;
  case 0xfaba84b2:
    return kSS_Patrol;
  case 0xfb51c971:
    return kSS_DeathRattle;
  case 0xfc7b88f1:
    return kSS_ScanDone;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMetroidMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CMetroidMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetroidMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  if (mScale.valid()) {
    const float scale = *mScale;
    const CModelDataMP1 model(mgr, *this, AnimResOf(*mAnimation, CVector3f(scale, scale, scale)),
                              CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(*mActorParameters));
    mEntity.emplace(CEntityInfoMP1(this, kST_Metroid), *mFlavor, EntityGOC()->Placement().mTransform, model,
                    *mPatternedInfo, *mActorParameters, *mMetroidData, *mParentId);
    return;
  }
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrMetroidMP1 >().mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrMetroidMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(
      CEntityInfoMP1(this, kST_Metroid), CPatternedMP1::EFlavorType(Properties< SLdrMetroidMP1 >().x4e8_),
      EntityGOC()->Placement().mTransform, model,
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(Properties< SLdrMetroidMP1 >().mPatterned), actor,
      CMetroidDataMP1(Properties< SLdrMetroidMP1 >()), kInvalidUniqueId);
}

TUniqueId CMetroidMP1GOC::CreateMetroidGameObject(CStateManager& mgr, bool active, TAreaId areaId,
                                                  const CTransform4f& xf, float scale,
                                                  CPatternedMP1::EFlavorType flavor,
                                                  const CAnimationParametersMP1& animation,
                                                  const CPatternedInfoMP1& info, const CActorParametersMP1& parameters,
                                                  const CMetroidDataMP1& data, const IMP1EntityBaseGOC& parent) {
  NUtilMP1GOC::TConnections connections(parent.GetInstanceData().mConnections);
  CMetroidMP1GOC* const component = NUtilMP1GOC::CreateMP1GOC< CMetroidMP1GOC >(
      mgr, active, areaId, static_cast< NUtilMP1GOC::TConnections&& >(connections));
  if (component == nullptr) {
    return kInvalidUniqueId;
  }
  component->mScale = scale;
  component->mFlavor = flavor;
  component->mAnimation = animation;
  component->mPatternedInfo = info;
  component->mActorParameters = parameters;
  component->mMetroidData = data;
  component->mParentId = parent.GetUniqueId();

  // The parent's audio bus, for this one too.
  const TUniqueId busId = parent.EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xd515e89d));
  if (busId != kInvalidUniqueId) {
    if (const CGameObjectComponent* const parentBus = mgr.ObjectManager().ComponentById(busId)) {
      rstl::auto_ptr< const SGOComponentProperties > properties(
          NEW SLdrAudioBusDriver(SLdrAudioBusDriver::MakeCopy(static_cast< const SLdrAudioBusDriver& >(parentBus->GetProperties()))));
      if (properties.get() != nullptr) {
        const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
        const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
        NUtilMP1GOC::TConnections busConnections(parentBus->GetInstanceData().mConnections);
        SScriptLinkList links(parentBus->GetInstanceData().mLinks);
        SGOComponentInfo busInfo(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::kAOC_Yes,
                                 static_cast< NUtilMP1GOC::TConnections&& >(busConnections),
                                 static_cast< SScriptLinkList&& >(links), properties);
        if (CAudioBusDriverGOC* const bus = NEW CAudioBusDriverGOC(busInfo)) {
          mgr.ObjectManager().RegisterComponent(*bus);
          NUtilMP1GOC::CreateEntityGOCWithSecondaryGOC(mgr, *component, *bus, areaId, active, xf,
                                                       parent.EntityGOC()->GetInstanceData().mConnections);
          return component->GetUniqueId();
        }
      }
    }
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections(parent.EntityGOC()->GetInstanceData().mConnections));
  return component->GetUniqueId();
}

COMPONENT_SIZE(CMetroidMP1GOC)

CGameObjectComponent* LoadMetroidMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMetroidMP1& from = static_cast< const SLdrMetroidMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid() || from.x4e8_ == 1) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMetroidMP1GOC >(in, info);
}
