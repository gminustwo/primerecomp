#include "Kyoto/Materials/NMaterialFormat.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

namespace NMaterialFormat {

extern const uint skMetaDataVersion = 1;
extern const CFourCC k4CC_MaterialAsset('M', 'T', 'R', 'L');
extern const CFourCC k4CC_MaterialIdentifier('E', 'X', 'P', 'T');

static const uint skMaterialAssetType = 0x4d54524c; // MTRL

uint QueryMaterialReaderVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(skMaterialAssetType)->mVersion;
}

uint QueryMaterialWriterVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(skMaterialAssetType)->mWriterVersion;
}

CObjectTag build_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag(skMaterialAssetType, id, requester, nullptr);
}

CMaterialIdentifierShaderEntry::CMaterialIdentifierShaderEntry(
    const CShaderIdentifier& shader, const CShaderRuntimePermId& runtimeId)
: mShader(shader), mRuntimeId(runtimeId) {}

CMaterialIdentifierShaderEntry::CMaterialIdentifierShaderEntry(CInputStream& in)
: mShader(in), mRuntimeId(in) {}

void CMaterialIdentifierShaderEntry::PutTo(COutputStream& out) const {
  mShader.PutTo(out);
  mRuntimeId.PutTo(out);
}

SMetaData::SMetaData()
: mVersion(skMetaDataVersion)
, mReaderVersion(QueryMaterialReaderVersion())
, x8_(0)
, xc_(0)
, x10_(0) {}

SMetaData::SMetaData(CInputStream& in)
: mVersion(in.ReadUint32())
, mReaderVersion(in.ReadUint32())
, x8_(in.ReadUint32())
, xc_(in.ReadUint32())
, x10_(in.ReadUint32()) {}

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteUint32(mVersion);
  out.WriteUint32(mReaderVersion);
  out.WriteUint32(x8_);
  out.WriteUint32(xc_);
  out.WriteUint32(x10_);
}

SMaterialIdentifier::SMaterialIdentifier() : mMaterialId(skInvalidMaterialId), mHashId(0) {
  x14_.resize_uninitialized(kMT_Max);
}

SMaterialIdentifier::SMaterialIdentifier(CInputStream& in)
: mMaterialId(in.Get< CGuid >()), mHashId(in.ReadUint32()), x14_(in), mShaders(in) {}

void SMaterialIdentifier::PutTo(COutputStream& out) const {
  mMaterialId.PutTo(out);
  out.WriteUint32(mHashId);
  x14_.PutTo(out);
  mShaders.PutTo(out);
}

void SMaterialIdentifier::BuildFrom(SMaterialIdentifier&& other) {
  mMaterialId = other.mMaterialId;
  mHashId = other.mHashId;
  x14_ = rstl::move(other.x14_);
  mShaders = rstl::move(other.mShaders);
}

// Numbers of two, four or eight bytes. False for any other size.
static bool read_numbers(CInputStream& in, ushort size, uint count, void* out) {
  switch (size) {
  case 2:
    for (uint i = 0; i < count; ++i) {
      static_cast< ushort* >(out)[i] = in.ReadUint16();
    }
    return true;
  case 4:
    for (uint i = 0; i < count; ++i) {
      static_cast< uint* >(out)[i] = in.ReadUint32();
    }
    return true;
  case 8:
    for (uint i = 0; i < count; ++i) {
      static_cast< ulong* >(out)[i] = in.ReadUint64();
    }
    return true;
  default:
    return false;
  }
}

template < typename T >
static inline void read_ids(CInputStream& in, ushort size, uint count, void* out) {
  if (!read_numbers(in, size, count, out)) {
    for (uint i = 0; i < count; ++i) {
      static_cast< T* >(out)[i] = T(in);
    }
  }
}

inline CMaterialIdentifierRuntime::SLayout::SLayout(CInputStream& in)
: mRuntimeIdSize(in.ReadUint16())
, mPermutationSize(in.ReadUint16())
, mUniqueCount(in.ReadUint32())
, mUniquePermutations(in.ReadUint32())
, mTechniques() {}

CMaterialIdentifierRuntime::CMaterialIdentifierRuntime(CInputStream& in)
: mMaterialId(in), mHashId(in.ReadUint32()), x14_(in), mLayout(in) {
  for (STechniqueInfo& technique : mLayout.mTechniques) {
    technique.mCount = in.ReadUint32();
    technique.mUniqueCount = in.ReadUint32();
    technique.mRuntimeIds = in.ReadUint32();
    technique.mPermutations = in.ReadUint32();
  }
  const uint size = in.ReadUint32();
  if (size != 0) {
    const uint alignment = in.ReadUint32();
    mData.reset(static_cast< uchar* >(CMemory::Alloc(size, IAllocator::EHint(2),
                                                     IAllocator::EScope(1), alignment, "NA",
                                                     "uint8_t")));
    for (const STechniqueInfo& technique : mLayout.mTechniques) {
      read_ids< NMaterialUtil::CDynamicRuntimeId >(in, mLayout.mRuntimeIdSize, technique.mCount,
                                                   mData.get() + technique.mRuntimeIds);
    }
  }
  for (const STechniqueInfo& technique : mLayout.mTechniques) {
    uchar* out = mData.get() + technique.mPermutations;
    if (mLayout.mUniqueCount != 0) {
      for (uint i = 0; i < technique.mCount; ++i) {
        reinterpret_cast< ushort* >(out)[i] = in.ReadUint16();
      }
    } else {
      read_ids< NMaterialUtil::CPermutation >(in, mLayout.mPermutationSize, technique.mCount, out);
    }
  }
  if (mLayout.mUniqueCount != 0) {
    read_ids< NMaterialUtil::CPermutation >(in, mLayout.mPermutationSize, mLayout.mUniqueCount,
                                            mData.get() + mLayout.mUniquePermutations);
  }
}

CMaterialIdentifierRuntime::CMaterialIdentifierRuntime(CMaterialIdentifierRuntime&& other) =
    default;

static inline bool is_permutation_size(ushort size) {
  return size == 2 || size == 4 || size == 8 || size == 16;
}

static inline NMaterialUtil::CPermutation read_permutation(const uchar* data, ushort size) {
  switch (size) {
  case 2:
    return NMaterialUtil::CPermutation(*reinterpret_cast< const ushort* >(data), 0);
  case 4:
    return NMaterialUtil::CPermutation(*reinterpret_cast< const uint* >(data), 0);
  case 8:
    return NMaterialUtil::CPermutation(*reinterpret_cast< const ulong* >(data), 0);
  default:
    return *reinterpret_cast< const NMaterialUtil::CPermutation* >(data);
  }
}

NMaterialUtil::CPermutation
CMaterialIdentifierRuntime::GetPermutation(EMaterialTechnique technique, uint index) const {
  const ushort size = mLayout.mPermutationSize;
  if (!is_permutation_size(size)) {
    return NMaterialUtil::CPermutation();
  }
  const uchar* data = mData.get() + mLayout.mTechniques[technique].mPermutations;
  if (mLayout.mUniqueCount != 0) {
    const ushort number = reinterpret_cast< const ushort* >(data)[index];
    return read_permutation(mData.get() + mLayout.mUniquePermutations + size * number, size);
  }
  return read_permutation(data + size * index, size);
}

template < typename T >
static inline uint find_id(const uchar* data, uint count, T id) {
  const T* first = reinterpret_cast< const T* >(data);
  const T* last = first + count;
  return uint(rstl::binary_find(first, last, id, rstl::less< T >()) - first);
}

inline uint CMaterialIdentifierRuntime::FindRuntimeId(
    EMaterialTechnique technique, const NMaterialUtil::CDynamicRuntimeId& runtimeId) const {
  const STechniqueInfo& info = mLayout.mTechniques[technique];
  const uchar* ids = mData.get() + info.mRuntimeIds;
  switch (mLayout.mRuntimeIdSize) {
  case 2:
    return find_id(ids, info.mCount, ushort(runtimeId.GetWord(0)));
  case 4:
    return find_id(ids, info.mCount, uint(runtimeId.GetWord(0)));
  case 8:
    return find_id(ids, info.mCount, runtimeId.GetWord(0));
  default:
    return 0;
  }
}

// One that isn't there is taken for the one after the last.
CShaderIdentifier CMaterialIdentifierRuntime::FindShaderId(
    EMaterialTechnique technique, const NMaterialUtil::CDynamicRuntimeId& runtimeId) const {
  return CShaderIdentifier(technique,
                           GetPermutation(technique, FindRuntimeId(technique, runtimeId)));
}

uint CMaterialIdentifierRuntime::GetUniquePermutationCount(EMaterialTechnique technique) const {
  return technique != kMT_Invalid ? mLayout.mTechniques[technique].mUniqueCount : 0;
}

CMaterialIdentifierRuntime::SPermutationRange
CMaterialIdentifierRuntime::GetUniquePermutationRange(EMaterialTechnique technique) const {
  SPermutationRange range = {0, 0};
  if (technique != kMT_Invalid) {
    range.mEnd = mLayout.mTechniques[0].mUniqueCount;
    for (int i = 1; i <= technique; ++i) {
      range.mFirst = range.mEnd;
      range.mEnd += mLayout.mTechniques[i].mUniqueCount;
    }
  }
  return range;
}

NMaterialUtil::CPermutation CMaterialIdentifierRuntime::GetUniquePermutation(uint index) const {
  const ushort size = mLayout.mPermutationSize;
  if (!is_permutation_size(size)) {
    return NMaterialUtil::CPermutation();
  }
  return read_permutation(mData.get() + mLayout.mUniquePermutations + size * index, size);
}

CMaterialResourceToken::CMaterialResourceToken(CMaterialIdentifierRuntime&& identifier, uint handle)
: mIdentifier(rstl::move(identifier)), mHandle(handle) {}

} // namespace NMaterialFormat
