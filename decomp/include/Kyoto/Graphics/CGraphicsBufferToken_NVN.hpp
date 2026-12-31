#pragma once

#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"
#include "nvn/nvn.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

class CGraphicsBufferToken_NVN final : public CGraphicsBufferToken {
public:
  CGraphicsBufferToken_NVN();
  ~CGraphicsBufferToken_NVN() override;
  bool LockBuffer(CGraphicsDeviceContext& context, SGraphicsBufferLockDesc& desc) override;
  void UnlockBuffer(CGraphicsDeviceContext& context, SGraphicsBufferLockDesc& desc) override;
  void ResizeBuffer(uint size) override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, SBuildBufferParams& params);
  void UpdateBufferRange();

  inline const CGraphicsLockableBuffer_NVN& GetBuffer() const { return mBuffer; }
  inline const NVNbufferRange& GetRange() const { return mRange; }
  inline uint GetId() const { return mId; }

private:
  CGraphicsLockableBuffer_NVN mBuffer;
  NVNbufferRange mRange;
  uint mId; // another one each time it is made or gets another size
};
CHECK_SIZEOF(CGraphicsBufferToken_NVN, 0xa0);
