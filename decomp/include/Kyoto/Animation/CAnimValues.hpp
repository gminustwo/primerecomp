#pragma once

class CStringHashedCase;

class CAnimValues {
public:
  enum ELoopFlags { // the names of the values are guesses
    kLF_None = 0,
    kLF_Loop = 1,
    kLF_Forever = 2,
  };

  static const CStringHashedCase skPrimaryChannelName;
  static const CStringHashedCase skSecondaryChannelName;
};
