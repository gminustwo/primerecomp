#pragma once

#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDevice_NVN;
class CShaderInputMap_NVN;

namespace NVertexBufferNVN {
// Buffers that have the vertices in them already.
struct SLoadContext {
  SLoadContext();

  TVertexDataComponents mComponents;
  rstl::reserved_vector< rstl::ncrc_ptr< NVNManaged::CBuffer >, 4 > mBuffers;
  uint mVertexCount;
  uint mCpuAccess; // CGraphicsLockableBuffer_NVN::EFlags
};
CHECK_SIZEOF(SLoadContext, 0x60);
} // namespace NVertexBufferNVN

class CGraphicsVertexBufferToken_NVN final : public CGraphicsVertexBufferToken {
public:
  // What is needed to draw with it.
  struct SBindingInfo {
    SBindingInfo();

    inline void Clear() {
      mInputMapId = kVIM_None;
      mRanges.clear();
    }

    TVertexInputMappingID mInputMapId;
    rstl::reserved_vector< NVNbufferRange, 4 > mRanges; // by buffer
  };
  CHECK_SIZEOF(SBindingInfo, 0x50);

  CGraphicsVertexBufferToken_NVN();
  ~CGraphicsVertexBufferToken_NVN() override;
  uint GetBufferCount() const override;
  uint GetBufferSize(uint buffer) const override;
  void* LockBuffer(CGraphicsDeviceContext& context, uint buffer, CGraphicsVertexBufferToken::ELockType type,
                   const SGraphicsBufferLockRange* range) override;
  void UnlockBuffer(CGraphicsDeviceContext& context, uint buffer,
                    const SGraphicsBufferLockRange* range) override;
  void ReplaceBuffer(SVertexDataBuffer& buffer) override;
  bool ExtractPositionData(CGraphicsDeviceContext& context,
                           rstl::memory_array< CVector3f >& positions) const override;
  TVertexInputMappingID GetInputMapId() const override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, CShaderInputMap_NVN& inputMap,
                       SBuildVertexBufferParams& params);
  bool BuildFromContext(CShaderInputMap_NVN& inputMap, NVertexBufferNVN::SLoadContext& context);

  inline const SBindingInfo& GetBindingInfo() const { return mBinding; }
  inline uint GetId() const { return mId; }

private:
  bool ReplaceBufferInternal(CGraphicsDevice_NVN& device, SVertexDataBuffer& buffer);
  void UpdateBufferRange(NVNbufferRange& range, const CGraphicsLockableBuffer_NVN& buffer);
  void SetupBufferCache(const SVertexDataBuffer& buffer);

  rstl::reserved_vector< CGraphicsLockableBuffer_NVN, 4 > mBuffers;
  SBindingInfo mBinding;
  uint mId; // another one each time it is made or gets another buffer
};
CHECK_SIZEOF(CGraphicsVertexBufferToken_NVN, 0x268);
