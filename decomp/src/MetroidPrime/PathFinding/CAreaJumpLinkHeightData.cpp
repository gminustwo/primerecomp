#include "MetroidPrime/PathFinding/CAreaJumpLinkHeightData.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include <float.h>

SJumpHeightInfo::SJumpHeightInfo(CInputStream& in) : mUp(in.ReadReal32()), mDown(in.ReadReal32()) {}

inline void SJumpHeightInfo::PutTo(COutputStream& out) const {
  out.WriteReal32(mUp);
  out.WriteReal32(mDown);
}

CAreaJumpLinkHeightData::CAreaJumpLinkHeightData(uint numRegions)
: mNumRegions(numRegions), mIndices(int(numRegions * numRegions), 1), mIsSmall(false) {
  mHeights.reserve(0x10000);
  mHeights.push_back(SJumpHeightInfo(0.f, 0.f));
  mHeights.push_back(SJumpHeightInfo(FLT_MAX, FLT_MAX));
}

CAreaJumpLinkHeightData::CAreaJumpLinkHeightData(CInputStream& in) : mNumRegions(0), mIsSmall(false) {
  in.ReadUint32(); // JLHD
  mNumRegions = in.ReadUint32();
  mHeights.push_back(in, std::integral_constant< bool, false >());
  mIsSmall = in.ReadBool();
  if (mIsSmall) {
    mSmallIndices.push_back(in, std::integral_constant< bool, true >());
  } else {
    mIndices.push_back(in, std::integral_constant< bool, false >());
  }
}

void CAreaJumpLinkHeightData::PutTo(COutputStream& out) {
  out.WriteUint32('JLHD');
  out.WriteUint32(mNumRegions);
  mHeights.PutTo(out);
  mIsSmall = mHeights.size() < 0x100;
  out.WriteBool(mIsSmall);
  if (mIsSmall) {
    mSmallIndices.reserve(mIndices.size());
    for (int i = 0; i < mIndices.size(); ++i) {
      mSmallIndices.push_back(uchar(mIndices[i]));
    }
    mSmallIndices.PutTo(out);
  } else {
    mIndices.PutTo(out);
  }
}

bool CAreaJumpLinkHeightData::AddJumpLinkHeightData(uint from, uint to, SJumpHeightInfo info) {
  const uint path = mNumRegions * from + to;
  if (info.mUp == 0.f && info.mDown == 0.f) {
    mIndices[path] = 0;
    return true;
  }
  if (info.mUp == FLT_MAX && info.mDown == FLT_MAX) {
    mIndices[path] = 1;
    return true;
  }
  if (info.mUp == FLT_MAX || info.mDown == FLT_MAX) {
    return false;
  }
  int index = 0;
  for (; index < mHeights.size(); ++index) {
    if (__builtin_fabsf(mHeights[index].mUp - info.mUp) < 0.00001f &&
        __builtin_fabsf(mHeights[index].mDown - info.mDown) < 0.00001f) {
      break;
    }
  }
  if (index == mHeights.size()) {
    if (index == 0xffff) {
      return false;
    }
    mHeights.push_back(info);
  }
  mIndices[path] = ushort(index);
  return true;
}

const SJumpHeightInfo& CAreaJumpLinkHeightData::GetHeightForPath(uint from, uint to) const {
  const uint path = mNumRegions * from + to;
  return mHeights[mIsSmall ? mSmallIndices[path] : mIndices[path]];
}
