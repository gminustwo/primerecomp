#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameSurface.hpp"

class CGameSurfaceSphere;

struct SLdrGameSurfaceSphere final : SLdrIGameSurface {
  SLdrGameSurfaceSphere();
  SLdrGameSurfaceSphere(SLdrGameSurfaceSphere&& other) = default;
  ~SLdrGameSurfaceSphere() override;
  SLdrGameSurfaceSphere& operator=(SLdrGameSurfaceSphere&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameSurface > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameSurface >& self) const override;
  rstl::auto_ptr< CGameSurfaceSphere > BuildTypedef(const rstl::rc_ptr< SLdrGameSurfaceSphere >& self) const;

  static void Load(SLdrGameSurfaceSphere& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameSurfaceSphere& from, SLdrGameSurfaceSphere& to);
  static SLdrGameSurfaceSphere MakeCopy(const SLdrGameSurfaceSphere& from);
};
CHECK_SIZEOF(SLdrGameSurfaceSphere, 0x8);
