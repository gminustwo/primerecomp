#include "Kyoto/Materials/GraphicsTokenMocks.hpp"

#include "rstl/memory_array.hpp"

namespace NMaterialUtil {

CGraphicsTextureToken_Mock::CGraphicsTextureToken_Mock(ETextureType type, ETextureFormat format,
                                                       EMultiSample multiSample, uint width,
                                                       uint height, uint depth, uchar mipCount) {
  SetData(type, format, multiSample, width, height, STextureViewDepthRange(0, depth),
          STextureViewMipLevelRange(0, mipCount), STextureViewDepthRange(0, depth),
          STextureViewMipLevelRange(0, mipCount), 0);
}

CGraphicsTextureToken_Mock::~CGraphicsTextureToken_Mock() {}

bool CGraphicsTextureToken_Mock::Map(CGraphicsDeviceContext& context, EMapType type,
                                     STextureMapping& mapping) {
  return false;
}

void CGraphicsTextureToken_Mock::Unmap(CGraphicsDeviceContext& context) {}

void CGraphicsTextureToken_Mock::UpdateFromMemory(CGraphicsDeviceContext& context,
                                                  const uchar* data, uint x1, uint x2, uint x3,
                                                  uint x4, const CAABox3i& box) {}

const rstl::rc_ptr< CGraphicsTextureSampler >&
CGraphicsTextureToken_Mock::GetDefaultSampler() const {
  return mDefaultSampler;
}

const SSparseTextureTileLayout* CGraphicsTextureToken_Mock::GetSparseTileLayout() const {
  return &mTileLayout;
}

bool CGraphicsTextureToken_Mock::MapVirtualTiles(
    CGraphicsDeviceContext& context,
    rstl::memory_array< const SVirtualTextureMappingRequest > tiles) {
  return false;
}

bool CGraphicsTextureToken_Mock::RebuildFromExistingAllocation(CGraphicsDevice& device,
                                                               CGraphicsDeviceContext& context,
                                                               const CGraphicsTextureToken& other,
                                                               const SBuildTextureParams& params) {
  return false;
}

CGraphicsStorageBufferToken_Mock::CGraphicsStorageBufferToken_Mock() {}

CGraphicsStorageBufferToken_Mock::~CGraphicsStorageBufferToken_Mock() {}

void* CGraphicsStorageBufferToken_Mock::LockBuffer(CGraphicsDeviceContext& context,
                                                   ELockType type) {
  return nullptr;
}

void CGraphicsStorageBufferToken_Mock::UnlockBuffer(CGraphicsDeviceContext& context) {}

} // namespace NMaterialUtil
