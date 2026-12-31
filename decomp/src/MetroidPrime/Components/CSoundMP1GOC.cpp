#include "MetroidPrime/Components/CSoundMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSoundMP1GOC, 0x46787ddd)

CSoundMP1GOC::CSoundMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSoundMP1GOC::~CSoundMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSoundMP1GOC, 0x46787ddd)

void CSoundMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x669db602:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x8edc8dce:
    OnAction_Stop(mgr, msg);
    break;
  case 0x9c8781fc:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xa93c4dab:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xd01cde83:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSoundMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x669db602};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x9c8781fc};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x8edc8dce};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa93c4dab};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xd01cde83};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSoundMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x669db602:
    return kSM_Activate;
  case 0x8edc8dce:
    return kSM_Stop;
  case 0x9c8781fc:
    return kSM_Deactivate;
  case 0xa93c4dab:
    return kSM_ToggleActive;
  case 0xd01cde83:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSoundMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x550a2bb8};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x5db96126};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSoundMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x550a2bb8:
    return kSS_Active;
  case 0x5db96126:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSoundMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CSoundMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSoundMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSoundMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSoundMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSoundMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSoundMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CSoundMP1GOC)

CGameObjectComponent* LoadSoundMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSoundMP1& from = static_cast< const SLdrSoundMP1& >(*info.mProperties);
  if (from.mSoundId == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSoundMP1GOC >(in, info);
}

void CSoundMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSoundMP1& properties = Properties< SLdrSoundMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Sound), EntityGOC()->Placement().mTransform, properties.mSoundId,
                  properties.mMaxDist, properties.mDistComp, properties.mStartDelay, properties.mMinVol,
                  properties.mVol, 0, properties.mPrio, properties.mPan, 0, properties.mLooped,
                  properties.mNonEmitter, properties.mAutoStart, properties.mOcclusionTest, properties.mAcoustics,
                  properties.mWorldSfx, properties.mAllowDuplicates, properties.mPitch,
                  NAudioManager::EBooleanOverride(properties.x38_), NAudioManager::EBooleanOverride(properties.x3c_),
                  properties.x47_);
}

