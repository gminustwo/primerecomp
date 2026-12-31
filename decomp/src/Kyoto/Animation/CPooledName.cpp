#include "Kyoto/Animation/CPooledName.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

extern "C" int printf(const char* format, ...);

const CGuid CPooledNameDataStreamContext::sDataContextId("db2804ec-a13c-4004-b57a-0a65ccc0cb4d");

static const CStringHashedCase sInvalidName{rstl::string()};

namespace NamedPool {

SNameEntry::SNameEntry(const CPool* pool, const rstl::string& name, uint ref)
: mName(name)
, mPoolOffset(int(reinterpret_cast< const char* >(pool) - reinterpret_cast< const char* >(this)))
, mRef(ref) {}

void SNameEntry::PutToRef(COutputStream& out) const { out.WriteUint32(mRef); }

CPool::CPool(const CPooledNameData* data, uint count)
: mCount(count)
, mDataOffset(int(reinterpret_cast< const char* >(data) - reinterpret_cast< const char* >(this))) {}

CPool::~CPool() {
  for (uint i = 0; i < mCount; ++i) {
    mEntries[i].~SNameEntry();
  }
}

const SNameEntry* CPool::FindNameEntry(const CStringHashedCase& name) const {
  for (uint i = 0; i < mCount; ++i) {
    if (mEntries[i].mName.GetHash() == name.GetHash()) {
      return &mEntries[i];
    }
  }
  return nullptr;
}

CNameSet::CNameSet(const CPooledNameData* data, ushort count)
: mCount(count)
, mRefsOffset(count * sizeof(uint) + 8)
, mDataOffset(int(reinterpret_cast< const char* >(data) - reinterpret_cast< const char* >(this))) {}

CNameSet::~CNameSet() {}

void CNameSet::PutTo(COutputStream& out) const {
  for (uint i = 0; i < mCount; ++i) {
    out.WriteUint32(mHashes[i]);
  }
  const uint* refs = GetRefs();
  for (uint i = 0; i < mCount; ++i) {
    out.WriteUint32(refs[i]);
  }
}

rstl::optional_object< int > CNameSet::FindIdxByHash(uint hash) const {
  for (uint i = 0; i < mCount; ++i) {
    if (mHashes[i] == hash) {
      return int(i);
    }
  }
  return rstl::optional_object< int >();
}

rstl::optional_object< int > CNameSet::FindIdxByName(const CStringHashedCase& name) const {
  return FindIdxByHash(name.GetHash());
}

const SNameEntry* CNameSet::GetEntryByIdx(uint i) const {
  if (i >= mCount) {
    return nullptr;
  }
  return GetData()->FindEntryByNameRef(GetRefs()[i]);
}

} // namespace NamedPool

using NamedPool::CNameSet;
using NamedPool::CPool;
using NamedPool::SNameEntry;

CPooledNameData::SConstructInfo::SConstructInfo(const rstl::string& text, ushort poolCount, ushort setCount,
                                                uint nameCount, uint refCount, uint textSize)
: mText(text)
, mPoolCount(poolCount)
, mSetCount(setCount)
, mNameCount(nameCount)
, mRefCount(refCount)
, mTextSize(textSize)
, mTotalSize(CalcTotalSize()) {}

// The block's own fields, for each pool and set their head and where they are, the names, and two numbers for each of
// a set's names.
int CPooledNameData::SConstructInfo::CalcTotalSize() const {
  return 0x28 + (mPoolCount + mSetCount) * 4 + mPoolCount * 8 + mSetCount * 8 + mNameCount * sizeof(SNameEntry) +
         mRefCount * 8;
}

CPooledNameData::CPooledNameData(const SConstructInfo& info)
: mRefCount(0), mPoolCount(info.mPoolCount), mSetCount(info.mSetCount), mSetsOffset(0), mText(info.mText) {
  mSetsOffset = mPoolCount * sizeof(int) + 0x28;
}

CPooledNameData::~CPooledNameData() {
  for (uint i = 0; i < mPoolCount; ++i) {
    GetPoolNoCheck(i)->~CPool();
  }
  if (mText.refcount() != 1) {
    printf("How?");
  }
  mText.clear();
}

uint CPooledNameData::BuildNameRef(uint pool, uint name) { return pool << 28 | name; }

int CPooledNameData::GetPoolStart() const { return 0x28 + (mPoolCount + mSetCount) * sizeof(int); }

int CPooledNameData::AllocPool(int at, uint pool, uint count, const SConstructInfo&) {
  mPoolOffsets[pool] = at;
  new (reinterpret_cast< char* >(this) + at) CPool(this, count);
  return at + count * sizeof(SNameEntry) + 8;
}

int CPooledNameData::AllocSet(int at, uint set, ushort count, const SConstructInfo&) {
  GetSetOffsets()[set] = at;
  new (GetSetNoCheck(set)) CNameSet(this, count);
  return at + count * 8 + 8;
}

CPooledNameData* CPooledNameData::New(SConstructInfo& info) {
  return new (CMemory::Alloc(info.mTotalSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"))
      CPooledNameData(info);
}

CPooledNameData* CPooledNameData::Load(CDataStream& in) {
  const long start = in.GetPosition();
  const int textSize = in.ReadInt32();
  const long size = textSize + 4;
  CMemoryInStream textIn(in.GetData() + start, size);
  const rstl::string text(textIn);
  in.SetPosition(start + size);

  const ushort poolCount = in.ReadUInt16();
  const ushort setCount = in.ReadUInt16();
  uint nameCount = 0;
  for (int i = 0; i < poolCount; ++i) {
    nameCount += in.ReadUint32();
  }
  uint refCount = 0;
  for (int i = 0; i < setCount; ++i) {
    refCount += in.ReadUint32();
  }

  SConstructInfo info(text, poolCount, setCount, nameCount, refCount, textSize);
  CPooledNameData* data = New(info);
  data->LoadInto(in, info);
  return data;
}

void CPooledNameData::LoadInto(CDataStream& in, const SConstructInfo& info) {
  int at = GetPoolStart();
  int textAt = 0;
  for (uint i = 0; i < mPoolCount; ++i) {
    const uint count = in.ReadUint32();
    at = AllocPool(at, i, count, info);
    for (uint j = 0; j < count; ++j) {
      const int length = __builtin_strlen(mText.data() + textAt);
      LoadNameEntry_Internal(mText.substr_shared(textAt, length), i, j, info);
      textAt += length + 1;
    }
  }
  for (uint i = 0; i < mSetCount; ++i) {
    const uint count = in.ReadUint32();
    at = AllocSet(at, i, ushort(count), info);
    CNameSet* hashes = GetSet(i);
    for (uint j = 0; j < count; ++j) {
      hashes->GetHashes()[j] = in.ReadUint32();
    }
    CNameSet* refs = GetSet(i);
    for (uint j = 0; j < count; ++j) {
      refs->GetRefs()[j] = in.ReadUint32();
    }
  }
}

void CPooledNameData::LoadNameEntry_Internal(const rstl::string& name, uint pool, uint entry,
                                             const SConstructInfo&) {
  CPool* in = GetPool(pool);
  new (in->GetEntry(entry)) SNameEntry(in, name, BuildNameRef(pool, entry));
}

void CPooledNameData::PutTo(COutputStream& out) const {
  mText.PutTo(out);
  out.WriteUint16(mPoolCount);
  out.WriteUint16(mSetCount);
  for (uint i = 0; i < mPoolCount; ++i) {
    out.WriteUint32(GetPoolNoCheck(i)->GetCount());
  }
  for (uint i = 0; i < mSetCount; ++i) {
    out.WriteUint32(GetSetNoCheck(i)->GetCount());
  }
  for (uint i = 0; i < mPoolCount; ++i) {
    out.WriteUint32(GetPoolNoCheck(i)->GetCount());
  }
  for (uint i = 0; i < mSetCount; ++i) {
    out.WriteUint32(GetSetNoCheck(i)->GetCount());
    GetSet(i)->PutTo(out);
  }
}

void CPooledNameData::intrusive_dec_ref(CPooledNameData* data) {
  if (__atomic_sub_fetch(&data->mRefCount, 1, __ATOMIC_ACQ_REL) == 0) {
    delete data;
  }
}

const SNameEntry* CPooledNameData::FindNameEntry(const CStringHashedCase& name) const {
  for (uint i = 0; i < mPoolCount; ++i) {
    if (const SNameEntry* entry = GetPoolNoCheck(i)->FindNameEntry(name)) {
      return entry;
    }
  }
  return nullptr;
}

int CPooledNameData::FindNameSetByPtr(const CNameSet* set) const {
  for (uint i = 0; i < mSetCount; ++i) {
    if (GetSetNoCheck(i) == set) {
      return i;
    }
  }
  return -1;
}

const SNameEntry* CPooledNameData::FindEntryByNameRef(uint ref) const {
  const CPool* pool = GetPool(ref >> 28);
  return pool != nullptr ? pool->GetEntry(ref & 0xfffffff) : nullptr;
}

CPooledNameDataStreamContext::CPooledNameDataStreamContext(CPooledNameData& names, CDataStream& stream)
: CDataStreamContext(sDataContextId, stream), mNames(names) {}

CPooledName::CPooledName(CDataStream& in) : mEntry(nullptr) { Load(in); }

void CPooledName::Load(CDataStream& in) {
  if (in.ReadBool()) {
    const CPooledNameData& names = static_cast< CPooledNameDataStreamContext* >(
                                       in.GetContextById(CPooledNameDataStreamContext::sDataContextId))
                                       ->GetNames();
    SetEntry(names.FindEntryByNameRefNoCheck(in.ReadUint32()));
  }
}

CPooledName::CPooledName(EConstructCopy, const CPooledName& other) : mEntry(nullptr) {
  if (other.mEntry != nullptr) {
    SetEntry(other.mEntry);
  }
}

bool CPooledName::InitFromPool(const CPooledNameData& data, const CStringHashedCase& name) {
  if (const SNameEntry* entry = data.FindNameEntry(name)) {
    SetEntry(entry);
    return true;
  }
  return false;
}

CPooledName::~CPooledName() {
  if (mEntry != nullptr) {
    CPooledNameData* data = mEntry->GetPool()->GetData();
    mEntry = nullptr;
    CPooledNameData::intrusive_dec_ref(data);
  }
}

void CPooledName::PutTo(COutputStream& out) const {
  if (mEntry != nullptr) {
    out.WriteBool(true);
    mEntry->PutToRef(out);
  } else {
    out.WriteBool(false);
  }
}

CStringHashedCase CPooledName::GetStrCopy() const {
  return CStringHashedCase(rstl::string(mEntry != nullptr ? mEntry->mName.GetString().c_str() : ""));
}

const char* CPooledName::GetInvalidEmptyStr() { return ""; }
uint CPooledName::GetInvalidHash() { return 0; }
const CStringHashedCase& CPooledName::GetInvalidStr() { return sInvalidName; }
