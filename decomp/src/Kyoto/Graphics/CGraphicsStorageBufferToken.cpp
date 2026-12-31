#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"

SBuildStorageBufferParams::SBuildStorageBufferParams(
    uint itemSize, uint count, rstl::enum_bit_field< EStorageBufferFlag, uint, kSBF_6 > flags)
: mItemSize(itemSize), mCount(count), mFlags(flags), mDataSize(0), x24_(-1) {}

SBuildStorageBufferParams::SBuildStorageBufferParams(
    uint itemSize, uint count, rstl::enum_bit_field< EStorageBufferFlag, uint, kSBF_6 > flags,
    rstl::auto_ptr< uchar >& data, uint dataSize)
: mItemSize(itemSize), mCount(count), mFlags(flags), mDataSize(0), x24_(-1) {
  mData = data;
  mDataSize = dataSize;
}

CGraphicsStorageBufferToken::CGraphicsStorageBufferToken() : mItemSize(0), mCount(0) {}

CGraphicsStorageBufferToken::~CGraphicsStorageBufferToken() {}

bool CGraphicsStorageBufferToken::SetData(const SBuildStorageBufferParams& params) {
  if (params.mItemSize == 0 || params.mCount == 0) {
    return false;
  }
  if (params.mData.get() != nullptr && params.mDataSize == 0) {
    return false;
  }
  static const CStorageBufferFlags sOneOf((1 << kSBF_4) | (1 << kSBF_5));
  const uint kind = params.mFlags.GetBits() & sOneOf.GetBits();
  if ((kind & (kind - 1)) != 0) {
    return false;
  }
  if ((kind & (1 << kSBF_5)) != 0 && params.x24_ == -1) {
    return false;
  }
  mItemSize = params.mItemSize;
  mCount = params.mCount;
  mFlags = params.mFlags;
  return true;
}

CScopedGraphicsStorageBufferLocker::CScopedGraphicsStorageBufferLocker(
    CGraphicsDeviceContext& context, CGraphicsStorageBufferToken& buffer,
    CGraphicsStorageBufferToken::ELockType type)
: mContext(context), mBuffer(buffer), mData(nullptr) {
  mData = mBuffer.LockBuffer(mContext, type);
}

CScopedGraphicsStorageBufferLocker::~CScopedGraphicsStorageBufferLocker() {
  if (mData != nullptr) {
    mBuffer.UnlockBuffer(mContext);
    mData = nullptr;
  }
}
