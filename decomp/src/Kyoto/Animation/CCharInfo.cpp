#include "Kyoto/Animation/CCharInfo.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CAnimCollisionPrimData.hpp"
#include "Kyoto/Animation/CAnimCompStream.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEffectSet.hpp"
#include "Kyoto/Animation/CEventStreamDataSet.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/NAnimComp.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Animation/NAnimStream.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CAssetHeaderExt.hpp"
#include "Kyoto/Streams/CAssetInputStreamEndianScope.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/new.hpp"

const CGuid CDataStreamCharInfoContext::sDataContextId("37b376fb-6e9a-41af-bb4f-3e9a6743b971");

static inline void* AllocBytes(size_t size, const char* type = "uint8") {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", type);
}

CCharInfo::SHeader::SHeader(int version) : mVersion(version) {}

CCharInfo::SHeader::SHeader(CDataStream& in) : mVersion(in.ReadUInt8()) {}

void CCharInfo::SHeader::PutTo(COutputStream& out) const { out.WriteUint8(mVersion); }

CCharInfo::SNodeSet::SNodeSet(ushort count) : mCount(count) {}

CCharInfo::SNodeSet::~SNodeSet() {}

CCharInfo::SNodeSet* CCharInfo::SNodeSet::New(ushort count) {
  return new (AllocBytes(count * sizeof(uint) + 0x10)) SNodeSet(count);
}

CCharInfo::SNodeSet* CCharInfo::SNodeSet::Load(CDataStream& in) {
  SNodeSet* const set = New(in.ReadUInt16());
  set->LoadInto(in);
  return set;
}

void CCharInfo::SNodeSet::LoadInto(CDataStream& in) {
  const CPooledNameData& names =
      static_cast< CPooledNameDataStreamContext* >(in.GetContextById(CPooledNameDataStreamContext::sDataContextId))
          ->GetNames();
  mNames = names.GetSet(in.ReadUInt16());
  for (uint i = 0; i < mCount; ++i) {
    mNodes[i] = in.ReadUint32();
  }
}

void CCharInfo::SNodeSet::PutTo(COutputStream& out) const {
  out.WriteUint16(mCount);
  out.WriteUint16(mNames->GetData()->FindNameSetByPtr(mNames));
  for (uint i = 0; i < mCount; ++i) {
    out.WriteUint32(mNodes[i]);
  }
}

uint CCharInfo::SNodeSet::GetNodeIdByHash(uint hash) const {
  const rstl::optional_object< int > idx = mNames->FindIdxByHash(hash);
  return idx.valid() ? mNodes[*idx] : uint(-1);
}

uint CCharInfo::SNodeSet::GetNodeIdByName(const CStringHashedCase& name) const {
  const rstl::optional_object< int > idx = mNames->FindIdxByName(name);
  return idx.valid() ? mNodes[*idx] : uint(-1);
}

int CCharInfo::SNodeSet::GetNodeIdxByNodeId(uint node) const {
  for (uint i = 0; i < mCount; ++i) {
    if (mNodes[i] == node) {
      return i;
    }
  }
  return -1;
}

int CCharInfo::SNodeSet::GetNodeIdxFromPartialId(ushort node) const {
  for (uint i = 0; i < mCount; ++i) {
    if (ushort(mNodes[i]) == node) {
      return i;
    }
  }
  return -1;
}

bool CCharInfo::SNodeSet::ValidateNodeId(uint node) const {
  for (uint i = 0; i < mCount; ++i) {
    if (mNodes[i] == node) {
      return true;
    }
  }
  return false;
}

const NamedPool::SNameEntry* CCharInfo::SNodeSet::GetNodeNameEntryByIdx(int idx) const {
  return mNames->GetEntryByIdx(idx);
}

CStringHashedCase CCharInfo::SNodeSet::GetNodeNameCopyByIdx(int idx) const {
  const NamedPool::SNameEntry* const entry = mNames->GetEntryByIdx(idx);
  if (entry == nullptr) {
    return CPooledName::GetInvalidStr();
  }
  return CStringHashedCase(rstl::string(entry->mName.GetString().data()));
}

CCharInfo::SRenderContext::SRenderContext()
: mBoneCount(0)
, mStateCount(0)
, mDwordCount(0)
, mBones(nullptr)
, mStates(nullptr)
, mDwords(nullptr)
, mAbsInv(nullptr)
, mExtra(nullptr)
, mLegacyAbsInv(nullptr)
, mLegacyIds(nullptr)
, mLegacyCount(0)
, mExtraSize(0) {}

inline void CCharInfo::SRenderContext::Setup(ushort boneCount, ushort stateCount, ushort legacyCount,
                                             ushort dwordCount, int extraSize) {
  mBones = reinterpret_cast< ushort* >(this + 1);
  mStates = mBones + boneCount;
  mDwords = mStates + stateCount;
  mLegacyIds = mDwords + dwordCount;
  mAbsInv = reinterpret_cast< CTransform4f* >(mLegacyIds + legacyCount);
  mBoneCount = boneCount;
  mStateCount = stateCount;
  mDwordCount = dwordCount;
  mLegacyCount = legacyCount;
  mExtraSize = extraSize;
  mLegacyAbsInv = mAbsInv + (boneCount + 1);
  mExtra = mLegacyAbsInv + legacyCount;
}

CCharInfo::SRenderContext* CCharInfo::SRenderContext::Load(CDataStream& in) {
  const ushort boneCount = in.ReadUInt16();
  const ushort stateCount = in.ReadUInt16();
  const ushort dwordCount = in.ReadUInt16();
  const ushort legacyCount = in.ReadUInt16();
  const int extraSize = in.ReadInt32();
  SRenderContext* const context = New(boneCount, stateCount, legacyCount, dwordCount, extraSize);
  in.Read(context->mBones, context->GetTotalSize());
  return context;
}

CCharInfo::SRenderContext* CCharInfo::SRenderContext::New(ushort boneCount, ushort stateCount, ushort legacyCount,
                                                          ushort dwordCount, int extraSize) {
  const int size = int(sizeof(SRenderContext) + sizeof(CTransform4f)) + extraSize + legacyCount * 0x32 +
                   boneCount * 0x32 + stateCount * 2 + dwordCount * 2;
  SRenderContext* const context = static_cast< SRenderContext* >(AllocBytes(size));
  context->Setup(boneCount, stateCount, legacyCount, dwordCount, extraSize);
  return context;
}

CCharInfo::SRenderContext::~SRenderContext() {
  if (mBones != nullptr) {
    mBones = nullptr;
    mStates = nullptr;
    mDwords = nullptr;
    mAbsInv = nullptr;
  }
}

void CCharInfo::SRenderContext::PutTo(COutputStream& out) const {
  out.WriteUint16(mBoneCount);
  out.WriteUint16(mStateCount);
  out.WriteUint16(mDwordCount);
  out.WriteUint16(mLegacyCount);
  out.WriteInt32(mExtraSize);
  out.Put(mBones, GetTotalSize());
}

const CTransform4f* CCharInfo::SRenderContext::GetLegacyAbsInv(int id) const {
  for (int i = 0; i < mLegacyCount; ++i) {
    if (mLegacyIds[i] == ushort(id)) {
      return &mLegacyAbsInv[i];
    }
  }
  return nullptr;
}

CCharInfo::SChannel::SChannel(const CPooledName& name)
: x0_(0), mChain(false), mAllowFade(false), mId(), mName(CPooledName::kCC_Copy, name) {}

CCharInfo::SChannel::~SChannel() {}

CCharInfo::SChannel* CCharInfo::SChannel::New(int count) {
  return count > 0 ? static_cast< SChannel* >(AllocBytes(size_t(uint(count)) * sizeof(SChannel), "SChannel")) : nullptr;
}

CCharInfo::SChannel* CCharInfo::SChannel::Load(CDataStream& in) {
  const uchar count = in.ReadUInt8();
  SChannel* const channels = New(count);
  for (int i = 0; i < count; ++i) {
    channels[i].ReadIntoMemory(in);
  }
  return channels;
}

void CCharInfo::SChannel::ReadIntoMemory(CDataStream& in) {
  const CPooledName name(in);
  new (this) SChannel(name);
  x0_ = in.ReadInt16();
  mChain = in.ReadBool();
  mAllowFade = in.ReadBool();
  mId = in.ReadGuid();
}

CCharInfo::SAnimContext::SAnimContext(uchar fragCount, uchar defaultCount, ushort relOpsSize, ushort defaultsSize,
                                      ushort resetsSize)
: mFragCount(fragCount)
, mDefaultCount(defaultCount)
, mRelOpsSize(relOpsSize)
, mRelOpsOffset(0x18 + fragCount * sizeof(SAnimFragInfo))
, mDefaultsOffset(mRelOpsOffset + relOpsSize)
, mResetsOffset(mDefaultsOffset + defaultsSize)
, mDefaultsSize(defaultsSize)
, mResetsSize(resetsSize)
, mEndOffset(mResetsOffset + resetsSize) {}

CCharInfo::SAnimContext::~SAnimContext() {
  if (mNodes != nullptr) {
    delete mNodes;
    mNodes = nullptr;
  }
}

CCharInfo::SAnimContext* CCharInfo::SAnimContext::New(uchar fragCount, uchar defaultCount, ushort relOpsSize,
                                                      ushort defaultsSize, ushort resetsSize) {
  const uint size = 0x18 + fragCount * uint(sizeof(SAnimFragInfo)) + relOpsSize + defaultsSize + resetsSize;
  return new (AllocBytes(size)) SAnimContext(fragCount, defaultCount, relOpsSize, defaultsSize, resetsSize);
}

inline void CCharInfo::SAnimContext::ReadFrags(CDataStream& in, SAnimContext& context, const uchar& count,
                                               const ushort& offset, const ushort& size) {
  void** const frags = context.At< void* >(offset);
  char* data = reinterpret_cast< char* >(frags + count);
  int pointerSize = 0;
  if (count != 0) {
    for (uint i = 0; i < count; ++i) {
      const short dataSize = in.ReadInt16();
      frags[i] = data;
      data += dataSize + int(sizeof(CAnimFragData));
    }
    pointerSize = count * int(sizeof(void*));
  }
  in.Read(*context.At< void* >(offset), size - pointerSize);
}

void CCharInfo::SAnimContext::ReadIntoMemory(CDataStream& in) {
  in.Read(mFrags, mFragCount * int(sizeof(SAnimFragInfo)));
  in.Read(At< uchar >(mRelOpsOffset), mRelOpsSize);
  ReadFrags(in, *this, mDefaultCount, mDefaultsOffset, mDefaultsSize);
  ReadFrags(in, *this, mFragCount, mResetsOffset, mResetsSize);
  mNodes = SNodeSet::Load(in);
}

CCharInfo::SAnimContext* CCharInfo::SAnimContext::Load(CDataStream& in) {
  const uchar fragCount = in.ReadUInt8();
  const uchar defaultCount = in.ReadUInt8();
  const ushort relOpsSize = in.ReadUInt16();
  const ushort defaultsSize = in.ReadUInt16();
  const ushort resetsSize = in.ReadUInt16();
  SAnimContext* const context = New(fragCount, defaultCount, relOpsSize, defaultsSize, resetsSize);
  context->ReadIntoMemory(in);
  return context;
}

uint CCharInfo::SAnimContext::GetStateAnimFragBits() const {
  uint bits = 0;
  for (uint i = 0; i < mFragCount; ++i) {
    bits |= mFrags[i].mKind == 5 ? 1 << i : 0;
  }
  return bits;
}

uint CCharInfo::SAnimContext::GetMoveAnimFragBits() const {
  uint bits = 0;
  for (uint i = 0; i < mFragCount; ++i) {
    bits |= mFrags[i].mMove == 1 ? 1 << i : 0;
  }
  return bits;
}

CCharInfo::SAbsContext::SAbsContext(uchar fragCount, ushort nodeCount, ushort opsSize, ushort ops2Size,
                                    ushort ops3Size)
: mFragCount(fragCount)
, mNodeCount(nodeCount)
, mOpsSize(opsSize)
, mOps2Size(ops2Size)
, mNodes(nullptr)
, mOps3Size(ops3Size)
, mStateFragCount(0)
, mFirstStateFrag(0)
, x3c_(0xff) {
  ConstructPtrs();
}

void CCharInfo::SAbsContext::ConstructPtrs() {
  mFrags = reinterpret_cast< SAnimFragInfo* >(this + 1);
  mOps = reinterpret_cast< uchar* >(mFrags + mFragCount);
  mOps2 = mOps + mOpsSize;
  mOps3 = mOps2 + mOps2Size;
  mParents = reinterpret_cast< uint* >(mOps3 + mOps3Size);
}

void CCharInfo::SAbsContext::ReadIntoMemory(CDataStream& in) {
  in.Read(mFrags, mFragCount * int(sizeof(SAnimFragInfo)));
  in.Read(mOps, mOpsSize);
  if (mOps2Size != 0) {
    in.Read(mOps2, mOps2Size);
  }
  if (mOps3Size != 0) {
    in.Read(mOps3, mOps3Size);
  }
  mNodes = SNodeSet::Load(in);
  in.Read(mParents, mNodeCount * int(sizeof(uint)));
  x3c_ = in.ReadUInt8();
  Finalize();
}

void CCharInfo::SAbsContext::Finalize() {
  for (uint i = 0; i < mFragCount; ++i) {
    if (mFrags[i].mKind == 5) {
      mFirstStateFrag = i;
      uint end = i + 1;
      while (end < mFragCount && mFrags[end].mKind == 5) {
        ++end;
      }
      mStateFragCount = end - i;
    }
  }
}

CCharInfo::SAbsContext* CCharInfo::SAbsContext::Load(CDataStream& in) {
  const uchar fragCount = in.ReadUInt8();
  const ushort nodeCount = in.ReadUInt16();
  const ushort opsSize = in.ReadUInt16();
  const ushort ops2Size = in.ReadUInt16();
  const ushort ops3Size = in.ReadUInt16();
  SAbsContext* const context = New(fragCount, nodeCount, opsSize, ops2Size, ops3Size);
  context->ReadIntoMemory(in);
  return context;
}

CCharInfo::SAbsContext* CCharInfo::SAbsContext::New(uchar fragCount, ushort nodeCount, ushort opsSize, ushort ops2Size,
                                                    ushort ops3Size) {
  const int size = int(sizeof(SAbsContext)) + fragCount * int(sizeof(SAnimFragInfo)) + opsSize +
                   nodeCount * int(sizeof(uint)) + ops2Size + ops3Size;
  return new (AllocBytes(size)) SAbsContext(fragCount, nodeCount, opsSize, ops2Size, ops3Size);
}

void CCharInfo::SAbsContext::PutTo(COutputStream& out) const {
  out.WriteUint8(mFragCount);
  out.WriteUint16(mNodeCount);
  out.WriteUint16(mOpsSize);
  out.WriteUint16(mOps2Size);
  out.WriteUint16(mOps3Size);
  out.Put(mFrags, mFragCount * sizeof(SAnimFragInfo));
  out.Put(mOps, mOpsSize);
  if (mOps2Size != 0) {
    out.Put(mOps2, mOps2Size);
  }
  if (mOps3Size != 0) {
    out.Put(mOps3, mOps3Size);
  }
  mNodes->PutTo(out);
  out.Put(mParents, mNodeCount * sizeof(uint));
  out.WriteUint8(x3c_);
}

CCharInfo::SAbsContext::~SAbsContext() {
  if (mNodes != nullptr) {
    delete mNodes;
    mNodes = nullptr;
  }
}

uint CCharInfo::SAbsContext::GetPrimaryAnchorNodeId() const {
  for (uint i = 0; i < mNodeCount; ++i) {
    const uint node = mNodes->mNodes[i];
    if ((node & 0x28000000) == 0x28000000) {
      return node;
    }
  }
  return uint(-1);
}

uint CCharInfo::SAbsContext::GetBlendSpaceNodeId() const {
  for (uint i = 0; i < mNodeCount; ++i) {
    const uint node = mNodes->mNodes[i];
    if ((node & 0x4000000) != 0) {
      return node;
    }
  }
  return uint(-1);
}

int CCharInfo::SAbsContext::GetStateIdxStartFromFragment(int frag) const {
  int start = 0;
  for (int i = mFirstStateFrag; i < frag; ++i) {
    start += mFrags[i].mCount;
  }
  return start;
}

CCharInfo::SAnchorInfo::SAnchorInfo(CDataStream& in)
: mNode(in.ReadUInt16()), x2_(in.ReadUInt16()), x4_(in.ReadUint32()), x8_(in.ReadUint32()) {}

void CCharInfo::SAnchorInfo::PutTo(COutputStream& out) const {
  out.WriteUint16(mNode);
  out.WriteUint16(x2_);
  out.WriteUint32(x4_);
  out.WriteUint32(x8_);
}

CCharInfo::SPoseInfo::SPoseInfo(uchar count) : mCount(count), mHasMovement(false) {}

CCharInfo::SPoseInfo::~SPoseInfo() {}

CCharInfo::SPoseInfo* CCharInfo::SPoseInfo::Load(CDataStream& in) {
  SPoseInfo* const info = New(in.ReadUInt8());
  info->ReadIntoMemory(in);
  return info;
}

CCharInfo::SPoseInfo* CCharInfo::SPoseInfo::New(int count) {
  return new (AllocBytes(count * int(sizeof(ushort)) + 2)) SPoseInfo(count);
}

void CCharInfo::SPoseInfo::ReadIntoMemory(CDataStream& in) {
  mHasMovement = in.ReadBool();
  in.Read(mData, mCount * int(sizeof(ushort)));
}

void CCharInfo::SPoseInfo::PutTo(COutputStream& out) const {
  out.WriteUint8(mCount);
  out.WriteBool(mHasMovement);
  out.Put(mData, mCount * sizeof(ushort));
}

CCharInfo::SModelNode::SModelNode(const CPooledName& name, const CGuid& id, const CObjectId& model, int x10, int xc)
: mName(CPooledName::kCC_Copy, name)
, mNameCRC(CCRC32::CalculateOnString(mName.c_str(), uint(-1)))
, xc_(xc & 0xffff)
, x10_(x10)
, mId(id)
, mIdCRC(CCRC32::CalculateOnGuid(mId))
, mModelId(model)
, mStaticBounds(nullptr)
, mModel(nullptr) {}

CCharInfo::SModelNode::SModelNode(CDataStream& in)
: mName(in)
, mNameCRC(CCRC32::CalculateOnString(mName.c_str(), uint(-1)))
, xc_(in.ReadInt32())
, x10_(in.ReadInt32())
, mId(in.ReadGuid())
, mIdCRC(CCRC32::CalculateOnGuid(mId))
, mModelId(in.ReadGuid())
, mStaticBounds(nullptr)
, mModel(nullptr) {}

CCharInfo::SModelNode::SModelNode(const SModelNode& other)
: mName(CPooledName::kCC_Copy, other.mName)
, mNameCRC(other.mNameCRC)
, xc_(other.xc_)
, x10_(other.x10_)
, mId(other.mId)
, mIdCRC(other.mIdCRC)
, mModelId(other.mModelId)
, mStaticBounds(nullptr)
, mModel(nullptr) {
  if (other.mModel.get() != nullptr) {
    SetModel(NEW CToken(*other.mModel));
  }
}

void CCharInfo::SModelNode::SetModel(CToken* token) const { mModel.reset(token); }

CCharInfo::SModelNode::~SModelNode() {}

void CCharInfo::SModelNode::InitStaticBounds(const CCharInfo& info, const CAABox& modelBounds) const {
  const SRenderContext& context = info.GetRenderContext();
  mBounds = modelBounds.GetTransformedAABox(context.mAbsInv[context.mBoneCount]).MakeScaledAABox(CVector3f(1.2f, 1.2f, 1.2f));
  mStaticBounds = &mBounds;
}

CCharInfo::SSubCharData::SSubCharData(ushort count, const int* sizes) : mCount(count), mDefault(0) {
  char* at = reinterpret_cast< char* >(this) + 4 + count * sizeof(SSubChar*);
  for (uint i = 0; i < count; ++i) {
    mSubChars[i] = reinterpret_cast< SSubChar* >(at);
    at += sizes[i] + long(sizeof(SSubChar));
  }
}

CCharInfo::SSubCharData::~SSubCharData() {
  for (uint i = 0; i < mCount; ++i) {
    mSubChars[i]->~SSubChar();
  }
}

CCharInfo::SSubCharData* CCharInfo::SSubCharData::New(short count, const int* sizes) {
  int size = 4 + count * int(sizeof(SSubChar*)) + count * int(sizeof(SSubChar));
  for (int i = 0; i < count; ++i) {
    size += sizes[i];
  }
  return new (AllocBytes(size)) SSubCharData(count, sizes);
}

CCharInfo::SSubCharData* CCharInfo::SSubCharData::Load(CDataStream& in) {
  const ushort count = in.ReadUInt16();
  int* const sizes = static_cast< int* >(__builtin_alloca(count * sizeof(int)));
  for (uint i = 0; i < count; ++i) {
    sizes[i] = in.ReadInt32();
  }
  SSubCharData* const data = New(count, sizes);
  data->ReadIntoMemory(in, sizes);
  return data;
}

void CCharInfo::SSubCharData::ReadIntoMemory(CDataStream& in, const int* sizes) {
  mDefault = in.ReadInt16();
  for (uint i = 0; i < mCount; ++i) {
    SSubChar::Load(in, mSubChars[i], sizes[i]);
  }
}

CCharInfo::SSubChar* CCharInfo::SSubChar::Load(CDataStream& in, SSubChar* at, short size) {
  const CPooledName name(in);
  const CGuid id = in.ReadGuid();
  const uchar varCount = in.ReadUInt8();
  new (at) SSubChar(name, id, size, varCount);
  at->ReadIntoMemory(in);
  return at;
}

CCharInfo::SIdSet::SIdSet(int count, bool canBeNone) : mCount(count), mCanBeNone(canBeNone), x3_(0) {}

rstl::optional_object< int > CCharInfo::SIdSet::FindIdx(const CGuid& id) const {
  if (mCanBeNone && id == CGuid()) {
    return -1;
  }
  for (int i = 0; i < mCount; ++i) {
    if (mIds[i] == id) {
      return i;
    }
  }
  return rstl::optional_object< int >();
}

CCharInfo::SComplexDataSet::SComplexDataSet(int count, int size) : mCount(count), mSize(size) {}

CCharInfo::SComplexDataSet* CCharInfo::SComplexDataSet::New(int count, int size) {
  return new (AllocBytes(size + count * int(sizeof(SEntry)) + 4)) SComplexDataSet(count, size);
}

CCharInfo::SComplexDataSet* CCharInfo::SComplexDataSet::Load(CDataStream& in) {
  const short count = in.ReadInt16();
  const ushort size = in.ReadUInt16();
  SComplexDataSet* const set = New(count, size);
  set->ReadIntoMemory(in);
  return set;
}

void CCharInfo::SComplexDataSet::ReadIntoMemory(CDataStream& in) {
  in.Read(mEntries, mCount * int(sizeof(SEntry)));
  in.Read(mEntries + mCount, mSize);
}

void CCharInfo::SComplexDataSet::PutTo(COutputStream& out) const {
  out.WriteUint16(mCount);
  out.WriteUint16(mSize);
  out.Put(mEntries, mCount * long(sizeof(SEntry)));
  out.Put(mEntries + mCount, mSize);
}

const uchar* CCharInfo::SComplexDataSet::FindComplex(uint node) const {
  for (int i = 0; i < mCount; ++i) {
    if (mEntries[i].mNode == ushort(node)) {
      return reinterpret_cast< const uchar* >(this) + mEntries[i].mOffset;
    }
  }
  return nullptr;
}

CCharInfo::SEnumDataSet::SEnumDataSet(int count, int size) : mCount(count), mSize(size) {}

CCharInfo::SEnumDataSet* CCharInfo::SEnumDataSet::New(int count, int size) {
  return new (AllocBytes(size + count * int(sizeof(SEntry)) + 8)) SEnumDataSet(count, size);
}

CCharInfo::SEnumDataSet* CCharInfo::SEnumDataSet::Load(CDataStream& in) {
  const int count = in.ReadInt32();
  const int size = in.ReadInt32();
  SEnumDataSet* const set = New(count, size);
  set->ReadIntoMemory(in);
  return set;
}

void CCharInfo::SEnumDataSet::ReadIntoMemory(CDataStream& in) {
  in.Read(mEntries, mCount * int(sizeof(SEntry)));
  in.Read(mEntries + mCount, mSize);
}

void CCharInfo::SEnumDataSet::PutTo(COutputStream& out) const {
  out.WriteInt32(mCount);
  out.WriteInt32(mSize);
  out.Put(mEntries, mCount * int(sizeof(SEntry)));
  out.Put(mEntries + mCount, mSize);
}

const CCharInfo::SIdSet* CCharInfo::SEnumDataSet::FindIdSet(uint node) const {
  for (int i = 0; i < mCount; ++i) {
    if (mEntries[i].mNode == node) {
      return reinterpret_cast< const SIdSet* >(reinterpret_cast< const char* >(this) + mEntries[i].mOffset);
    }
  }
  return nullptr;
}

CCharInfo::SSubChar::SSubChar(const CPooledName& name, const CGuid& id, short size, uchar varCount)
: mName(CPooledName::kCC_Copy, name), mId(id), mHasOps(false), mVarCount(varCount), mVarsOffset(0) {
  const int opsSize = size - varCount * int(sizeof(SVar));
  if (opsSize != 0) {
    mHasOps = true;
  }
  mVarsOffset = opsSize + int(sizeof(SSubChar));
}

void CCharInfo::SSubChar::ReadIntoMemory(CDataStream& in) {
  const int varsSize = mVarCount * int(sizeof(SVar));
  in.Read(mHasOps ? GetData() : nullptr, mVarsOffset - int(sizeof(SSubChar)));
  in.Read(GetVars(), varsSize);
}

int CCharInfo::SSubChar::GetDataSize() const {
  return mVarsOffset + mVarCount * int(sizeof(SVar)) - int(sizeof(SSubChar));
}

CCharInfo::SSubChar::~SSubChar() {}

void CCharInfo::SSubChar::SetVars(CChar& chr) const {
  if (mHasOps) {
    const uchar* op = GetData();
    do {
      op = NAnimOp::sVarsFuncSet[*op](op + 1, &chr, nullptr);
    } while (op != nullptr);
  }
}

rstl::optional_object< int > CCharInfo::SSubChar::FindComplexIntVarByHash(uint name) const {
  const SVar* const vars = GetVars();
  for (uint i = 0; i < mVarCount; ++i) {
    if (vars[i].mName == name) {
      return *reinterpret_cast< const int* >(GetData() + vars[i].mOffset);
    }
  }
  return rstl::optional_object< int >();
}

CCharInfo::SAnimParamNode::SAnimParamNode(const CGuid& id, const rstl::rc_ptr< CPASDatabase >& database, uint legacyId)
: mId(id), mDatabase(database), mLegacyId(legacyId) {}

CCharInfo::SAnimParamNode::SAnimParamNode(const SAnimParamNode& other)
: mId(other.mId), mDatabase(other.mDatabase), mLegacyId(other.mLegacyId) {}

CCharInfo::SAnimParamNode::~SAnimParamNode() {}

// These two parts of the file are still as the other games have them, and an input stream reads them.
template < typename T >
static inline void ReadOldObject(CDataStream& in, rstl::rc_ptr< T >& object) {
  const long start = in.GetPosition();
  CMemoryInStream stream(in.GetData() + start, in.GetSize() - start);
  stream.SetEndian(CInputStream::kFEM_Little);
  object = rstl::make_ncrc_ptr< T >(stream);
  in.SetPosition(start + stream.GetReadPosition());
}

CCharInfo::SAnimParamNode::SAnimParamNode(CDataStream& in) : mId(in.ReadGuid()) {
  mLegacyId = in.ReadUint32();
  ReadOldObject(in, mDatabase);
}

void CCharInfo::SAnimParamNode::PutTo(COutputStream& out) const {
  mId.PutTo(out);
  out.WriteUint32(mLegacyId);
  mDatabase->PutTo(out);
}

CCharInfo::SStreamFragDecodeData::SStreamFragDecodeData(int count) : mCount(count) {
  if (count > 0) {
    mFrags = static_cast< NAnimStream::SFragDecode** >(
        AllocBytes(size_t(uint(count)) * sizeof(NAnimStream::SFragDecode*), "NAnimStream::SFragDecode *"));
  }
}

CCharInfo::SStreamFragDecodeData* CCharInfo::SStreamFragDecodeData::Load(CDataStream& in) {
  const int count = in.ReadInt32();
  SStreamFragDecodeData* const data = New(count);
  for (int i = 0; i < count; ++i) {
    data->mFrags[i] = NAnimStream::SFragDecode::Load(in);
  }
  return data;
}

CCharInfo::SStreamFragDecodeData* CCharInfo::SStreamFragDecodeData::New(int count) {
  SStreamFragDecodeData* const data = NEW SStreamFragDecodeData(count);
  CBasics::FastZeroMemory(data->mFrags, count * long(sizeof(NAnimStream::SFragDecode*)));
  return data;
}

CCharInfo::SStreamFragDecodeData::~SStreamFragDecodeData() {
  if (mCount > 0) {
    for (int i = 0; i < mCount; ++i) {
      delete mFrags[i];
    }
    operator delete(mFrags);
  }
}

void CCharInfo::SStreamFragDecodeData::PutTo(COutputStream& out) const {
  out.WriteInt32(mCount);
  for (int i = 0; i < mCount; ++i) {
    mFrags[i]->PutTo(out);
  }
}

CCharInfo::SStreamConstData::SStreamConstData(int count) : mCount(count) {
  mPools = static_cast< NAnimComp::SConstPool** >(
      AllocBytes(size_t(uint(count)) * sizeof(NAnimComp::SConstPool*), "NAnimComp::SConstPool *"));
}

CCharInfo::SStreamConstData* CCharInfo::SStreamConstData::Load(CDataStream& in) {
  const int count = in.ReadInt32();
  SStreamConstData* const data = New(count);
  for (int i = 0; i < count; ++i) {
    data->mPools[i] = NAnimComp::SConstPool::Load(in);
  }
  return data;
}

CCharInfo::SStreamConstData* CCharInfo::SStreamConstData::New(int count) {
  SStreamConstData* const data = NEW SStreamConstData(count);
  CBasics::FastZeroMemory(data->mPools, count * long(sizeof(NAnimComp::SConstPool*)));
  return data;
}

CCharInfo::SStreamConstData::~SStreamConstData() {
  for (uint i = 0; i < mCount; ++i) {
    delete mPools[i];
  }
  operator delete(mPools);
}

void CCharInfo::SStreamConstData::PutTo(COutputStream& out) const {
  out.WriteUint32(mCount);
  for (uint i = 0; i < mCount; ++i) {
    mPools[i]->PutTo(out);
  }
}

CCharInfo::STransData::STransData(short transitionCount, short fadeCount, short targetCount, short fadeTargetCount,
                                  short defaultTarget, short defaultFade, short phaseTimeCount, short idCount)
: mTransitionCount(transitionCount)
, mFadeCount(fadeCount)
, mTargetCount(targetCount)
, mFadeTargetCount(fadeTargetCount)
, mTransitionsOffset(sizeof(STransData))
, mFadesOffset(mTransitionsOffset + transitionCount * int(sizeof(CAnimTrans*)))
, mTargetsOffset(mFadesOffset + fadeCount * int(sizeof(CAnimTransFade)))
, mFadeTargetsOffset(mTargetsOffset + targetCount * int(sizeof(CAnimTransTarget)))
, mDefaultTarget(defaultTarget)
, mDefaultFade(defaultFade)
, mPhaseTimeCount(phaseTimeCount)
, mPhaseTimesOffset(mFadeTargetsOffset + fadeTargetCount * int(sizeof(CAnimFadeTarget)))
, mIdCount(idCount)
, mIdsOffset(mPhaseTimesOffset + phaseTimeCount * int(sizeof(float))) {}

CCharInfo::STransData::~STransData() {
  CAnimTrans** const transitions = GetTransitions();
  for (int i = 0; i < mTransitionCount; ++i) {
    if (CAnimTrans* transition = transitions[i]) {
      transitions[i] = nullptr;
      delete transition;
    }
  }
  CAnimTransTarget* const targets = GetTargets();
  for (int i = 0; i < mTargetCount; ++i) {
    targets[i].~CAnimTransTarget();
  }
}

CCharInfo::STransData* CCharInfo::STransData::New(short transitionCount, short fadeCount, short targetCount,
                                                  short fadeTargetCount, short defaultTarget, short defaultFade,
                                                  short phaseTimeCount, short idCount) {
  const int size = int(sizeof(STransData)) + transitionCount * int(sizeof(CAnimTrans*)) +
                   fadeCount * int(sizeof(CAnimTransFade)) + targetCount * int(sizeof(CAnimTransTarget)) +
                   fadeTargetCount * int(sizeof(CAnimFadeTarget)) + phaseTimeCount * int(sizeof(float)) +
                   idCount * int(sizeof(CGuid));
  return new (AllocBytes(size)) STransData(transitionCount, fadeCount, targetCount, fadeTargetCount, defaultTarget,
                                           defaultFade, phaseTimeCount, idCount);
}

CCharInfo::STransData* CCharInfo::STransData::Load(CDataStream& in) {
  const short transitionCount = in.ReadUInt16();
  const short fadeCount = in.ReadUInt16();
  const short targetCount = in.ReadUInt16();
  const short fadeTargetCount = in.ReadUInt16();
  const short defaultTarget = in.ReadInt16();
  const short defaultFade = in.ReadInt16();
  const short phaseTimeCount = in.ReadInt16();
  const short idCount = in.ReadInt16();
  STransData* const data = New(transitionCount, fadeCount, targetCount, fadeTargetCount, defaultTarget, defaultFade,
                               phaseTimeCount, idCount);
  data->ReadIntoMemory(in);
  return data;
}

void CCharInfo::STransData::ReadIntoMemory(CDataStream& in) {
  CAnimTrans** const transitions = GetTransitions();
  for (int i = 0; i < mTransitionCount; ++i) {
    transitions[i] = CAnimTrans::Load(in);
  }
  CAnimTransFade* const fades = GetFades();
  for (int i = 0; i < mFadeCount; ++i) {
    new (&fades[i]) CAnimTransFade(in);
  }
  CAnimTransTarget* const targets = GetTargets();
  for (int i = 0; i < mTargetCount; ++i) {
    new (&targets[i]) CAnimTransTarget(in);
  }
  CAnimFadeTarget* const fadeTargets = GetFadeTargets();
  for (int i = 0; i < mFadeTargetCount; ++i) {
    new (&fadeTargets[i]) CAnimFadeTarget(in);
  }
  float* const phaseTimes = GetPhaseTimes();
  for (int i = 0; i < mPhaseTimeCount; ++i) {
    phaseTimes[i] = in.ReadReal32();
  }
  CGuid* const ids = GetIds();
  for (int i = 0; i < mIdCount; ++i) {
    ids[i] = in.ReadGuid();
  }
}

CCharInfo::~CCharInfo() {
  if (SChannel* channels = mChannels.release()) {
    for (uint i = 0; i < mChannelCount; ++i) {
      channels[i].~SChannel();
    }
    CMemory::Free(channels);
  }
  if (CAnim** anims = mAnims) {
    mAnims = nullptr;
    for (uint i = 0; i < mAnimationCount; ++i) {
      if (CAnim* anim = anims[i]) {
        anims[i] = nullptr;
        CAnim::intrusive_dec_ref(anim);
      }
    }
    operator delete(anims);
  }
  if (SAnchorInfo* anchors = mAnchors) {
    mAnchors = nullptr;
    operator delete(anchors);
  }
  if (SModelNode* models = mModels) {
    mModels = nullptr;
    for (uint i = 0; i < mModelCount; ++i) {
      models[i].~SModelNode();
    }
    operator delete(models);
  }
  mSubChars.reset();
  mComplexData.reset();
  mEnumData.reset();
  if (SAnimParamNode** params = mAnimParams) {
    mAnimParams = nullptr;
    for (uint i = 0; i < mAnimParamCount; ++i) {
      delete params[i];
      params[i] = nullptr;
    }
    operator delete(params);
  }
  if (CGuid* ids = mAnimIds) {
    mAnimIds = nullptr;
    mAnimLegacyIds = nullptr;
    operator delete(ids);
  }
  if (mNext != nullptr) {
    delete mNext;
    mNext = nullptr;
  }
}

CCharInfo::CCharInfo(CDataStream& in, const CObjectId& id)
: mNames(CPooledNameData::Load(in))
, mModelCount(0)
, mSubCharCount(0)
, mChannelCount(0)
, mAnchorCount(0)
, mAnimationCount(0)
, mAnimParamCount(0)
, mAnimNames(0)
, mAnims(nullptr)
, mAnchors(nullptr)
, mModels(nullptr)
, mAnimParams(nullptr)
, mId(id)
, mNext(nullptr)
, mAnimIds(nullptr)
, mAnimLegacyIds(nullptr) {
  CPooledNameDataStreamContext nameContext(*mNames, in);
  CDataStreamCharInfoContext infoContext(*this, in);

  mPoseInfo.reset(SPoseInfo::Load(in));
  mAnimContext.reset(SAnimContext::Load(in));
  mAbsContext.reset(SAbsContext::Load(in));
  mRenderContext.reset(SRenderContext::Load(in));
  mChannels.reset(SChannel::Load(in));
  mModelCount = in.ReadUInt8();
  mChannelCount = in.ReadUInt8();
  mAnchorCount = in.ReadUInt8();
  mAnimationCount = in.ReadUInt16();
  mAnimParamCount = in.ReadUInt16();
  if (in.ReadBool()) {
    mFragDecodeData.reset(SStreamFragDecodeData::Load(in));
  }
  if (in.ReadBool()) {
    mConstData.reset(SStreamConstData::Load(in));
  }
  mAnimNames = in.ReadInt16();
  if (mAnimationCount != 0) {
    mAnims = static_cast< CAnim** >(AllocBytes(mAnimationCount * sizeof(CAnim*), "CAnim *"));
    for (uint i = 0; i < mAnimationCount; ++i) {
      mAnims[i] = CAnim::Load(in);
    }
  }
  mAnchors = static_cast< SAnchorInfo* >(AllocBytes(mAnchorCount * sizeof(SAnchorInfo), "SAnchorInfo"));
  for (uint i = 0; i < mAnchorCount; ++i) {
    new (&mAnchors[i]) SAnchorInfo(in);
  }
  mModels = static_cast< SModelNode* >(AllocBytes(mModelCount * sizeof(SModelNode), "SModelNode"));
  for (uint i = 0; i < mModelCount; ++i) {
    new (&mModels[i]) SModelNode(in);
  }
  mSubChars.reset(SSubCharData::Load(in));
  if (mSubChars.get() != nullptr) {
    mSubCharCount = mSubChars->mCount;
  }
  mComplexData.reset(SComplexDataSet::Load(in));
  mEnumData.reset(SEnumDataSet::Load(in));
  if (mAnimParamCount != 0) {
    mAnimParams = static_cast< SAnimParamNode** >(AllocBytes(mAnimParamCount * sizeof(SAnimParamNode*), "SAnimParamNode *"));
    for (uint i = 0; i < mAnimParamCount; ++i) {
      mAnimParams[i] = NEW SAnimParamNode(in);
    }
  }
  if (mAnimationCount != 0) {
    void* const ids = AllocBytes(mAnimationCount * (sizeof(CGuid) + sizeof(uint)));
    mAnimIds = static_cast< CGuid* >(ids);
    mAnimLegacyIds = reinterpret_cast< uint* >(mAnimIds + mAnimationCount);
    for (uint i = 0; i < mAnimationCount; ++i) {
      mAnimIds[i] = in.ReadGuid();
    }
    for (uint i = 0; i < mAnimationCount; ++i) {
      mAnimLegacyIds[i] = in.ReadUint32();
    }
  }
  if (in.ReadBool()) {
    ReadOldObject(in, mCollision);
  }
  if (in.ReadBool()) {
    mEffects.reset(CEffectSet::Load(in));
  }
  if (in.ReadBool()) {
    mEvents.reset(CActionData::Load(in));
  }
  if (in.ReadBool()) {
    mTransData.reset(STransData::Load(in));
  }
  if (in.ReadBool()) {
    mEventStreams.reset(CEventStreamDataSet::Load(in));
    if (mEventStreams.get() != nullptr) {
      InitAnimEventStreams();
    }
  }
  if (mTransData.get() != nullptr) {
    InitAnimTransTargets();
  }
}

void CCharInfo::InitAnimEventStreams() {
  for (int i = 0; i < mEventStreams->GetCount(); ++i) {
    const CEventStreamDataSet::SNode* const node = mEventStreams->GetNode(i);
    mAnims[node->mAnim]->SetEventStream(node->GetStream());
  }
}

void CCharInfo::InitAnimTransTargets() {
  const CAnimTransTarget* const targets = mTransData->GetTargets();
  const CAnimTransFade* const fades = mTransData->GetFades();
  const CAnimFadeTarget* const fadeTargets = mTransData->GetFadeTargets();
  const short defaultTarget = mTransData->mDefaultTarget;
  const short defaultFade = mTransData->mDefaultFade;
  for (uint i = 0; i < mAnimationCount; ++i) {
    mAnims[i]->SetTransition(&targets[defaultTarget]);
    mAnims[i]->SetFade(&fades[defaultFade]);
  }
  for (int i = 0; i < mTransData->mTargetCount; ++i) {
    if (targets[i].GetAnim() != -1) {
      mAnims[targets[i].GetAnim()]->SetTransition(&targets[i]);
    }
  }
  for (int i = 0; i < mTransData->mFadeTargetCount; ++i) {
    if (fadeTargets[i].GetAnim() != -1) {
      mAnims[fadeTargets[i].GetAnim()]->SetFade(&fades[fadeTargets[i].GetFade()]);
    }
  }
}

bool CCharInfo::LockAllTokens(IObjectStore& store, const CObjectId& id) {
  for (CCharInfo* info = this; info != nullptr; info = info->mNext) {
    for (uint i = 0; i < info->mModelCount; ++i) {
      const SModelNode& model = info->mModels[i];
      if (model.mModel.get() == nullptr) {
        model.SetModel(NEW CToken(store.GetObj(CObjectTag('SMDL', model.mModelId, id, nullptr))));
      }
      model.mModel->Lock();
    }
    if (info->mEffects.get() != nullptr) {
      info->mEffects->LockTokens(store, id);
    }
  }
  return true;
}

rstl::auto_ptr< CCharInfo > CCharInfo::Load(CDataStream& in, IObjectStore* store, const CObjectId& id, bool lock) {
  const uchar count = in.ReadUInt8();
  CCharInfo* first;
  {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(CMemory::GetOverrideAllocationHint() | 0x400));
    first = NEW CCharInfo(in, id);
    CCharInfo* last = first;
    for (int i = 1; i < count; ++i) {
      CCharInfo* const next = NEW CCharInfo(in, id);
      last->mNext = next;
      last = next;
    }
  }
  if (store != nullptr && lock) {
    first->LockAllTokens(*store, id);
  }
  return rstl::auto_ptr< CCharInfo >(first);
}

bool CCharInfo::InitConstData() {
  bool all = true;
  for (uint i = 0; i < mAnimationCount; ++i) {
    CAnim* const anim = mAnims[i];
    if (anim->GetType() == NAnim::kAT_Stream) {
      all &= static_cast< CAnimCompStream* >(anim)->InitConstData(*this);
    }
  }
  return all;
}

rstl::optional_object< int > CCharInfo::GetAnimIdByNameHash(uint name) const {
  if (const NamedPool::CNameSet* names = GetAnimNames()) {
    return names->FindIdxByHash(name);
  }
  return rstl::optional_object< int >();
}

static inline rstl::optional_object< int > IdxIf(bool found, int idx) {
  return found ? rstl::optional_object< int >(idx) : rstl::optional_object< int >();
}

rstl::optional_object< int > CCharInfo::GetAnimIdByNamePrefix(const rstl::string& prefix) const {
  uint i = 0;
  for (; i < mAnimationCount; ++i) {
    if (CStringExtras::BeginsWith(mAnims[i]->GetName().GetStr().GetString(), prefix)) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetAnimIdxByGuid(const CGuid& id) const {
  uint i = 0;
  for (; i < mAnimationCount; ++i) {
    if (mAnimIds[i] == id) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetAnimIdxByLegacyId(uint id) const {
  uint i = 0;
  for (; i < mAnimationCount; ++i) {
    if (mAnimLegacyIds[i] == id) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

const CAnim* CCharInfo::GetAnimByGuid(const CGuid& id) const {
  for (uint i = 0; i < mAnimationCount; ++i) {
    if (mAnimIds[i] == id) {
      return mAnims[i];
    }
  }
  return nullptr;
}

const CGuid& CCharInfo::GetAnimGuidByIdx(int idx) const {
  return idx >= 0 && idx < mAnimationCount ? mAnimIds[idx] : CGuid::skInvalidGuidBase;
}

const CPooledName* CCharInfo::GetAnimNameById(int idx) const {
  return idx >= 0 && idx < mAnimationCount ? &mAnims[idx]->GetName() : nullptr;
}

const CAnim* CCharInfo::GetAnimByIdx(int idx) const {
  return idx >= 0 && idx < mAnimationCount ? mAnims[idx] : nullptr;
}

const CAnim* CCharInfo::GetStreamByName(const CStringHashedCase& name) const {
  const rstl::optional_object< int > idx = GetAnimIdByNameHash(name.GetHash());
  return idx.valid() ? mAnims[*idx] : nullptr;
}

rstl::optional_object< double > CCharInfo::GetAnimDurationNative(const CChar& chr, int anim) const {
  const CAnim* const found = GetAnimByIdx(anim);
  return found != nullptr ? rstl::optional_object< double >(found->GetNativeDuration(chr)) : rstl::optional_object< double >();
}

uint CCharInfo::GetReadVersion() { return NAssetTypesList::query_asset_type_info_by_type('CHPR')->mVersion; }

uint CCharInfo::GetWriteVersion() { return NAssetTypesList::query_asset_type_info_by_type('CHPR')->mWriterVersion; }

bool CCharInfo::ValidateVersion(CDataStream& in) {
  const ushort magic = in.ReadUInt16();
  const uchar readVersion = in.ReadUInt8();
  const uchar writeVersion = in.ReadUInt8();
  const CAssetHeaderExt header(magic, readVersion, writeVersion);
  const uchar ourReadVersion = GetReadVersion();
  return header.ValidateAgainst(CAssetHeaderExt(CAssetHeaderExt::kMagic, ourReadVersion, GetWriteVersion()));
}

// Adds an asset unless it is there already.
static inline void AddTag(rstl::vector< CObjectTag >& tags, uint type, const CObjectId& id, const CObjectId& requester) {
  const CObjectTag tag(type, id, requester, nullptr);
  for (rstl::vector< CObjectTag >::const_iterator it = tags.begin(); it != tags.end(); ++it) {
    if (it->GetId() == tag.GetId()) {
      return;
    }
  }
  tags.push_back(tag);
}

bool CCharInfo::GenerateDependencies(rstl::vector< CObjectTag >& tags, const CObjectId& id) const {
  tags.reserve(tags.size() + mModelCount);
  for (uint i = 0; i < mModelCount; ++i) {
    AddTag(tags, 'SMDL', mModels[i].mModelId, id);
  }
  if (mEffects.get() != nullptr) {
    for (int i = 0; i < mEffects->GetEffectCount(); ++i) {
      const SResTag& tag = *mEffects->GetTagByIdx(i);
      AddTag(tags, tag.mType, tag.mId, id);
    }
  }
  return true;
}

rstl::optional_object< int > CCharInfo::GetModelIdxByNameHash(uint name) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mName.GetHash() == name) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetModelIdxByNameHashCRC(uint name) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mNameCRC == name) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetModelIdxByName(const CStringHashedCase& name) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mName.GetStr().GetHash() == name.GetHash()) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetModelIdxById(const CGuid& id) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mId == id) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetModelIdxByIdHash(uint id) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mIdCRC == id) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

rstl::optional_object< int > CCharInfo::GetModelIdxByObjId(const CGuid& id) const {
  uint i = 0;
  for (; i < mModelCount; ++i) {
    if (mModels[i].mModelId == id) {
      return IdxIf(true, i);
    }
  }
  return IdxIf(false, i);
}

const CAnimTrans* CCharInfo::GetTransition(int idx) const { return mTransData->GetTransitions()[idx]; }

const NAnimStream::SFragDecode* CCharInfo::GetFragDecode(int idx) const { return mFragDecodeData->mFrags[idx]; }

const CCharInfo::SSubChar* CCharInfo::GetSubCharById(const CGuid& id) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    const SSubChar* const subChar = mSubChars->mSubChars[i];
    if (subChar->mId == id) {
      return subChar;
    }
  }
  return nullptr;
}

int CCharInfo::GetSubCharIdxById(const CGuid& id) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    if (mSubChars->mSubChars[i]->mId == id) {
      return i;
    }
  }
  return -1;
}

int CCharInfo::GetSubCharIdxByCRC32(uint name) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    if (CCRC32::CalculateOnString(mSubChars->mSubChars[i]->mName.c_str(), uint(-1)) == name) {
      return i;
    }
  }
  return -1;
}

int CCharInfo::GetSubCharIdxByName(const CStringHashedCase& name) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    if (mSubChars->mSubChars[i]->mName.GetStr().GetHash() == name.GetHash()) {
      return i;
    }
  }
  return -1;
}

const CCharInfo::SSubChar* CCharInfo::GetSubCharByName(const CStringHashedCase& name) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    const SSubChar* const subChar = mSubChars->mSubChars[i];
    if (subChar->mName.GetStr().GetHash() == name.GetHash()) {
      return subChar;
    }
  }
  return nullptr;
}

const CCharInfo::SSubChar* CCharInfo::GetSubCharByName_CaseInsensitive(const rstl::string& name) const {
  for (uint i = 0; i < mSubCharCount; ++i) {
    const SSubChar* const subChar = mSubChars->mSubChars[i];
    if (CStringExtras::EquateCaseInsensitive(subChar->mName.GetStr().GetString(), name)) {
      return subChar;
    }
  }
  return nullptr;
}

const CCharInfo::SSubChar* CCharInfo::GetDefaultSubChar() const {
  const short idx = mSubChars->mDefault;
  return idx >= 0 ? mSubChars->mSubChars[idx] : nullptr;
}

bool CCharInfo::HasMovement() const { return mPoseInfo->mHasMovement; }

const CCharInfo::SChannel* CCharInfo::GetChannelByName(const CStringHashedCase& name) const {
  const SChannel* channel = mChannels.get();
  for (int i = 0; i < mChannelCount; ++i, ++channel) {
    const CStringHashedCase& channelName = channel->mName.GetStr();
    if (channelName.GetHash() == name.GetHash() && channelName.GetString() == name.GetString()) {
      return channel;
    }
  }
  return nullptr;
}

CAnimRenderDataRef CCharInfo::AllocRenderData(const CCharPose& pose, const CAnimRenderDataRef& previous) const {
  return CAnimRenderDataRef(AllocRenderData_Internal(pose, previous));
}

// Goes on with what was worked out for the same pose, if it is still there.
CAnimRenderData* CCharInfo::AllocRenderData_Internal(const CCharPose& pose, const CAnimRenderDataRef& previous) const {
  const SRenderContext& context = *mRenderContext;
  const int boneCount = context.mBoneCount;
  const int dwordCount = context.mDwordCount;
  const int stateWordCount = (context.mStateCount + 31) >> 5;
  bool changed = true;
  if (previous.Get() != nullptr && previous.Get()->GetCounter() == ushort(pose.GetCounter())) {
    CAnimRenderMemCounter* const memory = CAnimRenderMemRef(previous.Get()->GetMemory()).Get();
    changed = false;
    if (memory != nullptr) {
      return mRenderPool.AllocData(memory, boneCount, stateWordCount, dwordCount);
    }
  }
  CAnimRenderMem* const memory = mRenderPool.AllocMem((stateWordCount + dwordCount) * int(sizeof(uint)) + boneCount * int(sizeof(CTransform4f)));
  CAnimRenderData* const data = mRenderPool.AllocData(memory, boneCount, stateWordCount, dwordCount);
  if (changed) {
    data->SetCounter(ushort(pose.GetCounter()));
    CAnimFragData* const* const absolute = pose.GetSpace(CCharPose::kS_Absolute);
    CTransform4f* const bones = data->Bones();
    for (int i = 0; i < boneCount; ++i) {
      bones[i] = *CCharPose::GetValue< CTransform4f, 8 >(absolute, context.mBones[i]) * context.mAbsInv[i];
    }
    for (int i = 0; i < dwordCount; ++i) {
      data->Dwords()[i] = *CCharPose::GetValue< uint, 4 >(absolute, context.mDwords[i]);
    }
    for (int i = 0; i < stateWordCount; ++i) {
      data->States()[i] = 0;
    }
    uchar* const states = reinterpret_cast< uchar* >(data->States());
    for (uint i = 0; i < context.mStateCount; ++i) {
      const ushort node = context.mStates[i];
      const uint word = *static_cast< const uint* >(absolute[node & 0x1f]->GetData());
      states[i >> 3] |= (word >> (node >> 5) & 1) << (i & 7);
    }
  }
  return data;
}

const uchar* CCharInfo::GetComplexOpForNodeId(uint node) const { return mComplexData->FindComplex(node); }

const CCharInfo::SIdSet* CCharInfo::GetIdSetForNodeId(uint node) const { return mEnumData->FindIdSet(node); }

void CCharInfo::ReleaseResources() const {
  for (uint i = 0; i < mModelCount; ++i) {
    mModels[i].SetModel(nullptr);
  }
  if (mEffects.get() != nullptr) {
    mEffects->ReleaseTokens();
  }
}

CDataStreamCharInfoContext::CDataStreamCharInfoContext(CCharInfo& info, CDataStream& stream)
: CDataStreamContext(sDataContextId, stream), mInfo(info) {}

const CFactoryFnReturn FCharInfo(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                 IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CAssetHeaderExt header(in);
  const uchar readVersion = uchar(NAssetTypesList::query_asset_type_info_by_type('CHPR')->mVersion);
  const CAssetHeaderExt expected(CAssetHeaderExt::kMagic, readVersion,
                                 uchar(NAssetTypesList::query_asset_type_info_by_type('CHPR')->mWriterVersion));
  const CAssetInputStreamEndianScope scope(in, header, expected);
  header.ValidateAgainst(expected);
  const ulong position = in.GetReadPosition();
  CDataStream stream(data.get() + position, long(size) - long(position));
  rstl::auto_ptr< CCharInfo > info = CCharInfo::Load(stream, store, tag.GetRequester(), CFileBasics::GetFileConfiguration() != CFileBasics::kFC_NoFiles);
  if (info.get() == nullptr) {
    return rstl::auto_ptr< IObj >();
  }
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CCharInfo >(info.owns() ? info.release() : nullptr));
}

extern const SFactoryDefinition FCharInfoFactoryDef;
const SFactoryDefinition FCharInfoFactoryDef = {&FCharInfo, 0, 'CHPR'};

CDataStreamCharInfoContext::~CDataStreamCharInfoContext() {}
