#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

class CDebugMenuDataMenu;

struct SLdrDebugMenuDataMenu final : SLdrIDebugMenuData {
  rstl::string mName;
  TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > > mEntries;

  SLdrDebugMenuDataMenu();
  SLdrDebugMenuDataMenu(SLdrDebugMenuDataMenu&& other) = default;
  ~SLdrDebugMenuDataMenu() override;
  SLdrDebugMenuDataMenu& operator=(SLdrDebugMenuDataMenu&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDebugMenuData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDebugMenuData >& self) const override;
  rstl::auto_ptr< CDebugMenuDataMenu > BuildTypedef(const rstl::rc_ptr< SLdrDebugMenuDataMenu >& self) const;

  static void Load(SLdrDebugMenuDataMenu& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuDataMenu& from, SLdrDebugMenuDataMenu& to);
  static SLdrDebugMenuDataMenu MakeCopy(const SLdrDebugMenuDataMenu& from);
};
CHECK_SIZEOF(SLdrDebugMenuDataMenu, 0x48);
