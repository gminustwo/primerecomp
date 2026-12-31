#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class COutputStream;
class CPooledNameData;

// All the names of a character in one block of memory: pools of names, and sets that list names from the pools in an
// order that means something (the names of its nodes, of its animations). Everything in the block finds the rest by
// how far away it is. The fields' names are guesses.
namespace NamedPool {

class CPool;

struct SNameEntry {
  SNameEntry(const CPool* pool, const rstl::string& name, uint ref);
  void PutToRef(COutputStream& out) const;

  inline const CPool* GetPool() const {
    return reinterpret_cast< const CPool* >(reinterpret_cast< const char* >(this) + mPoolOffset);
  }

  CStringHashedCase mName;
  int mPoolOffset;
  uint mRef; // which pool in the top 4 bits, which name of it in the others
};
CHECK_SIZEOF(SNameEntry, 0x28);

class CPool {
public:
  CPool(const CPooledNameData* data, uint count);
  ~CPool();

  const SNameEntry* FindNameEntry(const CStringHashedCase& name) const;

  inline CPooledNameData* GetData() const {
    return mDataOffset != 0 ? reinterpret_cast< CPooledNameData* >(
                                  const_cast< char* >(reinterpret_cast< const char* >(this)) + mDataOffset)
                            : nullptr;
  }
  inline uint GetCount() const { return mCount; }
  inline const SNameEntry* GetEntry(uint i) const { return i < mCount ? &mEntries[i] : nullptr; }
  inline SNameEntry* GetEntry(uint i) { return i < mCount ? &mEntries[i] : nullptr; }

private:
  uint mCount;
  int mDataOffset;
  union {
    SNameEntry mEntries[1]; // as many as there are
  };
};
CHECK_SIZEOF(CPool, 0x30);

class CNameSet {
public:
  CNameSet(const CPooledNameData* data, ushort count);
  ~CNameSet();
  void PutTo(COutputStream& out) const;

  rstl::optional_object< int > FindIdxByHash(uint hash) const;
  rstl::optional_object< int > FindIdxByName(const CStringHashedCase& name) const;
  const SNameEntry* GetEntryByIdx(uint i) const; // null: no such name

  inline CPooledNameData* GetData() const {
    return mDataOffset != 0 ? reinterpret_cast< CPooledNameData* >(
                                  const_cast< char* >(reinterpret_cast< const char* >(this)) + mDataOffset)
                            : nullptr;
  }
  inline ushort GetCount() const { return mCount; }
  inline uint* GetHashes() { return mHashes; }
  inline const uint* GetHashes() const { return mHashes; }
  inline uint* GetRefs() {
    return reinterpret_cast< uint* >(reinterpret_cast< char* >(this) + mRefsOffset);
  }
  inline const uint* GetRefs() const {
    return reinterpret_cast< const uint* >(reinterpret_cast< const char* >(this) + mRefsOffset);
  }

private:
  ushort mCount;
  ushort mRefsOffset;
  int mDataOffset;
  uint mHashes[1]; // as many as there are, then as many references to the names
};
CHECK_SIZEOF(CNameSet, 0xc);

} // namespace NamedPool

class CPooledNameData {
public:
  // What the block will hold.
  struct SConstructInfo {
    SConstructInfo(const rstl::string& text, ushort poolCount, ushort setCount, uint nameCount, uint refCount,
                   uint textSize);
    int CalcTotalSize() const;

    rstl::string mText;
    ushort mPoolCount;
    ushort mSetCount;
    uint mNameCount; // of all pools
    uint mRefCount;  // of all sets
    uint mTextSize;
    int mTotalSize;
  };

  CPooledNameData(const SConstructInfo& info);
  ~CPooledNameData();
  static CPooledNameData* New(SConstructInfo& info);
  static CPooledNameData* Load(CDataStream& in);
  void PutTo(COutputStream& out) const;

  static uint BuildNameRef(uint pool, uint name);
  const NamedPool::SNameEntry* FindNameEntry(const CStringHashedCase& name) const;
  int FindNameSetByPtr(const NamedPool::CNameSet* set) const; // -1: none
  const NamedPool::SNameEntry* FindEntryByNameRef(uint ref) const;

  inline const NamedPool::SNameEntry* FindEntryByNameRefNoCheck(uint ref) const {
    return GetPoolNoCheck(ref >> 28)->GetEntry(ref & 0xfffffff);
  }

  static inline void intrusive_add_ref(CPooledNameData* data) {
    __atomic_fetch_add(&data->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(CPooledNameData* data);

  inline ushort GetPoolCount() const { return mPoolCount; }
  inline ushort GetSetCount() const { return mSetCount; }
  // Not every caller looks whether there is such a pool.
  inline const NamedPool::CPool* GetPoolNoCheck(uint i) const {
    return reinterpret_cast< const NamedPool::CPool* >(reinterpret_cast< const char* >(this) +
                                                       mPoolOffsets[i]);
  }
  inline NamedPool::CPool* GetPoolNoCheck(uint i) {
    return reinterpret_cast< NamedPool::CPool* >(reinterpret_cast< char* >(this) + mPoolOffsets[i]);
  }
  inline const NamedPool::CPool* GetPool(uint i) const {
    return i < mPoolCount ? GetPoolNoCheck(i) : nullptr;
  }
  inline NamedPool::CPool* GetPool(uint i) { return i < mPoolCount ? GetPoolNoCheck(i) : nullptr; }
  inline const int* GetSetOffsets() const {
    return reinterpret_cast< const int* >(reinterpret_cast< const char* >(this) + mSetsOffset);
  }
  inline int* GetSetOffsets() {
    return reinterpret_cast< int* >(reinterpret_cast< char* >(this) + mSetsOffset);
  }
  inline const NamedPool::CNameSet* GetSetNoCheck(uint i) const {
    return reinterpret_cast< const NamedPool::CNameSet* >(reinterpret_cast< const char* >(this) +
                                                          GetSetOffsets()[i]);
  }
  inline NamedPool::CNameSet* GetSetNoCheck(uint i) {
    return reinterpret_cast< NamedPool::CNameSet* >(reinterpret_cast< char* >(this) + GetSetOffsets()[i]);
  }
  inline const NamedPool::CNameSet* GetSet(uint i) const {
    return i < mSetCount ? GetSetNoCheck(i) : nullptr;
  }
  inline NamedPool::CNameSet* GetSet(uint i) { return i < mSetCount ? GetSetNoCheck(i) : nullptr; }

private:
  // Both return where the next one goes.
  int AllocPool(int at, uint pool, uint count, const SConstructInfo& info);
  int AllocSet(int at, uint set, ushort count, const SConstructInfo& info);
  int GetPoolStart() const;
  void LoadInto(CDataStream& in, const SConstructInfo& info);
  void LoadNameEntry_Internal(const rstl::string& name, uint pool, uint entry, const SConstructInfo& info);

  int mRefCount;
  ushort mPoolCount;
  ushort mSetCount;
  int mSetsOffset; // of the list of where the sets are
  rstl::string mText; // all names one after the other
  int mPoolOffsets[1]; // as many as there are pools

  friend struct SPooledNameDataLayout;
};
struct SPooledNameDataLayout {
  CHECK_OFFSETOF(CPooledNameData, mText, 0x10);
  CHECK_OFFSETOF(CPooledNameData, mPoolOffsets, 0x28);
};

// Tells what is read from a stream where its names are.
class CPooledNameDataStreamContext : public CDataStreamContext {
public:
  CPooledNameDataStreamContext(CPooledNameData& names, CDataStream& stream);

  inline CPooledNameData& GetNames() const { return mNames; }

  static const CGuid sDataContextId;

private:
  CPooledNameData& mNames;
};
CHECK_SIZEOF(CPooledNameDataStreamContext, 0x30);

// A name of a pool, or none. It keeps all the names in memory.
class CPooledName {
public:
  enum EConstructCopy { kCC_Copy }; // name of the value is a guess

  inline CPooledName() : mEntry(nullptr) {}
  CPooledName(CDataStream& in);
  CPooledName(EConstructCopy, const CPooledName& other);
  ~CPooledName();
  void Load(CDataStream& in);
  bool InitFromPool(const CPooledNameData& data, const CStringHashedCase& name);
  void PutTo(COutputStream& out) const;

  CStringHashedCase GetStrCopy() const;
  static const char* GetInvalidEmptyStr();
  static uint GetInvalidHash();
  static const CStringHashedCase& GetInvalidStr();

  // The game inlines these; the names are guesses.
  inline bool IsValid() const { return mEntry != nullptr; }
  inline uint GetHash() const { return mEntry != nullptr ? mEntry->mName.GetHash() : GetInvalidHash(); }
  inline const char* c_str() const {
    return mEntry != nullptr ? mEntry->mName.GetString().c_str() : GetInvalidEmptyStr();
  }
  inline const CStringHashedCase& GetStr() const {
    return mEntry != nullptr ? mEntry->mName : GetInvalidStr();
  }

private:
  CPooledName(const CPooledName& other) = delete;
  CPooledName& operator=(const CPooledName& other) = delete;

  inline void SetEntry(const NamedPool::SNameEntry* entry) {
    mEntry = entry;
    CPooledNameData::intrusive_add_ref(entry->GetPool()->GetData());
  }

  const NamedPool::SNameEntry* mEntry;
};
CHECK_SIZEOF(CPooledName, 0x8);
