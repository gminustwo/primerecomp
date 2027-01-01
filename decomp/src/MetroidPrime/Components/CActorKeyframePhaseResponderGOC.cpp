#include "MetroidPrime/Components/CActorKeyframePhaseResponderGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorKeyframeGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorKeyframePhaseResponder.hpp"

static const NScriptMsg::EScriptLink skKeyframe = {0x81ae253e}; // the name is a guess

COMPONENT_CASTS_SOURCE(CActorKeyframePhaseResponderGOC, 0x35fa03a6)

COMPONENT_TYPE_SOURCE(CActorKeyframePhaseResponderGOC, 0x35fa03a6)

void CActorKeyframePhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CActorKeyframePhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CActorKeyframePhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CActorKeyframePhaseResponderGOC::CActorKeyframePhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CActorKeyframePhaseResponderGOC::Think)
, mKeyframeId(kInvalidUniqueId)
, mPhase(0.f)
, mDriven(false)
, mAnimId(-1) {}

CActorKeyframePhaseResponderGOC::~CActorKeyframePhaseResponderGOC() {}

void CActorKeyframePhaseResponderGOC::Think(CStateManager& mgr, float dt) {
  if (mDriven) {
    CActorKeyframeGOC* const keyframe = CActorKeyframeGOC::CastToPtr(mgr.ObjectManager().ComponentById(mKeyframeId));
    if (keyframe == nullptr) {
      return;
    }
    if (int(Properties< SLdrActorKeyframePhaseResponder >().x8_) == keyframe->GetCurrentIndex() &&
        keyframe->GetAnimIdOfRightMostAnim(mgr) == mAnimId) {
      keyframe->SetPhaseForCurrentAnimation(mgr, mPhase);
      return;
    }
    mDriven = false;
  }
  mThinkSlot.SetActive(false);
}

void CActorKeyframePhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mKeyframeId = FindLinkedComponent(mgr.ObjectManager(), skKeyframe, EComponentInterfaceType(0x1fb9af22));
}

void CActorKeyframePhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mDriven);
}

void CActorKeyframePhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mPhase = phase;
    CActorKeyframeGOC* const keyframe = CActorKeyframeGOC::CastToPtr(mgr.ObjectManager().ComponentById(mKeyframeId));
    if (keyframe != nullptr && mDriven && keyframe->GetAnimIdOfRightMostAnim(mgr) == mAnimId) {
      keyframe->SetPhaseForCurrentAnimation(mgr, mPhase);
    }
  }
}

void CActorKeyframePhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) {
  if (!IsReallyActive()) {
    return;
  }
  if (driven == kED_Yes) {
    if (CActorKeyframeGOC* const keyframe =
            CActorKeyframeGOC::CastToPtr(mgr.ObjectManager().ComponentById(mKeyframeId))) {
      keyframe->StartPhaseDrivenAnimation(mgr, Properties< SLdrActorKeyframePhaseResponder >().x8_, OriginatorOf(*this));
      mAnimId = keyframe->GetAnimIdOfRightMostAnim(mgr);
      mDriven = true;
    }
  } else if (mDriven) {
    mThinkSlot.SetActive(true);
  }
}

void CActorKeyframePhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    CActorKeyframePhaseResponderGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(kInvalidUniqueId), CDataEnumValue::Invalid(), -1, tags);
  }
}

COMPONENT_CONSTRUCT(CActorKeyframePhaseResponderGOC)
COMPONENT_SIZE(CActorKeyframePhaseResponderGOC)
