#include "MetroidPrime/Components/CRelayMemoryGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayMemory.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skIsDefault = {0xef9ce2d0};
static const NScriptMsg::EScriptEvent skIsMin = {0x1c456b9e};
static const NScriptMsg::EScriptEvent skIsMax = {0x24a5f341};
static const NScriptMsg::EScriptEvent skIsCondition[10] = {
    {0x6d2803a9}, {0x63f0a1bc}, {0xbdaa876f}, {0x64710eb9}, {0x38317fea},
    {0x70e6983c}, {0xfbd09b67}, {0x69cebf1b}, {0xe528ec3d}, {0x2ee5c29d},
};
static const NScriptMsg::EScriptAction skSetToMax = {0xbe563a09};

static inline int Default(const SLdrRelayMemory& data) { return int(data.x30_); }
static inline int Min(const SLdrRelayMemory& data) { return int(data.x34_); }
static inline int Max(const SLdrRelayMemory& data) { return int(data.x38_); }
static inline int Limit(const SLdrRelayMemory& data, int value) {
  const int most = Max(data) < value ? Max(data) : value;
  return Min(data) > value ? Min(data) : most;
}

COMPONENT_CASTS_SOURCE(CRelayMemoryGOC, 0x91c301a5)

CRelayMemoryGOC::~CRelayMemoryGOC() {}

COMPONENT_TYPE_SOURCE(CRelayMemoryGOC, 0x91c301a5)

COMPONENT_INTERFACE_SOURCE(CRelayMemoryGOC, 0x91c301a5)

void CRelayMemoryGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CRelayMemoryGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayMemoryGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayMemoryGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x30f73ce:
    OnAction_Increment(mgr, msg);
    break;
  case 0x55b31f11:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x53657492:
    OnAction_SetToMin(mgr, msg);
    break;
  case 0xbe563a09:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0x1a8b1d1e:
    OnAction_SetToDefault(mgr, msg);
    break;
  case 0x14dd618c:
    OnAction_QueryValue(mgr, msg);
    break;
  case 0xf0c19341:
    OnAction_SetToCondition0(mgr, msg);
    break;
  case 0x4055aac2:
    OnAction_SetToCondition1(mgr, msg);
    break;
  case 0xef2f453d:
    OnAction_SetToCondition2(mgr, msg);
    break;
  case 0xa25f372:
    OnAction_SetToCondition3(mgr, msg);
    break;
  case 0x15431662:
    OnAction_SetToCondition4(mgr, msg);
    break;
  case 0xd99b5177:
    OnAction_SetToCondition5(mgr, msg);
    break;
  case 0xa5efe02d:
    OnAction_SetToCondition6(mgr, msg);
    break;
  case 0x131eb74c:
    OnAction_SetToCondition7(mgr, msg);
    break;
  case 0xf1850f66:
    OnAction_SetToCondition8(mgr, msg);
    break;
  case 0xc8adc88c:
    OnAction_SetToCondition9(mgr, msg);
    break;
  }
}

CRelayMemoryGOC::CRelayMemoryGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mValue(Limit(Properties< SLdrRelayMemory >(), Default(Properties< SLdrRelayMemory >()))) {}

void CRelayMemoryGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const rstl::optional_object< int > value = EntityGOC()->GetArea()->GetEnvironmentVarValue(mgr, GetInstanceData().mEditorId);
  if (value.valid()) {
    mValue = Limit(Properties< SLdrRelayMemory >(), *value);
  }
}

void CRelayMemoryGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrRelayMemory >().x3c_ && IsReallyActive()) {
    SendScriptMsgsForValueQuery(mgr, OriginatorOf(*this));
  }
}

int CRelayMemoryGOC::GetValue(const CStateManager& mgr) const {
  const rstl::optional_object< int > value = EntityGOC()->GetArea()->GetEnvironmentVarValue(mgr, GetInstanceData().mEditorId);
  return value.valid() ? *value : 0;
}

void CRelayMemoryGOC::SetValue(CStateManager& mgr, int value, const NScriptMsg::SOriginator& originator) {
  if (Min(Properties< SLdrRelayMemory >()) > value || Max(Properties< SLdrRelayMemory >()) < value ||
      mValue == value) {
    return;
  }
  mValue = value;
  EntityGOC()->GetArea()->SetEnvironmentVarValue(mgr, GetInstanceData().mEditorId, value, originator);
}

void CRelayMemoryGOC::SetValueToCondition(CStateManager& mgr, int condition,
                                          const NScriptMsg::SOriginator& originator) {
  if (condition < Properties< SLdrRelayMemory >().x8_.size()) {
    SetValue(mgr, Properties< SLdrRelayMemory >().x8_[condition], originator);
  }
}

void CRelayMemoryGOC::SendScriptMsgsForValueQuery(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mValue == Default(Properties< SLdrRelayMemory >())) {
    QueueScriptMsgs(skIsDefault, mgr, originator);
  }
  if (mValue == Min(Properties< SLdrRelayMemory >())) {
    QueueScriptMsgs(skIsMin, mgr, originator);
  }
  if (mValue == Max(Properties< SLdrRelayMemory >())) {
    QueueScriptMsgs(skIsMax, mgr, originator);
  }
  for (int i = 0; i < Properties< SLdrRelayMemory >().x8_.size(); ++i) {
    if (Properties< SLdrRelayMemory >().x8_[i] == mValue) {
      QueueScriptMsgs(skIsCondition[i], mgr, originator);
    }
  }
}

NScriptMsg::EScriptAction CRelayMemoryGOC::GetSetToMaxAction() { return skSetToMax; }

void CRelayMemoryGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetValue(mgr, mValue + 1, msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetValue(mgr, mValue - 1, msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_SetToMin(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetValue(mgr, Min(Properties< SLdrRelayMemory >()), msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetValue(mgr, Max(Properties< SLdrRelayMemory >()), msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_SetToDefault(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetValue(mgr, Default(Properties< SLdrRelayMemory >()), msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SendScriptMsgsForValueQuery(mgr, msg.GetOriginator());
  }
}

void CRelayMemoryGOC::OnAction_SetToCondition0(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 0, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition1(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 1, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition2(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 2, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition3(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 3, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition4(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 4, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition5(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 5, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition6(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 6, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition7(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 7, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition8(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 8, msg.GetOriginator());
}

void CRelayMemoryGOC::OnAction_SetToCondition9(CStateManager& mgr, const CScriptMsg& msg) {
  SetValueToCondition(mgr, 9, msg.GetOriginator());
}

COMPONENT_CONSTRUCT(CRelayMemoryGOC)
COMPONENT_SIZE(CRelayMemoryGOC)
