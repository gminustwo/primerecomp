#pragma once

#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/CScriptStringPool.hpp"

namespace NScriptStringPool {

// A text in the file is a place in the level's pool, or -1 and the text itself.
template < typename String >
const String read_pooled_string(CInputStream& in, const CScriptStringPool< String >* pool);
template < typename String >
const rstl::memory_description calculate_pooled_string_memory(const rstl::memory_description& size, CInputStream& in);
void skip_pooled_string(CInputStream& in);

} // namespace NScriptStringPool
