#include "MetroidPrime/Components/CMIDITransmitterGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CMIDIReceiverGOC.hpp"
#include "MetroidPrime/Components/CMIDISequenceGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDITransmitter.hpp"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptLink skSL_Sequence = {0x1c01a41e}; // the name is a guess
static const CGuid skMIDIReceiverLookup(0x924883f, 0x5ec3, 0x48a6, 0x9c, 0x3b, 0xa0, 0x7f, 0xa5, 0x57, 0x00, 0xc6);

// Receivers that aren't there or belong to another transmitter.
struct SIsOtherReceiver {
  CStateManager& mMgr;
  uint mId;

  inline SIsOtherReceiver(CStateManager& mgr, uint id)
  : mMgr(mgr)
  , mId(id) {}
  inline bool operator()(TUniqueId id) const {
    const CMIDIReceiverGOC* const receiver =
        static_cast< const CMIDIReceiverGOC* >(mMgr.ObjectManager().ComponentById(id));
    return receiver == nullptr || receiver->GetReceiverId() != mId;
  }
};

typedef rstl::growable_reserved_vector< TUniqueId, 128 > TReceivers;

// The receivers of one list that the other one lacks; the name is a guess.
// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static void FindMissing(const TReceivers& from, const TReceivers& in, TReceivers& out) {
  if (in.empty()) {
    out.insert(out.begin(), from.begin(), from.end());
    return;
  }
  for (const TUniqueId id : from) {
    if (rstl::find(in.begin(), in.end(), id) == in.end()) {
      out.reserve(out.size() + 1);
      out.push_back(id);
    }
  }
}

COMPONENT_CASTS_SOURCE(CMIDITransmitterGOC, 0xe6a64862)

COMPONENT_TYPE_SOURCE(CMIDITransmitterGOC, 0xe6a64862)

COMPONENT_INTERFACE_SOURCE(CMIDITransmitterGOC, 0xe6a64862)

void CMIDITransmitterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x630876ea:
    OnAction_DisableTransmission(mgr, msg);
    break;
  case 0xadecd387:
    OnAction_SetChannel(mgr, msg, PayloadOf< SLdrMIDIChannelActionPayload >(msg));
    break;
  case 0xd3c39545:
    OnAction_EnableTransmission(mgr, msg);
    break;
  }
}

CMIDITransmitterGOC::CMIDITransmitterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CMIDITransmitterGOC::Think)
, mChannel(Properties< SLdrMIDITransmitter >().x3c_)
, mTransmitting(Properties< SLdrMIDITransmitter >().x44_) {}

CMIDITransmitterGOC::~CMIDITransmitterGOC() {}

uint CMIDITransmitterGOC::GetTransmitterId() const {
  return Properties< SLdrMIDITransmitter >().x8_.GetId();
}

void CMIDITransmitterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrMIDITransmitter >().x10_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
}

void CMIDITransmitterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mTransmitting && Properties< SLdrMIDITransmitter >().mMIDITransmitterMode == 0) {
    StartListening(mgr);
  }
}

void CMIDITransmitterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive() && mTransmitting);
}

void CMIDITransmitterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(mTransmitting);
    if (mTransmitting && Properties< SLdrMIDITransmitter >().mMIDITransmitterMode == 0) {
      StartListening(mgr);
    }
  } else {
    mThinkSlot.SetActive(false);
    if (IsListening()) {
      StopListening(mgr);
    }
  }
  UpdateCurrentReceivers(mgr);
}

void CMIDITransmitterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopListening(mgr);
  mTransmitting = false;
  UpdateCurrentReceivers(mgr);
  mShapes.clear();
  mThinkSlot.Disconnect();
}

void CMIDITransmitterGOC::OnAction_EnableTransmission(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTransmitting = true;
    mThinkSlot.SetActive(true);
    UpdateCurrentReceivers(mgr);
  }
}

void CMIDITransmitterGOC::OnAction_DisableTransmission(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTransmitting = false;
    mThinkSlot.SetActive(false);
    UpdateCurrentReceivers(mgr);
  }
}

void CMIDITransmitterGOC::OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrMIDIChannelActionPayload& payload) {
  if (IsReallyActive()) {
    if (IsListening()) {
      StopListening(mgr);
    }
    mChannel = payload.x8_;
    if (Properties< SLdrMIDITransmitter >().mMIDITransmitterMode == 0) {
      StartListening(mgr);
    }
  }
}

void CMIDITransmitterGOC::Think(CStateManager& mgr, float dt) {
  UpdateCurrentReceivers(mgr);
}

void CMIDITransmitterGOC::StartListening(CStateManager& mgr) {
  const TUniqueId sequenceId =
      FindLinkedComponent(mgr.GetObjectManager(), skSL_Sequence, EComponentInterfaceType(0x18e10190));
  if (sequenceId == kInvalidUniqueId) {
    CMusicManager& music = *mgr.MusicManager();
    mChannelConnection = music.RegisterMIDIChannelCallback(
        mgr, AsReal(Properties< SLdrMIDITransmitter >().x40_), mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDITransmitterGOC::OnMIDIChannelEvent));
    mSystemConnection = music.RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrMIDITransmitter >().x40_), ESequenceRhythm(1),
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDITransmitterGOC::OnMIDISystemEvent));
  } else if (CMIDISequenceGOC* const sequence =
                 static_cast< CMIDISequenceGOC* >(mgr.ObjectManager().ComponentById(sequenceId))) {
    mChannelConnection = sequence->RegisterMIDIChannelCallback(
        mgr, AsReal(Properties< SLdrMIDITransmitter >().x40_), mChannel,
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDITransmitterGOC::OnMIDIChannelEvent));
    mSystemConnection = sequence->RegisterMIDISystemCallback(
        mgr, AsReal(Properties< SLdrMIDITransmitter >().x40_), ESequenceRhythm(1),
        TFunctorR< void, CStateManager&, const CMIDIEvent& >(this, &CMIDITransmitterGOC::OnMIDISystemEvent));
  }
}

void CMIDITransmitterGOC::StopListening(CStateManager& mgr) {
  mChannelConnection.reset();
  mSystemConnection.reset();
}

void CMIDITransmitterGOC::UpdateCurrentReceivers(CStateManager& mgr) {
  TReceivers receivers;
  if (IsReallyActive() && mTransmitting) {
    GetReceiversInRange(mgr, receivers);
  }
  TReceivers left;
  TReceivers entered;
  FindMissing(mReceivers, receivers, left);
  FindMissing(receivers, mReceivers, entered);
  if (left.empty() && entered.empty()) {
    return;
  }
  for (const TUniqueId id : left) {
    if (CMIDIReceiverGOC* const receiver = static_cast< CMIDIReceiverGOC* >(mgr.ObjectManager().ComponentById(id))) {
      receiver->Leave(mgr);
    }
  }
  for (const TUniqueId id : entered) {
    if (CMIDIReceiverGOC* const receiver = static_cast< CMIDIReceiverGOC* >(mgr.ObjectManager().ComponentById(id))) {
      receiver->Enter(mgr);
    }
  }
  mReceivers = rstl::move(receivers);
}

void CMIDITransmitterGOC::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  for (const TUniqueId id : mReceivers) {
    if (CMIDIReceiverGOC* const receiver = static_cast< CMIDIReceiverGOC* >(mgr.ObjectManager().ComponentById(id))) {
      receiver->ProcessChannelMessage(mgr, event);
    }
  }
}

void CMIDITransmitterGOC::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (!IsReallyActive()) {
    return;
  }
  for (const TUniqueId id : mReceivers) {
    if (CMIDIReceiverGOC* const receiver = static_cast< CMIDIReceiverGOC* >(mgr.ObjectManager().ComponentById(id))) {
      receiver->ProcessSystemMessage(mgr, event);
    }
  }
}

void CMIDITransmitterGOC::GetReceiversInRange(CStateManager& mgr,
                                              rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInBounds(
      mgr, skMIDIReceiverLookup, mShapes, placement.mTransform, placement.mScale, out);
  if (!out.empty()) {
    out.erase(rstl::remove_if(out.begin(), out.end(), SIsOtherReceiver(mgr, GetTransmitterId())), out.end());
  }
}

COMPONENT_CONSTRUCT(CMIDITransmitterGOC)
COMPONENT_SIZE(CMIDITransmitterGOC)
