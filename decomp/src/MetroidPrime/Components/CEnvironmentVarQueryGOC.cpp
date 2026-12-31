#include "MetroidPrime/Components/CEnvironmentVarQueryGOC.hpp"

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarQuery.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntCompareEventCriteria.hpp"

// The names are guesses.
static NScriptMsg::EScriptAction skSA_LayerActivated = {'LACT'};
static NScriptMsg::EScriptEvent skSE_Changed = {0x1c7061fa};
static NScriptMsg::EScriptEvent skSE_Increased = {0xca2b32a7};
static NScriptMsg::EScriptEvent skSE_Decreased = {0x2c61c40d};
static NScriptMsg::EScriptEvent skSE_ValueCompares = {0xfddbd7d4};
static NScriptMsg::EScriptEvent skSE_IsValue0 = {0x9770eca8};
static NScriptMsg::EScriptEvent skSE_IsValue1 = {0x075fa340};
static NScriptMsg::EScriptEvent skSE_IsValue2 = {0x010a6c2d};
static NScriptMsg::EScriptEvent skSE_IsValue3 = {0xb0c2ec19};
static NScriptMsg::EScriptEvent skSE_IsValue4 = {0x615b7e9f};
static NScriptMsg::EScriptEvent skSE_IsValue5 = {0xa21a8d07};
static NScriptMsg::EScriptEvent skSE_IsValue6 = {0x50162ffa};
static NScriptMsg::EScriptEvent skSE_IsValue7 = {0xaad7f218};
static NScriptMsg::EScriptEvent skSE_IsValue8 = {0xd40be6ca};
static NScriptMsg::EScriptEvent skSE_IsValue9 = {0x85e1649c};
enum {
  kCompare_Equal,
  kCompare_NotEqual,
  kCompare_Greater,
  kCompare_GreaterOrEqual,
  kCompare_Less,
  kCompare_LessOrEqual
};

// The table is filled at the first use.
static inline NScriptMsg::EScriptEvent ValueEvent(int index) {
  static const NScriptMsg::EScriptEvent skEvents[] = {skSE_IsValue0, skSE_IsValue1, skSE_IsValue2, skSE_IsValue3,
                                                      skSE_IsValue4, skSE_IsValue5, skSE_IsValue6, skSE_IsValue7,
                                                      skSE_IsValue8, skSE_IsValue9};
  return skEvents[index];
}

static inline bool Compares(int value, int operation, int number) {
  switch (operation) {
  case kCompare_Equal:
    return number == value;
  case kCompare_NotEqual:
    return number != value;
  case kCompare_Greater:
    return number < value;
  case kCompare_GreaterOrEqual:
    return number <= value;
  case kCompare_Less:
    return value < number;
  case kCompare_LessOrEqual:
    return value <= number;
  default:
    return false;
  }
}

COMPONENT_CASTS_SOURCE(CEnvironmentVarQueryGOC, 0x4c183ebb)

CEnvironmentVarQueryGOC::CEnvironmentVarQueryGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CEnvironmentVarQueryGOC, 0x4c183ebb)

COMPONENT_INTERFACE_SOURCE(CEnvironmentVarQueryGOC, 0x4c183ebb)

void CEnvironmentVarQueryGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1cc53033:
    OnAction_Query(mgr, msg);
    break;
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

CEnvironmentVarQueryGOC::~CEnvironmentVarQueryGOC() {}

void CEnvironmentVarQueryGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    SetupCallbacks();
    if (Properties< SLdrEnvironmentVarQuery >().x40_) {
      const rstl::optional_object< int > value = GetEnvironmentVarValue(mgr);
      if (value.valid()) {
        QueryEnvironmentVarConditions(
            mgr, *value, *value, kSME_No,
            NScriptMsg::SOriginator(GetEntityUniqueId(), EntityGOC()->Placement().mTransform));
      }
    }
  }
}

void CEnvironmentVarQueryGOC::SetupCallbacks() {
  if (IsReallyActive() && Properties< SLdrEnvironmentVarQuery >().x42_) {
    if (mChangedConnection.get() == nullptr) {
      mChangedConnection =
          EntityGOC()->GetArea()->ConnectEnvironmentVarChangedCallback(CGameArea::TEnvironmentVarChangedCallback(
              this, &CEnvironmentVarQueryGOC::EnvironmentVariableChangedCallback));
    }
  } else {
    mChangedConnection.reset(nullptr);
  }
}

void CEnvironmentVarQueryGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetupCallbacks();
  if (Properties< SLdrEnvironmentVarQuery >().x41_ && IsReallyActive() && msg.GetAction() == skSA_LayerActivated) {
    const rstl::optional_object< int > value = GetEnvironmentVarValue(mgr);
    if (value.valid()) {
      QueryEnvironmentVarConditions(mgr, *value, *value, kSME_No,
                                    NScriptMsg::SOriginator(GetEntityUniqueId(), EntityGOC()->Placement().mTransform));
    }
  }
}

void CEnvironmentVarQueryGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mChangedConnection.reset(nullptr);
}

void CEnvironmentVarQueryGOC::OnAction_Query(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const rstl::optional_object< int > value = GetEnvironmentVarValue(mgr);
    if (value.valid()) {
      QueryEnvironmentVarConditions(mgr, *value, *value, kSME_No, msg.GetOriginator());
    }
  }
}

rstl::optional_object< int > CEnvironmentVarQueryGOC::GetEnvironmentVarValue(const CStateManager& mgr) const {
  const CGuid& id = Properties< SLdrEnvironmentVarQuery >().x8_;
  return id != CGuid::skInvalidGuidBase ? EntityGOC()->GetArea()->GetEnvironmentVarValue(mgr, id) : rstl::optional_object< int >();
}

void CEnvironmentVarQueryGOC::EnvironmentVariableChangedCallback(CStateManager& mgr, const CGuid& id, int from, int to,
                                                                 const NScriptMsg::SOriginator& originator) {
  const SLdrEnvironmentVarQuery& properties = Properties< SLdrEnvironmentVarQuery >();
  if (id == properties.x8_ && (from != to || !properties.x43_)) {
    QueryEnvironmentVarConditions(mgr, from, to, kSME_Yes, originator);
  }
}

void CEnvironmentVarQueryGOC::QueryEnvironmentVarConditions(CStateManager& mgr, int from, int to,
                                                            ESignalModificationEvent signal,
                                                            const NScriptMsg::SOriginator& originator) {
  if (signal == kSME_Yes) {
    QueueScriptMsgs(skSE_Changed, mgr, originator);
    if (from < to) {
      QueueScriptMsgs(skSE_Increased, mgr, originator);
    } else if (to < from) {
      QueueScriptMsgs(skSE_Decreased, mgr, originator);
    }
  }
  for (int i = 0; i < Properties< SLdrEnvironmentVarQuery >().x18_.size(); ++i) {
    if (Properties< SLdrEnvironmentVarQuery >().x18_[i] == to) {
      QueueScriptMsgs(ValueEvent(i), mgr, originator);
    }
  }
  const SConnectionRange connections = GetConnectionRange(skSE_ValueCompares, ETypedefInterfaceType(0x96bcd2cf));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrIntCompareEventCriteria& criteria = static_cast< const SLdrIntCompareEventCriteria& >(*it->mCriteria);
    if (Compares(to, criteria.mRelationalOperator, criteria.xc_)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CONSTRUCT(CEnvironmentVarQueryGOC)
COMPONENT_SIZE(CEnvironmentVarQueryGOC)
