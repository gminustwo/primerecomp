#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameObjectComponent;
class CMIDIEvent;
class CStateManager;

// For the components that pass a song's messages on to each other.
namespace NMIDIResponderUtil {

// The components (IMIDIResponderGOC) that get the messages.
class CResponderList {
public:
  CResponderList();

  void FindLinkedResponders(const CStateManager& mgr, const CGameObjectComponent& from, NScriptMsg::EScriptLink link);
  inline void Clear() { mResponders.clear(); } // the name is a guess
  void BroadcastEnter(CStateManager& mgr, TUniqueId id);
  void BroadcastLeave(CStateManager& mgr, TUniqueId id);
  void BroadcastChannelMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event);
  void BroadcastSystemMessage(CStateManager& mgr, TUniqueId id, const CMIDIEvent& event);
  void BroadcastMetaMessages(CStateManager& mgr, TUniqueId id, const CAudioMIDI::CMetaMessage& message);

private:
  rstl::vector< TUniqueId > mResponders;
  bool mBroadcasting; // so that a circle of links ends
};
CHECK_SIZEOF(CResponderList, 0x18);

// The keys that are down: in the order they were pressed, and from low to high.
class CNoteLatch {
public:
  typedef rstl::growable_reserved_vector< CAudioMIDI::SNote, 16 > TNotes;

  void AddNote(const CAudioMIDI::SNote& note);
  void ReleaseNote(const CAudioMIDI::SNote& note);
  bool HasNote(const CAudioMIDI::SNote& note) const;
  void ReleaseAllNotes();
  CAudioMIDI::SNote& GetNote(int i);
  CAudioMIDI::SNote& GetSortedNote(int i);

  // The game inlines these; the names are guesses.
  inline int GetNoteCount() const { return mNotes.size(); }

private:
  TNotes mSortedNotes;
  TNotes mNotes;
};
CHECK_SIZEOF(CNoteLatch, 0xd0);

void SendNotePayloadMsg(CStateManager& mgr, CGameObjectComponent& from, NScriptMsg::EScriptEvent event,
                        const CAudioMIDI::SNote& note);

} // namespace NMIDIResponderUtil
