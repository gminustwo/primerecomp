#pragma once

#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// An animation of a state: its value for each of the state's parameters.
class CPASAnimInfo {
public:
  typedef rstl::reserved_vector< CPASAnimParm::UParmValue, 8 > Values;

  explicit CPASAnimInfo(int id);
  CPASAnimInfo(int id, const Values& values);
  // The game copies it as it is, also the room its values leave.
  inline CPASAnimInfo(const CPASAnimInfo& other) { __builtin_memcpy(static_cast< void* >(this), &other, sizeof(*this)); }
  CPASAnimParm GetAnimParmData(uint index, CPASAnimParm::EParmType type) const;
  const CPASAnimParm::UParmValue& GetAnimParmValue(uint index) const;

  inline int GetAnimId() const { return mId; }

private:
  int mId;
  Values mValues;
};
CHECK_SIZEOF(CPASAnimInfo, 0x28);
