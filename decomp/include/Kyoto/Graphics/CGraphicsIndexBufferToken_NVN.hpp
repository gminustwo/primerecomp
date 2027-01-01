#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

namespace NIndexBufferNVN {
// A buffer that has the numbers in it already.
struct SLoadContext {
  SLoadContext();

  rstl::ncrc_ptr< NVNManaged::CBuffer > mBuffer;
  CGraphicsIndexBufferToken::EDataType mDataType;
};
CHECK_SIZEOF(SLoadContext, 0x18);
} // namespace NIndexBufferNVN

class CGraphicsIndexBufferToken_NVN : public CGraphicsIndexBufferToken {
public:
  CGraphicsIndexBufferToken_NVN();
  ~CGraphicsIndexBufferToken_NVN() override;
  void* LockBuffer(CGraphicsDeviceContext& context, CGraphicsIndexBufferToken::ELockType type,
                   const SGraphicsBufferLockRange* range) override;
  void UnlockBuffer(CGraphicsDeviceContext& context,
                    const SGraphicsBufferLockRange* range) override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, const SBuildIndexBufferParams& params);
  bool BuildFromContext(NIndexBufferNVN::SLoadContext& context);

  inline const CGraphicsLockableBuffer_NVN& GetBuffer() const { return mBuffer; }
  inline EDataType GetDataType() const { return mDataType; }
  inline uint GetId() const { return mId; }

private:
  CGraphicsLockableBuffer_NVN mBuffer;
  uint mId; // another one each time it is made
};
CHECK_SIZEOF(CGraphicsIndexBufferToken_NVN, 0x98);
