#include "MetroidPrime/Components/CDroneMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDroneMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_ShieldDriver = {0x257df79d};
static const EComponentInterfaceType skRealNumberDriverInterface = EComponentInterfaceType(0xe1684060);

COMPONENT_CASTS_SOURCE(CDroneMP1GOC, 0x50b7576d)

CDroneMP1GOC::CDroneMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDroneMP1GOC::~CDroneMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDroneMP1GOC, 0x50b7576d)

void CDroneMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xa911d14:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x15254c74:
    OnAction_ToggleActive(mgr, msg);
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
  case 0x8b23a9f0:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xac37fa22:
    OnAction_Play(mgr, msg);
    break;
  case 0xc7abe017:
    OnAction_Alert(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDroneMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8b23a9f0};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa911d14};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x15254c74};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xac37fa22};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0xc7abe017};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDroneMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xa911d14:
    return kSM_Deactivate;
  case 0x15254c74:
    return kSM_ToggleActive;
  case 0x8b23a9f0:
    return kSM_Activate;
  case 0xac37fa22:
    return kSM_Play;
  case 0xc7abe017:
    return kSM_Alert;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDroneMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xfec25479};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd8c8de0b};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xa95e1959};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x1a5a07bd};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0x77beae4d};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x30ea1d80};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x6dcf72fb};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xe02f125d};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x28db3e68};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x367e9794};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x75e2db32};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xe31a67b4};
  case kSS_MassiveFrozenDeath:
    return NScriptMsg::EScriptEvent{0xe361eec2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDroneMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1a5a07bd:
    return kSS_Attack;
  case 0x28db3e68:
    return kSS_DeactivateState;
  case 0x30ea1d80:
    return kSS_Retreat;
  case 0x367e9794:
    return kSS_MassiveDeath;
  case 0x6dcf72fb:
    return kSS_Patrol;
  case 0x75e2db32:
    return kSS_DeathRattle;
  case 0x77beae4d:
    return kSS_CloseIn;
  case 0xa95e1959:
    return kSS_Zero;
  case 0xd8c8de0b:
    return kSS_Inactive;
  case 0xe02f125d:
    return kSS_Dead;
  case 0xe31a67b4:
    return kSS_AboutToMassivelyDie;
  case 0xe361eec2:
    return kSS_MassiveFrozenDeath;
  case 0xfec25479:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDroneMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_MassiveFrozenDeath:
    return true;
  default:
    return false;
  }
}

void CDroneMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDroneMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDroneMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDroneMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDroneMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDroneMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDroneMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrDroneMP1 >().mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrDroneMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CObjectId areaId = info.mArea->GetAssetId();
  const rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > flare1 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(areaId, Properties< SLdrDroneMP1 >().x3b0_);
  const rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > flare2 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(areaId, Properties< SLdrDroneMP1 >().x3dc_);
  const rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > flare3 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(areaId, Properties< SLdrDroneMP1 >().x408_);
  const rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > flare4 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(areaId, Properties< SLdrDroneMP1 >().x434_);
  const rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > flare5 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(areaId, Properties< SLdrDroneMP1 >().x460_);
  rstl::vector< CVisorFlareMP1::CFlareDefMP1 > flares;
  flares.reserve(5);
  if (flare1.valid()) {
    flares.push_back(*flare1);
  }
  if (flare2.valid()) {
    flares.push_back(*flare2);
  }
  if (flare3.valid()) {
    flares.push_back(*flare3);
  }
  if (flare4.valid()) {
    flares.push_back(*flare4);
  }
  if (flare5.valid()) {
    flares.push_back(*flare5);
  }
  rstl::single_ptr< CParticleGen > effect;
  if (Properties< SLdrDroneMP1 >().x8_ != CObjectId::Invalid()) {
    mParticleData.SetupProxy(mgr, *this);
    effect.reset(NEffectUtils::construct_effect(Properties< SLdrDroneMP1 >().x8_, mgr, *this, mParticleData.mData,
                                                nullptr, NRenderGOC::ERenderTargetScene(0)));
  }
  const SLdrDroneMP1& properties = Properties< SLdrDroneMP1 >();
  mEntity.emplace(CPatternedMP1::EFlavorType(properties.x4dc_), CEntityInfoMP1(this, kST_Drone),
                  EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  CPatternedMP1::kMT_Flyer, CPatternedMP1::kCT_One, CBodyStateInfoMP1::kBT_Pitchable,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x360_), properties.x18_,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x388_), properties.x4e0_,
                  properties.x38_, flares, properties.x4e8_, properties.x4ec_, properties.x4f0_, properties.x4f4_,
                  properties.x4f8_, properties.x4fc_, properties.x500_, properties.x504_, properties.x508_,
                  properties.x50c_, properties.x510_, properties.x514_, properties.x518_, properties.x51c_,
                  properties.x520_, properties.x524_, properties.x528_, properties.x52c_, properties.x530_,
                  properties.x48_, properties.x534_, properties.x538_, properties.x540_, properties.x53c_,
                  properties.x58_, properties.x544_, properties.x48c_, properties.x49c_, properties.x4ac_,
                  properties.x4bc_, properties.x4cc_, static_cast< rstl::single_ptr< CParticleGen >&& >(effect));
}

void CDroneMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetShieldDriverId(
        FindLinkedComponent(mgr.GetObjectManager(), skSL_ShieldDriver, skRealNumberDriverInterface));
  }
}

COMPONENT_SIZE(CDroneMP1GOC)

CGameObjectComponent* LoadDroneMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrDroneMP1& from = static_cast< const SLdrDroneMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (gpResourceFactory->GetTypeById(patterned.GetAnimationParameters().GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CDroneMP1GOC >(in, info);
}
