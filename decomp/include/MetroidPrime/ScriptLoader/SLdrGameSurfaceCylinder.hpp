#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameSurface.hpp"

class CGameSurfaceCylinder;

struct SLdrGameSurfaceCylinder final : SLdrIGameSurface {
  SLdrGameSurfaceCylinder();
  SLdrGameSurfaceCylinder(SLdrGameSurfaceCylinder&& other) = default;
  ~SLdrGameSurfaceCylinder() override;
  SLdrGameSurfaceCylinder& operator=(SLdrGameSurfaceCylinder&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameSurface > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameSurface >& self) const override;
  rstl::auto_ptr< CGameSurfaceCylinder > BuildTypedef(const rstl::rc_ptr< SLdrGameSurfaceCylinder >& self) const;

  static void Load(SLdrGameSurfaceCylinder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameSurfaceCylinder& from, SLdrGameSurfaceCylinder& to);
  static SLdrGameSurfaceCylinder MakeCopy(const SLdrGameSurfaceCylinder& from);
};
CHECK_SIZEOF(SLdrGameSurfaceCylinder, 0x8);
