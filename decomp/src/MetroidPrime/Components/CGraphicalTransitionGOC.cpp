#include "MetroidPrime/Components/CGraphicalTransitionGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CCinematicSkipIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGraphicalTransition.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Open = {0x414baf13};
static const NScriptMsg::EScriptEvent skSE_Close = {0xac94ebcc};
static const NScriptMsg::EScriptEvent skSE_Swap = {0xed67d582};
static const ETypedefInterfaceType skTransitionCriteria = ETypedefInterfaceType(-0x59d5ecc3);
static const CDataEnumValue skTransitionEnds = CDataEnumValue(0xcd2af59d);
static const CDataEnumValue skTransitionBegins = CDataEnumValue(0x494a31eb);

static inline bool IsForTransition(const SConnection& connection, const CDataEnumValue& transition) {
  return static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria).x8_ == transition;
}

inline void CGraphicalTransitionGOC::QueueMessagesForTransition(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                                                const CDataEnumValue& transition) {
  const SConnectionRange connections = GetConnectionRange(event, skTransitionCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (IsForTransition(*it, transition)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
      break;
    }
  }
}

COMPONENT_CASTS_SOURCE(CGraphicalTransitionGOC, 0xd745dc42)

CGraphicalTransitionGOC::CGraphicalTransitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeginFrameSlot(*this, &CGraphicalTransitionGOC::BeginFrame)
, mState(kS_None) {}

COMPONENT_TYPE_SOURCE(CGraphicalTransitionGOC, 0xd745dc42)

COMPONENT_INTERFACE_SOURCE(CGraphicalTransitionGOC, 0xd745dc42)

void CGraphicalTransitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xcfcc5c30:
    OnAction_TransitionClosedCB(mgr, msg);
    break;
  case 0xda98ac69:
    OnAction_TransitionOpenedCB(mgr, msg);
    break;
  }
}

void CGraphicalTransitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeginFrameSlot.SetActive(IsReallyActive());
}

CGraphicalTransitionGOC::~CGraphicalTransitionGOC() {}

void CGraphicalTransitionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  NGameInstanceState::CGraphicalTransitionState& state = mgr.GameInstanceState()->GraphicalTransitionState(mgr);
  state.SetTransitionAvailable(true);
  for (const SLdrTransitionOnTime& onTime : Properties< SLdrGraphicalTransition >().x8_) {
    state.AddOnTime(onTime.x0_, AsReal(onTime.x4_));
  }
}

void CGraphicalTransitionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginFrame().Connect(mBeginFrameSlot);
  mBeginFrameSlot.SetActive(IsReallyActive());
  mUIProxyEventSlot =
      mgr.Signals().mUIProxyEvent.Connect(TFunctorR< void, CStateManager&, const NUIRelayGOC::SUIProxyEventData& >(
          this, &CGraphicalTransitionGOC::UIProxyEventCallback));
}

void CGraphicalTransitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.GameInstanceState()->GraphicalTransitionState(mgr).SetTransitionAvailable(false);
  mBeginFrameSlot.Disconnect();
  mUIProxyEventSlot.reset();
}

void CGraphicalTransitionGOC::OnAction_TransitionOpenedCB(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_Opening) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_TransitionOpened);
  } else if (mState == kS_Swapping) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_TransitionSwapped);
  } else {
    return;
  }
  mState = kS_Open;
}

void CGraphicalTransitionGOC::OnAction_TransitionClosedCB(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_Closing) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_TransitionClosed);
  } else if (mState == kS_Killing) {
    mgr.EmitUIProxyEvent(NUIRelayGOC::kUPE_TransitionKilled);
  } else {
    return;
  }
  mState = kS_Closed;
}

void CGraphicalTransitionGOC::UIProxyEventCallback(CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data) {
  typedef NGameInstanceState::CGraphicalTransitionRequests CRequests;
  CRequests::TRequests& requests = mgr.GameInstanceState()->TransitionRequests().Requests();
  switch (data.mEvent) {
  case NUIRelayGOC::kUPE_OpenTransition:
    for (const CRequests::SRequest& request : requests) {
      if (request.mTransition == data.mTransition.x8_) {
        return;
      }
    }
    requests.push_back(CRequests::SRequest(data.mTransition.x8_, CRequests::kR_Open, NGameFlow::kGFM_None));
    break;
  case NUIRelayGOC::kUPE_CloseTransition:
    if (!requests.empty() && requests[0].mRequest == CRequests::kR_Open) {
      requests[0].mRequest = CRequests::kR_Close;
    }
    break;
  case NUIRelayGOC::kUPE_SwapTransition:
    if (requests.size() == 1 && requests[0].mRequest == CRequests::kR_Open &&
        !(data.mTransition.x8_ == requests[0].mTransition)) {
      requests[0].mRequest = CRequests::kR_Swap;
      requests.push_back(CRequests::SRequest(data.mTransition.x8_, CRequests::kR_Open, NGameFlow::kGFM_None));
    }
    break;
  case NUIRelayGOC::kUPE_KillTransition:
    if (!requests.empty()) {
      requests[0].mRequest = CRequests::kR_Kill;
    }
    break;
  default:
    break;
  }
}

void CGraphicalTransitionGOC::BeginFrame(CStateManager& mgr, float dt) {
  typedef NGameInstanceState::CGraphicalTransitionRequests CRequests;
  CRequests& transitions = mgr.GameInstanceState()->TransitionRequests();
  CRequests::TRequests& requests = transitions.CommandQueue(mgr);
  switch (mState) {
  case kS_None:
    if (!requests.empty() && OpenInternal(mgr)) {
      mState = kS_Opening;
    }
    break;
  case kS_Opening:
    if (requests.empty()) {
      mState = kS_None;
    } else if (requests[0].mRequest == CRequests::kR_Kill && KillInternal(mgr)) {
      mState = kS_Killing;
    }
    break;
  case kS_Open:
    if (requests.empty()) {
      mState = kS_None;
    } else if (requests[0].mRequest == CRequests::kR_Close) {
      if (CloseInternal(mgr)) {
        mState = kS_Closing;
      }
    } else if (requests[0].mRequest == CRequests::kR_Swap) {
      if (SwapInternal(mgr)) {
        mState = kS_Swapping;
      }
    } else if (requests[0].mRequest == CRequests::kR_Kill && KillInternal(mgr)) {
      mState = kS_Killing;
    }
    break;
  case kS_Closed:
    transitions.ClearCompletedTransitions();
    mState = kS_None;
    break;
  default:
    break;
  }
  NGameInstanceState::CGraphicalTransitionState& state = mgr.GameInstanceState()->GraphicalTransitionState(mgr);
  state.SetCurrent(requests.empty() || mState == kS_None ? CDataEnumValue::Invalid() : requests[0].mTransition,
                   mState == kS_Open);
  const CCinematicSkipIOWin* const skip = CCinematicSkipIOWin::Instance();
  state.SetPhase(skip == nullptr     ? NGameInstanceState::CGraphicalTransitionState::kP_None
                 : skip->IsCovered() ? NGameInstanceState::CGraphicalTransitionState::kP_Covered
                                     : NGameInstanceState::CGraphicalTransitionState::kP_Unknown1);
}

bool CGraphicalTransitionGOC::OpenInternal(CStateManager& mgr) {
  NGameInstanceState::CGraphicalTransitionRequests& transitions = mgr.GameInstanceState()->TransitionRequests();
  NGameInstanceState::CGraphicalTransitionRequests::TRequests& requests = transitions.CommandQueue(mgr);
  if (requests[0].mRequest != NGameInstanceState::CGraphicalTransitionRequests::kR_Open) {
    transitions.ClearCompletedTransitions();
    return false;
  }
  QueueMessagesForTransition(mgr, skSE_Open, requests[0].mTransition);
  mgr.RumbleManagers()->HardStop();
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
  event.mFilter.mValue = skTransitionBegins;
  mgr.EmitUIProxyEvent(event);
  mgr.GameInstanceState()->PauseState().RequestPause();
  return true;
}

bool CGraphicalTransitionGOC::CloseInternal(CStateManager& mgr) {
  NGameInstanceState::CGraphicalTransitionRequests::TRequests& requests =
      mgr.GameInstanceState()->TransitionRequests().CommandQueue(mgr);
  if (requests[0].mRequest != NGameInstanceState::CGraphicalTransitionRequests::kR_Close) {
    return false;
  }
  QueueMessagesForTransition(mgr, skSE_Close, requests[0].mTransition);
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
  event.mFilter.mValue = skTransitionEnds;
  mgr.EmitUIProxyEvent(event);
  mgr.GameInstanceState()->PauseState().ReleasePause();
  if (requests[0].mMessage != NGameFlow::kGFM_None) {
    mgr.GameInstanceState()->GameFlowRequests().QueueGameFlowMessage(requests[0].mMessage);
  }
  return true;
}

bool CGraphicalTransitionGOC::KillInternal(CStateManager& mgr) {
  NGameInstanceState::CGraphicalTransitionRequests::TRequests& requests =
      mgr.GameInstanceState()->TransitionRequests().CommandQueue(mgr);
  if (requests[0].mRequest != NGameInstanceState::CGraphicalTransitionRequests::kR_Kill) {
    return false;
  }
  QueueMessagesForTransition(mgr, skSE_Close, requests[0].mTransition);
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
  event.mFilter.mValue = skTransitionEnds;
  mgr.EmitUIProxyEvent(event);
  mgr.GameInstanceState()->PauseState().RequestPause();
  return true;
}

bool CGraphicalTransitionGOC::SwapInternal(CStateManager& mgr) {
  typedef NGameInstanceState::CGraphicalTransitionRequests CRequests;
  CRequests& transitions = mgr.GameInstanceState()->TransitionRequests();
  CRequests::TRequests& requests = transitions.CommandQueue(mgr);
  const SConnectionRange from = GetConnectionRange(skSE_Swap, skTransitionCriteria);
  SConnectionRange::const_iterator it = from.begin();
  const SConnectionRange::const_iterator end = from.end();
  for (; it != end; ++it) {
    if (!IsForTransition(*it, requests[0].mTransition)) {
      continue;
    }
    const SConnectionRange to = GetConnectionRange(skSE_Swap, skTransitionCriteria);
    SConnectionRange::const_iterator other = to.begin();
    const SConnectionRange::const_iterator toEnd = to.end();
    for (; other != toEnd; ++other) {
      if (IsForTransition(*other, requests[1].mTransition)) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
        QueueScriptMessagesForConnection(mgr, *other, rstl::rc_ptr< const SLdrActionPayload >(), OriginatorOf(*this));
        transitions.ClearSwappedTransition();
        return true;
      }
    }
  }
  requests[0].mRequest = CRequests::kR_Open;
  requests[1].mRequest = CRequests::kR_Close;
  transitions.ClearCompletedTransitions();
  return false;
}

COMPONENT_CONSTRUCT(CGraphicalTransitionGOC)
COMPONENT_SIZE(CGraphicalTransitionGOC)
