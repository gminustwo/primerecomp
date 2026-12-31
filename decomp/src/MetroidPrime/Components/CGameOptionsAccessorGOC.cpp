#include "MetroidPrime/Components/CGameOptionsAccessorGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionEnumActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameOptionsAccessor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Real = {0x70e0edb};
static const NScriptMsg::EScriptEvent skSE_Bool = {0xd344495a};
static const NScriptMsg::EScriptEvent skSE_Int = {0xb70db311};
static const NScriptMsg::EScriptEvent skSE_Enum = {0xc6cbc9ac};
static const ETypedefInterfaceType skOptionCriteria = ETypedefInterfaceType(0xa62a133d);

COMPONENT_CASTS_SOURCE(CGameOptionsAccessorGOC, 0xa190eaa2)

CGameOptionsAccessorGOC::CGameOptionsAccessorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeginFrameSlot(*this, &CGameOptionsAccessorGOC::BeginFrame)
, mQueryAll(false) {}

COMPONENT_TYPE_SOURCE(CGameOptionsAccessorGOC, 0xa190eaa2)

COMPONENT_INTERFACE_SOURCE(CGameOptionsAccessorGOC, 0xa190eaa2)

void CGameOptionsAccessorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x23feb45:
    OnAction_SetGameOptionInt(mgr, msg, PayloadOf< SLdrGameOptionIntActionPayload >(msg));
    break;
  case 0x3bb588d:
    OnAction_QueryGameOptionEnum(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x2f53f211:
    OnAction_QueryGameOptionReal(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x36402928:
    OnAction_RestoreGameOptionEnumDefault(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  case 0x73debdf2:
    OnAction_QueryGameOptionBool(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x76deca5c:
    OnAction_SetGameOptionEnum(mgr, msg, PayloadOf< SLdrGameOptionEnumActionPayload >(msg));
    break;
  case 0x876b833f:
    OnAction_RestoreGameOptionDefaults(mgr, msg);
    break;
  case 0xc64687f7:
    OnAction_RestoreGameOptionBoolDefault(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xd07fb935:
    OnAction_QueryAllGameOptions(mgr, msg);
    break;
  case 0xe1062648:
    OnAction_SetGameOptionReal(mgr, msg, PayloadOf< SLdrGameOptionRealActionPayload >(msg));
    break;
  case 0xe2c3b1ae:
    OnAction_QueryGameOptionInt(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xe98943ee:
    OnAction_RestoreGameOptionIntDefault(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf4d6c5f9:
    OnAction_RestoreGameOptionRealDefault(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf54de4bc:
    OnAction_SetGameOptionBool(mgr, msg, PayloadOf< SLdrGameOptionBoolActionPayload >(msg));
    break;
  }
}

void CGameOptionsAccessorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginFrame().Connect(mBeginFrameSlot);
  mBeginFrameSlot.SetActive(false);
}

CGameOptionsAccessorGOC::~CGameOptionsAccessorGOC() {}

inline const CDataEnumValue& CGameOptionsAccessorGOC::OptionOf(const SConnection& connection) const {
  const CDataEnumValue& option = static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria).x8_;
  return option.IsValid() ? option : Properties< SLdrGameOptionsAccessor >().x8_;
}

inline bool CGameOptionsAccessorGOC::IsAbout(const SConnection& connection, const CDataEnumValue& option) const {
  const CDataEnumValue& own = static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria).x8_;
  return option == own || (!own.IsValid() && option == Properties< SLdrGameOptionsAccessor >().x8_);
}

template < typename TPayload >
inline void CGameOptionsAccessorGOC::QueueOption(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                                 const CDataEnumValue& option, TPayload& payload,
                                                 const NScriptMsg::SOriginator& originator) {
  const rstl::rc_ptr< TPayload > sent = NewPayload(payload);
  const SConnectionRange connections = GetConnectionRange(event, skOptionCriteria);
  for (const SConnection& connection : connections) {
    if (IsAbout(connection, option)) {
      QueueScriptMessagesForConnection(mgr, connection, AsPayload(sent), originator);
    }
  }
}

inline void CGameOptionsAccessorGOC::DisconnectFromOptions() {
  mRealChangedSlot.reset();
  mBoolChangedSlot.reset();
  mIntChangedSlot.reset();
  mEnumChangedSlot.reset();
}

void CGameOptionsAccessorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    OnActivation(mgr);
  }
}

void CGameOptionsAccessorGOC::OnActivation(CStateManager& mgr) {
  mQueryAll = true;
  mBeginFrameSlot.SetActive(true);
}

void CGameOptionsAccessorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    OnActivation(mgr);
  } else {
    DisconnectFromOptions();
  }
}

void CGameOptionsAccessorGOC::BeginFrame(CStateManager& mgr, float dt) {
  if (mQueryAll) {
    CGameOptions& options = *mgr.GameState().GameOptions();
    mReals.reserve(options.GetReals().size());
    mBools.reserve(options.GetBools().size());
    mInts.reserve(options.GetInts().size());
    mEnums.reserve(options.GetEnums().size());
    mRealChangedSlot = options.ConnectGameOptionRealChanged(TFunctorR< void, const CDataEnumValue&, const float >(
        this, &CGameOptionsAccessorGOC::OnGameOptionRealChanged));
    mBoolChangedSlot = options.ConnectGameOptionBoolChanged(
        TFunctorR< void, const CDataEnumValue&, const bool >(this, &CGameOptionsAccessorGOC::OnGameOptionBoolChanged));
    mIntChangedSlot = options.ConnectGameOptionIntChanged(
        TFunctorR< void, const CDataEnumValue&, const int >(this, &CGameOptionsAccessorGOC::OnGameOptionIntChanged));
    mEnumChangedSlot =
        options.ConnectGameOptionEnumChanged(TFunctorR< void, const CDataEnumValue&, const CDataEnumValue& >(
            this, &CGameOptionsAccessorGOC::OnGameOptionEnumChanged));
    for (const SConnection& connection : GetConnectionRange(skSE_Real, skOptionCriteria)) {
      const CDataEnumValue& option = OptionOf(connection);
      mReals.insert_or_assign(CDataEnumValue(option), options.GetRealValue(option));
    }
    for (const SConnection& connection : GetConnectionRange(skSE_Bool, skOptionCriteria)) {
      const CDataEnumValue& option = OptionOf(connection);
      mBools.insert_or_assign(CDataEnumValue(option), options.GetBoolValue(option));
    }
    for (const SConnection& connection : GetConnectionRange(skSE_Int, skOptionCriteria)) {
      const CDataEnumValue& option = OptionOf(connection);
      mInts.insert_or_assign(CDataEnumValue(option), options.GetIntValue(option));
    }
    for (const SConnection& connection : GetConnectionRange(skSE_Enum, skOptionCriteria)) {
      const CDataEnumValue& option = OptionOf(connection);
      mEnums.insert_or_assign(option, options.GetEnumValue(option));
    }
    mQueryAll = false;
  }
  const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
  for (int i = 0; i < mReals.size(); ++i) {
    const CDataEnumValue option = mReals.keys()[i];
    SLdrRealActionPayload payload;
    payload.mValue = mReals.values()[i];
    QueueOption(mgr, skSE_Real, option, payload, originator);
  }
  mReals.clear();
  for (int i = 0; i < mBools.size(); ++i) {
    const CDataEnumValue option = mBools.keys()[i];
    SLdrBoolActionPayload payload;
    payload.x8_ = mBools.values()[i];
    QueueOption(mgr, skSE_Bool, option, payload, originator);
  }
  mBools.clear();
  for (int i = 0; i < mInts.size(); ++i) {
    const CDataEnumValue option = mInts.keys()[i];
    SLdrIntActionPayload payload;
    payload.x8_ = mInts.values()[i];
    QueueOption(mgr, skSE_Int, option, payload, originator);
  }
  mInts.clear();
  for (int i = 0; i < mEnums.size(); ++i) {
    const CDataEnumValue option = mEnums.keys()[i];
    SLdrDataEnumValueActionPayload payload;
    payload.mValue = mEnums.values()[i];
    QueueOption(mgr, skSE_Enum, option, payload, originator);
  }
  mEnums.clear();
  mBeginFrameSlot.SetActive(false);
}

void CGameOptionsAccessorGOC::OnGameOptionRealChanged(const CDataEnumValue& option, float value) {
  if (!IsReallyActive()) {
    return;
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Real, skOptionCriteria)) {
    if (IsAbout(connection, option)) {
      mReals.insert_or_assign(option, value);
      mBeginFrameSlot.SetActive(true);
      return;
    }
  }
}

void CGameOptionsAccessorGOC::OnGameOptionBoolChanged(const CDataEnumValue& option, bool value) {
  if (!IsReallyActive()) {
    return;
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Bool, skOptionCriteria)) {
    if (IsAbout(connection, option)) {
      mBools.insert_or_assign(option, value);
      mBeginFrameSlot.SetActive(true);
      return;
    }
  }
}

void CGameOptionsAccessorGOC::OnGameOptionIntChanged(const CDataEnumValue& option, int value) {
  if (!IsReallyActive()) {
    return;
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Int, skOptionCriteria)) {
    if (IsAbout(connection, option)) {
      mInts.insert_or_assign(option, value);
      mBeginFrameSlot.SetActive(true);
      return;
    }
  }
}

void CGameOptionsAccessorGOC::OnGameOptionEnumChanged(const CDataEnumValue& option, const CDataEnumValue& value) {
  if (!IsReallyActive()) {
    return;
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Enum, skOptionCriteria)) {
    if (IsAbout(connection, option)) {
      mEnums.insert_or_assign(option, value);
      mBeginFrameSlot.SetActive(true);
      return;
    }
  }
}

void CGameOptionsAccessorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeginFrameSlot.Disconnect();
  DisconnectFromOptions();
}

void CGameOptionsAccessorGOC::OnAction_QueryAllGameOptions(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CGameOptions& options = *mgr.GetGameState().GameOptions();
  const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
  for (const SConnection& connection : GetConnectionRange(skSE_Real, skOptionCriteria)) {
    const CDataEnumValue& option = OptionOf(connection);
    SLdrRealActionPayload payload;
    payload.mValue = options.GetRealValue(option);
    QueueScriptMessagesForConnection(mgr, connection, AsPayload(NewPayload(payload)), originator);
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Bool, skOptionCriteria)) {
    const CDataEnumValue& option = OptionOf(connection);
    SLdrBoolActionPayload payload;
    payload.x8_ = options.GetBoolValue(option);
    QueueScriptMessagesForConnection(mgr, connection, AsPayload(NewPayload(payload)), originator);
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Int, skOptionCriteria)) {
    const CDataEnumValue& option = OptionOf(connection);
    SLdrIntActionPayload payload;
    payload.x8_ = options.GetIntValue(option);
    QueueScriptMessagesForConnection(mgr, connection, AsPayload(NewPayload(payload)), originator);
  }
  for (const SConnection& connection : GetConnectionRange(skSE_Enum, skOptionCriteria)) {
    const CDataEnumValue& option = OptionOf(connection);
    SLdrDataEnumValueActionPayload payload;
    payload.mValue = options.GetEnumValue(option);
    QueueScriptMessagesForConnection(mgr, connection, AsPayload(NewPayload(payload)), originator);
  }
}

void CGameOptionsAccessorGOC::OnAction_QueryGameOptionReal(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SLdrRealActionPayload value;
    value.mValue = mgr.GetGameState().GameOptions()->GetRealValue(payload.mValue);
    QueueOption(mgr, skSE_Real, payload.mValue, value,
                NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
  }
}

void CGameOptionsAccessorGOC::OnAction_SetGameOptionReal(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrGameOptionRealActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option = payload.x8_.IsValid() ? payload.x8_ : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->SetRealValue(option, AsReal(payload.xc_));
  }
}

void CGameOptionsAccessorGOC::OnAction_RestoreGameOptionRealDefault(CStateManager& mgr, const CScriptMsg& msg,
                                                                    const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option =
        payload.mValue.IsValid() ? payload.mValue : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->RestoreRealDefault(option);
  }
}

void CGameOptionsAccessorGOC::OnAction_QueryGameOptionBool(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SLdrBoolActionPayload value;
    value.x8_ = mgr.GetGameState().GameOptions()->GetBoolValue(payload.mValue);
    QueueOption(mgr, skSE_Bool, payload.mValue, value,
                NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
  }
}

void CGameOptionsAccessorGOC::OnAction_SetGameOptionBool(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrGameOptionBoolActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option = payload.x8_.IsValid() ? payload.x8_ : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->SetBoolValue(option, payload.xc_);
  }
}

void CGameOptionsAccessorGOC::OnAction_RestoreGameOptionBoolDefault(CStateManager& mgr, const CScriptMsg& msg,
                                                                    const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option =
        payload.mValue.IsValid() ? payload.mValue : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->RestoreBoolDefault(option);
  }
}

void CGameOptionsAccessorGOC::OnAction_QueryGameOptionInt(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SLdrIntActionPayload value;
    value.x8_ = mgr.GetGameState().GameOptions()->GetIntValue(payload.mValue);
    QueueOption(mgr, skSE_Int, payload.mValue, value,
                NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
  }
}

void CGameOptionsAccessorGOC::OnAction_SetGameOptionInt(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrGameOptionIntActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option = payload.x8_.IsValid() ? payload.x8_ : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->SetIntValue(option, payload.xc_);
  }
}

void CGameOptionsAccessorGOC::OnAction_RestoreGameOptionIntDefault(CStateManager& mgr, const CScriptMsg& msg,
                                                                   const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option =
        payload.mValue.IsValid() ? payload.mValue : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->RestoreIntDefault(option);
  }
}

void CGameOptionsAccessorGOC::OnAction_QueryGameOptionEnum(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SLdrDataEnumValueActionPayload value;
    value.mValue = mgr.GetGameState().GameOptions()->GetEnumValue(payload.mValue);
    QueueOption(mgr, skSE_Enum, payload.mValue, value,
                NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
  }
}

void CGameOptionsAccessorGOC::OnAction_SetGameOptionEnum(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrGameOptionEnumActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option = payload.x8_.IsValid() ? payload.x8_ : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->SetEnumValue(option, payload.xc_);
  }
}

void CGameOptionsAccessorGOC::OnAction_RestoreGameOptionEnumDefault(CStateManager& mgr, const CScriptMsg& msg,
                                                                    const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const CDataEnumValue& option =
        payload.mValue.IsValid() ? payload.mValue : Properties< SLdrGameOptionsAccessor >().x8_;
    mgr.GameState().GameOptions()->RestoreEnumDefault(option);
  }
}

void CGameOptionsAccessorGOC::OnAction_RestoreGameOptionDefaults(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameState().GameOptions()->RestoreDefaults();
  }
}

COMPONENT_CONSTRUCT(CGameOptionsAccessorGOC)
COMPONENT_SIZE(CGameOptionsAccessorGOC)
