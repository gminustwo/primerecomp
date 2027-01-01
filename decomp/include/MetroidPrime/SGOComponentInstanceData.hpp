#pragma once

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

class CInputStream;
struct SScriptStringPoolCache;

// What the level's file says about a component apart from its properties: above all its connections and links. The names
// of the fields are guesses.
struct SGOComponentInstanceData {
  SGOComponentInstanceData();
  SGOComponentInstanceData(CInputStream& in, SScriptStringPoolCache& strings,
                           rstl::owned_memory_arena_allocator* arena);

  rstl::auto_ptr< SGOComponentInstanceData > Clone() const;
  rstl::auto_ptr< SGOComponentInstanceData >
  Clone(const rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >& arena) const;

  // How much memory it takes behind what is already in there.
  static rstl::memory_description ComputeSizeFromStream(const rstl::memory_description& size, CInputStream& in);
  static rstl::memory_description ComputeSizeForClone(rstl::memory_description size,
                                                      const SGOComponentInstanceData& from);

  rstl::ncrc_ptr< rstl::owned_memory_arena_allocator > mArena;
  CGuid mEditorId;
  SConnectionList mConnections;
  SScriptLinkList mLinks;
  rstl::auto_ptr< uchar > mRest; // whatever else the file has for it
  ulong mRestSize;
};
CHECK_SIZEOF(SGOComponentInstanceData, 0x88);
