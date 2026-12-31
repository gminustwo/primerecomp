#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"

static uint sNextId;

NVertexBufferNVN::SLoadContext::SLoadContext() : mVertexCount(0), mCpuAccess(0) {}

CGraphicsVertexBufferToken_NVN::CGraphicsVertexBufferToken_NVN() : mId(0) {}

CGraphicsVertexBufferToken_NVN::~CGraphicsVertexBufferToken_NVN() { Destroy(); }

void CGraphicsVertexBufferToken_NVN::Destroy() {
  mBuffers.clear();
  mBinding.Clear();
}

bool CGraphicsVertexBufferToken_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                                     CShaderInputMap_NVN& inputMap,
                                                     SBuildVertexBufferParams& params) {
  Destroy();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  uint last = 0;
  for (const SVertexDataBuffer& buffer : params.mBuffers) {
    if (buffer.x0_ >= last) {
      last = buffer.x0_;
    }
  }
  if (last >= uint(mBuffers.size())) {
    mBuffers.resize(last + 1, CGraphicsLockableBuffer_NVN());
    mBinding.mRanges.resize(last + 1, NVNbufferRange());
  }
  for (SVertexDataBuffer& buffer : params.mBuffers) {
    CGraphicsLockableBuffer_NVN& ours = mBuffers[buffer.x0_];
    ours.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, params.x24_ & 1);
    ours.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, params.x24_ & 2);
    if (!ReplaceBufferInternal(device, buffer)) {
      return false;
    }
  }
  x18_ = params.mVertexCount;
  x1c_ = params.x24_;
  AccumulateComponents(params.mComponents);
  mBinding.mInputMapId = inputMap.MapIdForComponents(mComponents.data(), mComponents.size());
  return true;
}

bool CGraphicsVertexBufferToken_NVN::ReplaceBufferInternal(CGraphicsDevice_NVN& device,
                                                           SVertexDataBuffer& buffer) {
  if (buffer.x0_ >= uint(mBuffers.size())) {
    return false;
  }
  CGraphicsLockableBuffer_NVN& ours = mBuffers[buffer.x0_];
  NVNbufferRange& range = mBinding.mRanges[buffer.x0_];
  if (buffer.mSize == 0) {
    ours.Destroy();
  } else {
    SetupBufferCache(buffer);
    const bool done =
        ours.HasBuffer()
            ? ours.ReplaceBuffer(device, buffer.mData.get(), buffer.mSize)
            : ours.AllocBuffer(
                  device, buffer.mSize, NVNUtil::TAccess(1),
                  SGraphicsAllocCtx(kGMC_1, rstl::string_l("CGraphicsVertexBufferToken_NVN")),
                  SGraphicsPoolAttrs(
                      kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(buffer.mSize)),
                  buffer.mData.get(), buffer.mSize);
    if (!done) {
      return false;
    }
  }
  UpdateBufferRange(range, ours);
  return true;
}

bool CGraphicsVertexBufferToken_NVN::BuildFromContext(CShaderInputMap_NVN& inputMap,
                                                      NVertexBufferNVN::SLoadContext& context) {
  Destroy();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  mBuffers.resize(context.mBuffers.size(), CGraphicsLockableBuffer_NVN());
  mBinding.mRanges.resize(context.mBuffers.size(), NVNbufferRange());
  for (uint i = 0; i < uint(context.mBuffers.size()); ++i) {
    CGraphicsLockableBuffer_NVN& ours = mBuffers[i];
    ours.SetFlag(CGraphicsLockableBuffer_NVN::kF_Cached, false);
    ours.SetFlag(CGraphicsLockableBuffer_NVN::kF_Readable, context.mCpuAccess & 1);
    ours.SetFlag(CGraphicsLockableBuffer_NVN::kF_Writable, context.mCpuAccess & 2);
    if (!ours.AssignBuffer(context.mBuffers[i], NVNUtil::TAccess(1))) {
      return false;
    }
    UpdateBufferRange(mBinding.mRanges[i], ours);
  }
  x18_ = context.mVertexCount;
  x1c_ = context.mCpuAccess;
  AccumulateComponents(context.mComponents);
  mBinding.mInputMapId = inputMap.MapIdForComponents(mComponents.data(), mComponents.size());
  return true;
}

void CGraphicsVertexBufferToken_NVN::UpdateBufferRange(NVNbufferRange& range,
                                                       const CGraphicsLockableBuffer_NVN& buffer) {
  range.mAddress = buffer.GetAddress();
  range.mSize = buffer.GetSize();
}

uint CGraphicsVertexBufferToken_NVN::GetBufferCount() const { return mBuffers.size(); }

uint CGraphicsVertexBufferToken_NVN::GetBufferSize(uint buffer) const {
  return uint(mBuffers[buffer].GetSize());
}

void* CGraphicsVertexBufferToken_NVN::LockBuffer(CGraphicsDeviceContext& context, uint buffer,
                                                 CGraphicsVertexBufferToken::ELockType type,
                                                 const SGraphicsBufferLockRange* range) {
  if (buffer >= uint(mBuffers.size())) {
    return nullptr;
  }
  CGraphicsLockableBuffer_NVN& ours = mBuffers[buffer];
  const SGraphicsBufferLockRange locked = range != nullptr ? *range : ours.GetFullRange();
  void* data = nullptr;
  switch (type) {
  case kLT_Read:
    return ours.LockBufferForRead(locked);
  case kLT_ReadNoFlush:
    return ours.LockBufferForReadNoFlush(locked);
  case kLT_WriteDiscard:
    data = ours.LockBufferForWriteDiscard(
        static_cast< CGraphicsDeviceContext_NVN& >(context).Device(), locked);
    break;
  case kLT_WriteNoOverlap:
    data = ours.LockBufferForWriteNoOverlap(locked);
    break;
  }
  if (data != nullptr) {
    UpdateBufferRange(mBinding.mRanges[buffer], ours);
  }
  return data;
}

void CGraphicsVertexBufferToken_NVN::UnlockBuffer(CGraphicsDeviceContext&, uint buffer,
                                                  const SGraphicsBufferLockRange* range) {
  if (buffer < uint(mBuffers.size())) {
    CGraphicsLockableBuffer_NVN& ours = mBuffers[buffer];
    ours.UnlockBuffer(range != nullptr ? *range : ours.GetFullRange());
  }
}

void CGraphicsVertexBufferToken_NVN::ReplaceBuffer(SVertexDataBuffer& buffer) {
  CGraphicsDevice_NVN& device = *CGraphicsServerDevice::NVN_Device();
  mId = __atomic_fetch_add(&sNextId, 1, __ATOMIC_SEQ_CST);
  ReplaceBufferInternal(device, buffer);
  if (buffer.x0_ == 0) {
    x18_ = buffer.mSize / GetStrideForBuffer(mComponents, 0);
  }
}

bool CGraphicsVertexBufferToken_NVN::ExtractPositionData(
    CGraphicsDeviceContext&, rstl::memory_array< CVector3f >&) const {
  return false;
}

CGraphicsVertexBufferToken_NVN::SBindingInfo::SBindingInfo() : mInputMapId(kVIM_None) {}

void CGraphicsVertexBufferToken_NVN::SetupBufferCache(const SVertexDataBuffer& buffer) {
  mBuffers[buffer.x0_].SetupCache(buffer.mType == kBT_1, buffer.mSize);
}

TVertexInputMappingID CGraphicsVertexBufferToken_NVN::GetInputMapId() const {
  return mBinding.mInputMapId;
}
