#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"

void NTextureLoadContext::init_load_context_nvn(const NTextureFormat::STextureHeader& header,
                                                const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                                                SGraphicsTextureLoadContext_NVN* context) {
  context->mType = header.mType;
  context->mWidth = header.mWidth;
  context->mHeight = header.mHeight;
  context->mDepth = header.mDepth;
  context->mFormat = header.mFormat;
  context->mMipSizes = header.mMipSizes;
  context->mLevels = header.mMipSizes.size();
  context->mSampler = NTextureFormat::BuildSamplerParams(header.mSampler);
  context->mMemory = memory;
}

void NTextureLoadContext::init_load_context_nvn(const NTextureFormat::STextureHeader& header,
                                                const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
                                                const rstl::ncrc_ptr< IGraphicsPoolAlloc >& tileMemory,
                                                SGraphicsTextureSparseTileContext_NVN* context) {
  context->mType = header.mType;
  context->mFormat = header.mFormat;
  context->mWidth = header.mWidth;
  context->mHeight = header.mHeight;
  context->mDepth = header.mDepth;
  context->mMipSizes = header.mMipSizes;
  context->mLevels = header.mMipSizes.size();
  context->mSampler = NTextureFormat::BuildSamplerParams(header.mSampler);
  context->mVirtualMemory = memory;
  context->mPhysicalMemory = tileMemory;
}

CGraphicsTextureToken* NTextureLoadContext::build_texture(SGraphicsTextureLoadContext_NVN& context,
                                                          const CObjectTag& tag, IAllocator::ECategory) {
  const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CGraphicsTextureToken_NVN* const texture = NEW CGraphicsTextureToken_NVN();
  if (texture->BuildFromContext(*CGraphicsServerDevice::NVN_Device(), context)) {
    return texture;
  }
  delete static_cast< CGraphicsTextureToken* >(texture);
  return nullptr;
}

CGraphicsTextureToken* NTextureLoadContext::build_texture(SGraphicsTextureSparseTileContext_NVN& context,
                                                          const CObjectTag& tag, IAllocator::ECategory) {
  const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CGraphicsTextureToken_NVN* const texture = NEW CGraphicsTextureToken_NVN();
  if (texture->BuildForSparseTile(*CGraphicsServerDevice::NVN_Device(), context)) {
    return texture;
  }
  delete static_cast< CGraphicsTextureToken* >(texture);
  return nullptr;
}
