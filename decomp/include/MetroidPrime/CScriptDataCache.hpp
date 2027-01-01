#pragma once

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/ScriptLoader/CScriptStringPool.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMemoryInStream;

struct SScriptStringPoolCache : CScriptStringPool< rstl::string > {
  inline SScriptStringPoolCache() {}
  inline SScriptStringPoolCache(CInputStream& in) : CScriptStringPool(in) {}
};
CHECK_SIZEOF(SScriptStringPoolCache, 0x18);

// Everything an area's file says about its objects' components, read once; the components point to it. Those that say
// the same share their properties. The names of the fields are guesses.
class CScriptDataCache {
public:
  enum EUseArenaAllocator { kUAA_No, kUAA_Yes };

  CScriptDataCache();
  ~CScriptDataCache();

  void Unload();
  void InitializeFromStream(CMemoryInStream& in, EUseArenaAllocator useArena);
  void ReadLayerDataFromStream(CMemoryInStream& in);

  // All of these are null when there is no such component.
  const SGOComponentProperties* GetComponentPropertiesByIndex(const CGuid& id, uint index) const;
  SGOComponentProperties* ComponentPropertiesByIndex(uint index);
  const SGOComponentProperties* GetComponentPropertiesByEditorId(const CGuid& id) const;
  SGOComponentProperties* ComponentPropertiesByEditorId(const CGuid& id);
  const SGOComponentInstanceData* InstanceDataByIndex(uint index) const;
  const SGOComponentInstanceData* GetInstanceDataByEditorId(const CGuid& id) const;
  SGOComponentInstanceData* InstanceDataByEditorId(const CGuid& id);
  bool TryGetIndexForEditorId(const CGuid& id, ulong& index) const;

  // The layers' own data: which components they have.
  inline const rstl::vector< uchar >& GetLayerData() const { return mLayerData; }
  inline const SScriptStringPoolCache& GetStrings() const { return mStrings; }

private:
  typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > allocator;

  rstl::owned_memory_arena_allocator mMemory;
  rstl::vector< rstl::auto_ptr< SGOComponentProperties >, allocator > mProperties;
  rstl::vector< rstl::auto_ptr< SGOComponentInstanceData >, allocator > mInstances;
  // By component: its id, in order, and its places in the two above.
  rstl::vector< CGuid, allocator > mEditorIds;
  rstl::vector< uint, allocator > mPropertyIndices;
  rstl::vector< uint, allocator > mInstanceIndices;
  SScriptStringPoolCache mStrings;
  rstl::vector< uchar > mLayerData;
  uint mPropertyCount;
};
CHECK_SIZEOF(CScriptDataCache, 0x118);
