#pragma once

#include "types.h"

namespace NScriptMsg {

// What an object links to another for: four characters, like the events and actions.
struct EScriptLink {
  uint mValue;
  friend inline bool operator==(EScriptLink a, EScriptLink b) { return a.mValue == b.mValue; }
  friend inline bool operator!=(EScriptLink a, EScriptLink b) { return a.mValue != b.mValue; }
};

static const EScriptLink skNoLink = {0}; // the name is a guess

} // namespace NScriptMsg
