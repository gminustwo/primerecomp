#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioSamplerVoice.hpp"
#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "Kyoto/Audio/SAudioSamplerChannelParameters.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/array.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMIDIEvent;
class CObjectTag;
class IObjectStore;

// Plays notes from banks of samples. It has 16 channels, and channel 0 stands for all of them.
class CAudioSampler {
public:
  static const uint kChannels = 17;
  typedef rstl::vector< CAudioSamplerVoice > TVoices;
  typedef rstl::key_value_vector< uint, TVoices > TVoiceMap;
  typedef rstl::growable_reserved_vector< TLockedToken< ISampleBankResource >, 2 > TBanks;
  typedef rstl::vector< uint >::iterator TKeyIterator;

  CAudioSampler();
  CAudioSampler(CAudioSampler&& other);
  ~CAudioSampler();
  CAudioSampler& operator=(CAudioSampler&& other);

  // A note's voices are found by its channel and key, or by its channel alone when it plays one note at a time.
  static uint GetPolyphonicKey(const CAudioMIDI::SNote& note);
  static uint GetChannelKey(const CAudioMIDI::SNote& note);

  void Update(float dt);
  void CullFinishedVoices();
  void Release();
  bool IsDestroyable() const;
  bool HasAnyActiveBanks() const;

  void SetChannelBank(uint channel, const CObjectTag& bank, IObjectStore& store);
  void SetChannelBank(uint channel, const TLockedToken< ISampleBankResource >& bank);
  void ClearChannelBank(uint channel);
  void AddChannelBank(uint channel, const CObjectTag& bank, IObjectStore& store);
  void AddChannelBank(uint channel, const TLockedToken< ISampleBankResource >& bank);
  void RemoveChannelBank(uint channel, const CObjectTag& bank);

  void SetMuted(uint channel, bool muted);
  bool IsMuted(uint channel) const;
  void SetModWheel(uint channel, uint value);
  uchar GetChannelModWheel(uint channel) const;
  void SetVolume(uint channel, float volume);
  float GetVolume(uint channel) const;
  float GetChannelVolume(uint channel) const;
  void SetExpression(uint channel, uint value);
  uchar GetExpression(uint channel) const;
  void SetPitchWheel(uint channel, uint value);
  void SetPitchWheel(uint channel, float value);
  void SetPan(uint channel, float pan);
  void SetSurroundPan(uint channel, float pan);
  void SetSustain(uint channel, bool sustain);
  bool IsSustained(uint channel) const;
  void SetCC(uint channel, uint controller, uint value);
  void ResetControllers(uint channel);
  void AllNotesOff(uint channel);
  void AllSoundOff(uint channel);
  void SelectPatch(uint channel, uint patch);
  void SetAfterTouch(uint channel, uint key, uint value);
  void SetChannelPressure(uint channel, uint value);

  void PlayEvent(const CMIDIEvent& event);
  void PlayNote(const CAudioMIDI::SNote& note, const rstl::optional_object< CVector3f >& position,
                const CObjectId& area);
  void PlayPortamentoNote(const CAudioMIDI::SNote& note, const CAudioMIDI::SNote& from,
                          const rstl::optional_object< CVector3f >& position, const CObjectId& area);
  void StopNote(const CAudioMIDI::SNote& note);

private:
  static rstl::pair< TKeyIterator, TKeyIterator > GetKeyRangeForChannel(TVoiceMap& voices, uint channel, uint group);
  static TVoices& VoiceVectorFromKeyIterator(TVoiceMap& voices, const TKeyIterator& key);

  void UpdateCleanupList();
  void CullVoiceList(TVoices& voices);
  void SetVoiceEntriesMuted(TVoiceMap& voices, uint channel, bool muted);
  void UpdatePlayingSoundVolume(uint channel);
  void PlayNoteInternal(const CAudioMIDI::SNote& note, const rstl::optional_object< CVector3f >& position,
                        const CObjectId& area);
  // The banks of channel 0 where the channel has none of its own.
  const TBanks& GetBanksForChannel(uint channel, bool unlessMuted) const;
  TVoices& VoiceVectorForKey(uint key);
  void SustainVoiceList(TVoices& voices);
  void StopVoiceList(TVoices& voices);

  inline const SAudioSamplerChannelParameters& GetParameters(uint channel) const;

  rstl::array< TBanks, kChannels > mBanks;
  rstl::array< SAudioSamplerChannelParameters, kChannels > mParameters;
  TVoiceMap mVoices;
  TVoiceMap mSustainedVoices; // of notes that ended while the channel sustains them
  TVoices mCleanupList;       // stopped, but still to be heard
};
CHECK_SIZEOF(CAudioSampler, 0x1918);
