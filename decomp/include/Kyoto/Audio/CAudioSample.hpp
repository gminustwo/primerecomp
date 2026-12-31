#pragma once

#include "Kyoto/Audio/CAudioSampleHeaderInfo.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CObjectTag;
class IAllocator;
class IMappedMemory;

// What a sound can be made of; CAudioSample is the only one there is.
class IAudioSampleData {
public:
  virtual ~IAudioSampleData() {}
  virtual uint GetType() const = 0;
  virtual float GetDuration() const = 0; // in seconds
};

namespace NAxal {
// The samples of one channel. The names of the fields are guesses.
struct SSampleDataDescriptor {
  EDataFormat mDataFormat;
  const void* mHeader; // nn::audio::AdpcmHeaderInfo, for the other format too
  const void* mData;
  uint mSize;
};
CHECK_SIZEOF(SSampleDataDescriptor, 0x20);
} // namespace NAxal

// A sound from a file, or the beginning of one that is streamed.
class CAudioSample : public IAudioSampleData {
public:
  typedef rstl::growable_reserved_vector< NAxal::SSampleDataDescriptor, 1 > TDescriptors;

  // Takes the memory, from the allocator if there is one and from the tag's if not.
  CAudioSample(const CAudioSampleHeaderInfo& header, IMappedMemory* data, int size, const CObjectTag& tag,
               IAllocator* allocator);
  ~CAudioSample() override;
  uint GetType() const override;
  float GetDuration() const override;

  static uint TypeCode();
  static const CAudioSample* CastToConstPtr(const IAudioSampleData* data);

  void LoadSampleDataDescriptors();
  const void* GetSampleDataBuffer() const;
  uint GetSampleDataSize() const;
  uint GetNumSamples() const;
  uint GetSampleRate() const;
  uint GetSampleAtTime(float time) const;
  bool GetIsStreamed() const;
  bool HasLoopData() const;
  uint GetLoopStart() const;
  uint GetLoopEnd() const; // the first one after it

  // The names of these are guesses.
  inline const CAudioSampleHeaderInfo& GetHeader() const { return mHeader; }
  inline const TDescriptors& GetDescriptors() const { return mDescriptors; }
  inline const CObjectId& GetRequesterId() const { return mRequesterId; }
  // Null when there are none.
  inline const rstl::vector< NAxal::SParsedLabelData >* GetLabels() const {
    return mHeader.GetLabels().size() > 0 ? &mHeader.GetLabels() : nullptr;
  }
  inline const NAxal::CSampleEnvelopeData* GetEnvelope() const {
    return !mHeader.GetEnvelope().IsEmpty() ? &mHeader.GetEnvelope() : nullptr;
  }

private:
  IMappedMemory* mData;
  int mDataSize;
  IAllocator* mAllocator;
  CAudioSampleHeaderInfo mHeader;
  TDescriptors mDescriptors;
  uint mNumSamples;
  int mSampleRate;
  float mDuration;
  uint mLoopStart;
  uint mLoopEnd;
  bool mLooped;
  CObjectId mRequesterId;
};
CHECK_SIZEOF(CAudioSample, 0xd8);
