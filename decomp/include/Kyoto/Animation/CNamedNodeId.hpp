#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "types.h"

class COutputStream;

// The names of the fields in this file are guesses.
// Which of a character's variables.
struct CVarNodeId {
  void PutTo(COutputStream& out) const;

  uint mNode;
};

// A node's name and, once it was looked for, its number.
class CResolvableNamedNodeId {
public:
  explicit CResolvableNamedNodeId(const CStringHashedCase& name);
  ~CResolvableNamedNodeId();

  void SolveNodeId(const CChar& chr, NAnim::EAttrSpace space) const;

private:
  CStringHashedCase mName;
  mutable int mNode;
};

struct SCharNodeInfo {
  SCharNodeInfo(const CStringHashedCase& name, uint node);
  ~SCharNodeInfo();

  CStringHashedCase mName;
  uint mNode;
};
