#include "MetroidPrime/Components/CRealValueRelayGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealValueRelay.hpp"

// The name is a guess.
static const NScriptMsg::EScriptLink skSL_Driven = {0x7c427343};

COMPONENT_CASTS_SOURCE(CRealValueRelayGOC, 0x63dd6841)

COMPONENT_TYPE_SOURCE(CRealValueRelayGOC, 0x63dd6841)

void CRealValueRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRealValueRelayGOC::CRealValueRelayGOC(SGOComponentInfo& info)
: IRealValueResponderGOC(info)
, mExternallyDriven(false)
, mIndex(-1)
, mCondition(
      ITagCondition::BuildFromScriptData(InterfaceOf< SLdrITagCondition >(Properties< SLdrRealValueRelay >().x8_))) {}

CRealValueRelayGOC::~CRealValueRelayGOC() {}

void CRealValueRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mExternallyDriven) {
    SetUseExternalTimeOnDrivenObjects(mgr, false);
  }
}

void CRealValueRelayGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CacheDrivenObjects(mgr);
  if (IsReallyActive() && mExternallyDriven) {
    SetUseExternalTimeOnDrivenObjects(mgr, true);
    mDriver.ResetCachedEntries(mgr, *this, Properties< SLdrRealValueRelay >().x18_);
  }
}

void CRealValueRelayGOC::CacheDrivenObjects(CStateManager& mgr) {
  mDriver.ClearCachedEntries();
  mDriver.AddCacheEntriesByLink(mgr, *this, skSL_Driven);
}

void CRealValueRelayGOC::SetUseExternalTimeOnDrivenObjects(CStateManager& mgr, bool use) {
  mDriver.SetUseExternalTimeOnCachedEntries(mgr, use, mIndex, Properties< SLdrRealValueRelay >().x18_);
}

void CRealValueRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mExternallyDriven) {
    SetUseExternalTimeOnDrivenObjects(mgr, IsReallyActive());
  }
}

void CRealValueRelayGOC::SetRealValue(CStateManager& mgr, float value, const NScriptMsg::SOriginator& originator,
                                      int index, const TTags& tags) {
  if (IsReallyActive() && mCondition.get() != nullptr && mCondition->Evaluate(tags)) {
    const SLdrRealValueRelay& data = Properties< SLdrRealValueRelay >();
    if (data.x44_) {
      index = data.x40_;
    }
    mIndex = index;
    mDriver.SetRealValueOnCachedEntries(mgr, value, originator, index, data.x18_);
  }
}

void CRealValueRelayGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, int index,
                                             const TTags& tags) {
  const bool before = mExternallyDriven;
  if (mCondition.get() != nullptr && mCondition->Evaluate(tags)) {
    if (Properties< SLdrRealValueRelay >().x44_) {
      index = Properties< SLdrRealValueRelay >().x40_;
    }
    mIndex = index;
    mExternallyDriven = driven == kED_Yes;
  }
  if (IsReallyActive() && mExternallyDriven != before) {
    SetUseExternalTimeOnDrivenObjects(mgr, mExternallyDriven);
  }
}

void CRealValueRelayGOC::ResetRealValue(CStateManager& mgr, const TTags& tags) {
  if (IsReallyActive() && mCondition.get() != nullptr && mCondition->Evaluate(tags)) {
    mDriver.ResetCachedEntries(mgr, *this, Properties< SLdrRealValueRelay >().x18_);
  }
}

COMPONENT_CONSTRUCT(CRealValueRelayGOC)
COMPONENT_SIZE(CRealValueRelayGOC)
