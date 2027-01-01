#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioMIDIInstance;
class CObjectTag;
class IObjectStore;

namespace NAudioManager {
enum EGameState : int;
}

// The songs that play, by their ids.
class CAudioMIDISequencer {
public:
  static void Initialize();
  static void Shutdown();
  static void UpdateGameThread(float dt);
  static void PauseSounds(NAudioManager::EGameState state);
  static void UnPauseSounds(NAudioManager::EGameState state);

  static rstl::ncrc_ptr< CAudioMIDIInstance > CreateSequence(IObjectStore* store, const CObjectTag& tag);
  static uint AddSequence(IObjectStore* store, const CObjectTag& tag);
  static void ReleaseSequence(uint sequence);
  static rstl::ncrc_ptr< CAudioMIDIInstance > GetSequencePointer(uint sequence);
  static void ReplaceMIDIResource(uint sequence, IObjectStore* store, const CObjectTag& tag);

  static void SlaveToVoice(uint sequence, int voiceId, float timeScale);
  static void SlaveToMusicChannel(uint sequence, uint channel, float timeScale);
  static void Unslave(uint sequence);
  static void SetTimeOffset(uint sequence, float offset);
  static void SetBeatResolution(uint sequence, ESequenceRhythm rhythm);

  static void Start(uint sequence);
  static void Stop(uint sequence);
  static void Pause(uint sequence);
  static void Restart(uint sequence);
  static void Resume(uint sequence);
  static void Rewind(uint sequence);
  static void Step(uint sequence, EMIDIStepSize step);

  static bool IsLoaded(uint sequence);
  static bool IsPlaying(uint sequence);
  static bool IsPaused(uint sequence);
  static bool IsStopped(uint sequence);
  static float TimeUntilNextBeat(uint sequence, ESequenceRhythm rhythm);
  static float TimeSinceLastBeat(uint sequence, ESequenceRhythm rhythm);
  static void CollectEvents(uint sequence, uint pulse, float duration, rstl::vector< CMIDIEvent >& events);
  static uint GetLastNotifiedPulse(uint sequence);
  static CMIDIEvent GetLastEvent(uint sequence, uint channel, CMIDIEvent::EType type);

  // It always gives null: the connection is gone before it returns.
  static rstl::single_ptr< ISlot > ConnectMIDIEvent(uint sequence, TFunctorR< void, const CMIDIEvent& > callback);
  static rstl::single_ptr< ISlot >
  ConnectMIDIMetaMessage(uint sequence, TFunctorR< void, const CAudioMIDI::CMetaMessage& > callback);
};
