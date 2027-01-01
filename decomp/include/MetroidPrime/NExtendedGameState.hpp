#pragma once

#include "Kyoto/CCRC32.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "types.h"

// What the start screen is told about a game's own state. Fields, enum and the functions without a symbol are guesses.
namespace NExtendedGameState {

class CDataModelValue {
public:
  enum EType { kT_Int = 1, kT_Uint = 2 };

  inline CDataModelValue(int value) : mType(kT_Int), mValue(uint(value)) {}
  inline CDataModelValue(uint value) : mType(kT_Uint), mValue(value) {}

  inline EType GetType() const { return mType; }
  inline uint GetValue() const { return mValue; }

private:
  EType mType;
  uint mValue;
};
CHECK_SIZEOF(CDataModelValue, 0x8);

class CDataModelDictionary {
public:
  typedef rstl::key_value_vector< uint, CDataModelValue > TValues; // by the name's checksum

  template < typename T >
  void AddEntry(const char* name, T value) { // one that is there already stays as it is
    const uint key = CCRC32::CalculateOnString(name, uint(-1));
    if (mValues.find_sorted(key) != nullptr) {
      return;
    }
    rstl::reserve_by_doubling(mValues, ulong(long(mValues.size())) + 1, 1);
    mValues.insert_sorted(uint(key), CDataModelValue(value));
  }

  inline const TValues& GetValues() const { return mValues; }
  inline int GetInt(const char* name) const { // 0 without such an entry
    const CDataModelValue* const value = mValues.find_sorted(CCRC32::CalculateOnString(name, uint(-1)));
    return value != nullptr ? int(value->GetValue()) : 0;
  }

private:
  TValues mValues;
};
CHECK_SIZEOF(CDataModelDictionary, 0x28);

} // namespace NExtendedGameState
