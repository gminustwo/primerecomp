#include "Kyoto/Animation/CEvalMemBuilder.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CEvalData.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NEval {

CEvalMemBuilder::CEvalMemBuilder() : x30_(1) {}

CEvalMemBuilder::~CEvalMemBuilder() {}

int CEvalMemBuilder::GetIdx() const { return int(mData.size()) >> 2; }

template < typename T >
inline void CEvalMemBuilder::AddBytes(const T& value, ESize size) {
  mData.reserve_back(sizeof(T));
  const uchar* const bytes = reinterpret_cast< const uchar* >(&value);
  for (size_t i = 0; i < sizeof(T); ++i) {
    mData.push_back(bytes[i]);
  }
  if (uint(mSizes.size() + 1) > uint(mSizes.capacity())) {
    mSizes.reserve(mSizes.capacity() + 32);
  }
  mSizes.push_back(uchar(size));
}

int CEvalMemBuilder::Add(float value) {
  const int idx = GetIdx();
  AddBytes(value, kS_4);
  return idx;
}

int CEvalMemBuilder::Add(double value) {
  const int idx = GetIdx();
  AddBytes(value, kS_8);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalId& value) {
  const int idx = GetIdx();
  AddBytes(value, kS_4);
  return idx;
}

int CEvalMemBuilder::Add(int value) {
  const int idx = GetIdx();
  AddBytes(value, kS_4);
  return idx;
}

int CEvalMemBuilder::Add(const CVector3f& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value[0]);
  Add(value[1]);
  Add(value[2]);
  return idx;
}

int CEvalMemBuilder::Add(const CQuaternion& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.GetScalar());
  Add(value.AxisX());
  Add(value.AxisY());
  Add(value.AxisZ());
  return idx;
}

int CEvalMemBuilder::Add(const CEvalSpherePrimData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mNode);
  Add(value.mRadius);
  Add(value.mCenter);
  Add(value.mScale);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalAABoxPrimData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mNode);
  Add(value.mCenter);
  Add(value.mMin);
  Add(value.mMax);
  Add(value.mScale);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalOBBoxTransformData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mNode);
  Add(value.mTranslation);
  Add(value.mRotation);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalOBBoxData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mTransform);
  Add(value.mExtents);
  Add(value.mScale);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalCapsuleTransformData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mNode);
  Add(value.mTranslation);
  Add(value.mRotation);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalCapsulePrimData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mTransform);
  Add(value.mStart);
  Add(value.mEnd);
  Add(value.mRadius);
  Add(value.mScale);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalCylinderTransformData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mNode);
  Add(value.mTranslation);
  Add(value.mRotation);
  return idx;
}

int CEvalMemBuilder::Add(const CEvalCylinderPrimData& value) {
  const int idx = GetIdx();
  mData.reserve_back(sizeof(value));
  Add(value.mTransform);
  Add(value.mStart);
  Add(value.mEnd);
  Add(value.mRadius);
  Add(value.mScale);
  return idx;
}

int CEvalMemBuilder::AddHandle(CEvalDataHandle* handle) {
  mHandles.reserve_back(1);
  mHandles.push_back(handle);
  return int(mHandles.size()) - 1;
}

void CEvalMemBuilder::ReserveBack(int count) {
  mData.reserve_back(count * sizeof(uint));
  mSizes.reserve_back(count);
}

int CEvalMemBuilder::SerializeMapSize(int count) {
  int bytes = 1;
  for (int left = count; left >= 0xff; left -= 0xff) {
    ++bytes;
  }
  return bytes + ((count + 3) >> 2);
}

void CEvalMemBuilder::GenSerializeMap(uchar* to, int size) const {
  uchar* out = to + size;
  int left = int(mSizes.size());
  for (; left >= 0xff; left -= 0xff) {
    *--out = 0xff;
  }
  *--out = uchar(left);
  --out;
  for (uint i = 0; int(i) < int(mSizes.size()); ++i) {
    uchar& four = *(out - (i >> 2));
    const uint shift = (i & 3) * 2;
    four = uchar((four & ~(3 << shift)) | ((mSizes[i] & 3) << shift));
  }
}

CEvalDataContext* CEvalMemBuilder::Build() const {
  CEvalDataContext* const context = NEW CEvalDataContext;
  const int size = GetCompleteDataSize();
  context->mWords = static_cast< uint* >(
      CMemory::Alloc((size >> 2) * sizeof(uint), IAllocator::kHI_None, IAllocator::kSC_Default, 8,
                     "NA", "uint32"));
  CompleteData(reinterpret_cast< uchar* >(context->mWords), size);
  context->mWordCount = size >> 2;
  context->mHandleCount = int(mHandles.size());
  context->mHandles = static_cast< CEvalDataHandle** >(
      CMemory::Alloc(mHandles.size() * sizeof(CEvalDataHandle*), IAllocator::kHI_None,
                     IAllocator::kSC_Default, 8, "NA", "CEvalDataHandle *"));
  for (int i = 0; i < int(mHandles.size()); ++i) {
    context->mHandles[i] = mHandles[i];
  }
  return context;
}

int CEvalMemBuilder::GetCompleteDataSize() const {
  return (int(mData.size()) + SerializeMapSize(int(mSizes.size())) + 3) & ~3;
}

void CEvalMemBuilder::CompleteData(uchar* to, int size) const {
  CBasics::FastMemCopy(to, mData.data(), mData.size());
  GenSerializeMap(to, size);
}

// How many parts there are; the pointer goes from the end to the first byte of the map.
static inline int ReadPartCount(const uchar*& map) {
  int count = 0;
  while (*map == 0xff) {
    count += 0xff;
    --map;
  }
  return count + *map--;
}

template < typename T >
static inline void PutSwapped(COutputStream& out, T swapped) {
  out.Put(&swapped, sizeof(swapped));
}

static inline void SwapBytes(uchar& a, uchar& b) {
  const uchar kept = a;
  a = b;
  b = kept;
}

void CEvalMemBuilder::SerializeInData(CInputStream& in, uchar* to, int size) {
  in.Get(to, size, CInputStream::kRA_Advance);
  const uchar* map = to + size - 1;
  const int count = ReadPartCount(map);
  for (uint i = 0; int(i) != count; ++i) {
    switch ((*(map - (i >> 2)) >> ((i & 3) * 2)) & 3) {
    case kS_8:
      SwapBytes(to[0], to[7]);
      SwapBytes(to[1], to[6]);
      SwapBytes(to[2], to[5]);
      SwapBytes(to[3], to[4]);
      to += 8;
      break;
    case kS_4:
      SwapBytes(to[0], to[3]);
      SwapBytes(to[1], to[2]);
      to += 4;
      break;
    case kS_2:
      SwapBytes(to[0], to[1]);
      to += 2;
      break;
    case kS_1:
      ++to;
      break;
    }
  }
}

void CEvalMemBuilder::SerializeOutData(COutputStream& out, const uchar* data, int size) {
  const uchar* map = data + size - 1;
  const uchar* from = data;
  const int count = ReadPartCount(map);
  for (uint i = 0; int(i) != count; ++i) {
    switch ((*(map - (i >> 2)) >> ((i & 3) * 2)) & 3) {
    case kS_8:
      PutSwapped(out, __builtin_bswap64(*reinterpret_cast< const ulong* >(from)));
      from += 8;
      break;
    case kS_4:
      PutSwapped(out, __builtin_bswap32(*reinterpret_cast< const uint* >(from)));
      from += 4;
      break;
    case kS_2:
      PutSwapped(out, __builtin_bswap16(*reinterpret_cast< const ushort* >(from)));
      from += 2;
      break;
    case kS_1:
      out.WriteUint8(*from);
      ++from;
      break;
    }
  }
  out.Put(from, int(data - from) + size);
}

int CEvalTimeContext::PutTo(CEvalMemBuilder& to) const {
  const int idx = to.GetIdx();
  to.Add(mTime);
  to.Add(mRate);
  to.Add(mDuration);
  to.Add(mDurationInv);
  to.Add(mPhaseTime);
  to.Add(mLoops);
  return idx;
}

int CEvalSampleReal::PutTo(CEvalMemBuilder& to) const {
  const int idx = to.GetIdx();
  to.Add(mOut);
  to.Add(mTime);
  to.Add(x8_);
  to.Add(mHandle);
  return idx;
}

int CEvalAnimUv::PutTo(CEvalMemBuilder& to) const {
  const int idx = to.GetIdx();
  to.Add(mOffsetU);
  to.Add(mOffsetV);
  to.Add(mScaleU);
  to.Add(mScaleV);
  to.Add(mRotation);
  return idx;
}

} // namespace NEval
