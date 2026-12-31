#include "MetroidPrime/Components/CCameraHintMP1GOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraHintMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static constexpr float skDegrees = 0.017453292f; // the name is a guess

COMPONENT_CASTS_SOURCE(CCameraHintMP1GOC, 0xad191c7e)

CCameraHintMP1GOC::CCameraHintMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CCameraHintMP1GOC, 0xad191c7e)

void CCameraHintMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x258d8e47:
    OnAction_Follow(mgr, msg);
    break;
  case 0x2795442b:
    OnAction_Increment(mgr, msg);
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
  case 0x588af1a8:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x73175590:
    OnAction_Play(mgr, msg);
    break;
  case 0x780901c1:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xa530e988:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraHintMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x588af1a8};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa530e988};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x780901c1};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0x258d8e47};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x2795442b};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x73175590};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraHintMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x258d8e47:
    return kSM_Follow;
  case 0x2795442b:
    return kSM_Increment;
  case 0x588af1a8:
    return kSM_Activate;
  case 0x73175590:
    return kSM_Play;
  case 0x780901c1:
    return kSM_Decrement;
  case 0xa530e988:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraHintMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x429f5a20};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xea60b45};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraHintMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xea60b45:
    return kSS_Inactive;
  case 0x429f5a20:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraHintMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraHintMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraHintMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraHintMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraHintMP1& properties = Properties< SLdrCameraHintMP1 >();
  const uint flags = NTypedefToMP1Type::SLdrFlags_MP1TypedefToFlags(properties.mOverrideFlags) |
                     uint(properties.mMinDist.mOverride) << 22 | uint(properties.mMaxDist.mOverride) << 23 |
                     uint(properties.mBackwardsDist.mOverride) << 24 | uint(properties.mLookAtOffset.mOverride) << 25 |
                     uint(properties.mChaseLookAtOffset.mOverride) << 26 | uint(properties.mFov.mOverride) << 27 |
                     uint(properties.mAttitudeRange.mOverride) << 28 | uint(properties.mAzimuthRange.mOverride) << 29 |
                     uint(properties.mAnglePerSecond.mOverride) << 30 | uint(properties.mElevation.mOverride) << 31;
  const CTransform4f areaXf = EntityGOC()->GetArea()->GetTransform();
  const CVector3f ballToCam =
      areaXf.Rotate(NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mBallToCam));
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraHint), EntityGOC()->Placement().mTransform, properties.mPriority,
                  CBallCameraMP1::EBallCameraBehaviour(properties.mBehaviour.mBehavior), flags,
                  properties.mMinDist.mDistance, properties.mMaxDist.mDistance, properties.mBackwardsDist.mDistance,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mLookAtOffset.mOffset),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mChaseLookAtOffset.mOffset),
                  ballToCam, properties.mFov.mFov, properties.mAttitudeRange.mRange * skDegrees,
                  properties.mAzimuthRange.mRange * skDegrees, properties.mAnglePerSecond.mAnglePerSecond * skDegrees,
                  properties.mClampVelRange, properties.mClampRotRange * skDegrees, properties.mElevation.mElevation,
                  properties.mInterpolateTime, properties.mClampVelTime, properties.mControlInterpDur, properties.xa8_,
                  properties.xa9_);
}

COMPONENT_CONSTRUCT(CCameraHintMP1GOC)
COMPONENT_SIZE(CCameraHintMP1GOC)
