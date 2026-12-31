#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"

CGraphicsStorageBufferToken_NVN::CGraphicsStorageBufferToken_NVN() {}

CGraphicsStorageBufferToken_NVN::~CGraphicsStorageBufferToken_NVN() {}

void* CGraphicsStorageBufferToken_NVN::LockBuffer(CGraphicsDeviceContext& context,
                                                  CGraphicsStorageBufferToken::ELockType type) {
  const SGraphicsBufferLockRange range = mBuffer.GetFullRange();
  switch (type) {
  case kLT_Read:
    return mBuffer.LockBufferForRead(range);
  case kLT_WriteDiscard:
    return mBuffer.LockBufferForWriteDiscard(
        static_cast< CGraphicsDeviceContext_NVN& >(context).Device(), range);
  case kLT_WriteNoOverlap:
    return mBuffer.LockBufferForWriteNoOverlap(range);
  }
  return nullptr;
}

void CGraphicsStorageBufferToken_NVN::UnlockBuffer(CGraphicsDeviceContext&) {
  mBuffer.UnlockBuffer(mBuffer.GetFullRange());
}

bool CGraphicsStorageBufferToken_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                                      const SBuildStorageBufferParams& params) {
  if (!SetData(params)) {
    return false;
  }
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, mFlags.GetBits() & 1);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, mFlags.GetBits() & 2);
  const uint size = mCount * mItemSize;
  const uint memFlags = NVNUtil::get_mem_flags_for_sequential_cpu_access(size);
  const NVNUtil::TAccess access(mFlags.GetBits() & 4 ? 0x404 : 4);
  return mBuffer.AllocBuffer(
      device, size, access,
      SGraphicsAllocCtx(kGMC_2, rstl::string_l("CGraphicsStorageBufferToken_NVN")),
      SGraphicsPoolAttrs(kGMT_0, memFlags), params.mData.get(), params.mDataSize);
}
