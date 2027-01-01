#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"

SBuildBufferParams::SBuildBufferParams(EBufferType type, CBufferCPUAccess cpuAccess,
                                       CBufferViews views, const rstl::auto_ptr< uchar >& data,
                                       uint size)
: mType(type), mCPUAccess(cpuAccess), mViews(views), mData(data), mSize(size) {}

SGraphicsBufferLockDesc::SGraphicsBufferLockDesc(EBufferLockType type,
                                                 const SGraphicsBufferLockRange& range)
: mType(type), mRange(range), mData(nullptr), x18_(nullptr) {}

CGraphicsBufferToken::CGraphicsBufferToken() : mSize(0) {}

CGraphicsBufferToken::~CGraphicsBufferToken() {}

void CGraphicsBufferToken::SetBase(uint size, CBufferCPUAccess cpuAccess, CBufferViews views) {
  mSize = size;
  mCPUAccess = cpuAccess;
  mViews = views;
}

CScopedGraphicsBufferLocker::CScopedGraphicsBufferLocker(CGraphicsDeviceContext& context,
                                                         CGraphicsBufferToken& buffer,
                                                         EBufferLockType type,
                                                         const SGraphicsBufferLockRange& range)
: mContext(context), mBuffer(buffer), mDesc(type, range) {
  mBuffer.LockBuffer(mContext, mDesc);
}

CScopedGraphicsBufferLocker::~CScopedGraphicsBufferLocker() {
  if (mDesc.mData != nullptr) {
    mBuffer.UnlockBuffer(mContext, mDesc);
  }
}
