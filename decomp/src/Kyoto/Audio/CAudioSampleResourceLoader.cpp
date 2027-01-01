#include "Kyoto/Audio/CAudioSampleResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSample.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CMappedAudio.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

static SAudioSampleEntry ReadEntry(CInputStream& in) {
  SAudioSampleEntry entry;
  entry.mRegion = static_cast< signed char >(in.Get< uchar >());
  entry.mLanguage = static_cast< signed char >(in.Get< uchar >());
  entry.mHeaderSize = in.Get< ushort >();
  entry.mPrefixSize = in.Get< ushort >();
  entry.mSize = in.Get< uint >();
  entry.mOffset = in.Get< uint >();
  return entry;
}

CAudioSampleResourceLoaderContext::CAudioSampleResourceLoaderContext(IResourceReader& reader, const CObjectTag& tag)
: mTag(tag), mFormat(' ', ' ', ' ', ' '), mAllocator(tag.GetAllocator()), mChunkSize(0), mData(nullptr) {
  CMemoryInStream in(reader.GetMetaData(), reader.GetMetaDataSize());
  in.Get< ushort >();
  mFormat = CFourCC(in);
  if (mFormat == CFourCC('O', 'P', 'U', 'S')) { // not a kind this can load
    mChunkSize = in.Get< uint >();
    return;
  }
  const int region = COsContext::GetRegion();
  const int language = COsContext::GetLanguage();
  if (mFormat == CFourCC('R', 'A', 'S', '3')) {
    mChunkSize = in.Get< uint >();
  } else {
    mChunkSize = 0;
  }
  in.Get< bool >();
  const ushort count = in.Get< ushort >();
  if (count == 1) {
    mEntry = ReadEntry(in);
  } else if (count != 0) {
    // The player's own, else the one for everywhere, else the first.
    bool found = false;
    SAudioSampleEntry first;
    for (int i = 0; i < count; ++i) {
      const SAudioSampleEntry entry = ReadEntry(in);
      if ((entry.mRegion & entry.mLanguage) == -1) {
        found = true;
        mEntry = entry;
      } else if (entry.mRegion == region && entry.mLanguage == language) {
        found = true;
        mEntry = entry;
        break;
      } else if (i == 0) {
        first = entry;
      }
    }
    if (!found) {
      mEntry = first;
    }
  }
  if (mAllocator == nullptr) {
    mAllocator = CAudioManager::mpAxalSystem->GetSystemPoolAllocator();
  }
  mHeaderData.reset(NEW uchar[mEntry.mHeaderSize]);
  const uint size = GetDataSize();
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mData = mapped->AllocMappedMemory(
        size, 0x40, IAllocator::EHint(0x2000 | IAllocator::kHI_ScopedAllocator | IAllocator::kHI_Aligned),
        IMappedMemory::kMT_Audio, nullptr);
  }
  if (mData != nullptr && static_cast< CMappedAudio* >(mData)->IsAttached()) {
    StartReadingSampleData(reader);
  }
}

bool CAudioSampleResourceLoaderContext::HasAttachedMemoryPool() const {
  return mData != nullptr && static_cast< CMappedAudio* >(mData)->IsAttached();
}

void CAudioSampleResourceLoaderContext::StartReadingSampleData(IResourceReader& reader) {
  const uint size = GetDataSize();
  mHeaderRequest = reader.AsyncSeekRead(mHeaderData.get(), mEntry.mHeaderSize, IFileBase::kSO_Set, mEntry.mOffset);
  mDataRequest =
      reader.AsyncSeekRead(mData->Address(), size, IFileBase::kSO_Set, mEntry.mOffset + mEntry.mHeaderSize);
}

CAudioSampleResourceLoaderContext::~CAudioSampleResourceLoaderContext() {
  mHeaderRequest.reset();
  mDataRequest.reset();
  if (mData != nullptr) {
    IAllocatorMappedMemory* mapped = nullptr;
    if (mAllocator != nullptr &&
        mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
      mapped->FreeMappedMemory(mData);
    }
  }
}

CFactoryFnReturn CAudioSampleResourceLoaderContext::CreateResource(const CObjectTag& tag) {
  if (mFormat == CFourCC('C', 'S', 'M', 'P') || mFormat == CFourCC('R', 'A', 'S', '3')) {
    CAudioSample* const sample = CreateAudioSample(tag);
    return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAudioSample >(sample));
  }
  return CFactoryFnReturn();
}

CAudioSample* CAudioSampleResourceLoaderContext::CreateAudioSample(const CObjectTag& tag) {
  mHeaderRequest.reset();
  mDataRequest.reset();
  const rstl::single_ptr< uchar > header(mHeaderData.release());
  CMemoryInStream in(header.get(), mEntry.mHeaderSize);
  mHeader = CAudioSampleHeaderInfo(in, tag);
  int size;
  IMappedMemory* data;
  if (mHeader.GetStream() != nullptr) {
    mHeader.Stream()->mDataOffset = mEntry.mOffset + mEntry.mHeaderSize + mEntry.mPrefixSize;
    size = mChunkSize + mEntry.mPrefixSize;
  } else {
    size = mEntry.mSize;
  }
  data = mData;
  mData = nullptr;
  const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  return NEW CAudioSample(mHeader, data, size, tag, mAllocator);
}

bool CAudioSampleResourceLoaderContext::IsComplete() const {
  if (mDataRequest && !mDataRequest->IsComplete()) {
    return false;
  }
  return !mHeaderRequest || mHeaderRequest->IsComplete();
}

void CAudioSampleResourceLoaderContext::CancelReadRequests() {
  if (mDataRequest && !mDataRequest->IsComplete()) {
    mDataRequest->PostCancelRequest();
  }
  if (mHeaderRequest && !mHeaderRequest->IsComplete()) {
    mHeaderRequest->PostCancelRequest();
  }
}

CAudioSampleResourceLoader::CAudioSampleResourceLoader() {}

CAudioSampleResourceLoader::~CAudioSampleResourceLoader() {}

CFactoryFnReturn CAudioSampleResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore*,
                                                        rstl::optional_object< float >) {
  if (mContext.get() == nullptr) {
    mContext.reset(NEW CAudioSampleResourceLoaderContext(reader, tag));
  } else if (!mContext->IsReading()) {
    if (mContext->HasAttachedMemoryPool()) {
      mContext->StartReadingSampleData(reader);
    }
  } else if (mContext->IsComplete()) {
    const rstl::single_ptr< CAudioSampleResourceLoaderContext > context(mContext.release());
    return context->CreateResource(tag);
  }
  return CFactoryFnReturn();
}

bool CAudioSampleResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (mContext.get() != nullptr) {
    mContext->CancelReadRequests();
    if (!mContext->IsComplete()) {
      return false;
    }
    mContext.reset();
  }
  delete object;
  return true;
}
