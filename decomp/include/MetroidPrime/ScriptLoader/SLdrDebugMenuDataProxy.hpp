#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

class CDebugMenuDataProxy;

struct SLdrDebugMenuDataProxy final : SLdrIDebugMenuData {
  rstl::string mName;
  rstl::string x20_;

  SLdrDebugMenuDataProxy();
  SLdrDebugMenuDataProxy(SLdrDebugMenuDataProxy&& other) = default;
  ~SLdrDebugMenuDataProxy() override;
  SLdrDebugMenuDataProxy& operator=(SLdrDebugMenuDataProxy&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDebugMenuData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDebugMenuData >& self) const override;
  rstl::auto_ptr< CDebugMenuDataProxy > BuildTypedef(const rstl::rc_ptr< SLdrDebugMenuDataProxy >& self) const;

  static void Load(SLdrDebugMenuDataProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuDataProxy& from, SLdrDebugMenuDataProxy& to);
  static SLdrDebugMenuDataProxy MakeCopy(const SLdrDebugMenuDataProxy& from);
};
CHECK_SIZEOF(SLdrDebugMenuDataProxy, 0x38);
