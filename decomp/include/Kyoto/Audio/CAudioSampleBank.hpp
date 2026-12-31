#pragma once

#include "Kyoto/Audio/CAudioSampleBankEntry.hpp"
#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMemoryInStream;
class CObjectTag;
class IObjectStore;

// Sounds for the keys of a channel, in order by their first key.
class CAudioSampleBank : public ISampleBankResource {
public:
  static uint ResType();

  CAudioSampleBank(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag, IObjectStore& store);
  CAudioSampleBank(CMemoryInStream& in, IObjectStore& store);
  ~CAudioSampleBank() override;

  bool IsPolyphonic() const override;
  uint Play2D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
              const SAudioSamplerChannelParameters& parameters, float volume, float startTime, const CObjectId& area,
              uint x4, uint owner) const override;
  uint Play3D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
              const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
              const CVector3f& position, const CObjectId& area, uint x4, uint owner) const override;
  CAudioMIDI::SNote AdjustNote(const CAudioMIDI::SNote& note,
                               const SAudioSamplerChannelParameters& parameters) const override;

  CAudioMIDI::SNote ForceAdjustNote(const CAudioMIDI::SNote& note) const;
  rstl::pair< uchar, uchar > GetNoteRange() const; // the lowest and the highest key

  inline bool AdjustsNotes() const { return mAdjustsNotes; }

private:
  rstl::vector< CAudioSampleBankEntry > mEntries;
  float mPitch;  // in semitones
  float mVolume; // in decibels
  bool mAdjustsNotes;
};
CHECK_SIZEOF(CAudioSampleBank, 0x28);
