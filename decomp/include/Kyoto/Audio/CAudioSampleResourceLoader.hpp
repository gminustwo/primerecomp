#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAudioSampleHeaderInfo.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSample;
class CFileSystemRequest;

// The file's version for one region and language, both -1 for the one that fits everywhere. The names are guesses.
struct SAudioSampleEntry {
  inline SAudioSampleEntry() : mRegion(-1), mLanguage(-1), mHeaderSize(0), mPrefixSize(0), mSize(0), mOffset(0) {}

  int mRegion;
  int mLanguage;
  ushort mHeaderSize;
  ushort mPrefixSize; // before the first chunk of a streamed sound
  uint mSize;
  uint mOffset;
};
CHECK_SIZEOF(SAudioSampleEntry, 0x14);

// A sound on its way into memory: its header and its samples, or the start of them if it is streamed. The names of the
// fields are guesses.
class CAudioSampleResourceLoaderContext {
public:
  CAudioSampleResourceLoaderContext(IResourceReader& reader, const CObjectTag& tag);
  ~CAudioSampleResourceLoaderContext();

  bool HasAttachedMemoryPool() const; // the samples can only be read into one
  void StartReadingSampleData(IResourceReader& reader);
  CFactoryFnReturn CreateResource(const CObjectTag& tag);
  CAudioSample* CreateAudioSample(const CObjectTag& tag);
  bool IsComplete() const;
  void CancelReadRequests();

  inline bool IsReading() const { return bool(mDataRequest); }

private:
  inline uint GetDataSize() const {
    return mFormat == CFourCC('R', 'A', 'S', '3') ? mChunkSize + mEntry.mPrefixSize : mEntry.mSize;
  }

  CObjectTag mTag;
  CFourCC mFormat;
  IAllocator* mAllocator;
  SAudioSampleEntry mEntry;
  CAudioSampleHeaderInfo mHeader;
  uint mChunkSize;
  rstl::single_ptr< uchar > mHeaderData;
  IMappedMemory* mData;
  rstl::ncrc_ptr< CFileSystemRequest > mHeaderRequest;
  rstl::ncrc_ptr< CFileSystemRequest > mDataRequest;
};
CHECK_SIZEOF(CAudioSampleResourceLoaderContext, 0xd8);

class CAudioSampleResourceLoader : public IResourceLoader {
public:
  CAudioSampleResourceLoader();
  ~CAudioSampleResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  rstl::single_ptr< CAudioSampleResourceLoaderContext > mContext;
};
CHECK_SIZEOF(CAudioSampleResourceLoader, 0x10);
