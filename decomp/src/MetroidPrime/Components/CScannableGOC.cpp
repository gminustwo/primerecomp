#include "MetroidPrime/Components/CScannableGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScannable.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Activated = {'ACTV'};
static const NScriptMsg::EScriptEvent skSE_Deactivated = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_ScanCompleted = {0x7d85986d};
static const NScriptMsg::EScriptEvent skSE_ScanStarted = {0xa9be79a7};
static const NScriptMsg::EScriptEvent skSE_ScanResumed = {0xe53fcd7c};
static const NScriptMsg::EScriptEvent skSE_ScanStartedAgain = {0xcb9f3678};
static const NScriptMsg::EScriptEvent skSE_ScanInterrupted = {0xdeaa424e};
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptLink skSL_Phase = {0xdd6d5a8e};
static const NScriptMsg::EScriptLink skSL_ActivatedWith = {0x0a222e9d};

COMPONENT_CASTS_SOURCE(CScannableGOC, 0x157533dd)

COMPONENT_TYPE_SOURCE(CScannableGOC, 0x157533dd)

COMPONENT_INTERFACE_SOURCE(CScannableGOC, 0x157533dd)

void CScannableGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x8324c070:
    OnAction_ResetScanningTime(mgr, msg);
    break;
  }
}

void CScannableGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CScannableGOC::CScannableGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mState(kSS_Idle)
, mTimeLeft(Properties< SLdrScannable >().x20_)
, mPhase(0.f)
, mRenderVisuals(false)
, mRenderCompletedVisuals(false) {}

CScannableGOC::~CScannableGOC() {}

void CScannableGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { SetRenderVisuals(false); }

void CScannableGOC::OnAction_ResetScanningTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetRenderVisuals(false);
    mState = kSS_Resetting;
    mTimeLeft = Properties< SLdrScannable >().x20_;
  }
}

void CScannableGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ResetForGeneration_SharedWithAreaEntitiesLoaded(mgr);
}

void CScannableGOC::ResetForGeneration_SharedWithAreaEntitiesLoaded(CStateManager& mgr) {
  mPhaseUtil.ClearCachedEntries();
  mPhaseUtil.AddCacheEntriesByLink(mgr, *this, skSL_Phase);
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
  mPhaseUtil.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
  CStateManagerObject& objects = mgr.ObjectManager();
  CGameObjectComponent* const object = objects.ComponentById(FindLinkedObject(objects, skSL_ActivatedWith));
  if (object != nullptr && object->EntityGOC() != nullptr) {
    // Its object goes on and off with the other one.
    SConnectionList& connections = object->EntityGOC()->ConnectionListOwnedCopy();
    const ulong wanted = ulong(connections.size()) + 2;
    if (ulong(connections.capacity()) < wanted) {
      ulong room = ulong(connections.capacity()) * 2;
      if (room < 2) {
        room = 2;
      }
      while (room < wanted) {
        room *= 2;
      }
      connections.reserve(room);
    }
    connections.emplace_back(skSE_Activated, skSA_ActivateGameObject, SConnectionTarget(kInvalidEditorId, EntityGOC()->GetUniqueId()));
    connections.emplace_back(skSE_Deactivated, skSA_DeactivateGameObject, SConnectionTarget(kInvalidEditorId, EntityGOC()->GetUniqueId()));
  }
}

inline void CScannableGOC::SetPhase(CStateManager& mgr, float phase) {
  mPhase = phase;
  mRenderVisuals = true;
  mPhaseUtil.SetPhaseOnCachedEntries(mgr, *this, phase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
}

void CScannableGOC::SetPhaseResponderValue(CStateManager& mgr, float phase) { SetPhase(mgr, phase); }

void CScannableGOC::CompleteScanning(CStateManager& mgr) {
  QueueScriptMsgs(skSE_ScanCompleted, mgr, NScriptMsg::SOriginator(GetUniqueId()));
  mState = kSS_Completed;
  SetPhase(mgr, 1.f);
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  SetRenderVisuals(true);
}

void CScannableGOC::AllowRenderScanningVisuals(const CStateManager& mgr, bool allow) {
  if (!allow) {
    SetRenderVisuals(false);
  } else if (IsScanningCompleted()) {
    SetRenderVisuals(true);
  }
}

void CScannableGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { AllowRenderScanningVisuals(mgr, IsReallyActive()); }

NGeneration::EResetResult CScannableGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  ResetForGeneration_SharedWithAreaEntitiesLoaded(mgr);
  SetRenderVisuals(false);
  mState = kSS_Resetting;
  mTimeLeft = Properties< SLdrScannable >().x20_;
  mPhase = 0.f;
  return NGeneration::EResetResult(0);
}

void CScannableGOC::StartScanning(CStateManager& mgr) {
  switch (mState) {
  case kSS_Completed:
  case kSS_CompletedInterrupted:
  case kSS_ScanningAgain:
    SetRenderVisuals(true);
    QueueScriptMsgs(skSE_ScanStartedAgain, mgr, NScriptMsg::SOriginator(GetUniqueId()));
    mState = kSS_ScanningAgain;
    break;
  case kSS_Resetting:
  case kSS_Idle:
    QueueScriptMsgs(skSE_ScanStarted, mgr, NScriptMsg::SOriginator(GetUniqueId()));
    mState = kSS_Scanning;
    mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
    break;
  case kSS_Interrupted:
    QueueScriptMsgs(skSE_ScanResumed, mgr, NScriptMsg::SOriginator(GetUniqueId()));
    mState = kSS_Scanning;
    mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
    break;
  case kSS_Scanning:
    break;
  }
}

void CScannableGOC::InterruptScanning(CStateManager& mgr) {
  SetRenderVisuals(false);
  if (mState == kSS_Completed || mState == kSS_ScanningAgain) {
    mState = kSS_CompletedInterrupted;
  } else if (mState == kSS_Scanning) {
    QueueScriptMsgs(skSE_ScanInterrupted, mgr, NScriptMsg::SOriginator(GetUniqueId()));
    mState = kSS_Interrupted;
    mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CScannableGOC::AdvanceScanning(CStateManager& mgr, float dt) {
  const float before = mTimeLeft;
  mTimeLeft = CMath::FastMax(0.f, before - dt);
  if (mTimeLeft <= 0.f) {
    if (before > 0.f) {
      CompleteScanning(mgr);
    }
  } else {
    SetPhase(mgr, 1.f - mTimeLeft / Properties< SLdrScannable >().x20_);
  }
}

bool CScannableGOC::IsResetting() const { return mState == kSS_Resetting; }

bool CScannableGOC::IsAttemptingScan() const {
  switch (mState) {
  case kSS_Scanning:
  case kSS_Completed:
  case kSS_ScanningAgain:
    return true;
  default:
    return false;
  }
}

bool CScannableGOC::IsScanning() const { return mState == kSS_Scanning; }

bool CScannableGOC::IsScanningCompleted() const {
  switch (mState) {
  case kSS_Completed:
  case kSS_CompletedInterrupted:
  case kSS_ScanningAgain:
    return true;
  default:
    return false;
  }
}

COMPONENT_CONSTRUCT(CScannableGOC)
COMPONENT_SIZE(CScannableGOC)
