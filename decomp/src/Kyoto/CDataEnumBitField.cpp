#include "Kyoto/CDataEnumBitField.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/new.hpp"

CDataEnumBitField::CDataEnumBitField(CInputStream& in, rstl::owned_memory_arena_allocator* arena)
: mBits(in, allocator(arena)), mType(in) {
  CObjectId other(in); // isn't used
}

CDataEnumBitField::CDataEnumBitField(const rstl::vector< CDataEnumValue >& values, CObjectId type)
: mType(type) {
  mBits.reserve(ulong(long(values.size())));
  for (const CDataEnumValue& value : values) {
    mBits.insert_sorted(value.GetId(), true);
  }
}

void CDataEnumBitField::AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena) {
  this->~CDataEnumBitField();
  new (static_cast< void* >(this)) CDataEnumBitField(in, arena);
}

bool CDataEnumBitField::TryLookupBitValue(const uint& id, bool& bit) const {
  const bool* found = mBits.find_sorted(id);
  if (found == nullptr) {
    return false;
  }
  bit = *found;
  return true;
}

bool CDataEnumBitField::TryLookupBitValue(const CDataEnumValue& value, bool& bit) const {
  return TryLookupBitValue(value.GetId(), bit);
}

bool CDataEnumBitField::TrySetBitValue(const uint& id, bool bit) {
  bool* found = mBits.find_sorted(id);
  if (found == nullptr) {
    return false;
  }
  *found = bit;
  return true;
}

bool CDataEnumBitField::TrySetBitValue(const CDataEnumValue& value, bool bit) {
  return TrySetBitValue(value.GetId(), bit);
}

template < typename Values >
bool CDataEnumBitField::SetAll(const Values& values, bool bit) {
  if (mBits.empty()) {
    return values.empty();
  }
  bool all = true;
  for (const CDataEnumValue& value : values) {
    if (value.IsValid()) {
      all &= TrySetBitValue(value, bit);
    }
  }
  return all;
}

bool CDataEnumBitField::TryToSetAllData(const rstl::vector< CDataEnumValue >& values, bool bit) {
  return SetAll(values, bit);
}

bool CDataEnumBitField::TryToSetAllData(const rstl::vector< CDataEnumValue, allocator >& values, bool bit) {
  return SetAll(values, bit);
}

bool CDataEnumBitField::TryToSetAllData(const rstl::vector< uint, allocator >& ids, bool bit) {
  if (mBits.empty()) {
    return ids.empty();
  }
  bool all = true;
  for (const uint& id : ids) {
    all &= TrySetBitValue(id, bit);
  }
  return all;
}

bool CDataEnumBitField::TryToOverrideData(const CDataEnumBitField& other, bool bit) {
  bool all = true;
  for (const uint& id : other.mBits.keys()) {
    if (other.IsBitSet(id)) {
      all &= TrySetBitValue(id, bit);
    }
  }
  return all;
}

bool CDataEnumBitField::IsBitSet(const uint& id) const {
  bool bit = false;
  return TryLookupBitValue(id, bit) && bit;
}

bool CDataEnumBitField::IsBitSet(const CDataEnumValue& value) const { return IsBitSet(value.GetId()); }

bool CDataEnumBitField::AnyMatchingSetBits(const CDataEnumBitField& other) const {
  const int count = mBits.size();
  if (other.mType == mType && count == other.mBits.size()) { // then they have the same values
    for (int i = 0; i < count; ++i) {
      if (other.mBits.values()[ulong(i)] && mBits.values()[ulong(i)]) {
        return true;
      }
    }
    return false;
  }
  for (int i = 0; i < count; ++i) {
    if (mBits.values()[ulong(i)] && other.IsBitSet(mBits.keys()[ulong(i)])) {
      return true;
    }
  }
  return false;
}

bool CDataEnumBitField::AnyBitsSet() const {
  for (const bool& bit : mBits.values()) {
    if (bit) {
      return true;
    }
  }
  return false;
}

void CDataEnumBitField::Clear() {
  for (const uint& id : mBits.keys()) {
    TrySetBitValue(id, false);
  }
}

rstl::memory_description CDataEnumBitField::CalculateAllocatedMemorySize(CInputStream& in) {
  const uint ids = in.ReadUint32();
  for (uint i = 0; i < ids; ++i) {
    in.SkipAhead(sizeof(uint));
  }
  const uint bits = in.ReadUint32();
  for (uint i = 0; i < bits; ++i) {
    in.SkipAhead(sizeof(bool));
  }
  CObjectId type(in);
  CObjectId other(in);
  // There are as many ids as bits.
  rstl::memory_description size;
  size += rstl::memory_description::of< uint >(bits);
  size += rstl::memory_description::of< bool >(bits);
  return size;
}
