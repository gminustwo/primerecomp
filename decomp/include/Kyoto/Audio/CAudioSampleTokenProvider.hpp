#pragma once

#include "Kyoto/Audio/CAudioSample.hpp"
#include "Kyoto/Audio/ISampleDataProvider.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAxalVoice;
class IAllocator;
class IResourceReader;

// Plays a sound that was loaded from a file.
class CAudioSampleTokenProvider : public ISampleDataProvider {
public:
  explicit CAudioSampleTokenProvider(TLockedToken< CAudioSample >& sample);
  ~CAudioSampleTokenProvider() override;
  float GetSoundLength() const override;
  uint GetSampleCount() const override;
  uint GetSampleRate() const override;
  const NAxal::SChannelInfo& GetChannelInfo() const override;
  NAxal::EDataFormat GetDataFormat() const override;
  const CObjectId& GetRequesterId() const override;
  void Update() override;

protected:
  const CAudioSample* GetAudioSample() const;
  rstl::single_ptr< IResourceReader > AllocResourceReader(); // null when the sound isn't from a file
  IAllocator* GetAllocator();

private:
  TLockedToken< CAudioSample > mSample;
};
CHECK_SIZEOF(CAudioSampleTokenProvider, 0x20);

// Whichever the sound needs, or null when it isn't one.
rstl::single_ptr< ISampleDataProvider > CreateTokenSampleProvider(const CToken& sample);
