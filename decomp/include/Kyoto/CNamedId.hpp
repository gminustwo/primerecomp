#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "rstl/string.hpp"
#include "types.h"

// An id together with the name it stands for, written as id|name. The names of the fields are guesses.
class CNamedId {
public:
  CNamedId(const CGuid& id, const CStringHashedCase& name);
  ~CNamedId();

  static CNamedId LoadFromString(const rstl::string& text);
  rstl::string ToString() const;

  inline const CGuid& GetId() const { return mId; }
  inline const CStringHashedCase& GetName() const { return mName; }

private:
  CGuid mId;
  CStringHashedCase mName;
};
CHECK_SIZEOF(CNamedId, 0x30);
