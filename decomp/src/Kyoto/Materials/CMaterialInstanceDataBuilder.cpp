#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/construct.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"

// None of the names in here are in the game; it has these classes in an unnamed namespace.
namespace {

enum EPieceType {
  kPT_Int,
  kPT_Float,
  kPT_Int4,
  kPT_Color,
  kPT_Matrix4,
  kPT_TextureRaw,
  kPT_TextureToken,
  kPT_Complex,
  kPT_Count
};

static const ushort kNoPiece = 0xffff;

// A piece as it waits in the builder's memory. Its place is where it is in there.
struct SPiece {
  SPiece(EMaterialDataId id, EPieceType type) : mId(id), mType(type), mNext(kNoPiece), mOffset(0) {}
  virtual ~SPiece() {}

  EMaterialDataId mId;
  short mType;
  ushort mNext;   // place of the one that was added after it
  ushort mOffset; // in the finished block
};

template < typename T, EPieceType Type >
struct TPiece : SPiece {
  TPiece(EMaterialDataId id, const T& value) : SPiece(id, Type), mValue(value) {}

  T mValue;
};

typedef TPiece< int, kPT_Int > SIntPiece;
typedef TPiece< float, kPT_Float > SFloatPiece;
typedef TPiece< CVector4i, kPT_Int4 > SInt4Piece;
typedef TPiece< CColor4f, kPT_Color > SColorPiece;
typedef TPiece< CMatrix4f, kPT_Matrix4 > SMatrix4Piece;

struct SSamplerInfo {
  SSamplerInfo(const rstl::rc_ptr< CGraphicsTextureSampler >& sampler, uint texCoordIndex)
  : mSampler(sampler), mTexCoordIndex(texCoordIndex) {}

  rstl::rc_ptr< CGraphicsTextureSampler > mSampler;
  uint mTexCoordIndex;
};

// At most one of the two says how the texture is read.
struct STextureRawPiece : SPiece {
  STextureRawPiece(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture)
  : SPiece(id, kPT_TextureRaw), mTexture(texture) {}
  STextureRawPiece(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                   const STextureUsageInfo& usage)
  : SPiece(id, kPT_TextureRaw), mTexture(texture), mUsage(usage) {}
  STextureRawPiece(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                   const SSamplerInfo& sampler)
  : SPiece(id, kPT_TextureRaw), mTexture(texture), mSampler(sampler) {}

  rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  rstl::optional_object< STextureUsageInfo > mUsage;
  rstl::optional_object< SSamplerInfo > mSampler;
};
CHECK_SIZEOF(STextureRawPiece, 0x68);

struct STextureTokenPiece : SPiece {
  STextureTokenPiece(EMaterialDataId id, TCachedToken< CGraphicsTextureToken >&& texture,
                     const STextureUsageInfo& usage)
  : SPiece(id, kPT_TextureToken), mTexture(rstl::move(texture)), mUsage(usage) {}

  TCachedToken< CGraphicsTextureToken > mTexture;
  STextureUsageInfo mUsage;
};
CHECK_SIZEOF(STextureTokenPiece, 0x50);

struct SComplexPiece : SPiece {
  SComplexPiece(rstl::single_ptr< CMaterialData >&& data)
  : SPiece(data->GetId(), kPT_Complex), mData(rstl::move(data)) {}

  rstl::single_ptr< CMaterialData > mData;
};
CHECK_SIZEOF(SComplexPiece, 0x20);

// A single value.
template < typename T >
class TSingleValueBase : public CMaterialInstanceData_NullImplementation {
public:
  TSingleValueBase(const CGuid& type, TMaterialFlags flags, EMaterialDataId id, const T& value)
  : CMaterialInstanceData_NullImplementation(type, flags), mId(id), mValue(value) {
    mDataMask.Add(TMaterialDataMask(id));
  }
  bool IsReady() const override { return true; }

protected:
  inline const T* Find(EMaterialDataId id) const { return mId == id ? &mValue : nullptr; }

  EMaterialDataId mId;
  T mValue;
};

class CSingleInt : public TSingleValueBase< int > {
public:
  using TSingleValueBase::TSingleValueBase;
  const int* GetInt(EMaterialDataId id) const override { return Find(id); }
};
CHECK_SIZEOF(CSingleInt, 0x28);

class CSingleFloat : public TSingleValueBase< float > {
public:
  using TSingleValueBase::TSingleValueBase;
  const float* GetScalar(EMaterialDataId id) const override { return Find(id); }
};
CHECK_SIZEOF(CSingleFloat, 0x28);

class CSingleInt4 : public TSingleValueBase< CVector4i > {
public:
  using TSingleValueBase::TSingleValueBase;
  const CVector4i* GetInt4(EMaterialDataId id) const override { return Find(id); }
};
CHECK_SIZEOF(CSingleInt4, 0x38);

class CSingleColor : public TSingleValueBase< CColor4f > {
public:
  using TSingleValueBase::TSingleValueBase;
  const CColor4f* GetColor(EMaterialDataId id) const override { return Find(id); }
};
CHECK_SIZEOF(CSingleColor, 0x38);

class CSingleMatrix4 : public TSingleValueBase< CMatrix4f > {
public:
  using TSingleValueBase::TSingleValueBase;
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const override { return Find(id); }
};
CHECK_SIZEOF(CSingleMatrix4, 0x68);

enum EEntryKind {
  kEK_Value,  // the value itself
  kEK_Object, // a CMaterialData
  kEK_Pointer // to one that is ours
};

struct SEntry {
  SEntry(EMaterialDataId id, uint offset, uint kind) : mId(ushort(id)), mOffset(ushort(offset)), mKind(ushort(kind)) {}

  ushort mId;
  ushort mOffset : 14; // from the beginning of the block
  ushort mKind : 2;
};
CHECK_SIZEOF(SEntry, 4);

struct SEntryIdLess {
  inline bool operator()(const SEntry& entry, int id) const { return entry.mId < id; }
  inline bool operator()(int id, const SEntry& entry) const { return id < entry.mId; }
};

// All in one block of memory: this, the list of what there is, by id, then the pieces, by type.
class CPackedData : public CMaterialInstanceData {
public:
  CPackedData(const CGuid& type, TMaterialFlags flags, const TMaterialDataMask& mask, uint count)
  : CMaterialInstanceData(type, flags), mEntries(sizeof(CPackedData)), mReady(false), mCount(ushort(count)) {
    mDataMask.Add(mask);
  }
  ~CPackedData() override {
    for (const SEntry *it = Begin(), *end = End(); it != end; ++it) {
      switch (it->mKind) {
      case kEK_Object:
        At< CMaterialData >(*it)->~CMaterialData();
        break;
      case kEK_Pointer:
        delete *At< CMaterialData* >(*it);
        break;
      default:
        break;
      }
    }
  }
  bool IsReady() const override {
    if (mReady) {
      return true;
    }
    for (const SEntry *it = Begin(), *end = End(); it != end; ++it) {
      switch (it->mKind) {
      case kEK_Object:
        if (!At< CMaterialData >(*it)->IsReady()) {
          return false;
        }
        break;
      case kEK_Pointer:
        if (!(*At< CMaterialData* >(*it))->IsReady()) {
          return false;
        }
        break;
      default:
        break;
      }
    }
    mReady = true;
    return mReady;
  }
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override {
    return Find< CMaterialTextureData >(id);
  }
  const CMaterialData* GetComplexData(EMaterialDataId id) const override { return FindPointer(id); }
  const CMaterialData* GetDebugData(EMaterialDataId id) const override { return FindPointer(id); }
  const CColor4f* GetColor(EMaterialDataId id) const override { return Find< CColor4f >(id); }
  const float* GetScalar(EMaterialDataId id) const override { return Find< float >(id); }
  const int* GetInt(EMaterialDataId id) const override { return Find< int >(id); }
  const CVector4i* GetInt4(EMaterialDataId id) const override { return Find< CVector4i >(id); }
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const override { return Find< CMatrix4f >(id); }

private:
  inline const SEntry* Begin() const {
    return reinterpret_cast< const SEntry* >(reinterpret_cast< const uchar* >(this) + mEntries);
  }
  inline const SEntry* End() const { return Begin() + mCount; }
  template < typename T >
  inline T* At(const SEntry& entry) const {
    return reinterpret_cast< T* >(const_cast< uchar* >(reinterpret_cast< const uchar* >(this)) + entry.mOffset);
  }
  template < typename T >
  inline const T* Find(EMaterialDataId id) const {
    if (!GetDataMask().Has(id)) {
      return nullptr;
    }
    return At< const T >(*rstl::binary_find(Begin(), End(), int(id), SEntryIdLess()));
  }
  inline const CMaterialData* FindPointer(EMaterialDataId id) const {
    const CMaterialData* const* data = Find< const CMaterialData* >(id);
    return data != nullptr ? *data : nullptr;
  }

  ushort mEntries : 15; // where the list begins
  mutable ushort mReady : 1;
  ushort mCount;
};
CHECK_SIZEOF(CPackedData, 0x28);

struct SPieceRef {
  EMaterialDataId mId;
  ushort mPlace;

  inline bool operator<(const SPieceRef& other) const { return mId < other.mId; }
};
CHECK_SIZEOF(SPieceRef, 8);

inline ulong align_up(ulong value, ulong alignment) { return (value + alignment - 1) & ulong(-long(alignment)); }

typedef rstl::growable_reserved_vector< uchar, 1024 > TMemory;

// Returns the place, which stays right when the memory moves.
ulong allocate(TMemory& memory, ulong alignment, ulong size) {
  const ulong place = align_up(ulong(long(memory.size())), alignment);
  const ulong end = place + size;
  rstl::reserve_by_doubling(memory, end, end - ulong(long(memory.size())));
  memory.resize_uninitialized(int(end));
  return place;
}

inline SPiece* piece_at(TMemory& memory, ulong place) { return reinterpret_cast< SPiece* >(memory.data() + place); }

inline SPiece* next_piece(TMemory& memory, const SPiece& piece) {
  return piece.mNext == kNoPiece ? nullptr : piece_at(memory, piece.mNext);
}

template < typename T, typename... Args >
inline void add_piece(TMemory& memory, ulong& last, uint& count, Args&&... args) {
  const ulong place = allocate(memory, 8, sizeof(T));
  new (static_cast< void* >(memory.data() + place)) T(rstl::forward< Args >(args)...);
  if (count != 0) {
    piece_at(memory, last)->mNext = ushort(place);
    last = ushort(place);
    ++count;
  } else {
    count = 1;
  }
}

template < typename T, typename Piece >
inline CMaterialInstanceData* build_single(const CGuid& type, TMaterialFlags flags, const SPiece& piece) {
  return new ("NA", nullptr) T(type, flags, piece.mId, static_cast< const Piece& >(piece).mValue);
}

rstl::single_ptr< CMaterialInstanceData > build_single(const CGuid& type, TMaterialFlags flags, const SPiece& piece) {
  CMaterialInstanceData* data = nullptr;
  switch (piece.mType) {
  case kPT_Int:
    data = build_single< CSingleInt, SIntPiece >(type, flags, piece);
    break;
  case kPT_Float:
    data = build_single< CSingleFloat, SFloatPiece >(type, flags, piece);
    break;
  case kPT_Int4:
    data = build_single< CSingleInt4, SInt4Piece >(type, flags, piece);
    break;
  case kPT_Color:
    data = build_single< CSingleColor, SColorPiece >(type, flags, piece);
    break;
  case kPT_Matrix4:
    data = build_single< CSingleMatrix4, SMatrix4Piece >(type, flags, piece);
    break;
  default:
    break;
  }
  return rstl::single_ptr< CMaterialInstanceData >(data);
}

// Where the pieces of one type go.
struct STypeBlock {
  ulong mAlignment;
  ulong mSize;
};

template < typename T >
inline STypeBlock block_of(uint count) {
  const STypeBlock block = {alignof(T), sizeof(T) * count};
  return block;
}

template < typename T >
inline T* place_for(uchar* memory, const ulong* starts, const STypeBlock* blocks, rstl::reserved_vector< uchar, 8 >& done,
                    int type) {
  return reinterpret_cast< T* >(memory + align_up(starts[type], blocks[type].mAlignment)) + done[type];
}

} // namespace

NMaterialInstanceDataBuilder::SData::SData() : mLast(0), mCount(0), mFinalized(false) {}

CMaterialInstanceDataBuilder::CMaterialInstanceDataBuilder() {}

CMaterialInstanceDataBuilder::~CMaterialInstanceDataBuilder() {
  if (mPieces.mCount != 0) {
    for (SPiece* piece = piece_at(mPieces.mMemory, 0); piece != nullptr;) {
      SPiece* next = next_piece(mPieces.mMemory, *piece);
      piece->~SPiece();
      piece = next;
    }
  }
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddFloat(EMaterialDataId id, float value) {
  add_piece< SFloatPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, value);
  return *this;
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddInt(EMaterialDataId id, int value) {
  add_piece< SIntPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, value);
  return *this;
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddColor(EMaterialDataId id, const CColor4f& value) {
  add_piece< SColorPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, value);
  return *this;
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddInt4(EMaterialDataId id, const CVector4i& value) {
  add_piece< SInt4Piece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, value);
  return *this;
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddMatrix4(EMaterialDataId id, const CMatrix4f& value) {
  add_piece< SMatrix4Piece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, value);
  return *this;
}

CMaterialInstanceDataBuilder&
CMaterialInstanceDataBuilder::AddTextureRaw(EMaterialDataId id,
                                            const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  add_piece< STextureRawPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, texture);
  return *this;
}

CMaterialInstanceDataBuilder&
CMaterialInstanceDataBuilder::AddTextureRaw(EMaterialDataId id,
                                            const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                            const STextureUsageInfo& usage) {
  add_piece< STextureRawPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, texture, usage);
  return *this;
}

CMaterialInstanceDataBuilder&
CMaterialInstanceDataBuilder::AddTextureRaw(EMaterialDataId id,
                                            const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                            const rstl::rc_ptr< CGraphicsTextureSampler >& sampler,
                                            uint texCoordIndex) {
  add_piece< STextureRawPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, texture, SSamplerInfo(sampler, texCoordIndex));
  return *this;
}

CMaterialInstanceDataBuilder&
CMaterialInstanceDataBuilder::AddTextureToken(EMaterialDataId id, const TCachedToken< CGraphicsTextureToken >& texture,
                                              const STextureUsageInfo& usage) {
  add_piece< STextureTokenPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, id, TCachedToken< CGraphicsTextureToken >(texture), usage);
  return *this;
}

CMaterialInstanceDataBuilder& CMaterialInstanceDataBuilder::AddComplexData(rstl::single_ptr< CMaterialData >&& data) {
  if (data.get() != nullptr) {
    add_piece< SComplexPiece >(mPieces.mMemory, mPieces.mLast, mPieces.mCount, rstl::move(data));
  }
  return *this;
}

bool CMaterialInstanceDataBuilder::HasData() const { return mPieces.mCount != 0; }

rstl::single_ptr< CMaterialInstanceData > CMaterialInstanceDataBuilder::Finalize(const CGuid& type,
                                                                                TMaterialFlags flags) {
  mPieces.mFinalized = true;
  if (mPieces.mCount == 0) {
    return rstl::single_ptr< CMaterialInstanceData >(new ("NA", nullptr) CMaterialInstanceData_NoData(type, flags));
  }
  if (mPieces.mCount == 1) {
    rstl::single_ptr< CMaterialInstanceData > single = build_single(type, flags, *piece_at(mPieces.mMemory, 0));
    if (single.get() != nullptr) {
      return single;
    }
  }

  // The list is in the same memory, behind the pieces.
  const ulong refs = allocate(mPieces.mMemory, alignof(SPieceRef), sizeof(SPieceRef) * mPieces.mCount);
  TMaterialDataMask mask;
  rstl::reserved_vector< uchar, 8 > counts(kPT_Count, uchar(0));
  SPieceRef* ref = reinterpret_cast< SPieceRef* >(mPieces.mMemory.data() + refs);
  ushort place = 0;
  for (const SPiece* piece = piece_at(mPieces.mMemory, 0); piece != nullptr; piece = next_piece(mPieces.mMemory, *piece)) {
    ++counts[piece->mType];
    mask.Add(TMaterialDataMask(piece->mId));
    ref->mId = piece->mId;
    ref->mPlace = place;
    ++ref;
    place = piece->mNext;
  }

  const STypeBlock blocks[kPT_Count] = {
      block_of< int >(counts[kPT_Int]),
      block_of< float >(counts[kPT_Float]),
      block_of< CVector4i >(counts[kPT_Int4]),
      block_of< CColor4f >(counts[kPT_Color]),
      block_of< CMatrix4f >(counts[kPT_Matrix4]),
      block_of< CMaterialTextureRawData >(counts[kPT_TextureRaw]),
      block_of< CMaterialTextureTokenData >(counts[kPT_TextureToken]),
      block_of< CMaterialData* >(counts[kPT_Complex]),
  };
  ulong size = sizeof(CPackedData);
  if (mPieces.mCount != 0) {
    size += sizeof(SEntry) * mPieces.mCount;
  }
  ulong starts[kPT_Count];
  for (int i = 0; i < kPT_Count; ++i) {
    starts[i] = size;
    if (blocks[i].mSize != 0) {
      size = align_up(size, blocks[i].mAlignment) + blocks[i].mSize;
    }
  }

  uchar* memory = static_cast< uchar* >(
      CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 8, "NA", "uint8_t"));
  rstl::reserved_vector< uchar, 8 > done(kPT_Count, uchar(0));
  SPieceRef* first = reinterpret_cast< SPieceRef* >(mPieces.mMemory.data() + refs);
  rstl::sort(first, first + mPieces.mCount);

  SEntry* entries = reinterpret_cast< SEntry* >(memory + sizeof(CPackedData));
  for (uint i = 0; i < mPieces.mCount; ++i) {
    SPiece& piece = *piece_at(mPieces.mMemory, first[i].mPlace);
    const int kind = piece.mType;
    void* at = nullptr;
    switch (kind) {
    case kPT_Int:
      at = new (static_cast< void* >(place_for< int >(memory, starts, blocks, done, kind)))
          int(static_cast< SIntPiece& >(piece).mValue);
      break;
    case kPT_Float:
      at = new (static_cast< void* >(place_for< float >(memory, starts, blocks, done, kind)))
          float(static_cast< SFloatPiece& >(piece).mValue);
      break;
    case kPT_Int4:
      at = new (static_cast< void* >(place_for< CVector4i >(memory, starts, blocks, done, kind)))
          CVector4i(static_cast< SInt4Piece& >(piece).mValue);
      break;
    case kPT_Color:
      at = new (static_cast< void* >(place_for< CColor4f >(memory, starts, blocks, done, kind)))
          CColor4f(static_cast< SColorPiece& >(piece).mValue);
      break;
    case kPT_Matrix4:
      at = new (static_cast< void* >(place_for< CMatrix4f >(memory, starts, blocks, done, kind)))
          CMatrix4f(static_cast< SMatrix4Piece& >(piece).mValue);
      break;
    case kPT_TextureRaw: {
      const STextureRawPiece& texture = static_cast< STextureRawPiece& >(piece);
      at = place_for< CMaterialTextureRawData >(memory, starts, blocks, done, kind);
      if (texture.mUsage.valid()) {
        new (at) CMaterialTextureRawData(piece.mId, texture.mTexture, *texture.mUsage);
      } else if (texture.mSampler.valid()) {
        new (at) CMaterialTextureRawData(piece.mId, texture.mTexture, (*texture.mSampler).mSampler,
                                         (*texture.mSampler).mTexCoordIndex);
      } else {
        new (at) CMaterialTextureRawData(piece.mId, texture.mTexture);
      }
      break;
    }
    case kPT_TextureToken: {
      const STextureTokenPiece& texture = static_cast< STextureTokenPiece& >(piece);
      at = place_for< CMaterialTextureTokenData >(memory, starts, blocks, done, kind);
      new (at) CMaterialTextureTokenData(piece.mId, texture.mTexture, texture.mUsage);
      break;
    }
    case kPT_Complex:
      at = place_for< CMaterialData* >(memory, starts, blocks, done, kind);
      *static_cast< CMaterialData** >(at) = static_cast< SComplexPiece& >(piece).mData.release();
      break;
    default:
      break;
    }
    if (at != nullptr) {
      ++done[kind];
      piece.mOffset = ushort(static_cast< uchar* >(at) - memory);
    }
    uint entryKind = kEK_Value;
    switch (kind) {
    case kPT_TextureRaw:
    case kPT_TextureToken:
      entryKind = kEK_Object;
      break;
    case kPT_Complex:
      entryKind = kEK_Pointer;
      break;
    default:
      break;
    }
    entries[i] = SEntry(first[i].mId, piece.mOffset, entryKind);
  }
  return rstl::single_ptr< CMaterialInstanceData >(new (static_cast< void* >(memory))
                                                      CPackedData(type, flags, mask, mPieces.mCount));
}
