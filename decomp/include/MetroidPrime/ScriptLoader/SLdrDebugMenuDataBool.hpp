#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

class CDebugMenuDataBool;

struct SLdrDebugMenuDataBool final : SLdrIDebugMenuData {
  rstl::string mName;
  bool mDefault;

  SLdrDebugMenuDataBool();
  SLdrDebugMenuDataBool(SLdrDebugMenuDataBool&& other) = default;
  ~SLdrDebugMenuDataBool() override;
  SLdrDebugMenuDataBool& operator=(SLdrDebugMenuDataBool&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDebugMenuData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDebugMenuData >& self) const override;
  rstl::auto_ptr< CDebugMenuDataBool > BuildTypedef(const rstl::rc_ptr< SLdrDebugMenuDataBool >& self) const;

  static void Load(SLdrDebugMenuDataBool& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuDataBool& from, SLdrDebugMenuDataBool& to);
  static SLdrDebugMenuDataBool MakeCopy(const SLdrDebugMenuDataBool& from);
};
CHECK_SIZEOF(SLdrDebugMenuDataBool, 0x28);
