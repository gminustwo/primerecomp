#include "MetroidPrime/Components/CThardusMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrThardusMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skStartedCombat = {0x6669953a};
static const NScriptMsg::EScriptEvent skRolling[2] = {{0x55cf637e}, {0x750e6318}}; // yes, no
static const NScriptMsg::EScriptEvent skBigThermalFlash[2] = {{0x20946b71}, {0x960d58fb}};
static const NScriptMsg::EScriptEvent skSummonIceStorm[2] = {{0x9983b0c1}, {0xd5ab7391}};
static const NScriptMsg::EScriptEvent skUnsummonIceStorm[2] = {{0xacb6124e}, {0x5e4c4bbf}};

COMPONENT_CASTS_SOURCE(CThardusMP1GOC, 0xeaa40b01)

CThardusMP1GOC::CThardusMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CThardusMP1GOC::~CThardusMP1GOC() {}

COMPONENT_TYPE_SOURCE(CThardusMP1GOC, 0xeaa40b01)

void CThardusMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xf90a4bc:
    OnAction_Follow(mgr, msg);
    break;
  case 0x3671c1df:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x43c6a4dd:
    OnAction_SetToMax(mgr, msg);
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
  case 0x66c4be31:
    OnAction_Reset(mgr, msg);
    break;
  case 0x856a52bd:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xb616c01b:
    OnAction_Play(mgr, msg);
    break;
  case 0xc622727f:
    OnAction_Action(mgr, msg);
    break;
  case 0xd89963ed:
    OnAction_Stop(mgr, msg);
    break;
  case 0xe5673a88:
    OnAction_Open(mgr, msg);
    break;
  case 0xfe773ba0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CThardusMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x856a52bd};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfe773ba0};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0xf90a4bc};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0xe5673a88};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x66c4be31};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0x43c6a4dd};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xd89963ed};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3671c1df};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xc622727f};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xb616c01b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CThardusMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xf90a4bc:
    return kSM_Follow;
  case 0x3671c1df:
    return kSM_ToggleActive;
  case 0x43c6a4dd:
    return kSM_SetToMax;
  case 0x66c4be31:
    return kSM_Reset;
  case 0x856a52bd:
    return kSM_Activate;
  case 0xb616c01b:
    return kSM_Play;
  case 0xc622727f:
    return kSM_Action;
  case 0xd89963ed:
    return kSM_Stop;
  case 0xe5673a88:
    return kSM_Open;
  case 0xfe773ba0:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CThardusMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x2c7146e6};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xf3c50b28};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x734df1c1};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x92d4f84c};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0xcb352d23};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x888528c2};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x895ef735};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xae55c34f};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xf99023d5};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x7c7fe10d};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x685dbaef};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x434bd7ad};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CThardusMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2c7146e6:
    return kSS_Active;
  case 0x434bd7ad:
    return kSS_DeathRattle;
  case 0x685dbaef:
    return kSS_Play;
  case 0x734df1c1:
    return kSS_Entered;
  case 0x7c7fe10d:
    return kSS_DeactivateState;
  case 0x888528c2:
    return kSS_Zero;
  case 0x895ef735:
    return kSS_Retreat;
  case 0x92d4f84c:
    return kSS_Inactive;
  case 0xae55c34f:
    return kSS_Patrol;
  case 0xcb352d23:
    return kSS_MaxReached;
  case 0xf3c50b28:
    return kSS_Arrived;
  case 0xf99023d5:
    return kSS_Dead;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CThardusMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Entered:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_Play:
  case kSS_DeathRattle:
    return true;
  default:
    return false;
  }
}

void CThardusMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CThardusMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThardusMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CScale3f scale(EntityGOC()->Placement().mScale);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(
      Properties< SLdrThardusMP1 >().mPatterned);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrThardusMP1 >().mActorInformation);
  const CAnimationParametersMP1& animation = patterned.GetAnimationParameters();
  const CAnimResMPT animRes(animation.GetACSFile(), scale, animation.GetCharacter(), animation.GetInitialAnimation(),
                            true);
  const CModelDataMP1 model(mgr, *this, animRes, CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const SLdrThardusMP1& properties = Properties< SLdrThardusMP1 >();
  const CObjectId frozen1 = properties.x480_;
  const CObjectId frozen2 = properties.x490_;
  const CObjectId frozen3 = properties.x4a0_;
  const CObjectId frozen4 = properties.x4b0_;
  const SPlayerFrozenStateDataShip1 frozenState(frozen1, frozen2, frozen3, frozen4);
  rstl::vector< CModelDataMP1 > phazonModels;
  rstl::vector< CModelDataMP1 > rockModels;
  rockModels.reserve(7);
  phazonModels.reserve(7);
  const CModelLightingDataMP1 lighting = CModelLightingDataMP1::FromParams(actor);
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x370_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x390_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x380_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x3a0_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x3b0_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x3c0_, scale), lighting));
  rockModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x3d0_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x300_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x320_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x310_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x330_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x340_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x350_, scale), lighting));
  phazonModels.push_back(CModelDataMP1(*this, CStaticResMPT(properties.x360_, scale), lighting));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_Thardus), EntityGOC()->Placement().mTransform, model, actor,
                  patterned, properties.x548_, phazonModels, rockModels, properties.x3e0_, properties.x3f0_,
                  properties.x400_, properties.x410_, properties.x530_, properties.x534_, properties.x538_,
                  properties.x53c_, properties.x540_, properties.x544_, properties.x420_, properties.x430_,
                  properties.x440_, properties.x450_, properties.x460_, properties.x470_, frozenState,
                  properties.x4c0_, properties.x4d0_, properties.x4e0_, properties.x4f0_, properties.x500_,
                  properties.x510_, properties.x520_);
}

COMPONENT_SIZE(CThardusMP1GOC)

CGameObjectComponent* LoadThardusMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrThardusMP1& from = static_cast< const SLdrThardusMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CThardusMP1GOC >(in, info);
}

void CThardusMP1GOC::StartedCombat(const CStateManager& mgr) { QueueScriptMsgs(skStartedCombat, mgr); }

void CThardusMP1GOC::RollingChanged(const CStateManager& mgr, bool rolling) {
  QueueScriptMsgs(rolling ? skRolling[0] : skRolling[1], mgr);
}

void CThardusMP1GOC::BigThermalFlashChanged(const CStateManager& mgr, bool flashing) {
  QueueScriptMsgs(flashing ? skBigThermalFlash[0] : skBigThermalFlash[1], mgr);
}

void CThardusMP1GOC::SummonIceStormChanged(const CStateManager& mgr, bool summoning) {
  QueueScriptMsgs(summoning ? skSummonIceStorm[0] : skSummonIceStorm[1], mgr);
}

void CThardusMP1GOC::UnsummonIceStormChanged(const CStateManager& mgr, bool unsummoning) {
  QueueScriptMsgs(unsummoning ? skUnsummonIceStorm[0] : skUnsummonIceStorm[1], mgr);
}
