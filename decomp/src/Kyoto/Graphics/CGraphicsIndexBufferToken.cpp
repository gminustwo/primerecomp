#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"

SBuildIndexBufferParams::SBuildIndexBufferParams()
: mDataType(0xff), mSize(0), mType(kBT_Invalid) {}

SBuildIndexBufferParams::SBuildIndexBufferParams(uchar dataType, rstl::auto_ptr< uchar >& data,
                                                 uint size, EBufferType type)
: mDataType(dataType), mData(data), mSize(size), mType(type) {}

CGraphicsIndexBufferToken::CGraphicsIndexBufferToken()
: mDataType(kDT_Invalid), mSize(0), mType(kBT_Invalid) {}

CGraphicsIndexBufferToken::~CGraphicsIndexBufferToken() {}

CScopedGraphicsIndexBufferLocker::CScopedGraphicsIndexBufferLocker(
    CGraphicsDeviceContext& context, CGraphicsIndexBufferToken& buffer,
    CGraphicsIndexBufferToken::ELockType type, const SGraphicsBufferLockRange* range)
: mContext(context), mBuffer(buffer), mData(nullptr) {
  if (range != nullptr) {
    mRange = *range;
  }
  mData = mBuffer.LockBuffer(mContext, type, mRange.valid() ? &*mRange : nullptr);
}

CScopedGraphicsIndexBufferLocker::~CScopedGraphicsIndexBufferLocker() {
  if (mData != nullptr) {
    mBuffer.UnlockBuffer(mContext, mRange.valid() ? &*mRange : nullptr);
    mData = nullptr;
  }
}
