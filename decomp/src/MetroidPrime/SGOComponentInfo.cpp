#include "MetroidPrime/SGOComponentInfo.hpp"

SGOComponentInfo::SGOComponentInfo(TUniqueId uniqueId, const CGuid& editorId, const CObjectId& id,
                                   EActiveOnConstruction active,
                                   rstl::vector< SConnection, SScriptAllocator >&& connections,
                                   SScriptLinkList&& links,
                                   const rstl::auto_ptr< const SGOComponentProperties >& properties)
: SGOComponentInfo(rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >(), nullptr, uniqueId, id, active,
                   rstl::auto_ptr< SGOComponentInstanceData >(NEW SGOComponentInstanceData()), properties) {
  mInstance->mEditorId = editorId;
  static_cast< SConnectionList::base& >(mInstance->mConnections) =
      static_cast< rstl::vector< SConnection, SScriptAllocator >&& >(connections);
  mInstance->mLinks = static_cast< SScriptLinkList&& >(links);
}

SGOComponentInfo::SGOComponentInfo(TUniqueId uniqueId, const CObjectId& id, EActiveOnConstruction active,
                                   rstl::auto_ptr< SGOComponentInstanceData >&& instance,
                                   const rstl::auto_ptr< const SGOComponentProperties >& properties)
: SGOComponentInfo(rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >(), nullptr, uniqueId, id, active,
                   static_cast< rstl::auto_ptr< SGOComponentInstanceData >&& >(instance), properties) {}

SGOComponentInfo::SGOComponentInfo(const rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >& arena,
                                   const SScriptStringPoolCache* strings, TUniqueId uniqueId, const CObjectId& id,
                                   EActiveOnConstruction active,
                                   rstl::auto_ptr< SGOComponentInstanceData >&& instance,
                                   const rstl::auto_ptr< const SGOComponentProperties >& properties)
: mArena(arena)
, mStrings(strings)
, mUniqueId(uniqueId)
, mId(id)
, mActive(active == kAOC_Yes)
, mInstance(instance)
, mProperties(properties) {
  mInstance->mArena = mArena;
}
