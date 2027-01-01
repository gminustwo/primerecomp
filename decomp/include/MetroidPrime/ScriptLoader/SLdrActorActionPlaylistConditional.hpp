#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorActionConditionalData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorActionPlaylist.hpp"

class CActorActionPlaylistConditional;

struct SLdrActorActionPlaylistConditional final : SLdrIActorActionPlaylist {
  TSLdrVector< SLdrActorActionConditionalData > mEntries;

  SLdrActorActionPlaylistConditional();
  SLdrActorActionPlaylistConditional(SLdrActorActionPlaylistConditional&& other) = default;
  ~SLdrActorActionPlaylistConditional() override;
  SLdrActorActionPlaylistConditional& operator=(SLdrActorActionPlaylistConditional&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IActorActionPlaylist > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorActionPlaylist >& self) const override;
  rstl::auto_ptr< CActorActionPlaylistConditional > BuildTypedef(const rstl::rc_ptr< SLdrActorActionPlaylistConditional >& self) const;

  static void Load(SLdrActorActionPlaylistConditional& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorActionPlaylistConditional& from, SLdrActorActionPlaylistConditional& to);
  static SLdrActorActionPlaylistConditional MakeCopy(const SLdrActorActionPlaylistConditional& from);
};
CHECK_SIZEOF(SLdrActorActionPlaylistConditional, 0x30);
