#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CTextureResourceLoader.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"

CGraphicsTextureLoadContext_NVN::CGraphicsTextureLoadContext_NVN() {}

rstl::ncrc_ptr< CGraphicsTextureLoadContext > CTextureResourceLoader::BuildLoadContext() {
  return rstl::make_ncrc_ptr< CGraphicsTextureLoadContext_NVN >();
}

bool CGraphicsTextureLoadContext_NVN::RequiresFinishResource_GraphicsThread() const { return bool(mStreamingRequest); }

void CGraphicsTextureLoadContext_NVN::AllocateResources_AnyThread() {
  const CMemory::CScopedAllocatorPusher allocator(mLoad.mTag.GetAllocator(), mLoad.mTag.GetTypeRef(),
                                                  mLoad.mTag.GetId(), mLoad.mTag.GetRequester());
  GetAllocCategory();
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  uint size = 0;
  for (int i = 0; i < mLoad.mBuffers.size(); ++i) {
    size += mLoad.mBuffers[i].mSize;
  }
  const uint readAlignment = mLoad.mReadAlignment;
  const uint alignment = mLoad.mMetaData.mAlignment;
  const uint flags = NVNUtil::get_mem_flags_for_sequential_cpu_access(size);
  mMemory = CGraphicsPoolAllocator::Alloc(
      size, alignment < readAlignment ? readAlignment : alignment,
      SGraphicsAllocCtx(kGMC_3, rstl::string_l("CGraphicsTextureLoadContext_NVN")), SGraphicsPoolAttrs(kGMT_1, flags));
  uchar* data = static_cast< uchar* >(mMemory->GetPointer());
  for (int i = 0; i < mLoad.mBuffers.size(); ++i) {
    mLoad.mBuffers[i].mData = data;
    data += mLoad.mBuffers[i].mSize;
  }
}

bool CGraphicsTextureLoadContext_NVN::BuildTextureResource_AnyThread(
    const NTextureFormat::STextureHeader& header, rstl::single_ptr< CGraphicsTextureToken >& token) {
  GetAllocCategory();
  SGraphicsTextureLoadContext_NVN context;
  NTextureLoadContext::init_load_context_nvn(header, mMemory, &context);
  if (mStreamingRequest) {
    context.mFirstLevel = 1;
  }
  CGraphicsTextureToken* const texture =
      NTextureLoadContext::build_texture(context, mLoad.mTag, GetAllocCategory());
  if (texture == nullptr) {
    return false;
  }
  token.reset(texture);
  return true;
}

bool CGraphicsTextureLoadContext_NVN::BuildTextureResource_GraphicsThread(
    rstl::single_ptr< CGraphicsTextureToken >& token) {
  GetAllocCategory();
  if (mStreamingRequest && token.get() != nullptr) {
    CGraphicsTextureToken_NVN& texture = static_cast< CGraphicsTextureToken_NVN& >(*token);
    texture.SetStreamingHandle(NTextureStreaming::register_streaming_entry(
        &texture, rstl::move(mStreamingRequest), rstl::move(mStreamingData), mStreamingBuffer.mSize, mMemory,
        mStreamingBuffer.mDestOffset, mStreamingBuffer.mDestSize));
  }
  return true;
}

CGraphicsLoadContext::EResult
CGraphicsTextureLoadContext_NVN::DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >&) {
  if (mToken.get() != nullptr) {
    static_cast< CGraphicsTextureToken_NVN& >(*mToken).ShutdownResources_GraphicsThread();
  }
  if (object != nullptr) {
    CGraphicsTextureToken* const texture =
        static_cast< TObjOwnerDerivedFromIObj< CGraphicsTextureToken >* >(object)->GetOwned();
    if (texture != nullptr) {
      static_cast< CGraphicsTextureToken_NVN* >(texture)->ShutdownResources_GraphicsThread();
    }
  }
  return kR_Done;
}

CGraphicsLoadContext::EResult CGraphicsTextureLoadContext_NVN::DestroyObject_AnyThread(IObj* object) {
  if (mToken.get() != nullptr) {
    static_cast< CGraphicsTextureToken_NVN& >(*mToken).ShutdownResources_AnyThread();
  }
  if (object != nullptr) {
    CGraphicsTextureToken* const texture =
        static_cast< TObjOwnerDerivedFromIObj< CGraphicsTextureToken >* >(object)->GetOwned();
    if (texture != nullptr) {
      static_cast< CGraphicsTextureToken_NVN* >(texture)->ShutdownResources_AnyThread();
    }
    delete object;
  }
  return kR_Done;
}

void CGraphicsTextureLoadContext_NVN::Cleanup() {
  CGraphicsTextureLoadContext::Cleanup();
  mMemory.reset();
}

CGraphicsTextureLoadContext_NVN::~CGraphicsTextureLoadContext_NVN() {}
