#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioSamplerVoice;
class CVector3f;
struct SAudioSamplerChannelParameters;

// What the sampler plays notes with: a CAudioSampleBank or a CSamplerVoiceBank.
class ISampleBankResource {
public:
  virtual ~ISampleBankResource() {}
  virtual bool IsPolyphonic() const = 0;
  // Adds the voices a note begins to the list; returns how many. The volume is in decibels.
  virtual uint Play2D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                      const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                      const CObjectId& area, uint x4, uint x8) const = 0;
  virtual uint Play3D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                      const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                      const CVector3f& position, const CObjectId& area, uint x4, uint x8) const = 0;
  // The nearest note the bank has a sound for.
  virtual CAudioMIDI::SNote AdjustNote(const CAudioMIDI::SNote& note,
                                       const SAudioSamplerChannelParameters& parameters) const = 0;
};
