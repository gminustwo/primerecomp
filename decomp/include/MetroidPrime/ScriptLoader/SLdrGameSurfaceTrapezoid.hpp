#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameSurface.hpp"

class CGameSurfaceTrapezoid;

struct SLdrGameSurfaceTrapezoid final : SLdrIGameSurface {
  float mTopWidth;

  SLdrGameSurfaceTrapezoid();
  SLdrGameSurfaceTrapezoid(SLdrGameSurfaceTrapezoid&& other) = default;
  ~SLdrGameSurfaceTrapezoid() override;
  SLdrGameSurfaceTrapezoid& operator=(SLdrGameSurfaceTrapezoid&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameSurface > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameSurface >& self) const override;
  rstl::auto_ptr< CGameSurfaceTrapezoid > BuildTypedef(const rstl::rc_ptr< SLdrGameSurfaceTrapezoid >& self) const;

  static void Load(SLdrGameSurfaceTrapezoid& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameSurfaceTrapezoid& from, SLdrGameSurfaceTrapezoid& to);
  static SLdrGameSurfaceTrapezoid MakeCopy(const SLdrGameSurfaceTrapezoid& from);
};
CHECK_SIZEOF(SLdrGameSurfaceTrapezoid, 0x10);
