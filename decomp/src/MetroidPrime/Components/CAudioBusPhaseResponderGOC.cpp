#include "MetroidPrime/Components/CAudioBusPhaseResponderGOC.hpp"

#include "MetroidPrime/AudioBusDriverUtils.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusPhaseResponder.hpp"

COMPONENT_CASTS_SOURCE(CAudioBusPhaseResponderGOC, 0x62c5d8c7)

COMPONENT_TYPE_SOURCE(CAudioBusPhaseResponderGOC, 0x62c5d8c7)

CAudioBusPhaseResponderGOC::CAudioBusPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mInstalled(false)
, mEnabled(Properties< SLdrAudioBusPhaseResponder >().x34_)
, mArmed(false)
, mPhase(0.f) {}

CAudioBusPhaseResponderGOC::~CAudioBusPhaseResponderGOC() {}

void CAudioBusPhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  LoadAudioBusSets();
  if (mEnabled) {
    InstallOverrides();
  }
}

void CAudioBusPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mEnabled) {
      InstallOverrides();
    }
  } else {
    RemoveOverrides();
  }
}

void CAudioBusPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveOverrides();
}

void CAudioBusPhaseResponderGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = true;
    InstallOverrides();
  }
}

void CAudioBusPhaseResponderGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RemoveOverrides();
    mEnabled = false;
  }
}

void CAudioBusPhaseResponderGOC::OnAction_ArmSampling(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mArmed = true;
  }
}

void CAudioBusPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                          const CDataEnumValue& tag, int index, const TTags& tags) {
  if (!IsReallyActive()) {
    return;
  }
  switch (int(Properties< SLdrAudioBusPhaseResponder >().mAudioPhaseSampleMode)) {
  case 0:
    UpdatePhase(phase);
    break;
  case 1:
    if (mArmed) {
      UpdatePhase(phase);
      mArmed = false;
    }
    break;
  }
}

void CAudioBusPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                     const CDataEnumValue& tag, int index, const TTags& tags) {}

void CAudioBusPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  UpdatePhase(0.f);
}

void CAudioBusPhaseResponderGOC::LoadAudioBusSets() {
  const TSLdrVector< SLdrAudioBusDriverSettings >& all = Properties< SLdrAudioBusPhaseResponder >().x8_;
  mBusses.clear();
  mOwnBusses.clear();
  mBusses.reserve(ulong(long(all.size())));
  mOwnBusses.reserve(ulong(long(all.size())));
  for (const SLdrAudioBusDriverSettings& settings : all) {
    CAudioManager::TBusses busses;
    CAudioManager::TBusses ownBusses;
    AddAudioBusDriverSettingsBuses(settings, busses, ownBusses);
    mBusses.push_back(busses);
    mOwnBusses.push_back(ownBusses);
  }
}

void CAudioBusPhaseResponderGOC::InstallOverrides() {
  if (mInstalled || !CAudioManager::HasAudioBusHierarchy()) {
    return;
  }
  const int count = Properties< SLdrAudioBusPhaseResponder >().x8_.size();
  for (int i = 0; i < count; ++i) {
    const SLdrAudioBusDriverSettings& settings = Properties< SLdrAudioBusPhaseResponder >().x8_[i];
    CAudioManager::AddAudioBusOverride(GetUniqueId().Value(), uint(settings.x1fc_), settings.x1f0_, settings.x1f4_,
                                       NAxal::EAudioBusDriverPolicy(settings.mAudioBusDriverPolicy), mBusses[i],
                                       mOwnBusses[i], EntityGOC()->GetInstanceData().mEditorId, EntityGOC()->GetAreaAssetId());
  }
  mInstalled = true;
}

void CAudioBusPhaseResponderGOC::RemoveOverrides() {
  if (mInstalled) {
    CAudioManager::RemoveAudioBusOverrides(GetUniqueId().Value());
    mInstalled = false;
  }
}

void CAudioBusPhaseResponderGOC::UpdatePhase(float phase) {
  if (mInstalled) {
    const int count = Properties< SLdrAudioBusPhaseResponder >().x8_.size();
    for (int i = 0; i < count; ++i) {
      SendAudioBusDriverSettings(Properties< SLdrAudioBusPhaseResponder >().x8_[i], GetUniqueId().Value(), mBusses[i],
                                 phase);
    }
  }
  mPhase = phase;
}

void CAudioBusPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x92ed9407:
    OnAction_Disable(mgr, msg);
    break;
  case 0xa009554c:
    OnAction_ArmSampling(mgr, msg);
    break;
  case 0xe8ee2f17:
    OnAction_Enable(mgr, msg);
    break;
  }
}

void CAudioBusPhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

COMPONENT_CONSTRUCT(CAudioBusPhaseResponderGOC)
COMPONENT_SIZE(CAudioBusPhaseResponderGOC)
