#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

class CDebugMenuDataReal;

struct SLdrDebugMenuDataReal final : SLdrIDebugMenuData {
  rstl::string mName;
  float mDefault;
  float x24_;
  float x28_;
  float x2c_;

  SLdrDebugMenuDataReal();
  SLdrDebugMenuDataReal(SLdrDebugMenuDataReal&& other) = default;
  ~SLdrDebugMenuDataReal() override;
  SLdrDebugMenuDataReal& operator=(SLdrDebugMenuDataReal&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDebugMenuData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDebugMenuData >& self) const override;
  rstl::auto_ptr< CDebugMenuDataReal > BuildTypedef(const rstl::rc_ptr< SLdrDebugMenuDataReal >& self) const;

  static void Load(SLdrDebugMenuDataReal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuDataReal& from, SLdrDebugMenuDataReal& to);
  static SLdrDebugMenuDataReal MakeCopy(const SLdrDebugMenuDataReal& from);
};
CHECK_SIZEOF(SLdrDebugMenuDataReal, 0x30);
