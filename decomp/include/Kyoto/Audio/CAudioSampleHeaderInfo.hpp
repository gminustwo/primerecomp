#pragma once

#include "Kyoto/Audio/ISampleDataProvider.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CObjectTag;

// What a file of samples says before the samples. The names of the fields are guesses.
class CAudioSampleHeaderInfo {
public:
  inline CAudioSampleHeaderInfo() : mDataFormat(NAxal::EDataFormat(-1)) {}
  CAudioSampleHeaderInfo(CInputStream& in, const CObjectTag& tag);
  CAudioSampleHeaderInfo(const CAudioSampleHeaderInfo& other);
  CAudioSampleHeaderInfo& operator=(const CAudioSampleHeaderInfo& other);
  inline CAudioSampleHeaderInfo& operator=(CAudioSampleHeaderInfo&& other) = default;

  inline const rstl::vector< NAxal::SParsedLabelData >& GetLabels() const { return mLabels; }
  inline const NAxal::SChannelInfo& GetChannelInfo() const { return mChannelInfo; }
  inline NAxal::EDataFormat GetDataFormat() const { return mDataFormat; }
  inline const NAxal::CSampleEnvelopeData& GetEnvelope() const { return mEnvelope; }
  // Null for ADPCM, which has this with the samples of each channel.
  inline const NAxal::SPCMFormatInfo* GetPCMFormat() const { return mPCMFormat.get(); }
  // Null when all of the sound is in memory.
  inline const NAxal::SRASHeader3* GetStream() const { return mStream.get(); }
  inline NAxal::SRASHeader3* Stream() { return mStream.get(); }

private:
  rstl::vector< NAxal::SParsedLabelData > mLabels;
  NAxal::SChannelInfo mChannelInfo;
  NAxal::EDataFormat mDataFormat;
  NAxal::CSampleEnvelopeData mEnvelope;
  rstl::single_ptr< NAxal::SPCMFormatInfo > mPCMFormat;
  rstl::single_ptr< NAxal::SRASHeader3 > mStream;
};
CHECK_SIZEOF(CAudioSampleHeaderInfo, 0x48);
