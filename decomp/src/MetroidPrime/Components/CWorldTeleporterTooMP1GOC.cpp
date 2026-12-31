#include "MetroidPrime/Components/CWorldTeleporterTooMP1GOC.hpp"

#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWorldTeleporterTooMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CWorldTeleporterTooMP1GOC, 0x2fa104ff)

CWorldTeleporterTooMP1GOC::CWorldTeleporterTooMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWorldTeleporterTooMP1GOC::~CWorldTeleporterTooMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWorldTeleporterTooMP1GOC, 0x2fa104ff)

void CWorldTeleporterTooMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5086c517:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x8da98815:
    OnAction_Stop(mgr, msg);
    break;
  case 0xae6a38ca:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xb45ce97d:
    OnAction_Play(mgr, msg);
    break;
  case 0xb864dbde:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xdf595515:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CWorldTeleporterTooMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xdf595515};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x5086c517};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xb864dbde};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x8da98815};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xae6a38ca};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xb45ce97d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWorldTeleporterTooMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x5086c517:
    return kSM_Deactivate;
  case 0x8da98815:
    return kSM_Stop;
  case 0xae6a38ca:
    return kSM_ToggleActive;
  case 0xb45ce97d:
    return kSM_Play;
  case 0xb864dbde:
    return kSM_SetToZero;
  case 0xdf595515:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWorldTeleporterTooMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x47710aab};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8b8cedf5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWorldTeleporterTooMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x47710aab:
    return kSS_Active;
  case 0x8b8cedf5:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWorldTeleporterTooMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CWorldTeleporterTooMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWorldTeleporterTooMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldTeleporterTooMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrWorldTeleporterTooMP1& properties = Properties< SLdrWorldTeleporterTooMP1 >();
  if (properties.x119_) {
    mEntity.emplace(CEntityInfoMP1(this, kST_WorldTeleporterToo), properties.mWorldId, properties.mAreaId,
                    properties.mSoundId, uchar(properties.mVolume), uchar(properties.mPanning), properties.mFontId,
                    properties.mStringId, properties.mFadeWhite, properties.mCharFadeIn, properties.mCharsPerSecond,
                    properties.mShowDelay, properties.xe0_, properties.x11b_, properties.x10c_, properties.x110_,
                    properties.x114_);
    return;
  }
  const CVector3f scale = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mPlayerScale);
  if (scale.GetZ() == 0.f && scale.GetX() == 0.f && scale.GetY() == 0.f) {
    mEntity.emplace(CEntityInfoMP1(this, kST_WorldTeleporterToo), properties.mWorldId, properties.mAreaId);
    return;
  }
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  // The game hands over the animation before the character; the constructor uses neither.
  mEntity.emplace(CEntityInfoMP1(this, kST_WorldTeleporterToo), properties.mWorldId, properties.mAreaId,
                  animation.GetACSFile(), animation.GetInitialAnimation(), animation.GetCharacter(),
                  NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mPlayerScale), properties.mPlatformModel,
                  NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mPlatformScale), properties.mBackgroundModel,
                  NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mBackgroundScale), properties.mUpElevator,
                  properties.mSoundId, uchar(properties.mVolume), uchar(properties.mPanning));
}

COMPONENT_CONSTRUCT(CWorldTeleporterTooMP1GOC)
COMPONENT_SIZE(CWorldTeleporterTooMP1GOC)
