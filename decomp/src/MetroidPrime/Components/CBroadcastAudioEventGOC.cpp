#include "MetroidPrime/Components/CBroadcastAudioEventGOC.hpp"

#include "Kyoto/Audio/CAudioSoundEffectEvent.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CBroadcastAudioEventListenerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastAudioEvent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "rstl/growable_reserved_vector.hpp"

// Each once for everybody and once for one event. The names are guesses.
static NScriptMsg::EScriptEvent skStarted = {0xd511ba5e};
static NScriptMsg::EScriptEvent skStartedCriteria = {0xacebe866};
static NScriptMsg::EScriptEvent skEnded = {0x9a491cd};
static NScriptMsg::EScriptEvent skEndedCriteria = {0xea080dc1};
static NScriptMsg::EScriptEvent skTriggered = {0xf8aa3094};
static NScriptMsg::EScriptEvent skTriggeredCriteria = {0x311ba72c};

namespace {
class CCollectVisitor : public IComponentSpatialVisitorNc { // the name is a guess
public:
  inline explicit CCollectVisitor(rstl::growable_reserved_vector< TUniqueId, 128 >& ids) : mIds(ids) {}
  ~CCollectVisitor() override {}

  void Visit(TUniqueId id) override { mIds.push_back(id); }

private:
  rstl::growable_reserved_vector< TUniqueId, 128 >& mIds;
};
} // namespace

COMPONENT_CASTS_SOURCE(CBroadcastAudioEventGOC, 0x62fc6e51)

COMPONENT_TYPE_SOURCE(CBroadcastAudioEventGOC, 0x62fc6e51)

CBroadcastAudioEventGOC::CBroadcastAudioEventGOC(SGOComponentInfo& info)
: IBroadcasterGOC(info), mBroadcasting(Properties< SLdrBroadcastAudioEvent >().x40_) {}

CBroadcastAudioEventGOC::~CBroadcastAudioEventGOC() {}

void CBroadcastAudioEventGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mStateManager = mgr.GetWeakThis();
  RefreshPrimitiveShapeLists();
}

void CBroadcastAudioEventGOC::RefreshPrimitiveShapeLists() {
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrBroadcastAudioEvent >().x18_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
}

void CBroadcastAudioEventGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (IsReallyActive() && mBroadcasting) {
    ConnectListenerCallback();
  }
}

void CBroadcastAudioEventGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mBroadcasting) {
      ConnectListenerCallback();
    }
  } else {
    DisconnectListenerCallback();
  }
}

void CBroadcastAudioEventGOC::ConnectListenerCallback() {
  if (mListener.get() == nullptr) {
    mListener = CAudioManager::AddAudioEffectEventListener(
        TFunctorR< void, const CAudioSoundEffectEvent&, CAudioManager::ESoundEventEvent >(
            this, &CBroadcastAudioEventGOC::SoundEffectEventCallback),
        true);
  }
}

void CBroadcastAudioEventGOC::DisconnectListenerCallback() {
  mListener.reset();
}

void CBroadcastAudioEventGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DisconnectListenerCallback();
}

void CBroadcastAudioEventGOC::OnAction_StartBroadcasting(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mBroadcasting = true;
    ConnectListenerCallback();
  }
}

void CBroadcastAudioEventGOC::OnAction_StopBroadcasting(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    DisconnectListenerCallback();
    mBroadcasting = false;
  }
}

inline NScriptMsg::SOriginator CBroadcastAudioEventGOC::OriginatorFor(const CScriptMsg& msg) const {
  NScriptMsg::SOriginator originator = msg.GetOriginator();
  if (originator.mId == kInvalidUniqueId) {
    originator = OriginatorOf(*this);
  }
  return originator;
}

void CBroadcastAudioEventGOC::OnAction_BroadcastStartEvent(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrDataEnumValueActionPayload& payload) {
  DoNotifications(mgr, OriginatorFor(msg), payload.mValue, CAudioManager::kSEE_LingeringStarted);
}

void CBroadcastAudioEventGOC::OnAction_BroadcastStopEvent(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  DoNotifications(mgr, OriginatorFor(msg), payload.mValue, CAudioManager::kSEE_LingeringEnded);
}

void CBroadcastAudioEventGOC::OnAction_BroadcastTriggerEvent(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  DoNotifications(mgr, OriginatorFor(msg), payload.mValue, CAudioManager::kSEE_Started);
}

void CBroadcastAudioEventGOC::DoNotifications(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                              const CDataEnumValue& event, CAudioManager::ESoundEventEvent what) {
  switch (what) {
  case CAudioManager::kSEE_Started:
    DoBroadcast(mgr, originator, event, CBroadcastAudioEventListenerGOC::GetReceiveEventTriggeredAction(), skTriggered);
    QueueScriptMsgs(skTriggered, mgr, originator);
    DoCriteriaEvents(mgr, originator, event, skTriggeredCriteria);
    break;
  case CAudioManager::kSEE_LingeringStarted:
    DoBroadcast(mgr, originator, event, CBroadcastAudioEventListenerGOC::GetReceiveEventStartedAction(), skStarted);
    QueueScriptMsgs(skStarted, mgr, originator);
    DoCriteriaEvents(mgr, originator, event, skStartedCriteria);
    break;
  case CAudioManager::kSEE_LingeringEnded:
    DoBroadcast(mgr, originator, event, CBroadcastAudioEventListenerGOC::GetReceiveEventEndedAction(), skEnded);
    QueueScriptMsgs(skEnded, mgr, originator);
    DoCriteriaEvents(mgr, originator, event, skEndedCriteria);
    break;
  }
}

void CBroadcastAudioEventGOC::SoundEffectEventCallback(const CAudioSoundEffectEvent& event,
                                                       CAudioManager::ESoundEventEvent what) {
  if (event.GetId() != Properties< SLdrBroadcastAudioEvent >().x8_) {
    return;
  }
  const rstl::strong_ptr< CStateManager > mgr = mStateManager.lock();
  if (mgr.get() != nullptr) {
    const CDataEnumValue value(event.GetValue(), event.GetId());
    DoNotifications(*mgr, NScriptMsg::SOriginator(GetEntityUniqueId(), EntityGOC()->Placement().mTransform), value, what);
  }
}

static inline CScriptMsg CreateEventMsg(NScriptMsg::EScriptAction action, TUniqueId sender,
                                        const NScriptMsg::SOriginator& originator, const CDataEnumValue& event,
                                        NScriptMsg::EScriptEvent scriptEvent) {
  const rstl::rc_ptr< SLdrDataEnumValueActionPayload > payload = NewPayload< SLdrDataEnumValueActionPayload >();
  payload->mValue = event;
  return CScriptMsg::CreateWithOriginator(action, sender, kInvalidUniqueId, originator, AsPayload(payload), scriptEvent);
}

void CBroadcastAudioEventGOC::DoBroadcast(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                          const CDataEnumValue& event, NScriptMsg::EScriptAction action,
                                          NScriptMsg::EScriptEvent scriptEvent) {
  if (!IsReallyActive()) {
    return;
  }
  const SLdrBroadcastAudioEvent& properties = Properties< SLdrBroadcastAudioEvent >();
  const CComponentSpatialLookupManager& lookup = *mgr.GameData()->GetComponentSpatialLookupManager();
  rstl::growable_reserved_vector< TUniqueId, 128 > targets;
  if (properties.x42_) {
    const TAreaId area = EntityGOC()->GetArea()->GetId();
    if (properties.x41_) {
      CCollectVisitor visitor(targets);
      lookup.VisitAllComponentsForArea(properties.x8_, area, visitor);
    } else {
      const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
      lookup.GetComponentsInBoundsForArea(mgr, properties.x8_, mShapes, placement.mTransform, placement.mScale, area,
                                          targets);
    }
  } else if (properties.x41_) {
    CCollectVisitor visitor(targets);
    lookup.VisitAllComponents(properties.x8_, visitor);
  } else {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    lookup.GetComponentsInBounds(mgr, properties.x8_, mShapes, placement.mTransform, placement.mScale, targets);
  }
  if (targets.empty()) {
    return;
  }
  CScriptMsg msg = CreateEventMsg(action, GetUniqueId(), originator, event, scriptEvent);
  for (const TUniqueId& id : targets) {
    if (CBroadcastAudioEventListenerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id)) != nullptr) {
      msg.SetTarget(id);
      QueueScriptMsg(msg);
    }
  }
}

void CBroadcastAudioEventGOC::DoCriteriaEvents(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                               const CDataEnumValue& event, NScriptMsg::EScriptEvent scriptEvent) {
  const SConnectionRange connections = GetConnectionRange(scriptEvent, ETypedefInterfaceType(-0x59d5ecc3));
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

void CBroadcastAudioEventGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42369909:
    OnAction_BroadcastTriggerEvent(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4b56a956:
    OnAction_StopBroadcasting(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6770d0bf:
    OnAction_BroadcastStartEvent(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xae5f78f4:
    OnAction_BroadcastStopEvent(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xe86b71b2:
    OnAction_StartBroadcasting(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CBroadcastAudioEventGOC)
COMPONENT_SIZE(CBroadcastAudioEventGOC)
