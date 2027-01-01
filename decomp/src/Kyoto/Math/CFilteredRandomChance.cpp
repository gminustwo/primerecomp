#include "Kyoto/Math/CFilteredRandomChance.hpp"

#include "Kyoto/CRandom16.hpp"

// For chances of 1 to 50 percent; what is more likely than that takes the other answer's. The names are guesses.
static const int skMaxChanges[50] = {
    2, 4, 4, 4, 4, 4, 4, 4, 4, 6, 6, 6, 6, 6, 6, 8, 8, 8, 8, 8, 10, 10, 10, 10, 10,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 14, 14, 14, 14, 14,
};

static const int skMinChanges[50] = {
    0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 6, 6,
    6, 6, 6, 6, 6, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 10, 10, 10, 12, 12, 12, 12, 12,
};

static const int skMaxRunLikely[50] = {
    25, 25, 25, 25, 25, 25, 25, 15, 15, 15, 14, 14, 14, 12, 12, 12, 12, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3, 3,
};

static const int skMaxRunUnlikely[50] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
};

CFilteredRandomChance::CFilteredRandomChance()
: mHistory{false, true,  true,  true, false, false, true, true, false, false,
           false, true,  false, true, false, false, true, true, false, false} {}

inline int CFilteredRandomChance::CountChanges() const {
  int count = 0;
  for (int i = 0; i < kHistory - 1; ++i) {
    count += mHistory[i] != mHistory[i + 1];
  }
  return count;
}

inline int CFilteredRandomChance::GetRunLength() const {
  int length = 1;
  for (int i = kHistory - 1; i > 0 && mHistory[i] == mHistory[i - 1]; --i) {
    ++length;
  }
  return length;
}

bool CFilteredRandomChance::Next(CRandom16& rand, float chance) {
  bool* const h = mHistory;
  for (int i = 0; i < kHistory - 1; ++i) {
    h[i] = h[i + 1];
  }
  if (chance <= 0.f) {
    h[19] = false;
    return false;
  }
  if (chance >= 1.f) {
    h[19] = true;
    return true;
  }

  const int percent = int((chance > 0.5f ? 1.f - chance : chance) * 100.f + 0.5f);
  h[19] = rand.Float() <= chance;
  const int index = percent > 0 ? percent - 1 : 0;
  const int changes = CountChanges();
  if (changes > skMaxChanges[index]) {
    h[19] = h[18];
  } else if (changes < skMinChanges[index]) {
    h[19] = !h[18];
  }

  const bool likely = h[19] ? chance > 0.5f : !(chance > 0.5f);
  if (GetRunLength() > (likely ? skMaxRunLikely[index] : skMaxRunUnlikely[index])) {
    h[19] = !h[19];
  }

  if (chance >= 0.4f && chance <= 0.6f) {
    // The same four twice.
    if (h[19] == h[15] && h[18] == h[14] && h[17] == h[13] && h[16] == h[12]) {
      h[19] = !h[15];
    }
    // Three of each.
    if (!h[19]) {
      if (h[16] && h[15] && !h[18] && !h[17] && h[14]) {
        h[19] = true;
      }
    } else if (!h[16] && !h[14] && h[18] && !h[15] && h[17]) {
      h[19] = false;
    }
  }
  return h[19];
}
