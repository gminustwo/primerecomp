#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// An enum that lives in the game's data. The names of the fields are guesses.
class CDataEnumObject {
public:
  CDataEnumObject(CInputStream& in, CObjectId id);

  static rstl::optional_object< TLockedToken< CDataEnumObject > > GetFromStore(CObjectId type, CObjectId area);
  static uint CurrentVersion();
  static uint ResType();

  void GetAllValues(rstl::vector< CDataEnumValue >& values) const;

private:
  rstl::vector< uint > mValues;
  CObjectId mId;
  rstl::vector< CObjectId > mOthers; // whose values count as well
};
CHECK_SIZEOF(CDataEnumObject, 0x30);
