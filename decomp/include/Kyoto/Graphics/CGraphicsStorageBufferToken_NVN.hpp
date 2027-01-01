#pragma once

#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

class CGraphicsStorageBufferToken_NVN : public CGraphicsStorageBufferToken {
public:
  CGraphicsStorageBufferToken_NVN();
  ~CGraphicsStorageBufferToken_NVN() override;
  void* LockBuffer(CGraphicsDeviceContext& context, CGraphicsStorageBufferToken::ELockType type) override;
  void UnlockBuffer(CGraphicsDeviceContext& context) override;

  bool BuildFromParams(CGraphicsDevice_NVN& device, const SBuildStorageBufferParams& params);

  inline const CGraphicsLockableBuffer_NVN& GetBuffer() const { return mBuffer; }

private:
  CGraphicsLockableBuffer_NVN mBuffer;
};
CHECK_SIZEOF(CGraphicsStorageBufferToken_NVN, 0x90);
