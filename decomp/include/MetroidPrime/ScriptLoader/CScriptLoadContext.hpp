#pragma once

#include "rstl/owned_memory.hpp"
#include "rstl/string.hpp"
#include "types.h"

template < typename String >
class CScriptStringPool;

// What a level's script objects are loaded with: where their memory comes from, and the texts they share.
class CScriptLoadContext {
public:
  inline CScriptLoadContext(rstl::owned_memory_arena_allocator* arena,
                            const CScriptStringPool< rstl::string >* stringPool)
  : mArena(arena), mStringPool(stringPool) {}

  inline rstl::owned_memory_arena_allocator* GetArena() const { return mArena; }
  inline const CScriptStringPool< rstl::string >* GetStringPool() const { return mStringPool; }

private:
  rstl::owned_memory_arena_allocator* mArena; // null: everything comes from the heap
  const CScriptStringPool< rstl::string >* mStringPool;
};
