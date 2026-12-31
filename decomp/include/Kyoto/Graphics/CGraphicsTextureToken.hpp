#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/NMultiSample.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox3i;
class CGraphicsDevice;
class CGraphicsDeviceContext;
class CVector2i;
class CVector3i;
class CGraphicsTextureToken;
namespace rstl {
template < typename T >
class memory_array;
}

enum ETextureType : int {
  kTT_1D,
  kTT_2D,
  kTT_3D,
  kTT_Cube,
  kTT_1DArray,
  kTT_2DArray,
  kTT_2DMultiSample,
  kTT_2DMultiSampleArray,
  kTT_CubeArray
};
enum ETextureFormat : int;

// The structures' names and those of the functions are the game's, the fields' names guesses.
struct SCopyOffset {
  SCopyOffset();
  SCopyOffset(uint x, uint y, uint z);

  uint mX;
  uint mY;
  uint mZ;
};
struct SCopyRegion {
  SCopyRegion();
  SCopyRegion(const SCopyOffset& offset, uint width, uint height, uint depth);

  SCopyOffset mOffset;
  uint mWidth;
  uint mHeight;
  uint mDepth;
};
CHECK_SIZEOF(SCopyRegion, 0x18);

// The pixels of one size.
struct STextureMip {
  STextureMip();
  STextureMip(const rstl::auto_ptr< uchar >& data, ulong size);

  rstl::auto_ptr< uchar > mData;
  ulong mSize;
};
CHECK_SIZEOF(STextureMip, 0x18);

struct SSparseTextureTileLayout {
  SSparseTextureTileLayout();
  SSparseTextureTileLayout(int width, int height, int depth);
  explicit SSparseTextureTileLayout(const CVector3i& size);

  int mWidth;
  int mHeight;
  int mDepth;
};
bool operator==(const SSparseTextureTileLayout& a, const SSparseTextureTileLayout& b);
bool operator!=(const SSparseTextureTileLayout& a, const SSparseTextureTileLayout& b);

struct SVirtualTextureMappingRequest {
  SVirtualTextureMappingRequest();
  SVirtualTextureMappingRequest(const CGraphicsTextureToken* texture, ulong x8, uint x10, uint x14,
                                uint x18, ulong x20);

  const CGraphicsTextureToken* mTexture;
  ulong x8_;
  uint x10_;
  uint x14_;
  uint x18_;
  ulong x20_;
};
CHECK_SIZEOF(SVirtualTextureMappingRequest, 0x28);

// How to make a texture.
struct SBuildTextureParams {
  SBuildTextureParams(ETextureType type, ETextureFormat format, EMultiSample multiSample, uint width,
                      uint height, uint depth, uchar mipCount, uint x30, uint x34,
                      const SBuildTextureSamplerParams& sampler);

  static SBuildTextureParams BuildForRenderTarget(ETextureType type, ETextureFormat format,
                                                  ETextureFilter filter, ETextureWrap wrap,
                                                  uint width, uint height, uint depth);
  static uint CalculateMipCount(const SBuildTextureParams& params);

  ETextureType mType;
  ETextureFormat mFormat;
  EMultiSample mMultiSample;
  rstl::vector< STextureMip > mMips;
  uint mWidth;
  uint mHeight;
  uint mDepth;
  uchar mMipCount; // 0: as many as there is data for; 0xff: one
  uint x30_;
  uint x34_;
  SBuildTextureSamplerParams mSampler;
};
CHECK_SIZEOF(SBuildTextureParams, 0x68);

// Where a mapped texture is in memory.
struct STextureMapping {
  STextureMapping();
  STextureMapping(void* data, uint rowPitch, uint slicePitch);

  void* mData;
  uint mRowPitch;
  uint mSlicePitch;
};
CHECK_SIZEOF(STextureMapping, 0x10);

struct STextureViewDepthRange {
  STextureViewDepthRange();
  STextureViewDepthRange(uint first, uint count);

  uint mFirst;
  uint mCount;
};
struct STextureViewMipLevelRange {
  STextureViewMipLevelRange();
  STextureViewMipLevelRange(uchar first, uchar count);

  uchar mFirst;
  uchar mCount;
};

// A texture the graphics card has.
class CGraphicsTextureToken {
public:
  enum EMapType : int;

  CGraphicsTextureToken();
  virtual ~CGraphicsTextureToken();
  virtual bool Map(CGraphicsDeviceContext& context, EMapType type, STextureMapping& mapping) = 0;
  virtual void Unmap(CGraphicsDeviceContext& context) = 0;
  virtual void UpdateFromMemory(CGraphicsDeviceContext& context, const uchar* data, uint x1, uint x2,
                                uint x3, uint x4, const CAABox3i& box) = 0;
  virtual const rstl::rc_ptr< CGraphicsTextureSampler >& GetDefaultSampler() const = 0;
  virtual const SSparseTextureTileLayout* GetSparseTileLayout() const = 0;
  virtual bool MapVirtualTiles(CGraphicsDeviceContext& context,
                               rstl::memory_array< const SVirtualTextureMappingRequest > tiles) = 0;
  virtual bool RebuildFromExistingAllocation(CGraphicsDevice& device,
                                             CGraphicsDeviceContext& context,
                                             const CGraphicsTextureToken& other,
                                             const SBuildTextureParams& params) = 0;
  virtual bool SaveZCullInformation(CGraphicsDeviceContext& context);
  virtual bool RestoreZCullInformation(CGraphicsDeviceContext& context);

  void SetData(ETextureType type, ETextureFormat format, EMultiSample multiSample, uint width,
               uint height, const STextureViewDepthRange& depth,
               const STextureViewMipLevelRange& mipLevels, const STextureViewDepthRange& fullDepth,
               const STextureViewMipLevelRange& fullMipLevels, uint x34);
  uint GetFullTextureWidth() const;
  uint GetFullTextureHeight() const;
  CVector2i GetDimensions2D() const;
  CVector3i GetDimensions3D() const;

  inline ETextureType GetType() const { return mType; }
  inline ETextureFormat GetFormat() const { return mFormat; }
  inline EMultiSample GetMultiSample() const { return mMultiSample; }
  inline uint GetWidth() const { return mWidth; }
  inline uint GetHeight() const { return mHeight; }
  inline const STextureViewDepthRange& GetDepthRange() const { return mDepth; }
  inline const STextureViewMipLevelRange& GetMipLevelRange() const { return mMipLevels; }

protected:
  ETextureType mType;
  ETextureFormat mFormat;
  EMultiSample mMultiSample;
  uint mWidth;
  uint mHeight;
  STextureViewDepthRange mDepth;
  STextureViewMipLevelRange mMipLevels;
  STextureViewDepthRange mFullDepth;
  STextureViewMipLevelRange mFullMipLevels;
  uint x34_;
};
CHECK_SIZEOF(CGraphicsTextureToken, 0x38);

// Maps a texture for as long as it lives.
class CScopedGraphicsTextureMapper {
public:
  CScopedGraphicsTextureMapper(CGraphicsDeviceContext& context, CGraphicsTextureToken& texture,
                               CGraphicsTextureToken::EMapType type);
  ~CScopedGraphicsTextureMapper();

  inline const STextureMapping& GetMapping() const { return mMapping; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsTextureToken& mTexture;
  STextureMapping mMapping;
};
CHECK_SIZEOF(CScopedGraphicsTextureMapper, 0x20);
