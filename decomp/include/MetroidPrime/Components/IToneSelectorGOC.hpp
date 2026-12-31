#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// What to play for a note. The names are guesses.
struct SToneSelection {
  inline SToneSelection(uchar tone, uchar velocity, TUniqueId toneDataId)
  : mTone(tone), mVelocity(velocity), mChannel(0), mTrack(0), mToneDataId(toneDataId) {}
  inline SToneSelection(const CAudioMIDI::SNote& note, TUniqueId toneDataId)
  : mTone(note.mKey)
  , mVelocity(note.mVelocity)
  , mChannel(note.mChannel)
  , mTrack(note.mTrack)
  , mToneDataId(toneDataId) {}

  uchar mTone;
  uchar mVelocity; // 127 is the loudest
  uchar mChannel;
  uchar mTrack;
  TUniqueId mToneDataId;
};
CHECK_SIZEOF(SToneSelection, 8);

// Knows which tone comes next.
class IToneSelectorGOC : public CGameObjectComponent {
public:
  inline IToneSelectorGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IToneSelectorGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual SToneSelection GetToneSelection(const CStateManager& mgr, int index) const = 0;
};
