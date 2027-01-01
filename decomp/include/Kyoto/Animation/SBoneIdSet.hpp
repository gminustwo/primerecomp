#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "types.h"

class CChar;

// A bone's name and which node it is in three of the spaces. The names of the fields are guesses.
struct SBoneIdSet {
  SBoneIdSet();
  SBoneIdSet(const CStringHashedCase& name);

  bool InitNode(const CChar& chr); // false if it is in none of them

  uint mHash;
  int mNode0;
  int mNode2;
  int mNode3;
};
CHECK_SIZEOF(SBoneIdSet, 0x10);
