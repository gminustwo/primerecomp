#include "MetroidPrime/Components/CBroadcastAudioEventListenerGOC.hpp"

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastAudioEventListener.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

static NScriptMsg::EScriptAction skReceiveEventStarted = {0xe8c319c};
static NScriptMsg::EScriptAction skReceiveEventEnded = {0xb1c9fc48};
static NScriptMsg::EScriptAction skReceiveEventTriggered = {0xa6e8ae2};
static NScriptMsg::EScriptEvent skStarted = {0x88ecec41};
static NScriptMsg::EScriptEvent skStartedCriteria = {0xfd9ef3fa};
static NScriptMsg::EScriptEvent skEnded = {0x38b6543f};
static NScriptMsg::EScriptEvent skEndedCriteria = {0xa130d20c};
static NScriptMsg::EScriptEvent skTriggered = {0x18637478};
static NScriptMsg::EScriptEvent skTriggeredCriteria = {0x2bf7a92b};

COMPONENT_CASTS_SOURCE(CBroadcastAudioEventListenerGOC, 0x458501cf)

COMPONENT_TYPE_SOURCE(CBroadcastAudioEventListenerGOC, 0x458501cf)

NScriptMsg::EScriptAction CBroadcastAudioEventListenerGOC::GetReceiveEventStartedAction() {
  return skReceiveEventStarted;
}

NScriptMsg::EScriptAction CBroadcastAudioEventListenerGOC::GetReceiveEventEndedAction() {
  return skReceiveEventEnded;
}

NScriptMsg::EScriptAction CBroadcastAudioEventListenerGOC::GetReceiveEventTriggeredAction() {
  return skReceiveEventTriggered;
}

CBroadcastAudioEventListenerGOC::CBroadcastAudioEventListenerGOC(SGOComponentInfo& info)
: IBroadcastListenerGOC(info)
, mTransformChangedCallbackSlot(*this, &CBroadcastAudioEventListenerGOC::TransformChangedCallback)
, mStartedCount(0) {}

CBroadcastAudioEventListenerGOC::~CBroadcastAudioEventListenerGOC() {}

void CBroadcastAudioEventListenerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RefreshPrimitiveShapeList();
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CBroadcastAudioEventListenerGOC::RefreshPrimitiveShapeList() {
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrBroadcastAudioEventListener >().x8_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
}

void CBroadcastAudioEventListenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  } else {
    RemoveFromSpatialLookup();
  }
}

void CBroadcastAudioEventListenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveFromSpatialLookup();
  mTransformChangedCallbackSlot.Disconnect();
}

void CBroadcastAudioEventListenerGOC::TransformChangedCallback(const CEntityGOC& entity) {
  if (mHandle.valid()) {
    mHandle->Update(mShapes.empty() ? nullptr : &mShapes, entity.Placement().mTransform, entity.Placement().mScale);
  }
}

void CBroadcastAudioEventListenerGOC::AddToSpatialLookup(CStateManager& mgr) {
  const CObjectId kind = Properties< SLdrBroadcastAudioEventListener >().x30_.GetType();
  if (!mHandle.valid()) {
    const CEntityGOC& entity = *EntityGOC();
    if (kind != CObjectId::Invalid()) {
      const TPrimitiveShapeList* const shapes = mShapes.empty() ? nullptr : &mShapes;
      mHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
          kind, GetUniqueId(), entity.GetAreaId(), shapes, entity.Placement().mTransform, entity.Placement().mScale);
    }
  }
  mTransformChangedCallbackSlot.SetActive(true);
}

void CBroadcastAudioEventListenerGOC::RemoveFromSpatialLookup() {
  mHandle.clear();
  mTransformChangedCallbackSlot.SetActive(false);
}

bool CBroadcastAudioEventListenerGOC::MatchEvent(const CDataEnumValue& event) {
  return Properties< SLdrBroadcastAudioEventListener >().x30_.IsBitSet(event);
}

void CBroadcastAudioEventListenerGOC::OnAction_ReceiveEventStarted(CStateManager& mgr, const CScriptMsg& msg,
                                                                   const SLdrDataEnumValueActionPayload& payload) {
  if (MatchEvent(payload.mValue)) {
    if (!Properties< SLdrBroadcastAudioEventListener >().xb0_ || mStartedCount++ == 0) {
      OnBroadcast(mgr, payload.mValue, msg.GetOriginator(), skStarted, skStartedCriteria);
    }
  }
}

void CBroadcastAudioEventListenerGOC::OnAction_ReceiveEventEnded(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (!MatchEvent(payload.mValue)) {
    return;
  }
  if (Properties< SLdrBroadcastAudioEventListener >().xb0_) {
    const int count = mStartedCount - 1;
    mStartedCount = mStartedCount > 0 ? count : 0;
    if (count != 0) {
      return;
    }
  }
  OnBroadcast(mgr, payload.mValue, msg.GetOriginator(), skEnded, skEndedCriteria);
}

void CBroadcastAudioEventListenerGOC::OnAction_ReceiveEventTriggered(CStateManager& mgr, const CScriptMsg& msg,
                                                                     const SLdrDataEnumValueActionPayload& payload) {
  if (MatchEvent(payload.mValue)) {
    OnBroadcast(mgr, payload.mValue, msg.GetOriginator(), skTriggered, skTriggeredCriteria);
  }
}

void CBroadcastAudioEventListenerGOC::OnBroadcast(CStateManager& mgr, const CDataEnumValue& event,
                                                  const NScriptMsg::SOriginator& originator,
                                                  NScriptMsg::EScriptEvent scriptEvent,
                                                  NScriptMsg::EScriptEvent criteriaEvent) {
  QueueScriptMsgs(scriptEvent, mgr);
  const SConnectionRange connections = GetConnectionRange(criteriaEvent, ETypedefInterfaceType(-0x59d5ecc3));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    const CDataEnumValue& value =
        static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_;
    if (!value.IsValid() || value == event) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CBroadcastAudioEventListenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xa6e8ae2:
    OnAction_ReceiveEventTriggered(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xe8c319c:
    OnAction_ReceiveEventStarted(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  case 0xb1c9fc48:
    OnAction_ReceiveEventEnded(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CBroadcastAudioEventListenerGOC)
COMPONENT_SIZE(CBroadcastAudioEventListenerGOC)
