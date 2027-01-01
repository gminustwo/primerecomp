#include "MetroidPrime/Components/CChoreographerGOC.hpp"

#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CRelayChoreographyGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographer.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographySequence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static NScriptMsg::EScriptLink skSL_Group0 = {0x1a5d0345};
static NScriptMsg::EScriptLink skSL_Group1 = {0x73dc1216};
static NScriptMsg::EScriptLink skSL_Group2 = {0x4ef43829};
static NScriptMsg::EScriptLink skSL_Group3 = {0xaa02dc8d};
static NScriptMsg::EScriptLink skSL_Group4 = {0xdb4a4711};
static NScriptMsg::EScriptLink skSL_Group5 = {0x46bcbc62};
static NScriptMsg::EScriptLink skSL_Group6 = {0x59bdab47};
static NScriptMsg::EScriptLink skSL_Group7 = {0x0d01069e};
static NScriptMsg::EScriptLink skSL_Group8 = {0x7725b6a2};
static NScriptMsg::EScriptLink skSL_Group9 = {0x183aedec};
static const EGOComponentType skRelayChoreography = EGOComponentType(0xd7c7e6f9);
enum { kPlayback_Rhythm, kPlayback_Channel };

// The table is filled at the first use.
static inline NScriptMsg::EScriptLink GroupLink(int group) {
  static const NScriptMsg::EScriptLink skGroups[] = {skSL_Group0, skSL_Group1, skSL_Group2, skSL_Group3, skSL_Group4,
                                                     skSL_Group5, skSL_Group6, skSL_Group7, skSL_Group8, skSL_Group9};
  return skGroups[(group < 2 ? 1 : group) - 1];
}

COMPONENT_CASTS_SOURCE(CChoreographerGOC, 0x8ce59f27)

CChoreographerGOC::CChoreographerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CChoreographerGOC, 0x8ce59f27)

COMPONENT_INTERFACE_SOURCE(CChoreographerGOC, 0x8ce59f27)

void CChoreographerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CChoreographerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3ea2512b:
    OnAction_StartSequence(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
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
  case 0xa9906f3f:
    OnAction_AdvanceSequence(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xce040ee4:
    OnAction_ResetSequence(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xd449cb45:
    OnAction_StopSequence(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CChoreographerGOC::OnAction_SetSequence(CStateManager& mgr, const CScriptMsg& msg,
                                             const SLdrIntActionPayload& payload) {}

CChoreographerGOC::~CChoreographerGOC() {}

void CChoreographerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    StartListeningToAll(mgr);
  }
}

inline void CChoreographerGOC::StartListeningToAll(CStateManager& mgr) {
  const SLdrChoreographer& properties = Properties< SLdrChoreographer >();
  mTypes.reserve(properties.x8_.size());
  for (int i = 0; i < properties.x8_.size(); ++i) {
    mTypes.push_back(SSequenceType(*this, properties.x8_[i]));
    StartListening(mgr, mTypes.back());
  }
}

void CChoreographerGOC::StartListening(CStateManager& mgr, SSequenceType& type) {
  typedef TFunctorR< void, CStateManager&, const CMIDIEvent& > TCallback;
  const SLdrChoreographySequence& info = *type.mInfo;
  switch (info.mChoreographyPlaybackType) {
  case kPlayback_Rhythm: {
    const ESequenceRhythm rhythm =
        int(info.mSequenceRhythm) != kSR_None ? ESequenceRhythm(info.mSequenceRhythm) : kSR_FirstBeat;
    type.mSystemConnection = mgr.MusicManager()->RegisterMIDISystemCallback(
        mgr, AsReal(info.x34_), rhythm, TCallback(&type, &SSequenceType::OnMIDISystemEvent));
    break;
  }
  case kPlayback_Channel:
    type.mChannelConnection = mgr.MusicManager()->RegisterMIDIChannelCallback(
        mgr, AsReal(info.x34_), info.x2c_, TCallback(&type, &SSequenceType::OnMIDIChannelEvent));
    break;
  default:
    break;
  }
}

void CChoreographerGOC::StopListening(CStateManager& mgr, SSequenceType& type) {
  type.mChannelConnection.reset(nullptr);
  type.mSystemConnection.reset(nullptr);
}

void CChoreographerGOC::ClearStateAndStopListening(CStateManager& mgr) {
  for (int i = 0; i < Properties< SLdrChoreographer >().x8_.size(); ++i) {
    StopListening(mgr, mTypes[i]);
  }
  mTypes.clear();
  mInstances.clear();
}

void CChoreographerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StartListeningToAll(mgr);
  } else {
    ClearStateAndStopListening(mgr);
  }
}

void CChoreographerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ClearStateAndStopListening(mgr);
}

void CChoreographerGOC::OnAction_StartSequence(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    // Some give way to the next one.
    mInstances.erase(
        rstl::remove_if(mInstances.begin(), mInstances.end(),
                        [this](const SSequenceInstance& instance) { return mTypes[instance.mType].mInfo->x41_; }),
        mInstances.end());
    rstl::reserve_more(mInstances, 1);
    mInstances.push_back(SSequenceInstance(payload.x8_));
  }
}

void CChoreographerGOC::OnAction_StopSequence(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    const int type = payload.x8_;
    mInstances.erase(rstl::remove_if(mInstances.begin(), mInstances.end(),
                                     [type](const SSequenceInstance& instance) { return instance.mType == type; }),
                     mInstances.end());
  }
}

void CChoreographerGOC::OnAction_ResetSequence(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    for (SSequenceInstance& instance : mInstances) {
      if (int(payload.x8_) == instance.mType) {
        instance.mStep = 0;
      }
    }
  }
}

void CChoreographerGOC::OnAction_AdvanceSequence(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    UpdateSequencesByType(mgr, mTypes[payload.x8_]);
  }
}

void CChoreographerGOC::UpdateSequencesByType(CStateManager& mgr, const SSequenceType& type) {
  if (mInstances.empty()) {
    return;
  }
  const int index = int(&type - mTypes.data());
  bool anyDone = false;
  SSequenceInstance* it = mInstances.data();
  SSequenceInstance* const end = it + mInstances.size();
  for (; it != end; ++it) {
    if (it->mType == index) {
      ProcessLinkedObjects(mgr, *it);
      ++it->mStep;
      if (SequenceIsDone(*it)) {
        if (type.mInfo->x42_) {
          *it = SSequenceInstance(type.mInfo->x3c_);
        } else {
          it->mDone = true;
          anyDone = true;
        }
      }
    }
    if (anyDone) {
      mInstances.erase(rstl::remove_if(mInstances.begin(), mInstances.end(),
                                       [](const SSequenceInstance& instance) { return instance.mDone; }),
                       mInstances.end());
    }
  }
}

void CChoreographerGOC::SSequenceType::OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (event.GetType() == CMIDIEvent::kT_System && event.GetSystemEvent() == kSSE_Rhythm) {
    OnMIDIRhythmEvent(mgr, event);
  }
}

void CChoreographerGOC::SSequenceType::OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (mInfo->x2c_ >= 0 && event.GetType() == CMIDIEvent::kT_NoteOn) {
    mOwner->UpdateSequencesByType(mgr, *this);
  }
}

void CChoreographerGOC::SSequenceType::OnMIDIRhythmEvent(CStateManager& mgr, const CMIDIEvent& event) {
  if (event.GetRhythm().Has(ESequenceRhythm(mInfo->mSequenceRhythm))) {
    mOwner->UpdateSequencesByType(mgr, *this);
  }
}

void CChoreographerGOC::ProcessLinkedObjects(CStateManager& mgr, SSequenceInstance& instance) {
  const SLdrChoreographyStep& step = mTypes[instance.mType].mInfo->x0_[instance.mStep];
  rstl::growable_reserved_vector< TUniqueId, 32 > ids;
  FindLinkedObjects(mgr.GetObjectManager(), GroupLink(step.x0_), ids);
  for (const TUniqueId& id : ids) {
    const CGameObjectComponent* const object = mgr.GetObjectManager().GetComponentById(id);
    if (object == nullptr || object->EntityGOC() == nullptr) {
      continue;
    }
    CRelayChoreographyGOC* const relay = static_cast< CRelayChoreographyGOC* >(
        mgr.GetObjectManager().GetComponentById(object->EntityGOC()->GetFirstComponentByComponentType(skRelayChoreography)));
    if (relay != nullptr) {
      relay->CRelayChoreographyGOC::Action(mgr, NChoreography::EColor(step.mChoreographyColor)); // not a virtual call in the game
    }
  }
}

bool CChoreographerGOC::SequenceIsDone(const SSequenceInstance& instance) const {
  const SLdrChoreographySequence& info = *mTypes[instance.mType].mInfo;
  if (instance.mStep >= info.x0_.size()) {
    return true;
  }
  return info.x38_ >= 0 && instance.mStep >= info.x38_;
}

COMPONENT_CONSTRUCT(CChoreographerGOC)
COMPONENT_SIZE(CChoreographerGOC)
