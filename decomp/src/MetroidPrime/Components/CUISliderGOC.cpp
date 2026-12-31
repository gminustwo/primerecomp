#include "MetroidPrime/Components/CUISliderGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimatedMeterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUISlider.hpp"
#include "rstl/ncrc_ptr.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Meter = {0xe5680d0e};
static const NScriptMsg::EScriptEvent skSE_CurrentValue = {0x0f86f9ef};

COMPONENT_CASTS_SOURCE(CUISliderGOC, 0x5f0fa37c)

CUISliderGOC::CUISliderGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mMeterId(kInvalidUniqueId)
, mTickCount(0.f) {}

CUISliderGOC::~CUISliderGOC() {}

COMPONENT_TYPE_SOURCE(CUISliderGOC, 0x5f0fa37c)

COMPONENT_INTERFACE_SOURCE(CUISliderGOC, 0x5f0fa37c)

void CUISliderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x34a6ab03:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47d9320a:
    OnAction_NextTick(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x9ce9a81f:
    OnAction_QueryValue(mgr, msg);
    break;
  case 0xaf63fb8b:
    OnAction_PrevTick(mgr, msg);
    break;
  case 0xee287170:
    OnAction_GotoTick(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CUISliderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CUISliderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CUISliderGOC::OnAction_NextTick(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTickCount(mgr, mTickCount + 1.f, true);
  }
}

void CUISliderGOC::OnAction_PrevTick(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetTickCount(mgr, mTickCount - 1.f, true);
  }
}

void CUISliderGOC::OnAction_GotoTick(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  SetTickCount(mgr, payload.mValue, true);
}

void CUISliderGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  SetTickCount(mgr, payload.mValue * Properties< SLdrUISlider >().xc_, false);
}

void CUISliderGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendCurrentValueEvent(mgr);
  }
}

void CUISliderGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mMeterId = FindLinkedComponent(mgr.GetObjectManager(), skSL_Meter, EComponentInterfaceType(0xad2098fa));
}

void CUISliderGOC::SetTickCount(CStateManager& mgr, float count, bool sendEvent) {
  const float rounded = __builtin_floorf(CMath::Clamp(0.f, count, Properties< SLdrUISlider >().xc_) + 0.5f);
  if (rounded == mTickCount) {
    return;
  }
  mTickCount = rounded;
  if (CAnimatedMeterGOC* const meter = AnimatedMeter(mgr, mMeterId)) {
    const float max = Properties< SLdrUISlider >().xc_;
    meter->SetValues(mTickCount, max, max);
  }
  if (sendEvent) {
    SendCurrentValueEvent(mgr);
  }
}

void CUISliderGOC::SendCurrentValueEvent(CStateManager& mgr) {
  rstl::rc_ptr< const SLdrActionPayload > payload;
  if (Properties< SLdrUISlider >().x8_.IsValid()) {
    SLdrGameOptionRealActionPayload value;
    value.x8_ = Properties< SLdrUISlider >().x8_;
    value.xc_ = __builtin_bit_cast(uint, GetCurrentValue());
    payload = AsPayload(rstl::make_ncrc_ptr< SLdrGameOptionRealActionPayload >(rstl::move(value)));
  } else {
    SLdrRealActionPayload value;
    value.mValue = GetCurrentValue();
    payload = AsPayload(rstl::make_ncrc_ptr< SLdrRealActionPayload >(rstl::move(value)));
  }
  QueueScriptMsgs(skSE_CurrentValue, mgr, payload);
}

float CUISliderGOC::GetCurrentValue() {
  return CMath::Clamp(0.f, mTickCount / Properties< SLdrUISlider >().xc_, 1.f);
}

CAnimatedMeterGOC* CUISliderGOC::AnimatedMeter(CStateManager& mgr, TUniqueId id) {
  return CAnimatedMeterGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

COMPONENT_CONSTRUCT(CUISliderGOC)
COMPONENT_SIZE(CUISliderGOC)
