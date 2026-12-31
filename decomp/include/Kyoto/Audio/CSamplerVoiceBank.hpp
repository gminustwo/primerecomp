#pragma once

#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "Kyoto/Audio/SAudioSamplerChannelParameters.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioSampleBank;
class CInputStream;
class CMemoryInStream;
class CObjectTag;
class IObjectStore;

// A bank and what the channel's controllers must be for it to play.
class CSamplerVoiceBankEntry {
public:
  static const uchar kAnyPortamento = 0xff;

  CSamplerVoiceBankEntry();
  CSamplerVoiceBankEntry(CInputStream& in, CObjectId requester, IObjectStore* store);

  CAudioSampleBank* GetSampleBank() const; // null until it is loaded
  bool MatchParameters(const SAudioSamplerChannelParameters& parameters) const;

  inline uchar GetPortamento() const { return mPortamento; }
  inline void SetPortamento(uchar step) { mPortamento = step; }
  inline float GetFadeInTime() const { return mFadeInTime; }
  inline float GetFadeInCurve() const { return mFadeInCurve; }
  inline float GetFadeOutTime() const { return mFadeOutTime; }
  inline float GetFadeOutCurve() const { return mFadeOutCurve; }
  inline float GetStartTime() const { return mStartTime; }

private:
  struct SControllerRange {
    int mController;
    uchar mFirst;
    uchar mLast;
    inline SControllerRange(int controller, uchar first, uchar last)
    : mController(controller), mFirst(first), mLast(last) {}
  };

  inline void AddRange(int controller, uchar first, uchar last);

  rstl::optional_object< TCachedToken< CAudioSampleBank > > mBank;
  rstl::reserved_vector< SControllerRange, 6 > mRanges;
  uchar mPortamento; // an EPortamento, or any
  float mFadeInTime;
  float mFadeInCurve;
  float mFadeOutTime;
  float mFadeOutCurve;
  float mStartTime;
};
CHECK_SIZEOF(CSamplerVoiceBankEntry, 0x68);

// Several banks, chosen by the channel's controllers.
class CSamplerVoiceBank : public ISampleBankResource {
public:
  static uint ResType();

  CSamplerVoiceBank(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag, IObjectStore* store);
  CSamplerVoiceBank(CMemoryInStream& in, IObjectStore* store);
  ~CSamplerVoiceBank() override;

  bool IsPolyphonic() const override;
  uint Play2D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
              const SAudioSamplerChannelParameters& parameters, float volume, float startTime, const CObjectId& area,
              uint x4, uint owner) const override;
  uint Play3D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
              const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
              const CVector3f& position, const CObjectId& area, uint x4, uint owner) const override;
  CAudioMIDI::SNote AdjustNote(const CAudioMIDI::SNote& note,
                               const SAudioSamplerChannelParameters& parameters) const override;

private:
  void Initialize(CMemoryInStream& in, CObjectId requester, IObjectStore* store);
  void PostPlayCondition(rstl::vector< CAudioSamplerVoice >& voices, const SAudioSamplerChannelParameters& parameters,
                         uint count, const CSamplerVoiceBankEntry& entry) const;

  rstl::vector< CSamplerVoiceBankEntry > mEntries;
  float mVolume; // in decibels
};
CHECK_SIZEOF(CSamplerVoiceBank, 0x20);
