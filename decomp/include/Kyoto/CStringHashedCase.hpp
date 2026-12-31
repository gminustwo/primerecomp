#pragma once

#include "Kyoto/Basics/CFnvHash.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A string that keeps its hash, so that it is quick to find.
class CStringHashedCase {
public:
  inline CStringHashedCase() : mHash(CFnvHash::skStart32) {}
  inline explicit CStringHashedCase(const rstl::string& text)
  : mString(text), mHash(CFnvHash::GetStringHash32(text.data(), text.size(), CFnvHash::skStart32)) {}
  CStringHashedCase(const CStringHashedCase& other) = default;
  ~CStringHashedCase();

  // The index of the first one that is the same.
  static rstl::optional_object< int > FindInVector(const CStringHashedCase& text,
                                                   const CStringHashedCase* items, int count);
  static rstl::optional_object< int > FindInVectorByHash(uint hash, const CStringHashedCase* items,
                                                         int count);
  static rstl::optional_object< int > FindInVectorByHash(
      const CStringHashedCase& text, const rstl::vector< CStringHashedCase >& items);
  static void DestructInPlace(int count, CStringHashedCase* items);

  inline const rstl::string& GetString() const { return mString; }
  inline uint GetHash() const { return mHash; }
  inline bool operator==(const CStringHashedCase& other) const {
    return mHash == other.mHash && mString.size() == other.mString.size() &&
           CStringExtras::EquateSameSize(mString, other.mString);
  }

private:
  rstl::string mString;
  uint mHash;
};
CHECK_SIZEOF(CStringHashedCase, 0x20);

// A text of someone else's. The names of the fields are guesses.
class CTextHashedCase {
public:
  bool EquateSameSizeText(const char* text) const;

private:
  const char* mText;
  int mSize;
  uint mHash;
};

CStringHashedCase string_hashed_case_l(const char* text);
