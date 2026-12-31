#include "MetroidPrime/Components/CInventoryItemGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEqualsIntegerEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryItem.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skAmountChanged = {0xbbca57d0};
static const NScriptMsg::EScriptEvent skAmountDecreased = {0x69f8933f};
static const NScriptMsg::EScriptEvent skAmountIncreased = {0xc9629039};
static const NScriptMsg::EScriptEvent skCapacityReached = {0x4c3b4729};
static const NScriptMsg::EScriptEvent skAmountEquals = {0x47da33e5};
static const NScriptMsg::EScriptEvent skCapacityChanged = {0x2ad69fbc};
static const NScriptMsg::EScriptEvent skQueriedAmount = {0xef485910};
static const NScriptMsg::EScriptLink skSL_Source = {0xc4642cad};
static const EComponentInterfaceType skCounterInterface = EComponentInterfaceType(0xa7db53c1);
static const ETypedefInterfaceType skIntCriteria = ETypedefInterfaceType(0xceae520);
static const ETypedefInterfaceType skItemCriteria = ETypedefInterfaceType(0xdc0cc904);

static inline CPlayerState* PlayerState(CStateManager& mgr) { return &mgr.GameState().PlayerState(); }
static inline const CPlayerState* GetPlayerState(const CStateManager& mgr) { return &mgr.GetGameState().GetPlayerState(); }

COMPONENT_CASTS_SOURCE(CInventoryItemGOC, 0xf34edd1f)

CInventoryItemGOC::CInventoryItemGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mInventoryAmountChangedSlot(*this, &CInventoryItemGOC::InventoryAmountChanged)
, mInventoryCapacityChangedSlot(*this, &CInventoryItemGOC::InventoryCapacityChanged) {}

CInventoryItemGOC::~CInventoryItemGOC() {}

COMPONENT_TYPE_SOURCE(CInventoryItemGOC, 0xf34edd1f)

COMPONENT_INTERFACE_SOURCE(CInventoryItemGOC, 0xf34edd1f)

void CInventoryItemGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x284824df:
    OnAction_SetAmountUsingSource(mgr, msg);
    break;
  case 0x362868ee:
    OnAction_QueryAmount(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x44f659bf:
    OnAction_SetCapacity(mgr, msg, PayloadOf< SLdrInventoryActionPayload >(msg));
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
  case 0x7ded1761:
    OnAction_ChangeAmount(mgr, msg, PayloadOf< SLdrInventoryActionPayload >(msg));
    break;
  case 0x8626a718:
    OnAction_SetCapacityUsingSource(mgr, msg);
    break;
  case 0x8c3aa353:
    OnAction_ChangeCapacity(mgr, msg, PayloadOf< SLdrInventoryActionPayload >(msg));
    break;
  case 0x9f1de021:
    OnAction_SetAmount(mgr, msg, PayloadOf< SLdrInventoryActionPayload >(msg));
    break;
  }
}

void CInventoryItemGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CInventoryItemGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mInventoryAmountChangedSlot.Disconnect();
  mInventoryCapacityChangedSlot.Disconnect();
}

void CInventoryItemGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EvaluateInventoryCountEvents(mgr);
  }
}

void CInventoryItemGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->InventoryAmount().Connect(mInventoryAmountChangedSlot);
  EntityGOC()->GetArea()->InventoryCapacity().Connect(mInventoryCapacityChangedSlot);
  EvaluateConnectionStatus(mgr);
}

// It only listens to what somebody waits for.
void CInventoryItemGOC::EvaluateConnectionStatus(CStateManager& mgr) {
  mInventoryAmountChangedSlot.SetActive(HasConnectedEvent(skAmountChanged) || HasConnectedEvent(skAmountDecreased) ||
                                        HasConnectedEvent(skAmountIncreased) || HasConnectedEvent(skAmountEquals));
  mInventoryCapacityChangedSlot.SetActive(HasConnectedEvent(skCapacityChanged));
}

void CInventoryItemGOC::InventoryAmountChanged(CStateManager& mgr, const CDataEnumValue& item, float before,
                                               float after) {
  if (!Properties< SLdrInventoryItem >().x8_.IsValid() || !(item == Properties< SLdrInventoryItem >().x8_) ||
      !IsReallyActive()) {
    return;
  }
  QueueScriptMsgs(skAmountChanged, mgr);
  if (before > after) {
    QueueScriptMsgs(skAmountDecreased, mgr);
  } else if (before < after) {
    QueueScriptMsgs(skAmountIncreased, mgr);
  }
  if (HasConnectedEvent(skCapacityReached) && GetPlayerState(mgr)->GetInventoryCapacityReal32(item) <= before) {
    QueueScriptMsgs(skCapacityReached, mgr);
  }
  EvaluateInventoryCountEvents(mgr);
}

void CInventoryItemGOC::InventoryCapacityChanged(CStateManager& mgr, const CDataEnumValue& item, float before,
                                                 float after) {
  if (Properties< SLdrInventoryItem >().x8_.IsValid() && item == Properties< SLdrInventoryItem >().x8_ &&
      IsReallyActive()) {
    QueueScriptMsgs(skCapacityChanged, mgr);
  }
}

void CInventoryItemGOC::EvaluateInventoryCountEvents(CStateManager& mgr) {
  const int count = GetCurrentInventoryCount(mgr);
  const SConnectionRange connections = GetConnectionRange(skAmountEquals, skIntCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (count == int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
    }
  }
}

int CInventoryItemGOC::GetCurrentInventoryCount(const CStateManager& mgr) const {
  const CPlayerState* const player = GetPlayerState(mgr);
  return Properties< SLdrInventoryItem >().x8_.IsValid()
             ? player->GetInventoryCountInt32(Properties< SLdrInventoryItem >().x8_)
             : 0;
}

void CInventoryItemGOC::SetCurrentInventoryCount(CStateManager& mgr, int count) {
  if (!IsReallyActive()) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (Properties< SLdrInventoryItem >().x8_.IsValid()) {
    player->SetInventoryCount(Properties< SLdrInventoryItem >().x8_, count);
  }
}

void CInventoryItemGOC::OnAction_SetAmount(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrInventoryActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (payload.x8_.IsValid()) {
    player->SetInventoryCount(payload.x8_, int(payload.xc_));
  }
}

void CInventoryItemGOC::OnAction_ChangeAmount(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrInventoryActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (int(payload.xc_) < 0) {
    if (payload.x8_.IsValid()) {
      player->RemoveFromInventory(payload.x8_, -int(payload.xc_));
    }
  } else if (payload.x8_.IsValid()) {
    player->AddToInventory(mgr, payload.x8_, int(payload.xc_), NPlayerState::EPlayAcquiredEffects(0),
                           CTransform4f::skIdentity);
  }
}

void CInventoryItemGOC::OnAction_SetCapacity(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrInventoryActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (payload.x8_.IsValid()) {
    player->SetInventoryCapacity(payload.x8_, int(payload.xc_));
  }
}

void CInventoryItemGOC::OnAction_ChangeCapacity(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrInventoryActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (payload.x8_.IsValid()) {
    player->SetInventoryCapacity(payload.x8_, player->GetInventoryCapacityInt32(payload.x8_) + int(payload.xc_));
  }
}

void CInventoryItemGOC::OnAction_SetAmountUsingSource(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CCounterGOC* const source = CCounterGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Source, skCounterInterface)));
  if (source == nullptr) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (Properties< SLdrInventoryItem >().x8_.IsValid()) {
    player->SetInventoryCount(Properties< SLdrInventoryItem >().x8_, source->GetValue());
  }
}

void CInventoryItemGOC::OnAction_SetCapacityUsingSource(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CCounterGOC* const source = CCounterGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Source, skCounterInterface)));
  if (source == nullptr) {
    return;
  }
  CPlayerState* const player = PlayerState(mgr);
  if (Properties< SLdrInventoryItem >().x8_.IsValid()) {
    player->SetInventoryCapacity(Properties< SLdrInventoryItem >().x8_, source->GetValue());
  }
}

void CInventoryItemGOC::OnAction_QueryAmount(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrDataEnumValueActionPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  const CPlayerState* const player = GetPlayerState(mgr);
  if (!payload.mValue.IsValid()) {
    return;
  }
  const SConnectionRange connections = GetConnectionRange(skQueriedAmount, skItemCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrDataEnumValueEqualsIntegerEventCriteria& criteria =
        static_cast< const SLdrDataEnumValueEqualsIntegerEventCriteria& >(*it->mCriteria);
    if (!criteria.x8_.IsValid()) {
      continue;
    }
    const float count = player->GetInventory().GetCountReal32(payload.mValue);
    if (criteria.x8_ == payload.mValue && int(criteria.xc_) == int(__builtin_floorf(count + 0.5f))) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), msg.GetOriginator());
    }
  }
}

COMPONENT_CONSTRUCT(CInventoryItemGOC)
COMPONENT_SIZE(CInventoryItemGOC)
