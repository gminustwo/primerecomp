#include "Kyoto/Particles/CParticleResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Particles/NParticleFormat.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

CParticleResourceLoader::CParticleResourceLoader(const FFactory& factory)
: mState(kS_Start), mSize(0), mFactory() {
  mFactory = factory;
}

CParticleResourceLoader::~CParticleResourceLoader() {}

CFactoryFnReturn CParticleResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader,
                                                     IObjectStore* store,
                                                     rstl::optional_object< float > seconds) {
  CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mState) {
    case kS_Start: {
      mSize = reader.GetResourceUncompressedSize();
      mData = rstl::auto_ptr< uchar >(static_cast< uchar* >(CMemory::Alloc(
          mSize, IAllocator::kHI_Aligned, IAllocator::kSC_Default, reader.GetReadAlignment(), "NA", "uint8")));
      mRequest = reader.AsyncRead(mData.get(), mSize);
      const uchar* const data = reader.GetMetaData();
      CMemoryInStream in(data, reader.GetMetaDataSize());
      const NParticleFormat::SMetaData metaData(in);
      mDependencies.reserve(ulong(long(metaData.mDependencies.size())));
      for (const CObjectTag& dependency : metaData.mDependencies) {
        CToken token = store->GetObj(
            CObjectTag(dependency.GetType(), dependency.GetId(), tag.GetRequester(), nullptr));
        token.Lock();
        mDependencies.push_back(rstl::move(token));
      }
      mWaitingFor = mDependencies.begin();
      mState = kS_WaitForDependencies;
      break;
    }
    case kS_WaitForDependencies:
      while (mWaitingFor != mDependencies.end() && mWaitingFor->HasLoaded()) {
        ++mWaitingFor;
      }
      if (mWaitingFor != mDependencies.end()) {
        return CFactoryFnReturn();
      }
      mState = kS_Read;
      break;
    case kS_Read:
      if (mRequest.get() != nullptr && mRequest->IsComplete()) {
        mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
        mState = kS_Done;
        CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
        return mFactory(tag, mData, int(mSize), store);
      }
      break;
    case kS_Done:
      return CFactoryFnReturn();
    }
  }
  return CFactoryFnReturn();
}

bool CParticleResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (object != nullptr) {
    switch (mState) {
    case kS_Start:
    case kS_WaitForDependencies:
    case kS_Read:
    case kS_Done:
      NGameFile::cancel_read_request(mRequest);
      delete object;
      break;
    }
  }
  return true;
}
