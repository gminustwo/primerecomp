#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

class CInputStream;
class CScriptLoadContext;

namespace NScriptLoader {

// How one kind of STypedefInterfaceProperties is made. Member names are guesses.
struct SComplexPropertyLoadEntry {
  typedef const rstl::ncrc_ptr< STypedefInterfaceProperties > (*FConstruct)(
      rstl::owned_memory_arena_allocator* arena);
  typedef const rstl::memory_description (*FSize)(CInputStream& in);

  uint mType;
  FConstruct mConstruct;
  FSize mSize; // the memory it takes, with all it holds

  inline SComplexPropertyLoadEntry() : mType(0), mConstruct(nullptr), mSize(nullptr) {}
  inline bool operator<(const SComplexPropertyLoadEntry& other) const { return mType < other.mType; }
};
CHECK_SIZEOF(SComplexPropertyLoadEntry, 0x18);

// Every kind there is. The game (Prime 1, that is) adds a list of its own to the engine's.
struct SLoadEntryLUT {
  SComplexPropertyLoadEntry mEntries[1000];
  int mCount;
  bool mSorted;
  const SComplexPropertyLoadEntry* mExtended;
  int mExtendedCount;

  inline SLoadEntryLUT() : mCount(0), mSorted(false), mExtendedCount(0) {}
};
CHECK_SIZEOF(SLoadEntryLUT, 0x5dd8);

SLoadEntryLUT& GetLoadEntryLUT();
bool AddComplexPropertyLoadEntry(const SComplexPropertyLoadEntry& entry);
void RegisterExtendedComplexPropertyLoadList(SComplexPropertyLoadEntry* entries, int count);
void UnregisterExtendedComplexPropertyLoadList(SComplexPropertyLoadEntry* entries);
// Null for a type nobody knows.
const SComplexPropertyLoadEntry* get_typedef_interface_loader(ETypedefInterfaceType type);

rstl::ncrc_ptr< STypedefInterfaceProperties >
LoadTypedefInterfaceSLdrFromCRC32(CInputStream& in, uint type, CScriptLoadContext& context);
rstl::memory_description
CalculateAllocatedMemoryForTypedefInterfaceSLdrFromCRC32(CInputStream& in, uint type);

} // namespace NScriptLoader

// Calls an empty function of every structure, so that the linker keeps the objects that add the load entries.
bool workaround_deadcode_clangissue();
