#pragma once

#include "MetroidPrime/SGOComponentInfo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

class CGameObjectComponent;
class CInputStream;
struct SGOComponentInstanceData;
struct SGOComponentProperties;

// How one kind of component is made. The names of the fields are guesses.
struct SLoadEntry {
  // How much memory it takes, behind what is already in there. The same as before: no such component is made.
  typedef const rstl::memory_description (*FSize)(rstl::memory_description size, const SGOComponentInstanceData& instance,
                                                  const SGOComponentProperties& properties);
  typedef CGameObjectComponent* const (*FConstruct)(CInputStream& in, SGOComponentInfo& info);
  typedef const rstl::memory_description (*FPropertiesSize)(CInputStream& in, rstl::memory_description size);
  typedef SGOComponentProperties* (*FConstructProperties)(rstl::owned_memory_arena_allocator* arena);

  uint mType;
  FSize mSize;
  FConstruct mConstruct;
  FPropertiesSize mPropertiesSize;
  FConstructProperties mConstructProperties;

  inline bool operator<(const SLoadEntry& other) const { return mType < other.mType; }
};
CHECK_SIZEOF(SLoadEntry, 0x28);

// A game's own kinds of components.
struct SLoadEntryListInfo {
  uint mCount;
  SLoadEntry* mEntries;

  inline SLoadEntryListInfo(uint count, SLoadEntry* entries) : mCount(count), mEntries(entries) {}
};
CHECK_SIZEOF(SLoadEntryListInfo, 0x10);

namespace NScriptLoader {

void RegisterExtendedLoadList(rstl::ncrc_ptr< SLoadEntryListInfo >& list);
void UnregisterExtendedLoadList(rstl::ncrc_ptr< SLoadEntryListInfo >& list);

template < typename T, typename... Args >
CGameObjectComponent* const ConstructComponent(CInputStream& in, SGOComponentInfo& info, Args&&... args);
template < typename T >
const rstl::memory_description ComputeSizeForComponent(rstl::memory_description size, const SGOComponentInstanceData&,
                                                       const SGOComponentProperties&);

} // namespace NScriptLoader

template < typename T >
SGOComponentProperties* ConstructProperties(rstl::owned_memory_arena_allocator* arena);
template < typename T >
const rstl::memory_description ComputeComponentPropertiesSize(CInputStream& in, rstl::memory_description size);

// For the lists. Most kinds need nothing of their own; for the others the function's name is given.
#define LOAD_ENTRY_WITH(Type, Size, Construct, Properties)                                                             \
  {Type, &Size, &Construct, &ComputeComponentPropertiesSize< struct Properties >,                                      \
   &::ConstructProperties< struct Properties >}
#define LOAD_ENTRY(Type, Class, Properties)                                                                            \
  LOAD_ENTRY_WITH(Type, NScriptLoader::ComputeSizeForComponent< class Class >,                                         \
                  NScriptLoader::ConstructComponent< class Class >, Properties)
#define LOAD_ENTRY_CONSTRUCT(Type, Class, Construct, Properties)                                                       \
  LOAD_ENTRY_WITH(Type, NScriptLoader::ComputeSizeForComponent< class Class >, Construct, Properties)
