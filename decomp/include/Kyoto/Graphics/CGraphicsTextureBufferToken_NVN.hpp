#pragma once

#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;
class CGraphicsTextureToken_NVN;

class CGraphicsTextureBufferToken_NVN final : public CGraphicsTextureBufferToken {
public:
  CGraphicsTextureBufferToken_NVN();
  ~CGraphicsTextureBufferToken_NVN() override;
  void InitForTexture(const CGraphicsTextureToken& texture) override;
  bool HasPendingTransfer() const override;
  bool Map(CGraphicsDeviceContext& context, CGraphicsTextureBufferToken::EMapType type,
           STextureBufferMapping& mapping) override;
  void Unmap(CGraphicsDeviceContext& context) override;

  void Destroy();
  bool BuildFromParams();
  bool CopyTextureToBuffer(CGraphicsDevice_NVN& device,
                           const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
                           const CGraphicsTextureToken_NVN& texture);
  // One layer, in one of its sizes.
  bool CopyTextureToBuffer(CGraphicsDevice_NVN& device,
                           const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
                           const CGraphicsTextureToken_NVN& texture, uint level, uint layer);

private:
  bool InitCopyBuffer(CGraphicsDevice_NVN& device, ulong size, ulong align);
  void Copy(const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands,
            const CGraphicsTextureToken_NVN& texture, uint layer, uint width, uint height,
            ETextureFormat format, ETextureType type, uint rowPitch);

  rstl::single_ptr< NVNManaged::CBuffer > mBuffer;
  int mMapType; // EMapType, -1 when it isn't mapped
  STextureBufferMapping mMapping;
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands; // those of the last copy
  rstl::optional_object< TCommandBufferId > mCommandsId;
};
CHECK_SIZEOF(CGraphicsTextureBufferToken_NVN, 0x58);
