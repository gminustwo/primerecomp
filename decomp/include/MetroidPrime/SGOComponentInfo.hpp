#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

struct SScriptStringPoolCache;

// What a component is constructed from. The names of the fields are guesses.
struct SGOComponentInfo {
  enum EActiveOnConstruction { kAOC_No, kAOC_Yes };

  SGOComponentInfo(TUniqueId uniqueId, const CGuid& editorId, const CObjectId& id, EActiveOnConstruction active,
                   rstl::vector< SConnection, SScriptAllocator >&& connections, SScriptLinkList&& links,
                   const rstl::auto_ptr< const SGOComponentProperties >& properties);
  SGOComponentInfo(TUniqueId uniqueId, const CObjectId& id, EActiveOnConstruction active,
                   rstl::auto_ptr< SGOComponentInstanceData >&& instance,
                   const rstl::auto_ptr< const SGOComponentProperties >& properties);
  SGOComponentInfo(const rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >& arena,
                   const SScriptStringPoolCache* strings, TUniqueId uniqueId, const CObjectId& id,
                   EActiveOnConstruction active, rstl::auto_ptr< SGOComponentInstanceData >&& instance,
                   const rstl::auto_ptr< const SGOComponentProperties >& properties);

  rstl::ncrc_ptr< rstl::owned_memory_arena_allocator > mArena; // null: the component goes on the heap
  const SScriptStringPoolCache* mStrings;
  TUniqueId mUniqueId;
  CObjectId mId;
  bool mActive;
  rstl::auto_ptr< SGOComponentInstanceData > mInstance;
  rstl::auto_ptr< const SGOComponentProperties > mProperties;
};
CHECK_SIZEOF(SGOComponentInfo, 0x50);
