#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "rstl/functional.hpp"
#include "rstl/hash_table.hpp"
#include "rstl/pair.hpp"
#include "types.h"

// Values that scripts leave for each other by name, whatever area they are in.
namespace NBlackboard {

// How far something has come, from 0 to 1.
class CPhase {
public:
  CPhase();
  CPhase(float phase);
  ~CPhase();
  operator float() const;

private:
  float mPhase;
};

// All names below the ones of the table are guesses.
template < typename T >
class TBlackboard {
public:
  struct SDataEnumValueHash {
    inline int operator()(const CDataEnumValue& name) const { return name.GetId(); }
  };
  typedef rstl::pair< CDataEnumValue, T > TEntry;
  typedef rstl::hash_table< CDataEnumValue, TEntry, false, rstl::select1st< TEntry >, SDataEnumValueHash,
                            rstl::equal_to< CDataEnumValue > >
      TTable;

  inline TBlackboard() : mValues(53) {}

  inline T GetValue(const CDataEnumValue& name, const T& otherwise) const {
    const typename TTable::iterator it = mValues.find(name);
    return it != mValues.end() ? it->second : otherwise;
  }
  inline void SetValue(const CDataEnumValue& name, const T& value) {
    const typename TTable::iterator it = mValues.find(name);
    if (it != mValues.end()) {
      it->second = value;
    } else {
      mValues.insert(TEntry(name, value));
    }
  }

private:
  TTable mValues;
};

struct SBlackboardContainer {
  SBlackboardContainer();
  ~SBlackboardContainer();

  TBlackboard< bool > mBooleans;
  TBlackboard< CPhase > mPhases;
  TBlackboard< float > mRealNumbers;
};
CHECK_SIZEOF(SBlackboardContainer, 0xc0);

} // namespace NBlackboard
