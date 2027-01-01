#include "Kyoto/Audio/CAudioSoundEffectResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

static inline SAudioSoundEffectEntry ReadEntry(CInputStream& in) {
  const int region = static_cast< signed char >(in.Get< uchar >());
  const int language = static_cast< signed char >(in.Get< uchar >());
  const uint size = in.Get< ushort >();
  const uint offset = in.Get< uint >();
  return SAudioSoundEffectEntry(region, language, size, offset);
}

CAudioSoundEffectResourceLoaderContext::CAudioSoundEffectResourceLoaderContext(IResourceReader& reader,
                                                                               const CObjectTag& tag)
: mTag(tag), mEntry(-1, -1, 0, 0) {
  mEntry.mOffset = 0;
  mEntry.mSize = reader.GetResourceUncompressedSize();
  if (reader.GetMetaDataSize() != 0) {
    const int region = COsContext::GetRegion();
    const int language = COsContext::GetLanguage();
    CMemoryInStream in(reader.GetMetaData(), reader.GetMetaDataSize());
    in.Get< ushort >();
    const ushort count = in.Get< ushort >();
    if (count == 1) {
      mEntry = ReadEntry(in);
    } else if (count != 0) {
      // The player's own, else the one for everywhere, else the first.
      bool found = false;
      SAudioSoundEffectEntry first(-1, -1, 0, 0);
      for (int i = 0; i < count; ++i) {
        const SAudioSoundEffectEntry entry = ReadEntry(in);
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
  }
  mData.reset(NEW uchar[mEntry.mSize]);
  mRequest = reader.AsyncSeekRead(mData.get(), mEntry.mSize, IFileBase::kSO_Set, mEntry.mOffset);
}

CAudioSoundEffectResourceLoaderContext::~CAudioSoundEffectResourceLoaderContext() {
  mRequest.reset();
  mData.reset();
}

CAudioSoundEffect* CAudioSoundEffectResourceLoaderContext::CreateAudioSoundEffect(const CObjectTag& tag,
                                                                                  IObjectStore* store) {
  mRequest.reset();
  const rstl::single_ptr< uchar > data(mData.release());
  CMemoryInStream in(data.get(), mEntry.mSize);
  const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  return NEW CAudioSoundEffect(in, *store, tag);
}

bool CAudioSoundEffectResourceLoaderContext::IsComplete() const { return !mRequest || mRequest->IsComplete(); }

void CAudioSoundEffectResourceLoaderContext::CancelReadRequest() {
  if (mRequest && !mRequest->IsComplete()) {
    mRequest->PostCancelRequest();
  }
}

CAudioSoundEffectResourceLoader::CAudioSoundEffectResourceLoader() {}

CAudioSoundEffectResourceLoader::~CAudioSoundEffectResourceLoader() {}

CFactoryFnReturn CAudioSoundEffectResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader,
                                                             IObjectStore* store, rstl::optional_object< float >) {
  if (mContext.get() == nullptr) {
    mContext.reset(NEW CAudioSoundEffectResourceLoaderContext(reader, tag));
    return CFactoryFnReturn();
  }
  if (!mContext->IsComplete()) {
    return CFactoryFnReturn();
  }
  const rstl::single_ptr< CAudioSoundEffectResourceLoaderContext > context(mContext.release());
  CAudioSoundEffect* const sound = context->CreateAudioSoundEffect(tag, store);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAudioSoundEffect >(sound));
}

bool CAudioSoundEffectResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (mContext.get() != nullptr) {
    mContext->CancelReadRequest();
    if (!mContext->IsComplete()) {
      return false;
    }
    mContext.reset();
  }
  delete object;
  return true;
}
