#include "Kyoto/CFactoryResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"

// The names of these are guesses: the game inlines them.
static inline uchar* AllocBuffer(size_t len, IAllocator::EHint hint, size_t alignment) {
  return static_cast< uchar* >(CMemory::Alloc(len, hint, IAllocator::kSC_Default, alignment, "NA", "uint8"));
}

CFactoryResourceLoader::CFactoryResourceLoader(const SFactoryDefinition::TFactory& factory, uint)
: mState(kS_Start), mFactory(factory) {
  mDecompression.mValue = -1;
}

CFactoryResourceLoader::~CFactoryResourceLoader() {}

CFactoryFnReturn CFactoryResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader,
                                                    IObjectStore* store,
                                                    rstl::optional_object< float > seconds) {
  CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mState) {
    case kS_Start: {
      const size_t size = reader.GetResourceUncompressedSize();
      const size_t compressedSize = reader.GetResourceCompressedSize();
      const bool isCompressed = reader.GetResourceUncompressedSize() != reader.GetResourceCompressedSize();
      const size_t alignment = reader.GetReadAlignment();
      if (isCompressed) {
        mCompressed = rstl::auto_ptr< uchar >(AllocBuffer(compressedSize, IAllocator::kHI_Aligned, alignment));
        mRequest = reader.AsyncRead(mCompressed.get(), compressedSize);
        mState = kS_ReadCompressed;
      } else {
        mData = rstl::auto_ptr< uchar >(AllocBuffer(size, IAllocator::kHI_Aligned, alignment));
        mRequest = reader.AsyncRead(mData.get(), size);
        mState = kS_Read;
      }
      break;
    }
    case kS_ReadCompressed: {
      if (!mRequest->IsComplete()) {
        return CFactoryFnReturn();
      }
      const uint compressedSize = uint(reader.GetResourceCompressedSize());
      const uint size = uint(reader.GetResourceUncompressedSize());
      mData = rstl::auto_ptr< uchar >(AllocBuffer(size, IAllocator::kHI_None, 8));
      NDecompressionManager::SRequest request;
      request.mSource = mCompressed.get();
      request.mSourceLen = compressedSize;
      request.mDest = mData.get();
      request.mDestLen = size;
      if (NDecompressionManager::is_async_decompression_is_enabled()) {
        mDecompression = NDecompressionManager::async_decompress(request);
        mState = kS_Decompress;
        return CFactoryFnReturn();
      }
      CBufferedCompression::DecompressBuffer(mCompressed.get(), compressedSize, mData.get(), size);
      mState = kS_Build;
      break;
    }
    case kS_Read:
      if (!mRequest->IsComplete()) {
        return CFactoryFnReturn();
      }
      mState = kS_Build;
      break;
    case kS_Decompress:
      if (mDecompression.mValue != -1) {
        if (!NDecompressionManager::is_decompression_complete(&mDecompression, 1)) {
          NDecompressionManager::sync_decompress_assist();
          return CFactoryFnReturn();
        }
        NDecompressionManager::free_async_decompress_handles(&mDecompression, 1);
        mDecompression.mValue = -1;
      }
      mState = kS_Build;
      break;
    case kS_Build: {
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetType(), tag.GetId(),
                                                tag.GetRequester());
      const CFactoryFnReturn result = mFactory(tag, mData, int(reader.GetResourceUncompressedSize()), store);
      if (result.GetObj() != nullptr) {
        return result;
      }
      if (!mData.owns()) { // the factory has taken it: read it again
        mData = rstl::auto_ptr< uchar >();
        mState = kS_Start;
      }
      return CFactoryFnReturn();
    }
    default:
      return CFactoryFnReturn();
    }
  }
  return CFactoryFnReturn();
}

bool CFactoryResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float > seconds) {
  if (object != nullptr) {
    CStopwatch watch;
    while (has_time_remaining(watch, seconds)) {
      switch (mState) {
      case kS_Decompress:
        if (!NDecompressionManager::is_decompression_complete(&mDecompression, 1)) {
          NDecompressionManager::sync_decompress_assist();
          return false;
        }
        NDecompressionManager::free_async_decompress_handles(&mDecompression, 1);
        mDecompression.mValue = -1;
        mState = kS_Build;
        break;
      case kS_Start:
      case kS_ReadCompressed:
      case kS_Read:
      case kS_Build:
        NGameFile::cancel_read_request(mRequest);
        mData = rstl::auto_ptr< uchar >();
        mCompressed = rstl::auto_ptr< uchar >();
        delete object;
        return true;
      default:
        return true;
      }
    }
  }
  return true;
}

bool has_time_remaining(const CStopwatch& watch, const rstl::optional_object< float >& seconds) {
  return !seconds.valid() || watch.GetElapsedTime() < *seconds;
}
