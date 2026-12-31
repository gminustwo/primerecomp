#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectTag;
class IObjectStore;

// Plays a song one step after another, when it's told to.
class CAudioMIDIStepSequencer {
public:
  void SetMIDIResource(IObjectStore* store, const CObjectTag& tag);
  void ClearMIDIResource();
  CObjectTag GetMIDITag() const;
  bool IsLoaded() const;
  void Rewind();
  void SetPosition(uint step, EMIDIStepSize size);
  // Each gives the number of the step after this one.
  uint StepChannelMessages(rstl::vector< CMIDIEvent >& events, EMIDIStepSize size);
  uint StepChannelMessages(TSignalR< void, const CMIDIEvent& >& signal, EMIDIStepSize size);
  uint StepChannelMessages(TFunctorR< void, const CMIDIEvent& >& callback, EMIDIStepSize size);
  uint StepChannelMessages(void* context, TFunctorR< void, void*, const CMIDIEvent& >& callback, EMIDIStepSize size);
  bool EndOfSequence() const;

private:
  rstl::memory_array< const CAudioMIDI::CChannelMessage > StepChannelInternal(EMIDIStepSize size);

  // Null until it is loaded. The game inlines it; the name is a guess.
  inline const CAudioMIDI* GetMIDI() const { return mMIDI.valid() ? mMIDI->TryCache() : nullptr; }

  mutable rstl::optional_object< TCachedToken< CAudioMIDI > > mMIDI;
  uint mStep = 0;
  uint mPulse = 0;
};
CHECK_SIZEOF(CAudioMIDIStepSequencer, 0x24);
