#include "MetroidPrime/Components/CCounterGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCounter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCounterConditionEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_PhaseResponder = {0xacc6eca4};
static const NScriptMsg::EScriptEvent skSE_BecameZero = {0x14f6ecb8};
static const NScriptMsg::EScriptEvent skSE_BecameMax = {0xe5d0b94a};
static const NScriptMsg::EScriptEvent skSE_BecameNonZero = {0x646cf055};
static const NScriptMsg::EScriptEvent skSE_IsZero = {0xc163beb5};
static const NScriptMsg::EScriptEvent skSE_IsMax = {0x9ad068db};
static const NScriptMsg::EScriptEvent skSE_IsNonZero = {0x40e54906};
static const NScriptMsg::EScriptEvent skSE_IsEqual = {0x3c8ee46a};
static const NScriptMsg::EScriptEvent skSE_IsNotEqual = {0x379675da};
static const ETypedefInterfaceType skConditionCriteria = ETypedefInterfaceType(0xf0e34255);
enum { kBounds_Reset = 1, kBounds_Wrap = 2 };

inline float CCounterGOC::GetPhase() const {
  const int max = Properties< SLdrCounter >().xc_;
  return max < 1 ? 1.f : float(mValue) * FastReciprocalF(float(max));
}

COMPONENT_CASTS_SOURCE(CCounterGOC, 0xa7db53c1)

COMPONENT_TYPE_SOURCE(CCounterGOC, 0xa7db53c1)

COMPONENT_INTERFACE_SOURCE(CCounterGOC, 0xa7db53c1)

void CCounterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCounterGOC::OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg) {}

CCounterGOC::CCounterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mValue(Properties< SLdrCounter >().x8_) {}

CCounterGOC::~CCounterGOC() {}

void CCounterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildPhaseUtil(mgr);
}

void CCounterGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skSL_PhaseResponder)) {
    if (mPhaseUtil.get() == nullptr) {
      mPhaseUtil.reset(NEW CPhaseDriverUtil());
    }
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skSL_PhaseResponder);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CCounterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    } else {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
  }
}

void CCounterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x16ad9d0f:
    OnAction_AddCountToValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x2bb7337f:
    OnAction_Increment(mgr, msg);
    break;
  case 0x787f7b2b:
    OnAction_IncrementAndQueryValue(mgr, msg);
    break;
  case 0x93c513fb:
    OnAction_DecrementAndQueryValue(mgr, msg);
    break;
  case 0xa23e0e53:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xa8aa453f:
    OnAction_SetToInitial(mgr, msg);
    break;
  case 0xb8fe9fd9:
    OnAction_SetCountToValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xc38afbc1:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0xcdf104cd:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xe3cd40ca:
    OnAction_QueryValue(mgr, msg);
    break;
  }
}

void CCounterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset(nullptr);
  }
}

void CCounterGOC::OnAction_IncrementAndQueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActiveAndSendQueriedEvents(mValue + 1, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_DecrementAndQueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActiveAndSendQueriedEvents(mValue - 1, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActive(0, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActive(Properties< SLdrCounter >().xc_, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_SetToInitial(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActive(Properties< SLdrCounter >().x8_, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendQueriedScriptMsgs(mgr, msg.GetOriginator());
  }
}

void CCounterGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActive(mValue + 1, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  SetToValueIfActive(mValue - 1, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_SetCountToValue(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload) {
  SetToValueIfActive(payload.x8_, mgr, msg.GetOriginator());
}

void CCounterGOC::OnAction_AddCountToValue(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload) {
  SetToValueIfActive(payload.x8_ + mValue, mgr, msg.GetOriginator());
}

void CCounterGOC::SetToValueIfActiveAndSendQueriedEvents(int value, CStateManager& mgr,
                                                         const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive()) {
    const int old = mValue;
    SetValue(mgr, value, originator);
    if (old != mValue) {
      SendQueriedScriptMsgs(mgr, originator);
    }
  }
}

void CCounterGOC::SetToValueIfActive(int value, CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive()) {
    SetValue(mgr, value, originator);
  }
}

void CCounterGOC::SetValue(CStateManager& mgr, int value, const NScriptMsg::SOriginator& originator) {
  const int old = mValue;
  mValue = EnforceBounds(value);
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, GetPhase(), originator, -1, CPhaseDriverUtil::TTags());
  }
  if (old != mValue) {
    SendBoundsScriptMsgs(mgr, originator);
  }
}

void CCounterGOC::SendQueriedScriptMsgs(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mValue < 1) {
    QueueScriptMsgs(skSE_IsZero, mgr, originator);
  } else {
    if (mValue == Properties< SLdrCounter >().xc_) {
      QueueScriptMsgs(skSE_IsMax, mgr, originator);
    }
    QueueScriptMsgs(skSE_IsNonZero, mgr, originator);
  }
  {
    const SConnectionRange connections = GetConnectionRange(skSE_IsEqual, skConditionCriteria);
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrCounterConditionEventCriteria& >(*it->mCriteria).x8_) == mValue) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
  {
    const SConnectionRange connections = GetConnectionRange(skSE_IsNotEqual, skConditionCriteria);
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrCounterConditionEventCriteria& >(*it->mCriteria).x8_) != mValue) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

int CCounterGOC::EnforceBounds(int value) {
  const SLdrCounter& properties = Properties< SLdrCounter >();
  switch (properties.mCounterBoundsBehavior) {
  case kBounds_Wrap:
    if (value < 0) {
      return properties.xc_;
    }
    return value <= properties.xc_ ? value : 0;
  case kBounds_Reset:
    if (value < 0 || properties.xc_ < value) {
      return properties.x8_;
    }
    return value;
  default:
    return value < 0 ? 0 : value <= properties.xc_ ? value : properties.xc_;
  }
}

void CCounterGOC::SendBoundsScriptMsgs(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mValue < 1) {
    QueueScriptMsgs(skSE_BecameZero, mgr, originator);
  } else {
    if (mValue == Properties< SLdrCounter >().xc_) {
      QueueScriptMsgs(skSE_BecameMax, mgr, originator);
    }
    QueueScriptMsgs(skSE_BecameNonZero, mgr, originator);
  }
}

void CCounterGOC::SetCount(CStateManager& mgr, int count, const NScriptMsg::SOriginator& originator,
                           EQueryValueOnChange query) {
  if (query == kQVOC_Yes) {
    SetToValueIfActiveAndSendQueriedEvents(count, mgr, originator);
  } else {
    SetToValueIfActive(count, mgr, originator);
  }
}

void CCounterGOC::SetCountFromPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                    EQueryValueOnChange query) {
  SetCount(mgr, int(__builtin_floorf(CMath::Clamp(0.f, phase, 1.f) * float(Properties< SLdrCounter >().xc_) + 0.5f)), originator, query);
}

COMPONENT_CONSTRUCT(CCounterGOC)
COMPONENT_SIZE(CCounterGOC)
