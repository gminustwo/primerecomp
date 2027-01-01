#include "MetroidPrime/Components/CGlobalStateMonitorGOC.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGlobalStateMonitor.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_EnteredState = {0x343bfb8b};
static const NScriptMsg::EScriptEvent skSE_ExitedState = {0x41b38092};
static const NScriptMsg::EScriptEvent skSE_StateChecked = {0xfed33525};

enum EMonitorType {
  kMT_Always = 1,
  kMT_CurrentArea = 2,
  kMT_StartedInArea = 3,
  kMT_InAreaOnce = 4,
  kMT_NotInAreaOnce = 5,
  kMT_CanPause = 6
};

COMPONENT_CASTS_SOURCE(CGlobalStateMonitorGOC, 0xecd265d2)

CGlobalStateMonitorGOC::CGlobalStateMonitorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CGlobalStateMonitorGOC::Think)
, mInState(false) {}

CGlobalStateMonitorGOC::~CGlobalStateMonitorGOC() {}

COMPONENT_TYPE_SOURCE(CGlobalStateMonitorGOC, 0xecd265d2)

COMPONENT_INTERFACE_SOURCE(CGlobalStateMonitorGOC, 0xecd265d2)

void CGlobalStateMonitorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CGlobalStateMonitorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  switch (int(Properties< SLdrGlobalStateMonitor >().mGlobalStateMonitorType)) {
  case kMT_CanPause:
    EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
    mThinkSlot.SetActive(IsReallyActive());
    break;
  case kMT_CurrentArea:
    if (const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetAreaId())) {
      area->AddStateNotificationCallback(
          CGameArea::TStateCallback(this, &CGlobalStateMonitorGOC::AreaStateChangedCallback));
    }
    break;
  }
}

void CGlobalStateMonitorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    CheckOneShotState(mgr);
    CheckCanPauseState(mgr);
  }
}

void CGlobalStateMonitorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active) {
    CheckOneShotState(mgr);
    CheckCanPauseState(mgr);
  }
}

void CGlobalStateMonitorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (Properties< SLdrGlobalStateMonitor >().mGlobalStateMonitorType == kMT_CurrentArea) {
    if (const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetAreaId())) {
      area->RemoveStateNotificationCallback(
          CGameArea::TStateCallback(this, &CGlobalStateMonitorGOC::AreaStateChangedCallback));
    }
  }
}

void CGlobalStateMonitorGOC::AreaStateChangedCallback(CStateManager& mgr, CGameArea& area,
                                                      NGameArea::EAreaStateChange change) {
  if (Properties< SLdrGlobalStateMonitor >().mGlobalStateMonitorType == kMT_CurrentArea && IsReallyActive()) {
    if (change == NGameArea::kASC_RemovedAsCurrent) {
      ExitedState(mgr);
    } else if (change == NGameArea::kASC_SetAsCurrent) {
      EnteredState(mgr);
    }
  }
}

void CGlobalStateMonitorGOC::Think(CStateManager& mgr, float dt) {
  CheckCanPauseState(mgr);
}

void CGlobalStateMonitorGOC::CheckOneShotState(CStateManager& mgr) {
  const SLdrGlobalStateMonitor& properties = Properties< SLdrGlobalStateMonitor >();
  bool checked = false;
  if (properties.mGlobalStateMonitorType == kMT_Always) {
    EnteredState(mgr);
    checked = true;
  }
  switch (int(properties.mGlobalStateMonitorType)) {
  case kMT_StartedInArea:
    if (mgr.GetInitPhase() != CStateManager::kIP_Done &&
        mgr.GetGameState().GetInitialState().mAreaAssetId == mgr.AreaManager()->GetCurrentAreaAssetId() &&
        mgr.GetGameState().GetInitialState().mAreaAssetId == EntityGOC()->GetAreaAssetId()) {
      EnteredState(mgr);
    }
    checked = true;
    break;
  case kMT_InAreaOnce:
    if (mgr.AreaManager()->IsOrParentOfCurrentAreaAssetId(EntityGOC()->GetAreaAssetId())) {
      EnteredState(mgr);
    }
    checked = true;
    break;
  case kMT_NotInAreaOnce:
    if (!mgr.AreaManager()->IsOrParentOfCurrentAreaAssetId(EntityGOC()->GetAreaAssetId())) {
      EnteredState(mgr);
    }
    checked = true;
    break;
  }
  if (checked) {
    QueueScriptMsgs(skSE_StateChecked, mgr);
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CGlobalStateMonitorGOC::CheckCanPauseState(CStateManager& mgr) {
  if (Properties< SLdrGlobalStateMonitor >().mGlobalStateMonitorType == kMT_CanPause) {
    if (mgr.GameInstanceState()->PauseState().CanPause()) {
      EnteredState(mgr);
    } else {
      ExitedState(mgr);
    }
  }
}

void CGlobalStateMonitorGOC::EnteredState(CStateManager& mgr) {
  if (!mInState) {
    QueueScriptMsgs(skSE_EnteredState, mgr);
    mInState = true;
  }
}

void CGlobalStateMonitorGOC::ExitedState(CStateManager& mgr) {
  if (mInState) {
    QueueScriptMsgs(skSE_ExitedState, mgr);
    mInState = false;
  }
}

COMPONENT_CONSTRUCT(CGlobalStateMonitorGOC)
COMPONENT_SIZE(CGlobalStateMonitorGOC)
