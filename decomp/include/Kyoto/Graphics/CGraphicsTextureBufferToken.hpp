#pragma once

#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NTextureSelection.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsTextureToken;

// Where a mapped buffer is in memory, and of what texture it is. The fields' names are guesses.
struct STextureBufferMapping {
  STextureBufferMapping();

  uint mWidth;
  uint mHeight;
  ETextureFormat mFormat;
  ETextureType mType;
  void* mData;
  uint mRowPitch;
};
CHECK_SIZEOF(STextureBufferMapping, 0x20);

struct SBuildTextureBufferParams {
  SBuildTextureBufferParams();

  int x0_;
};

// Memory that a texture is copied to, to be read by the processor.
class CGraphicsTextureBufferToken {
public:
  enum EMapType : int;

  CGraphicsTextureBufferToken();
  virtual ~CGraphicsTextureBufferToken();
  virtual void InitForTexture(const CGraphicsTextureToken& texture) = 0;
  virtual bool HasPendingTransfer() const = 0;
  virtual bool Map(CGraphicsDeviceContext& context, EMapType type,
                   STextureBufferMapping& mapping) = 0;
  virtual void Unmap(CGraphicsDeviceContext& context) = 0;
};

// Maps a buffer for as long as it lives.
class CScopedGraphicsTextureBufferMapper {
public:
  CScopedGraphicsTextureBufferMapper(CGraphicsDeviceContext& context,
                                     CGraphicsTextureBufferToken& buffer,
                                     CGraphicsTextureBufferToken::EMapType type);
  ~CScopedGraphicsTextureBufferMapper();

  inline const STextureBufferMapping& GetMapping() const { return mMapping; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsTextureBufferToken& mBuffer;
  STextureBufferMapping mMapping;
};
CHECK_SIZEOF(CScopedGraphicsTextureBufferMapper, 0x30);
