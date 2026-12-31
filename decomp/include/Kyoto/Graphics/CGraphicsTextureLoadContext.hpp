#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
struct SGraphicsTextureLoadContext_NVN;
struct SGraphicsTextureSparseTileContext_NVN;

// What is read from a texture's file. The names of the fields are guesses.
struct SGraphicsTextureLoadData {
  typedef rstl::tracked_allocator< IAllocator::ECategory(1), IAllocator::EHint(0), 8 > TAllocator;

  SGraphicsTextureLoadData();

  uint mReadAlignment;
  NTextureFormat::SMetaData mMetaData;
  const uchar* mHead; // belongs to the loader
  uint mHeadSize;
  rstl::vector< SGraphicsLoadBuffer > mBuffers;
  CObjectTag mTag;
  rstl::growable_reserved_vector< NDecompressionManager::THandle, 16, TAllocator > mDecompressions;
};
CHECK_SIZEOF(SGraphicsTextureLoadData, 0x120);

class CGraphicsTextureLoadContext : public CGraphicsLoadContext {
public:
  CGraphicsTextureLoadContext();
  ~CGraphicsTextureLoadContext() override;
  EResult FinishResource_GraphicsThread(const rstl::optional_object< float >& seconds) override;
  virtual bool RequiresFinishResource_GraphicsThread() const = 0;
  virtual void AllocateResources_AnyThread() = 0;
  // Whether they worked.
  virtual bool BuildTextureResource_AnyThread(const NTextureFormat::STextureHeader& header,
                                              rstl::single_ptr< CGraphicsTextureToken >& token) = 0;
  virtual bool BuildTextureResource_GraphicsThread(rstl::single_ptr< CGraphicsTextureToken >& token) = 0;
  virtual void Cleanup();

  IAllocator::ECategory GetAllocCategory() const;
  bool FinishTexture_AnyThread();

  SGraphicsTextureLoadData mLoad;
  rstl::single_ptr< CGraphicsTextureToken > mToken;
  // The part that is left compressed until it is needed.
  rstl::ncrc_ptr< CFileSystemRequest > mStreamingRequest;
  rstl::single_ptr< uchar > mStreamingData;
  NTextureFormat::SCompressedBufferInfo mStreamingBuffer;
};
CHECK_SIZEOF(CGraphicsTextureLoadContext, 0x168);
CHECK_OFFSETOF(CGraphicsTextureLoadContext, mLoad, 0x10);
CHECK_OFFSETOF(CGraphicsTextureLoadContext, mToken, 0x130);

class CGraphicsTextureLoadContext_NVN : public CGraphicsTextureLoadContext {
public:
  CGraphicsTextureLoadContext_NVN();
  ~CGraphicsTextureLoadContext_NVN() override;
  EResult DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_AnyThread(IObj* object) override;
  bool RequiresFinishResource_GraphicsThread() const override;
  void AllocateResources_AnyThread() override;
  bool BuildTextureResource_AnyThread(const NTextureFormat::STextureHeader& header,
                                      rstl::single_ptr< CGraphicsTextureToken >& token) override;
  bool BuildTextureResource_GraphicsThread(rstl::single_ptr< CGraphicsTextureToken >& token) override;
  void Cleanup() override;

private:
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
};
CHECK_SIZEOF(CGraphicsTextureLoadContext_NVN, 0x178);

namespace NTextureLoadContext {
void init_load_context_nvn(const NTextureFormat::STextureHeader& header,
                           const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                           SGraphicsTextureLoadContext_NVN* context);
void init_load_context_nvn(const NTextureFormat::STextureHeader& header,
                           const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                           const rstl::ncrc_ptr< IGraphicsPoolAlloc >& tileMemory,
                           SGraphicsTextureSparseTileContext_NVN* context);
// Null when it didn't work.
CGraphicsTextureToken* build_texture(SGraphicsTextureLoadContext_NVN& context, const CObjectTag& tag,
                                     IAllocator::ECategory category);
CGraphicsTextureToken* build_texture(SGraphicsTextureSparseTileContext_NVN& context, const CObjectTag& tag,
                                     IAllocator::ECategory category);
// Whether it is a texture's file.
bool read_core_texture_header(CInputStream& in, const CObjectTag& tag, NTextureFormat::STextureHeader* header);
} // namespace NTextureLoadContext
