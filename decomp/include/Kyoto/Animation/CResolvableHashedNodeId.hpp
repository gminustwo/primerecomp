#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "types.h"

// A node of an animation graph by the hash of its name, looked up once.
class CResolvableHashedNodeId {
public:
  inline explicit CResolvableHashedNodeId(uint hash) : mHash(hash), mNode(kUnresolved) {}

  int SolveNodeId(const CChar& chr, NAnim::EAttrSpace space) const;

  // The game inlines it; the name is a guess.
  inline int GetNodeId(const CChar& chr, NAnim::EAttrSpace space) const {
    return mNode == kUnresolved ? SolveNodeId(chr, space) : mNode;
  }

private:
  enum { kUnresolved = 0x7fffffff };

  uint mHash;
  mutable int mNode; // -1: there is none
};
CHECK_SIZEOF(CResolvableHashedNodeId, 0x8);
