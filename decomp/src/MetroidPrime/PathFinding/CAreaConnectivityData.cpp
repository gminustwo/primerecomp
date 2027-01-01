#include "MetroidPrime/PathFinding/CAreaConnectivityData.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/reserve_more.hpp"

CRegionConnectivityData::CRegionConnectivityData(uint numRegions) : mNumRegions(numRegions) {
  mWords.assign((numRegions - 1) / 32 + 1, 0);
}

bool CRegionConnectivityData::GetConnectionExistsTo(uint region) const {
  return (mWords[region / 32] >> (region % 32)) & 1;
}

void CRegionConnectivityData::SetConnectionExistsTo(uint region, bool exists) {
  const uint bit = 1u << (region % 32);
  if (exists) {
    mWords[region / 32] |= bit;
  } else {
    mWords[region / 32] &= ~bit;
  }
}

bool CRegionConnectivityData::AllRegionsConnected() const {
  const int last = mWords.size() - 1;
  for (int i = 0; i < last; ++i) {
    if (mWords[i] != uint(-1)) {
      return false;
    }
  }
  uint bits = 0;
  for (uint i = 0; i < mNumRegions % 32; ++i) {
    bits |= 1u << i;
  }
  return mWords[last] == bits;
}

CAreaConnectivityData::CAreaConnectivityData(uint numGroups) : mGroups(numGroups, -1) {}

CAreaConnectivityData::CAreaConnectivityData(const CAreaConnectivityData& other) : mGroups(other.mGroups) {
  if (other.mCompression.get() == nullptr) {
    return;
  }
  const uint type = other.mCompression->GetFourCC().GetValue();
  if (type == CDictionaryAreaConnectivityCompression::kFourCC) {
    mCompression.reset(NEW CDictionaryAreaConnectivityCompression(
        static_cast< const CDictionaryAreaConnectivityCompression& >(*other.mCompression)));
  } else if (type == CUpperTriangularAreaConnectivityCompression::kFourCC) {
    mCompression.reset(NEW CUpperTriangularAreaConnectivityCompression(
        static_cast< const CUpperTriangularAreaConnectivityCompression& >(*other.mCompression)));
  }
}

CAreaConnectivityData::CAreaConnectivityData(CInputStream& in) {
  in.ReadUint32(); // CONN
  mGroups.push_back(in, std::integral_constant< bool, false >());
  bool any = false;
  for (int group : mGroups) {
    if (group >= 0) {
      any = true;
      break;
    }
  }
  if (any) {
    const uint type = CFourCC(in).GetValue();
    if (type == CDictionaryAreaConnectivityCompression::kFourCC) {
      mCompression.reset(NEW CDictionaryAreaConnectivityCompression(in));
    } else if (type == CUpperTriangularAreaConnectivityCompression::kFourCC) {
      mCompression.reset(NEW CUpperTriangularAreaConnectivityCompression(in));
    }
  }
}

void CAreaConnectivityData::PutTo(COutputStream& out) const {
  out.WriteUint32('CONN');
  mGroups.PutTo(out);
  if (mCompression.get() != nullptr) {
    mCompression->GetFourCC().PutTo(out);
    mCompression->PutTo(out);
  }
}

uint CAreaConnectivityData::GetDataSize() const {
  uint size = sizeof(*this);
  if (mCompression.get() != nullptr) {
    size += mCompression->GetDataSize();
  }
  return size + mGroups.size() * sizeof(int);
}

void CAreaConnectivityData::CreateConnectivityCompression(uint numRegions, const rstl::vector< bool >& allConnected) {
  const uint count = mGroups.size();
  int numGroups = 0;
  for (uint i = 0; i < count; ++i) {
    if (allConnected[i]) {
      mGroups[i] = -1;
    } else {
      mGroups[i] = numGroups++;
    }
  }
  if (numGroups == 0) {
    mCompression.reset();
    return;
  }
  if (numRegions >= 50) {
    mCompression.reset(NEW CDictionaryAreaConnectivityCompression(numRegions, numGroups));
  } else {
    mCompression.reset(NEW CUpperTriangularAreaConnectivityCompression(numRegions, numGroups));
  }
  const uint size = mCompression->GetConnectivityDataGroupSize();
  for (uint i = 0; i < count; ++i) {
    if (!allConnected[i]) {
      mGroups[i] *= size;
    }
  }
}

void CAreaConnectivityData::AddRegionConnectivityData(uint group, uint region, const CRegionConnectivityData& data) {
  if (mCompression.get() != nullptr) {
    mCompression->AddRegionConnectivityData(mGroups[group], region, data);
  }
}

bool CAreaConnectivityData::ConnectionExists(uint group, uint from, uint to) const {
  if (from == to || mGroups[group] < 0) {
    return true;
  }
  return mCompression.get() != nullptr && mCompression->ConnectionExists(mGroups[group], from, to);
}

CPathConnectivityData::CPathConnectivityData() : CAreaConnectivityData(kPCG_Max) {}

CPathConnectivityData::CPathConnectivityData(CInputStream& in) : CAreaConnectivityData(in) {}

void CPathConnectivityData::PutTo(COutputStream& out) const { CAreaConnectivityData::PutTo(out); }

uint CPathConnectivityData::GetDataSize() const { return CAreaConnectivityData::GetDataSize(); }

uint CPathConnectivityData::GetPathConnectivityGroupFlags(EPathConnectivityGroup group) const {
  switch (group) {
  case kPCG_Ground:
    return 0x1;
  case kPCG_Unknown1:
    return 0x9;
  case kPCG_Unknown2:
    return 0x109;
  case kPCG_Unknown3:
    return 0xb;
  case kPCG_Unknown4:
    return 0x11;
  default:
    return 0;
  }
}

void CPathConnectivityData::CreateConnectivityCompression(uint numRegions, const rstl::vector< bool >& allConnected) {
  CAreaConnectivityData::CreateConnectivityCompression(numRegions, allConnected);
}

void CPathConnectivityData::AddRegionConnectivityData(EPathConnectivityGroup group, uint region,
                                                      const CRegionConnectivityData& data) {
  CAreaConnectivityData::AddRegionConnectivityData(group, region, data);
}

bool CPathConnectivityData::PathExists(EPathConnectivityGroup group, uint from, uint to) const {
  return ConnectionExists(group, from, to);
}

CVisibilityConnectivityData::CVisibilityConnectivityData() : CAreaConnectivityData(1) {}

CVisibilityConnectivityData::CVisibilityConnectivityData(CInputStream& in) : CAreaConnectivityData(in) {}

void CVisibilityConnectivityData::PutTo(COutputStream& out) const { CAreaConnectivityData::PutTo(out); }

uint CVisibilityConnectivityData::GetDataSize() const { return CAreaConnectivityData::GetDataSize(); }

void CVisibilityConnectivityData::CreateConnectivityCompression(uint numRegions,
                                                                EIsEveryRegionVisible everyRegionVisible) {
  CAreaConnectivityData::CreateConnectivityCompression(numRegions,
                                                       rstl::vector< bool >(1, everyRegionVisible == kERV_Yes));
}

void CVisibilityConnectivityData::AddRegionConnectivityData(uint region, const CRegionConnectivityData& data) {
  CAreaConnectivityData::AddRegionConnectivityData(0, region, data);
}

bool CVisibilityConnectivityData::LineOfSightExists(uint from, uint to) const { return ConnectionExists(0, from, to); }

CDictionaryAreaConnectivityCompression::CDictionaryAreaConnectivityCompression(
    const CDictionaryAreaConnectivityCompression& other) = default;

CDictionaryAreaConnectivityCompression::CDictionaryAreaConnectivityCompression(uint numRegions, uint numGroups)
: mNumRegions(numRegions), mNumWords((numRegions - 1) / 32 + 1), mIndices(int(numGroups * numRegions), 0) {}

CDictionaryAreaConnectivityCompression::CDictionaryAreaConnectivityCompression(CInputStream& in)
: mNumRegions(0), mNumWords(0) {
  mNumRegions = in.ReadUint32();
  mNumWords = in.ReadInt32();
  mIndices.push_back(in, std::integral_constant< bool, false >());
  mWords.push_back(in, std::integral_constant< bool, false >());
}

CDictionaryAreaConnectivityCompression::~CDictionaryAreaConnectivityCompression() {}

void CDictionaryAreaConnectivityCompression::PutTo(COutputStream& out) const {
  out.WriteUint32(mNumRegions);
  out.WriteInt32(mNumWords);
  mIndices.PutTo(out);
  mWords.PutTo(out);
}

uint CDictionaryAreaConnectivityCompression::GetDataSize() const {
  return sizeof(*this) + (mIndices.size() + mWords.size()) * sizeof(uint);
}

uint CDictionaryAreaConnectivityCompression::GetConnectivityDataGroupSize() const { return mNumRegions; }

bool CDictionaryAreaConnectivityCompression::ConnectionExists(uint group, uint from, uint to) const {
  const int index = mIndices[group + from] + to / 32;
  return (mWords[index] >> (to % 32)) & 1;
}

void CDictionaryAreaConnectivityCompression::AddRegionConnectivityData(uint group, uint region,
                                                                       const CRegionConnectivityData& data) {
  const int index = FindConnectivityDataIndex(data.GetWords());
  if (index == -1) {
    mIndices[int(group + region)] = mWords.size();
    rstl::reserve_more(mWords, 1); // for as many as there are, it should be
    mWords.insert_into(mWords.end(), data.GetWords().size(), data.GetWords().begin());
  } else {
    mIndices[int(group + region)] = index;
  }
}

int CDictionaryAreaConnectivityCompression::FindConnectivityDataIndex(const rstl::vector< uint >& words) const {
  if (words.size() == mNumWords && words.size() <= mWords.size()) {
    for (int i = 0; i + words.size() <= mWords.size(); i += words.size()) {
      bool same = true;
      for (int j = 0; j < words.size(); ++j) {
        if (mWords[i + j] != words[j]) {
          same = false;
          break;
        }
      }
      if (same) {
        return i;
      }
    }
  }
  return -1;
}

CFourCC CDictionaryAreaConnectivityCompression::GetFourCC() const { return CFourCC(kFourCC); }

CUpperTriangularAreaConnectivityCompression::CUpperTriangularAreaConnectivityCompression(uint numRegions, uint numGroups)
: mNumRegions(numRegions) {
  const int count = (numRegions * (numRegions - 1) / 2 + 31) / 32 * numGroups;
  if (count > 0) {
    mWords.resize_uninitialized(count); // the game leaves them as they are
  }
}

CUpperTriangularAreaConnectivityCompression::CUpperTriangularAreaConnectivityCompression(CInputStream& in)
: mNumRegions(0) {
  mNumRegions = in.ReadUint32();
  mWords.push_back(in, std::integral_constant< bool, false >());
}

CUpperTriangularAreaConnectivityCompression::~CUpperTriangularAreaConnectivityCompression() {}

void CUpperTriangularAreaConnectivityCompression::PutTo(COutputStream& out) const {
  out.WriteUint32(mNumRegions);
  mWords.PutTo(out);
}

uint CUpperTriangularAreaConnectivityCompression::GetDataSize() const {
  return sizeof(*this) + mWords.size() * sizeof(uint);
}

uint CUpperTriangularAreaConnectivityCompression::GetConnectivityDataGroupSize() const {
  return mNumRegions * (mNumRegions - 1) / 2;
}

bool CUpperTriangularAreaConnectivityCompression::ConnectionExists(uint group, uint from, uint to) const {
  const uint index = group + GetTriangleIndex(from, to);
  return (mWords[index / 32] >> (index % 32)) & 1;
}

uint CUpperTriangularAreaConnectivityCompression::GetTriangleIndex(uint a, uint b) const {
  const uint low = a > b ? b : a;
  const uint high = a > b ? a : b;
  return mNumRegions * (mNumRegions - 1) / 2 - (mNumRegions - low) * (mNumRegions - low - 1) / 2 + high - low - 1;
}

void CUpperTriangularAreaConnectivityCompression::AddRegionConnectivityData(uint group, uint region,
                                                                            const CRegionConnectivityData& data) {
  for (uint i = region + 1; i < mNumRegions; ++i) {
    const uint index = group + GetTriangleIndex(region, i);
    if (data.GetConnectionExistsTo(i)) {
      mWords[index / 32] |= 1u << (index % 32);
    } else {
      mWords[index / 32] &= ~(1u << (index % 32));
    }
  }
}

CFourCC CUpperTriangularAreaConnectivityCompression::GetFourCC() const { return CFourCC(kFourCC); }
