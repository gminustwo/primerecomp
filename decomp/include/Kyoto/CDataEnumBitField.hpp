#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

// A set of values of an enum that lives in the game's data: every value it can have, and whether it does.
class CDataEnumBitField {
public:
  typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > allocator;

  CDataEnumBitField() = default;
  CDataEnumBitField(CInputStream& in, rstl::owned_memory_arena_allocator* arena);
  CDataEnumBitField(const rstl::vector< CDataEnumValue >& values, CObjectId type); // all of them set

  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  void AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena);

  // False when the value isn't one of the set's.
  bool TryLookupBitValue(const uint& id, bool& bit) const;
  bool TryLookupBitValue(const CDataEnumValue& value, bool& bit) const;
  bool TrySetBitValue(const uint& id, bool bit);
  bool TrySetBitValue(const CDataEnumValue& value, bool bit);
  // False when some of the values aren't the set's; the others are changed all the same.
  bool TryToSetAllData(const rstl::vector< CDataEnumValue >& values, bool bit);
  bool TryToSetAllData(const rstl::vector< CDataEnumValue, allocator >& values, bool bit);
  bool TryToSetAllData(const rstl::vector< uint, allocator >& ids, bool bit);
  bool TryToOverrideData(const CDataEnumBitField& other, bool bit); // for the values set in the other one

  bool IsBitSet(const uint& id) const;
  bool IsBitSet(const CDataEnumValue& value) const;
  bool AnyMatchingSetBits(const CDataEnumBitField& other) const;
  bool AnyBitsSet() const;
  void Clear();
  inline const CObjectId& GetType() const { return mType; } // the name is a guess

private:
  template < typename Values >
  bool SetAll(const Values& values, bool bit);

  rstl::key_value_vector< uint, bool, rstl::less< uint >, allocator > mBits; // by the values' ids
  CObjectId mType = CObjectId::Invalid();
};
CHECK_SIZEOF(CDataEnumBitField, 0x68);
