#pragma once

#include "types.h"

class CRandom16;

// Yes or no by chance, without the runs that don't look random: Steve Rabin's filtered randomness. The names of the
// fields are guesses.
class CFilteredRandomChance {
public:
  CFilteredRandomChance();

  bool Next(CRandom16& rand, float chance);

private:
  enum { kHistory = 20 };

  int CountChanges() const; // always inlined, as the next one
  int GetRunLength() const;

  bool mHistory[kHistory]; // the last one is the newest
};
CHECK_SIZEOF(CFilteredRandomChance, 0x14);
