#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"

#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseRelay.hpp"

static const NScriptMsg::EScriptLink skSL_PhaseDriven = {0x18cf32c3}; // the name is a guess

COMPONENT_CASTS_SOURCE(CPhaseRelayGOC, 0xc04d4753)

COMPONENT_TYPE_SOURCE(CPhaseRelayGOC, 0xc04d4753)

void CPhaseRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CPhaseRelayGOC::CPhaseRelayGOC(SGOComponentInfo& info) : IPhaseResponderGOC(info) , mExternallyDriven(false) ,
                               mIndex(-1) ,
                                      mCondition(ITagCondition::BuildFromScriptData( InterfaceOf< SLdrITagCondition >(Properties< SLdrPhaseRelay >().x8_))) {}

CPhaseRelayGOC::~CPhaseRelayGOC() {}

void CPhaseRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mExternallyDriven) {
    SetUseExternalTimeOnPhaseDrivenObjects(mgr, false);
  }
}

void CPhaseRelayGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CachePhaseDrivenObjects(mgr);
  if (IsReallyActive() && mExternallyDriven) {
    SetUseExternalTimeOnPhaseDrivenObjects(mgr, true);
    mPhaseUtil.ResetCachedEntries(mgr, *this, Properties< SLdrPhaseRelay >().x18_);
  }
}

void CPhaseRelayGOC::CachePhaseDrivenObjects(CStateManager& mgr) {
  mPhaseUtil.ClearCachedEntries();
  mPhaseUtil.AddCacheEntriesByLink(mgr, *this, skSL_PhaseDriven);
}

void CPhaseRelayGOC::SetUseExternalTimeOnPhaseDrivenObjects(CStateManager& mgr, bool use) {
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, use, mIndex, Properties< SLdrPhaseRelay >().x18_);
}

void CPhaseRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mExternallyDriven) {
    SetUseExternalTimeOnPhaseDrivenObjects(mgr, IsReallyActive());
  }
}

void CPhaseRelayGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                              const CDataEnumValue& tag, int index, const TTags& tags) {
  if (!IsReallyActive() || mCondition.get() == nullptr || !mCondition->Evaluate(tags)) {
    return;
  }
  if (Properties< SLdrPhaseRelay >().x7d_) {
    phase = Properties< SLdrPhaseRelay >().mSpline.EvaluateAt(phase, nullptr);
  }
  if (Properties< SLdrPhaseRelay >().x7c_) {
    index = Properties< SLdrPhaseRelay >().x78_;
  }
  mIndex = index;
  mPhaseUtil.SetPhaseOnCachedEntries(mgr, *this, phase, originator, index, Properties< SLdrPhaseRelay >().x18_);
}

void CPhaseRelayGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag,
                                         int index, const TTags& tags) {
  const bool before = mExternallyDriven;
  if (mCondition.get() != nullptr && mCondition->Evaluate(tags)) {
    if (Properties< SLdrPhaseRelay >().x7c_) {
      index = Properties< SLdrPhaseRelay >().x78_;
    }
    mIndex = index;
    mExternallyDriven = driven == kED_Yes;
  }
  if (IsReallyActive() && mExternallyDriven != before) {
    SetUseExternalTimeOnPhaseDrivenObjects(mgr, mExternallyDriven);
  }
}

void CPhaseRelayGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive() && mCondition.get() != nullptr && mCondition->Evaluate(tags)) {
    mPhaseUtil.ResetCachedEntries(mgr, *this, Properties< SLdrPhaseRelay >().x18_);
  }
}

COMPONENT_CONSTRUCT(CPhaseRelayGOC)
COMPONENT_SIZE(CPhaseRelayGOC)
