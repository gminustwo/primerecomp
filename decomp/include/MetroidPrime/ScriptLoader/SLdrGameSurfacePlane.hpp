#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameSurface.hpp"

class CGameSurfacePlane;

struct SLdrGameSurfacePlane final : SLdrIGameSurface {
  SLdrGameSurfacePlane();
  SLdrGameSurfacePlane(SLdrGameSurfacePlane&& other) = default;
  ~SLdrGameSurfacePlane() override;
  SLdrGameSurfacePlane& operator=(SLdrGameSurfacePlane&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameSurface > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameSurface >& self) const override;
  rstl::auto_ptr< CGameSurfacePlane > BuildTypedef(const rstl::rc_ptr< SLdrGameSurfacePlane >& self) const;

  static void Load(SLdrGameSurfacePlane& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameSurfacePlane& from, SLdrGameSurfacePlane& to);
  static SLdrGameSurfacePlane MakeCopy(const SLdrGameSurfacePlane& from);
};
CHECK_SIZEOF(SLdrGameSurfacePlane, 0x8);
