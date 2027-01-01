#include "MetroidPrime/Components/CTimeDilationGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTimeDilation.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_TimeScaleBegun = {0x63a0343d};
static const NScriptMsg::EScriptEvent skSE_TimeScaleEnded = {0xc2bafca9};
static const NScriptMsg::EScriptEvent skSE_RequestComplete = {0x8300c641};
static const NScriptMsg::EScriptEvent skSE_RequestCanceled = {0xfbbbe443};

COMPONENT_CASTS_SOURCE(CTimeDilationGOC, 0x3ec5d79a)

CTimeDilationGOC::CTimeDilationGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mData(SLdrTimeDilationData::MakeCopy(Properties< SLdrTimeDilation >().mTimeDilationData))
, mRequestId(0)
, mDataSet(false) {}

COMPONENT_TYPE_SOURCE(CTimeDilationGOC, 0x3ec5d79a)

COMPONENT_INTERFACE_SOURCE(CTimeDilationGOC, 0x3ec5d79a)

void CTimeDilationGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x72d65e8e:
    OnAction_CancelTimeScale(mgr, msg);
    break;
  case 0x8e36b31f:
    OnAction_EndTimeScale(mgr, msg);
    break;
  case 0xc1c75d5c:
    OnAction_BeginTimeScale(mgr, msg);
    break;
  }
}

CTimeDilationGOC::~CTimeDilationGOC() {}

void CTimeDilationGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRequestId != 0) {
    mgr.BlendOutTimeScale(mRequestId);
    mRequestId = 0;
  }
}

void CTimeDilationGOC::OnAction_BeginTimeScale(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    BeginTimeScale(mgr);
  }
}

void CTimeDilationGOC::OnAction_EndTimeScale(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EndTimeScale(mgr);
  }
}

void CTimeDilationGOC::OnAction_CancelTimeScale(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopTimeScale(mgr);
  }
}

void CTimeDilationGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && Properties< SLdrTimeDilation >().x18_) {
    BeginTimeScale(mgr);
  }
}

void CTimeDilationGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (Properties< SLdrTimeDilation >().x18_) {
      BeginTimeScale(mgr);
    }
  } else {
    EndTimeScale(mgr);
  }
}

void CTimeDilationGOC::BeginTimeScale(CStateManager& mgr) {
  if (mRequestId != 0) {
    const int state = mgr.GetTimeScaleState(mRequestId);
    if (state == 2 || state == -1) {
      mRequestId = 0;
    }
  }
  if (mRequestId != 0) {
    return;
  }
  mRequestId = mgr.StartTimeScale(mData.x0_, mData.x4_, mData.x8_, mData.xc_);
  mOnRequestCompleteSlot = mgr.ConnectToOnRequestCompleteSignal(
      mRequestId, TFunctorR< void, CStateManager&, CTimeScaleRequest::ERequestCompletionReason >(
                      this, &CTimeDilationGOC::OnRequestComplete));
  QueueScriptMsgs(skSE_TimeScaleBegun, mgr);
}

void CTimeDilationGOC::EndTimeScale(CStateManager& mgr) {
  if (mRequestId != 0) {
    mgr.BlendOutTimeScale(mRequestId);
    mRequestId = 0;
    QueueScriptMsgs(skSE_TimeScaleEnded, mgr);
  }
}

void CTimeDilationGOC::SetTimeDilationData(const SLdrTimeDilationData& data) {
  mData = SLdrTimeDilationData::MakeCopy(data);
  mDataSet = true;
}

void CTimeDilationGOC::StopTimeScale(CStateManager& mgr) {
  if (mRequestId != 0) {
    mgr.StopTimeScale(mRequestId);
    mRequestId = 0;
  }
}

void CTimeDilationGOC::OnRequestComplete(CStateManager& mgr, CTimeScaleRequest::ERequestCompletionReason reason) {
  mRequestId = 0;
  mOnRequestCompleteSlot.reset();
  if (reason == CTimeScaleRequest::kRCR_Unknown0) {
    QueueScriptMsgs(skSE_RequestComplete, mgr);
  } else if (reason == CTimeScaleRequest::kRCR_Unknown1) {
    QueueScriptMsgs(skSE_RequestCanceled, mgr);
  }
}

COMPONENT_CONSTRUCT(CTimeDilationGOC)
COMPONENT_SIZE(CTimeDilationGOC)
