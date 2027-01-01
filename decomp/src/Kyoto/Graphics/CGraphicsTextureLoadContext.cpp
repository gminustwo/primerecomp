#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"

#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
} // namespace NChunkFormat

SGraphicsTextureLoadData::SGraphicsTextureLoadData() : mReadAlignment(1), mHead(nullptr), mHeadSize(0) {}

CGraphicsTextureLoadContext::CGraphicsTextureLoadContext() {}

CGraphicsTextureLoadContext::~CGraphicsTextureLoadContext() { NGameFile::cancel_read_request(mStreamingRequest); }

IAllocator::ECategory CGraphicsTextureLoadContext::GetAllocCategory() const {
  switch (mLoad.mMetaData.x4_) {
  case 1:
    return IAllocator::ECategory(3);
  case 2:
    return IAllocator::ECategory(2);
  default:
    return IAllocator::ECategory(1);
  }
}

bool NTextureLoadContext::read_core_texture_header(CInputStream& in, const CObjectTag&,
                                                   NTextureFormat::STextureHeader* header) {
  if (header == nullptr || CFourCC::PeekFourCC(in) != NChunkFormat::kForm_RFRM) {
    return false;
  }
  const CFormDescriptor form(in);
  if (form.GetType() != NTextureFormat::k4CC_TextureAsset ||
      form.GetVersion() != NTextureFormat::QueryTextureReaderVersion()) {
    return false;
  }
  const CChunkDescriptor chunk(in);
  if (chunk.GetType() != NTextureFormat::k4CC_TextureHeader) {
    return false;
  }
  *header = NTextureFormat::STextureHeader(in);
  return true;
}

bool CGraphicsTextureLoadContext::FinishTexture_AnyThread() {
  CMemoryInStream in(mLoad.mHead, mLoad.mHeadSize);
  NTextureFormat::STextureHeader header;
  if (!NTextureLoadContext::read_core_texture_header(in, mLoad.mTag, &header)) {
    return false;
  }
  rstl::single_ptr< CGraphicsTextureToken > token;
  if (!BuildTextureResource_AnyThread(header, token)) {
    return false;
  }
  mToken = rstl::move(token);
  return true;
}

CGraphicsLoadContext::EResult
CGraphicsTextureLoadContext::FinishResource_GraphicsThread(const rstl::optional_object< float >&) {
  const bool good = BuildTextureResource_GraphicsThread(mToken);
  Cleanup();
  return good ? kR_Done : kR_Failed;
}

void CGraphicsTextureLoadContext::Cleanup() {}
