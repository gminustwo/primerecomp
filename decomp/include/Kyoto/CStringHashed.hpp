#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// CStringHashedCase with a second hash that ignores case.
class CStringHashed {
public:
  inline explicit CStringHashed(const rstl::string& text)
  : mString(text), mHash(0), mLowerCaseHash(0) {
    BuildHashes(text);
  }

  static uint BuildLowerCaseHash(const rstl::string& text);

  // The index of the first one that is the same.
  static rstl::optional_object< int > FindInVector(const CStringHashed& text,
                                                   const rstl::vector< CStringHashed >& items);
  static rstl::optional_object< int > FindInVectorCaseInsensitive(
      const CStringHashed& text, const rstl::vector< CStringHashed >& items);

  inline const rstl::string& GetString() const { return mString; }
  inline uint GetHash() const { return mHash; }
  inline uint GetLowerCaseHash() const { return mLowerCaseHash; }

private:
  void BuildHashes(const rstl::string& text);

  rstl::string mString;
  uint mHash;
  uint mLowerCaseHash;
};
CHECK_SIZEOF(CStringHashed, 0x20);

CStringHashed string_hashed_l(const char* text);
CStringHashed string_hash_convert_todo(const CStringHashedCase& text);
CStringHashedCase string_hash_convert_todo(const CStringHashed& text);
