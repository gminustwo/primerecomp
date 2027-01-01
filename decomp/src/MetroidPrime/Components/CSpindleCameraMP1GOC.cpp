#include "MetroidPrime/Components/CSpindleCameraMP1GOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpindleCameraMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// What goes in is an angle for some of the types, in degrees.
static CSpindleCameraInterpolantMP1 MakeInterpolant(const SLdrAngularSpeed2_MP1Typedef& from) {
  const CSpindleCameraInterpolantMP1::EInterpolateType type =
      CSpindleCameraInterpolantMP1::EInterpolateType(from.mInput);
  const CSpindleCameraInterpolantMP1::EInterpolateFlags flags = CSpindleCameraInterpolantMP1::EInterpolateFlags(
      NTypedefToMP1Type::SLdrInterpolateFlags_MP1TypedefToFlags(from.mInterpolateFlags));
  float lowIn = from.mLowIn;
  float highIn = from.mHighIn;
  if (type >= CSpindleCameraInterpolantMP1::EInterpolateType(3) &&
      type <= CSpindleCameraInterpolantMP1::EInterpolateType(5)) {
    lowIn *= CMath::skPi / 180.f;
    highIn *= CMath::skPi / 180.f;
  }
  return CSpindleCameraInterpolantMP1(type, flags, from.mLowOut, from.mHighOut, lowIn, highIn);
}

COMPONENT_CASTS_SOURCE(CSpindleCameraMP1GOC, 0x36b8d0d0)

CSpindleCameraMP1GOC::CSpindleCameraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpindleCameraMP1GOC::~CSpindleCameraMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpindleCameraMP1GOC, 0x36b8d0d0)

void CSpindleCameraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x48c6efc:
    OnAction_Increment(mgr, msg);
    break;
  case 0x24a1f81f:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x25e437b9:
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
  case 0xc9f79b43:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xdd7d3290:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSpindleCameraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xc9f79b43};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xdd7d3290};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x24a1f81f};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x48c6efc};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x25e437b9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpindleCameraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x48c6efc:
    return kSM_Increment;
  case 0x24a1f81f:
    return kSM_Decrement;
  case 0x25e437b9:
    return kSM_ToggleActive;
  case 0xc9f79b43:
    return kSM_Activate;
  case 0xdd7d3290:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpindleCameraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x7767e91d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xe4f2ebb4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpindleCameraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x7767e91d:
    return kSS_Active;
  case 0xe4f2ebb4:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpindleCameraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CSpindleCameraMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpindleCameraMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpindleCameraMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpindleCameraMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpindleCameraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpindleCameraMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpindleCameraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const uint flags = NTypedefToMP1Type::SLdrFlags9_MP1TypedefToFlags(Properties< SLdrSpindleCameraMP1 >().mFlags);
  const float hintToCamDistMin = Properties< SLdrSpindleCameraMP1 >().mHintToCamDistMin;
  const float hintToCamDistMax = Properties< SLdrSpindleCameraMP1 >().mHintToCamDistMax;
  const float hintToCamVOffMin = Properties< SLdrSpindleCameraMP1 >().mHintToCamVOffMin;
  const float hintToCamVOffMax = Properties< SLdrSpindleCameraMP1 >().mHintToCamVOffMax;
  CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVel =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg1);
  targetHintToCamDeltaAngleVel.ConvertToRadians();
  CSpindleCameraInterpolantMP1 deltaAngleScaleWithCamDist =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg2);
  CSpindleCameraInterpolantMP1 hintToCamDist =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg3);
  CSpindleCameraInterpolantMP1 distOffsetFromBallDist =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg4);
  CSpindleCameraInterpolantMP1 hintBallToCamAzimuth =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg5);
  hintBallToCamAzimuth.ConvertToRadians();
  CSpindleCameraInterpolantMP1 unused =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg6);
  unused.ConvertToRadians();
  CSpindleCameraInterpolantMP1 maxHintBallToCamAzimuth =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg7);
  maxHintBallToCamAzimuth.ConvertToRadians();
  CSpindleCameraInterpolantMP1 camLookRelAzimuth =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg8);
  camLookRelAzimuth.ConvertToRadians();
  CSpindleCameraInterpolantMP1 lookPosYOffset =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg9);
  CSpindleCameraInterpolantMP1 camPosYOffset =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg10);
  CSpindleCameraInterpolantMP1 clampedAzimuthFromHintDir =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg11);
  clampedAzimuthFromHintDir.ConvertToRadians();
  CSpindleCameraInterpolantMP1 dampingAzimuthSpeed =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg12);
  dampingAzimuthSpeed.ConvertToRadians();
  CSpindleCameraInterpolantMP1 targetHintToCamDeltaAngleVelRange =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg13);
  targetHintToCamDeltaAngleVelRange.ConvertToRadians();
  CSpindleCameraInterpolantMP1 deleteHintBallDist =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg14);
  CSpindleCameraInterpolantMP1 recoverClampedAzimuthFromHintDir =
      MakeInterpolant(Properties< SLdrSpindleCameraMP1 >().mSeg15);
  recoverClampedAzimuthFromHintDir.ConvertToRadians();
  const CCameraManagerMP1& cameras = *GameLogicMP1(mgr).GetCameraManager();
  mEntity.emplace(CEntityInfoMP1(this, kST_SpindleCamera), EntityGOC()->Placement().mTransform, flags, hintToCamDistMin,
                  hintToCamDistMax, hintToCamVOffMin, hintToCamVOffMax, cameras.GetDefaultNearClipDistance(),
                  cameras.GetDefaultFarClipDistance(), targetHintToCamDeltaAngleVel,
                  deltaAngleScaleWithCamDist,
                  hintToCamDist,
                  distOffsetFromBallDist,
                  hintBallToCamAzimuth,
                  unused,
                  maxHintBallToCamAzimuth,
                  camLookRelAzimuth,
                  lookPosYOffset,
                  camPosYOffset,
                  clampedAzimuthFromHintDir,
                  dampingAzimuthSpeed,
                  targetHintToCamDeltaAngleVelRange,
                  deleteHintBallDist,
                  recoverClampedAzimuthFromHintDir);
}

COMPONENT_CONSTRUCT(CSpindleCameraMP1GOC)
COMPONENT_SIZE(CSpindleCameraMP1GOC)
