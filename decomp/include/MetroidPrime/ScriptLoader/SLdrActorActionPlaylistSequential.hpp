#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorActionPlaylist.hpp"

class CActorActionPlaylistSequential;

struct SLdrActorActionPlaylistSequential final : SLdrIActorActionPlaylist {
  TSLdrVector< int > mActionIndices;

  SLdrActorActionPlaylistSequential();
  SLdrActorActionPlaylistSequential(SLdrActorActionPlaylistSequential&& other) = default;
  ~SLdrActorActionPlaylistSequential() override;
  SLdrActorActionPlaylistSequential& operator=(SLdrActorActionPlaylistSequential&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IActorActionPlaylist > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorActionPlaylist >& self) const override;
  rstl::auto_ptr< CActorActionPlaylistSequential > BuildTypedef(const rstl::rc_ptr< SLdrActorActionPlaylistSequential >& self) const;

  static void Load(SLdrActorActionPlaylistSequential& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorActionPlaylistSequential& from, SLdrActorActionPlaylistSequential& to);
  static SLdrActorActionPlaylistSequential MakeCopy(const SLdrActorActionPlaylistSequential& from);
};
CHECK_SIZEOF(SLdrActorActionPlaylistSequential, 0x30);
