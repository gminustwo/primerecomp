#include "MetroidPrime/Components/CTimeKeyframeGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/CUVTransformGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimeKeyframe.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSplineMotionLink = {0x39e168d0};
static const NScriptMsg::EScriptLink skTimerLink = {0x80c5d099};
static const NScriptMsg::EScriptLink skColorModifierLink = {0x4a6a6e7d};
static const NScriptMsg::EScriptLink skUVTransformLink = {0xb09cb61b};

COMPONENT_CASTS_SOURCE(CTimeKeyframeGOC, 0xf442a668)

CTimeKeyframeGOC::CTimeKeyframeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mTime(AsReal(Properties< SLdrTimeKeyframe >().x8_)) {}

CTimeKeyframeGOC::~CTimeKeyframeGOC() {}

COMPONENT_TYPE_SOURCE(CTimeKeyframeGOC, 0xf442a668)

COMPONENT_INTERFACE_SOURCE(CTimeKeyframeGOC, 0xf442a668)

void CTimeKeyframeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x7bc3a92:
    OnAction_SetTimePayload(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xd5cc04d:
    OnAction_SaveTimeValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0xa6662db4:
    OnAction_SetTimeAndUpdate(mgr, msg);
    break;
  case 0xa8b07ca9:
    OnAction_SetTimePayloadAndUpdate(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xe31e0e7b:
    OnAction_SetTime(mgr, msg);
    break;
  }
}

void CTimeKeyframeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CTimeKeyframeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CTimeKeyframeGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTimeOnLinkedObjects(mgr, mTime, kULO_No);
  }
}

void CTimeKeyframeGOC::OnAction_SetTimePayload(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTimeOnLinkedObjects(mgr, payload.mValue, kULO_No);
  }
}

void CTimeKeyframeGOC::OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTimeOnLinkedObjects(mgr, mTime, kULO_Yes);
  }
}

void CTimeKeyframeGOC::OnAction_SetTimePayloadAndUpdate(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetTimeOnLinkedObjects(mgr, payload.mValue, kULO_Yes);
  }
}

void CTimeKeyframeGOC::OnAction_SaveTimeValue(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTime = payload.mValue;
  }
}

void CTimeKeyframeGOC::SetTimeOnLinkedObjects(CStateManager& mgr, float time, EUpdateLinkedObjects update) {
  rstl::vector< TUniqueId > ids;
  FindLinkedComponents(mgr.GetObjectManager(), skSplineMotionLink, EComponentInterfaceType(0x2c4f2d31), ids);
  for (const TUniqueId& id : ids) {
    CSplineMotionGOC* motion = static_cast< CSplineMotionGOC* >(mgr.ObjectManager().ComponentById(id));
    const bool external = motion->GetUseExternalTime();
    motion->SetUseExternalTime(mgr, true);
    motion->SetTime(mgr, time, CSplineMotionGOC::ESetTimeMovingDirection(2),
                    CSplineMotionGOC::ESetTimeForceTransformUpdate(update == kULO_Yes));
    motion->SetUseExternalTime(mgr, external);
  }
  FindLinkedComponents(mgr.GetObjectManager(), skTimerLink, EComponentInterfaceType(0x862d63f4), ids);
  for (const TUniqueId& id : ids) {
    static_cast< ITimerGOC* >(mgr.ObjectManager().ComponentById(id))->SetTime(time, mgr);
  }
  FindLinkedComponents(mgr.GetObjectManager(), skColorModifierLink, EComponentInterfaceType(0xb85d6790), ids);
  for (const TUniqueId& id : ids) {
    static_cast< CColorModifierGOC* >(mgr.ObjectManager().ComponentById(id))->SetNewTimeAndColor(mgr, time);
  }
  FindLinkedComponents(mgr.GetObjectManager(), skUVTransformLink, EComponentInterfaceType(0x6302bbb3), ids);
  for (const TUniqueId& id : ids) {
    static_cast< CUVTransformGOC* >(mgr.ObjectManager().ComponentById(id))->SetTimeExternal(mgr, time);
  }
}

COMPONENT_CONSTRUCT(CTimeKeyframeGOC)
COMPONENT_SIZE(CTimeKeyframeGOC)
