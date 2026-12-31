#include "Kyoto/Graphics/NRenderTargets.hpp"

#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

namespace NRenderTargets {

// Pictures that several users share one after the other. The names in here are guesses.
class CTargetAllocator {
public:
  CTargetAllocator();
  ~CTargetAllocator();

  bool Alloc(const SAllocRequest* requests, uint count, rstl::ncrc_ptr< CGraphicsTextureToken >* textures);

private:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TAllocator;
  static const int kMaximumTextures = 256;

  struct SKey {
    inline SKey(ETextureFormat format, const SAllocDim& dim)
    : mFormat(ushort(format))
    , mWidth(ushort(dim.mWidth))
    , mHeight(ushort(dim.mHeight))
    , mMipCount(ushort(dim.mMipCount)) {}
    inline bool operator==(const SKey& other) const {
      return mFormat == other.mFormat && mWidth == other.mWidth && mHeight == other.mHeight &&
             mMipCount == other.mMipCount;
    }

    ushort mFormat;
    ushort mWidth;
    ushort mHeight;
    ushort mMipCount;
  };

  static inline SScalableTextureDim ToTextureDim(const SAllocDim& dim) {
    return SScalableTextureDim(dim.mWidth, dim.mHeight, 1, dim.mMipCount);
  }
  inline TTexture AllocOne(const SAllocRequest& request);

  rstl::vector< CScalableRenderTargetTexture, TAllocator > mTextures;
  rstl::vector< SKey, TAllocator > mKeys; // of the textures
  CMutex mMutex;
};
CHECK_SIZEOF(CTargetAllocator, 0x40);

static rstl::optional_object< CTargetAllocator > sAllocator;

SAllocDim SAllocDim::FullResolution(uint mipCount) { return SAllocDim(1600, 900, mipCount); }

SAllocDim SAllocDim::QuarterResolution(uint mipCount) { return SAllocDim(800, 450, mipCount); }

SAllocDim::SAllocDim(uint width, uint height, uint mipCount) : mWidth(width), mHeight(height), mMipCount(mipCount) {}

SAllocRequest::SAllocRequest(const SAllocDim& maximum, const SAllocDim& size, ETextureFormat format,
                             ETextureFilter filter, EAllocResidence residence)
: mMaximum(maximum)
, mSize(size)
, mFormat(format)
, mFilter(filter)
, mResidence(residence) {}

inline CTargetAllocator::CTargetAllocator() : mMutex(CMutex::ERecursive(0)) {
  mTextures.reserve(32);
  mKeys.reserve(32);
}

inline CTargetAllocator::TTexture CTargetAllocator::AllocOne(const SAllocRequest& request) {
  const SKey key(request.mFormat, request.mMaximum);
  for (int i = 0; i < mKeys.size(); ++i) {
    if (mKeys[i] == key && !mTextures[i].IsExternallyReferenced()) {
      const SScalableTextureDim dim = ToTextureDim(request.mSize);
      TTexture texture;
      mTextures[i].InitializeScaledTexture(dim, &texture);
      return texture;
    }
  }
  if (mTextures.size() == kMaximumTextures) {
    return TTexture();
  }
  rstl::reserve_by_doubling_for_push_back(mTextures);
  rstl::reserve_by_doubling_for_push_back(mKeys);
  const SScalableTextureDesc desc = {ETextureType(1), kSTU_RenderTarget, request.mFilter};
  mTextures.emplace_back(desc);
  mKeys.push_back(key);
  mTextures.back().InitializeMaximumTexture(ToTextureDim(request.mMaximum), request.mFormat);
  const SScalableTextureDim dim = ToTextureDim(request.mSize);
  TTexture texture;
  mTextures[mTextures.size() - 1].InitializeScaledTexture(dim, &texture);
  return texture;
}

bool CTargetAllocator::Alloc(const SAllocRequest* requests, uint count, TTexture* textures) {
  TScopedMutexLock< CMutex > lock(mMutex);
  for (uint i = 0; i < count; ++i) {
    textures[i] = AllocOne(requests[i]);
    if (textures[i].get() == nullptr) {
      return false;
    }
  }
  return true;
}

void initialize_render_target_allocator() { sAllocator.emplace(); }

void shutdown_render_target_allocator() { sAllocator.clear(); }

void finalize_frame() {}

rstl::ncrc_ptr< CGraphicsTextureToken > alloc_target_texture_2D(const SAllocRequest& request) {
  if (sAllocator.valid()) {
    rstl::ncrc_ptr< CGraphicsTextureToken > texture;
    if (sAllocator->Alloc(&request, 1, &texture)) {
      return texture;
    }
  }
  return rstl::ncrc_ptr< CGraphicsTextureToken >();
}

CTargetAllocator::~CTargetAllocator() {}

bool alloc_target_texture_2D_batched(const SAllocRequest* requests, uint count,
                                     rstl::ncrc_ptr< CGraphicsTextureToken >* textures) {
  return sAllocator.valid() && sAllocator->Alloc(requests, count, textures);
}

} // namespace NRenderTargets
