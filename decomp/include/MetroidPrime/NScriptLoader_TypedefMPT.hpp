#pragma once

#include "rstl/initializer_list.hpp"
#include "types.h"

namespace NScriptLoader_TypedefMPT {
// The first one is bit 0. The return type isn't in the game's symbols.
uint ordered_bools_to_flags(const std::initializer_list< bool >& bools);
} // namespace NScriptLoader_TypedefMPT
