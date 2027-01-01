#include "MetroidPrime/Components/CAudioSamplerPhaseResponderGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSamplerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioSamplerPhaseResponder.hpp"

static NScriptMsg::EScriptLink skSampler = {0x21ac24ba};

COMPONENT_CASTS_SOURCE(CAudioSamplerPhaseResponderGOC, 0xd54b0dcc)

COMPONENT_TYPE_SOURCE(CAudioSamplerPhaseResponderGOC, 0xd54b0dcc)

CAudioSamplerPhaseResponderGOC::CAudioSamplerPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info), mHasCurves(false), mSampler(uint(-1)) {}

CAudioSamplerPhaseResponderGOC::~CAudioSamplerPhaseResponderGOC() {}

void CAudioSamplerPhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mHasCurves = Properties< SLdrAudioSamplerPhaseResponder >().x8_.GetKnotCount() != 0 ||
               Properties< SLdrAudioSamplerPhaseResponder >().x40_.GetKnotCount() != 0;
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
        TFunctorR< void, CStateManager& >(static_cast< CGameObjectComponent* >(this),
                                           &CAudioSamplerPhaseResponderGOC::AreaLoadedCallback));
  }
}

inline void CAudioSamplerPhaseResponderGOC::FindSampler(CStateManager& mgr) {
  mSampler = FindLinkedObject(mgr.GetObjectManager(), skSampler);
}

void CAudioSamplerPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mSampler == TUniqueId(uint(-1))) {
    FindSampler(mgr);
  }
}

void CAudioSamplerPhaseResponderGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindSampler(mgr);
}

void CAudioSamplerPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                              const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                                              int index, const TTags& tags) {
  if (!IsReallyActive() || !mHasCurves) {
    return;
  }
  if (mSampler == TUniqueId(uint(-1))) {
    FindSampler(mgr);
  }
  CAudioSamplerGOC* const sampler = CAudioSamplerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSampler));
  if (sampler == nullptr) {
    return;
  }
  if (Properties< SLdrAudioSamplerPhaseResponder >().x8_.GetKnotCount() != 0) {
    sampler->SetPitchWheel(Properties< SLdrAudioSamplerPhaseResponder >().x8_.EvaluateAt(phase, nullptr) *
                           Properties< SLdrAudioSamplerPhaseResponder >().x78_);
  }
  if (Properties< SLdrAudioSamplerPhaseResponder >().x40_.GetKnotCount() != 0) {
    sampler->SetVolume(Properties< SLdrAudioSamplerPhaseResponder >().x40_.EvaluateAt(phase, nullptr));
  }
}

void CAudioSamplerPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                         const CDataEnumValue& tag, int index, const TTags& tags) {}

void CAudioSamplerPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive() && mHasCurves) {
    CAudioSamplerPhaseResponderGOC::SetPhase(mgr, 0.f, OriginatorOf(*this), CDataEnumValue::Invalid(), -1, tags);
  }
}

void CAudioSamplerPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CAudioSamplerPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CAudioSamplerPhaseResponderGOC)
COMPONENT_SIZE(CAudioSamplerPhaseResponderGOC)
