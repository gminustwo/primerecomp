#include "MetroidPrime/Components/CMIDIReceiverGOC.hpp"

#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NMIDINoteEventCriteria.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIReceiver.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Entered = {0x31cad6e8};
static const NScriptMsg::EScriptEvent skSE_Left = {0x3a3bdb3f};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0x295f4c3d};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0x29aa382f};
static const NScriptMsg::EScriptEvent skSE_NoteSelected = {0x2173361b};
static const NScriptMsg::EScriptEvent skSE_NoteReleased = {0x7ec3dcff};
static const NScriptMsg::EScriptEvent skSE_NoteOnIf = {0xb97195d6};
static const NScriptMsg::EScriptEvent skSE_NoteOffIf = {0x8e1ef397};
static const NScriptMsg::EScriptEvent skSE_ControllerIf = {0x4552c7e9};
static const NScriptMsg::EScriptLink skSL_Responder = {0xc5448c70};
static const CGuid skMIDIReceiverLookup(0x924883f, 0x5ec3, 0x48a6, 0x9c, 0x3b, 0xa0, 0x7f, 0xa5, 0x57, 0x00, 0xc6);

COMPONENT_CASTS_SOURCE(CMIDIReceiverGOC, 0x4f10becb)

COMPONENT_TYPE_SOURCE(CMIDIReceiverGOC, 0x4f10becb)

COMPONENT_INTERFACE_SOURCE(CMIDIReceiverGOC, 0x4f10becb)

void CMIDIReceiverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x78d127a2:
    OnAction_DisableReception(mgr, msg);
    break;
  case 0xb31ae5e3:
    OnAction_EnableReception(mgr, msg);
    break;
  }
}

CMIDIReceiverGOC::CMIDIReceiverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mReceiving(Properties< SLdrMIDIReceiver >().x60_)
, mTransformChangedCallbackSlot(*this, &CMIDIReceiverGOC::TransformChangedCallback) {}

CMIDIReceiverGOC::~CMIDIReceiverGOC() {}

void CMIDIReceiverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrMIDIReceiver >().x38_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(false);
  if (IsReallyActive() && mReceiving) {
    AddToSpatialLookup(mgr);
  }
}

void CMIDIReceiverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mResponders.FindLinkedResponders(mgr, *this, skSL_Responder);
}

void CMIDIReceiverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mReceiving) {
      AddToSpatialLookup(mgr);
    }
  } else if (mReceiving) {
    RemoveFromSpatialLookup();
  }
}

void CMIDIReceiverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveFromSpatialLookup();
  mTransformChangedCallbackSlot.Disconnect();
  mShapes.clear();
  mResponders.Clear();
}

void CMIDIReceiverGOC::OnAction_EnableReception(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mReceiving) {
    AddToSpatialLookup(mgr);
    mReceiving = true;
  }
}

void CMIDIReceiverGOC::OnAction_DisableReception(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mReceiving) {
    RemoveFromSpatialLookup();
    mReceiving = false;
  }
}

void CMIDIReceiverGOC::TransformChangedCallback(const CEntityGOC& entity) {
  if (mLookupHandle.valid()) {
    mLookupHandle->Update(&mShapes, entity.Placement().mTransform, entity.Placement().mScale);
  }
}

void CMIDIReceiverGOC::AddToSpatialLookup(CStateManager& mgr) {
  if (!mLookupHandle.valid()) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    mLookupHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
        skMIDIReceiverLookup, GetUniqueId(), EntityGOC()->GetAreaId(), &mShapes, placement.mTransform,
        placement.mScale);
  }
  mTransformChangedCallbackSlot.SetActive(true);
}

void CMIDIReceiverGOC::RemoveFromSpatialLookup() {
  mLookupHandle.clear();
  mTransformChangedCallbackSlot.SetActive(false);
}

void CMIDIReceiverGOC::Enter(CStateManager& mgr) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Entered, mgr);
    mResponders.BroadcastEnter(mgr, GetUniqueId());
  }
}

void CMIDIReceiverGOC::Leave(CStateManager& mgr) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skSE_Left, mgr);
    mResponders.BroadcastLeave(mgr, GetUniqueId());
  }
}

inline void CMIDIReceiverGOC::QueueNoteMsgs(CStateManager& mgr, const CMIDIEvent& event,
                                            NScriptMsg::EScriptEvent conditional,
                                            const rstl::rc_ptr< const SLdrActionPayload >& payload,
                                            const NScriptMsg::SOriginator& originator) {
  const SConnectionRange connections = GetConnectionRange(conditional, ETypedefInterfaceType(0xab15c81a));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrMIDINoteEventCriteria* const criterion =
        static_cast< const SLdrMIDINoteEventCriteria* >(it->mCriteria.get());
    if (criterion == nullptr || NMIDINoteEventCriteria::match_criterion(*criterion, event.GetNote())) {
      QueueScriptMessagesForConnection(mgr, *it, payload, originator);
    }
  }
}

void CMIDIReceiverGOC::ProcessChannelMessage(CStateManager& mgr, const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  const bool isNote = event.GetType() == CMIDIEvent::kT_NoteOn || event.GetType() == CMIDIEvent::kT_NoteOff;
  if (isNote && !NMIDINoteEventCriteria::match_criteria(Properties< SLdrMIDIReceiver >().x10_, event.GetNote())) {
    return;
  }
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
    QueueScriptMsgs(skSE_NoteOn, mgr);
    QueueNoteMsgs(mgr, event, skSE_NoteOnIf, payload, originator);
    break;
  case CMIDIEvent::kT_NoteOff:
    QueueScriptMsgs(skSE_NoteOff, mgr);
    QueueNoteMsgs(mgr, event, skSE_NoteOffIf, payload, originator);
    break;
  case CMIDIEvent::kT_CC: {
    const uint controller = event.GetController();
    const SConnectionRange connections = GetConnectionRange(skSE_ControllerIf, ETypedefInterfaceType(0x63ab26c4));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      const SLdrMIDIControllerEventCriteria* const criterion =
          static_cast< const SLdrMIDIControllerEventCriteria* >(it->mCriteria.get());
      if (criterion == nullptr || uint(criterion->mMIDIControllerMessage) == controller) {
        QueueScriptMessagesForConnection(mgr, *it, payload, originator);
      }
    }
    break;
  }
  default:
    break;
  }
  mResponders.BroadcastChannelMessage(mgr, GetUniqueId(), event);
}

void CMIDIReceiverGOC::ProcessSystemMessage(CStateManager& mgr, const CMIDIEvent& event) {
  if (IsReallyActive()) {
    if (event.GetSystemEvent() == kSSE_NoteSelected) {
      QueueScriptMsgs(skSE_NoteSelected, mgr);
    } else if (event.GetSystemEvent() == kSSE_NoteReleased) {
      QueueScriptMsgs(skSE_NoteReleased, mgr);
    }
    mResponders.BroadcastSystemMessage(mgr, GetUniqueId(), event);
  }
}

void CMIDIReceiverGOC::ProcessMetaMessages(CStateManager& mgr, const CAudioMIDI::CMetaMessage& message) {
  if (IsReallyActive()) {
    mResponders.BroadcastMetaMessages(mgr, GetUniqueId(), message);
  }
}

COMPONENT_CONSTRUCT(CMIDIReceiverGOC)
COMPONENT_SIZE(CMIDIReceiverGOC)
