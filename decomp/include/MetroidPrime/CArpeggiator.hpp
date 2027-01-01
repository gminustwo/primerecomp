#pragma once

#include "types.h"

class CRandom16;

// Tells which of the held notes comes next. The names of the values and members are guesses.
class CArpeggiator {
public:
  enum EMode {
    kM_Up,
    kM_Down,
    kM_UpDown,       // the highest and the lowest once each
    kM_UpDownRepeat, // the highest and the lowest twice
    kM_DownUp,
    kM_DownUpRepeat,
    kM_AsPlayed,
    kM_Random,
  };

  CArpeggiator();

  void Reset();
  void Advance();
  int GetNoteIndex(CRandom16& random, int count); // -1 if there is none

  // The game inlines these; the names are guesses.
  inline EMode GetMode() const { return mMode; }
  inline void SetMode(EMode mode) { mMode = mode; }
  inline void SetRepeats(uint repeats) { mRepeats = repeats == 0 ? 1 : repeats; }

private:
  EMode mMode;
  uint mRepeats; // how often each note plays
  uint mStep;
  uint mRepeatsLeft;
};
CHECK_SIZEOF(CArpeggiator, 0x10);
