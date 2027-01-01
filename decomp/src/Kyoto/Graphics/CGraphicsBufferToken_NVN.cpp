#include "Kyoto/Graphics/CGraphicsBufferToken_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

static uint sNextId;

static bool FillBuffer(CGraphicsDevice_NVN& device, CGraphicsLockableBuffer_NVN& buffer,
                       CBufferViews views, uint size, const uchar* data) {
  if (buffer.HasBuffer()) {
    return buffer.ReplaceBuffer(device, data, size);
  }
  const uint bits = views.GetBits();
  return buffer.AllocBuffer(
      device, size, NVNUtil::TAccess(ushort((bits & 1) | ((bits & 2) << 2))),
      SGraphicsAllocCtx(kGMC_1, rstl::string_l("CGraphicsBufferToken_NVN")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)), data,
      size);
}

CGraphicsBufferToken_NVN::CGraphicsBufferToken_NVN() : mRange(), mId(0) {}

CGraphicsBufferToken_NVN::~CGraphicsBufferToken_NVN() { Destroy(); }

void CGraphicsBufferToken_NVN::Destroy() {
  mBuffer.Destroy();
  mRange = NVNbufferRange();
}

bool CGraphicsBufferToken_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                               SBuildBufferParams& params) {
  Destroy();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, params.mCPUAccess.GetBits() & 1);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, params.mCPUAccess.GetBits() & 2);
  mBuffer.SetFlag(CGraphicsLockableBuffer_NVN::kF_Cached, params.mType == kBT_1);
  SetBase(params.mSize, params.mCPUAccess, params.mViews);
  if (params.mSize != 0 &&
      !FillBuffer(device, mBuffer, params.mViews, params.mSize, params.mData.get())) {
    return false;
  }
  UpdateBufferRange();
  return true;
}

void CGraphicsBufferToken_NVN::UpdateBufferRange() {
  if (mBuffer.HasBuffer()) {
    mRange.mAddress = mBuffer.GetBuffer()->GetAddress();
    mRange.mSize = mBuffer.GetBuffer()->GetSize();
  } else {
    mRange = NVNbufferRange();
  }
}

bool CGraphicsBufferToken_NVN::LockBuffer(CGraphicsDeviceContext& context,
                                          SGraphicsBufferLockDesc& desc) {
  desc.mData = nullptr;
  switch (desc.mType) {
  case kBLT_Read:
    desc.mData = mBuffer.LockBufferForRead(desc.mRange);
    break;
  case kBLT_ReadNoFlush:
    desc.mData = mBuffer.LockBufferForReadNoFlush(desc.mRange);
    break;
  case kBLT_WriteDiscard:
    desc.mData = mBuffer.LockBufferForWriteDiscard(
        static_cast< CGraphicsDeviceContext_NVN& >(context).Device(), desc.mRange);
    if (desc.mData != nullptr) {
      UpdateBufferRange();
    }
    break;
  case kBLT_WriteNoOverlap:
    desc.mData = mBuffer.LockBufferForWriteNoOverlap(desc.mRange);
    break;
  }
  return desc.mData != nullptr;
}

void CGraphicsBufferToken_NVN::UnlockBuffer(CGraphicsDeviceContext&,
                                            SGraphicsBufferLockDesc& desc) {
  mBuffer.UnlockBuffer(desc.mRange);
  desc.mData = nullptr;
}

void CGraphicsBufferToken_NVN::ResizeBuffer(uint size) {
  CGraphicsDevice_NVN& device = *CGraphicsServerDevice::NVN_Device();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  if (size == 0) {
    mBuffer.Destroy();
  } else {
    mBuffer.SetupCache(true, size);
    if (!FillBuffer(device, mBuffer, mViews, size, nullptr)) {
      return;
    }
    SetBase(size, mCPUAccess, mViews);
  }
  UpdateBufferRange();
}
