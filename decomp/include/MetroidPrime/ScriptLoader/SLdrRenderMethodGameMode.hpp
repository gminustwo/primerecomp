#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"

class CRenderMethodGameMode;

struct SLdrRenderMethodGameMode final : SLdrIRenderMethod {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrRenderMethodGameMode();
  SLdrRenderMethodGameMode(SLdrRenderMethodGameMode&& other) = default;
  ~SLdrRenderMethodGameMode() override;
  SLdrRenderMethodGameMode& operator=(SLdrRenderMethodGameMode&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderMethodGameMode > BuildTypedef(const rstl::rc_ptr< SLdrRenderMethodGameMode >& self) const;

  static void Load(SLdrRenderMethodGameMode& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderMethodGameMode& from, SLdrRenderMethodGameMode& to);
  static SLdrRenderMethodGameMode MakeCopy(const SLdrRenderMethodGameMode& from);
};
CHECK_SIZEOF(SLdrRenderMethodGameMode, 0x18);
