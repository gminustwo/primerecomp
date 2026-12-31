#pragma once

#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "types.h"

namespace NMaterialUtil {

// Has a texture's description but no pixels, to try out what a material would select.
class CGraphicsTextureToken_Mock : public CGraphicsTextureToken {
public:
  CGraphicsTextureToken_Mock(ETextureType type, ETextureFormat format, EMultiSample multiSample,
                             uint width, uint height, uint depth, uchar mipCount);
  ~CGraphicsTextureToken_Mock() override;

  bool Map(CGraphicsDeviceContext& context, EMapType type, STextureMapping& mapping) override;
  void Unmap(CGraphicsDeviceContext& context) override;
  void UpdateFromMemory(CGraphicsDeviceContext& context, const uchar* data, uint x1, uint x2,
                        uint x3, uint x4, const CAABox3i& box) override;
  const rstl::rc_ptr< CGraphicsTextureSampler >& GetDefaultSampler() const override;
  const SSparseTextureTileLayout* GetSparseTileLayout() const override;
  bool MapVirtualTiles(CGraphicsDeviceContext& context,
                       rstl::memory_array< const SVirtualTextureMappingRequest > tiles) override;
  bool RebuildFromExistingAllocation(CGraphicsDevice& device, CGraphicsDeviceContext& context,
                                     const CGraphicsTextureToken& other,
                                     const SBuildTextureParams& params) override;

private:
  rstl::rc_ptr< CGraphicsTextureSampler > mDefaultSampler;
  SSparseTextureTileLayout mTileLayout;
};
CHECK_SIZEOF(CGraphicsTextureToken_Mock, 0x58);

class CGraphicsStorageBufferToken_Mock : public CGraphicsStorageBufferToken {
public:
  CGraphicsStorageBufferToken_Mock();
  ~CGraphicsStorageBufferToken_Mock() override;

  void* LockBuffer(CGraphicsDeviceContext& context, ELockType type) override;
  void UnlockBuffer(CGraphicsDeviceContext& context) override;
};

} // namespace NMaterialUtil
