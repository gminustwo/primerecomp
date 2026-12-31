#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CToken;

// The names of the fields are guesses.
struct SColorGradeLutEntry {
  SColorGradeLutEntry(const CToken* lut, float weight);

  const CToken* mLut; // a texture with a color for each color
  float mWeight;
};
CHECK_SIZEOF(SColorGradeLutEntry, 0x10);

class CColorGradeData {
public:
  CColorGradeData();
  CColorGradeData(const rstl::reserved_vector< SColorGradeLutEntry, 4 >& luts);

  bool IsValid() const;
  inline const rstl::reserved_vector< SColorGradeLutEntry, 4 >& GetLuts() const { return mLuts; } // the name is a guess

private:
  rstl::reserved_vector< SColorGradeLutEntry, 4 > mLuts;
};
CHECK_SIZEOF(CColorGradeData, 0x48);
