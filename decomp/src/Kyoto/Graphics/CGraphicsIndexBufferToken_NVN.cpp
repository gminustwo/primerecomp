#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"

static uint sNextId;

NIndexBufferNVN::SLoadContext::SLoadContext()
: mDataType(CGraphicsIndexBufferToken::kDT_Invalid) {}

CGraphicsIndexBufferToken_NVN::CGraphicsIndexBufferToken_NVN() : mId(0) {}

CGraphicsIndexBufferToken_NVN::~CGraphicsIndexBufferToken_NVN() { Destroy(); }

void CGraphicsIndexBufferToken_NVN::Destroy() { mBuffer.Destroy(); }

bool CGraphicsIndexBufferToken_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                                    const SBuildIndexBufferParams& params) {
  Destroy();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, true);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, true);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Cached, params.mType == kBT_1);
  if (!mBuffer.AllocBuffer(
          device, params.mSize, NVNUtil::TAccess(8),
          SGraphicsAllocCtx(kGMC_0, rstl::string_l("CGraphicsIndexBufferToken_NVN")),
          SGraphicsPoolAttrs(kGMT_0,
                             NVNUtil::get_mem_flags_for_sequential_cpu_access(params.mSize)),
          params.mData.get(), params.mSize)) {
    return false;
  }
  mDataType = EDataType(params.mDataType);
  mSize = params.mSize;
  mType = params.mType;
  return true;
}

bool CGraphicsIndexBufferToken_NVN::BuildFromContext(NIndexBufferNVN::SLoadContext& context) {
  Destroy();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, false);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, false);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Cached, false);
  if (!mBuffer.AssignBuffer(context.mBuffer, NVNUtil::TAccess(8))) {
    return false;
  }
  mDataType = context.mDataType;
  mSize = uint(context.mBuffer->GetSize());
  mType = kBT_0;
  return true;
}

void* CGraphicsIndexBufferToken_NVN::LockBuffer(CGraphicsDeviceContext& context, CGraphicsIndexBufferToken::ELockType type,
                                                const SGraphicsBufferLockRange* range) {
  const SGraphicsBufferLockRange locked = range != nullptr ? *range : mBuffer.GetFullRange();
  switch (type) {
  case kLT_Read:
    return mBuffer.LockBufferForRead(locked);
  case kLT_WriteDiscard:
    return mBuffer.LockBufferForWriteDiscard(
        static_cast< CGraphicsDeviceContext_NVN& >(context).Device(), locked);
  case kLT_WriteNoOverlap:
    return mBuffer.LockBufferForWriteNoOverlap(locked);
  }
  return nullptr;
}

void CGraphicsIndexBufferToken_NVN::UnlockBuffer(CGraphicsDeviceContext&,
                                                 const SGraphicsBufferLockRange* range) {
  mBuffer.UnlockBuffer(range != nullptr ? *range : mBuffer.GetFullRange());
}
