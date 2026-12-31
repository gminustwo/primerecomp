#include "MetroidPrime/NMIDIResponderUtil.hpp"

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IMIDIResponderGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteActionPayload.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"

namespace NMIDIResponderUtil {

static const EComponentInterfaceType kResponderInterface = EComponentInterfaceType(0xce6f658);

static inline IMIDIResponderGOC* ResponderById(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr && component->GetInterfaceType() == kResponderInterface
             ? static_cast< IMIDIResponderGOC* >(component)
             : nullptr;
}

CResponderList::CResponderList() : mBroadcasting(false) {}

void CResponderList::FindLinkedResponders(const CStateManager& mgr, const CGameObjectComponent& from,
                                          NScriptMsg::EScriptLink link) {
  mResponders.clear();
  from.FindLinkedComponents(mgr.GetObjectManager(), link, kResponderInterface, mResponders);
}

void CResponderList::BroadcastEnter(CStateManager& mgr, TUniqueId id) {
  if (mBroadcasting) {
    return;
  }
  mBroadcasting = true;
  for (const TUniqueId responderId : mResponders) {
    if (IMIDIResponderGOC* responder = ResponderById(mgr, responderId)) {
      responder->Enter(mgr, id);
    }
  }
  mBroadcasting = false;
}

void CResponderList::BroadcastLeave(CStateManager& mgr, TUniqueId id) {
  if (mBroadcasting) {
    return;
  }
  mBroadcasting = true;
  for (const TUniqueId responderId : mResponders) {
    if (IMIDIResponderGOC* responder = ResponderById(mgr, responderId)) {
      responder->Leave(mgr, id);
    }
  }
  mBroadcasting = false;
}

void CResponderList::BroadcastChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (mBroadcasting) {
    return;
  }
  mBroadcasting = true;
  for (const TUniqueId responderId : mResponders) {
    if (IMIDIResponderGOC* responder = ResponderById(mgr, responderId)) {
      responder->ProcessChannelMessage(mgr, id, event);
    }
  }
  mBroadcasting = false;
}

void CResponderList::BroadcastSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event) {
  if (mBroadcasting) {
    return;
  }
  mBroadcasting = true;
  for (const TUniqueId responderId : mResponders) {
    if (IMIDIResponderGOC* responder = ResponderById(mgr, responderId)) {
      responder->ProcessSystemMessage(mgr, id, event);
    }
  }
  mBroadcasting = false;
}

void CResponderList::BroadcastMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message) {
  if (mBroadcasting) {
    return;
  }
  mBroadcasting = true;
  for (const TUniqueId responderId : mResponders) {
    if (IMIDIResponderGOC* responder = ResponderById(mgr, responderId)) {
      responder->ProcessMetaMessages(mgr, id, message);
    }
  }
  mBroadcasting = false;
}

struct SLowerKey {
  inline bool operator()(const CAudioMIDI::SNote& a, const CAudioMIDI::SNote& b) const { return a.mKey < b.mKey; }
};

void CNoteLatch::AddNote(const CAudioMIDI::SNote& note) {
  mNotes.reserve(long(mNotes.size()) + 1);
  mNotes.push_back(note);
  mSortedNotes.reserve(long(mSortedNotes.size()) + 1);
  const rstl::const_counting_iterator< CAudioMIDI::SNote > one(&note, 0);
  mSortedNotes.insert(rstl::lower_bound(mSortedNotes.begin(), mSortedNotes.end(), note, SLowerKey()), one, one + 1);
}

void CNoteLatch::ReleaseNote(const CAudioMIDI::SNote& note) {
  TNotes::iterator pressed = rstl::find(mNotes.begin(), mNotes.end(), note);
  if (mNotes.end() != pressed) {
    mNotes.erase(pressed, pressed + 1);
  }
  TNotes::iterator sorted = rstl::find(mSortedNotes.begin(), mSortedNotes.end(), note);
  if (mSortedNotes.end() != sorted) {
    mSortedNotes.erase(sorted, sorted + 1);
  }
}

bool CNoteLatch::HasNote(const CAudioMIDI::SNote& note) const {
  return rstl::find(mNotes.begin(), mNotes.end(), note) != mNotes.end();
}

void CNoteLatch::ReleaseAllNotes() {
  mNotes.clear();
  mSortedNotes.clear();
}

CAudioMIDI::SNote& CNoteLatch::GetNote(int i) {
  return mNotes[i];
}

CAudioMIDI::SNote& CNoteLatch::GetSortedNote(int i) {
  return mSortedNotes[i];
}

void SendNotePayloadMsg(CStateManager& mgr, CGameObjectComponent& from, NScriptMsg::EScriptEvent event,
                        const CAudioMIDI::SNote& note) {
  const NScriptMsg::SOriginator originator(from.GetUniqueId());
  SLdrMIDINoteActionPayload payload;
  payload.x8_ = note.mChannel;
  payload.xc_ = note.mTrack;
  payload.x10_ = note.mKey;
  payload.x14_ = note.mVelocity;
  payload.x18_ = 0;
  from.QueueScriptMsgs(
      event, mgr, originator,
      AsPayload(rstl::make_ncrc_ptr< SLdrMIDINoteActionPayload >(static_cast< SLdrMIDINoteActionPayload&& >(payload))));
}

} // namespace NMIDIResponderUtil
