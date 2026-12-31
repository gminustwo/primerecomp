#include "MetroidPrime/NScriptLoader_TypedefMPT.hpp"

uint NScriptLoader_TypedefMPT::ordered_bools_to_flags(const std::initializer_list< bool >& bools) {
  uint flags = 0;
  int bit = 0;
  for (const bool& b : bools) {
    if (b) {
      flags |= 1 << bit;
    }
    ++bit;
  }
  return flags;
}
