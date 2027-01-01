#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

class CDebugMenuDataInt;

struct SLdrDebugMenuDataInt final : SLdrIDebugMenuData {
  rstl::string mName;
  TSLdrVector< rstl::string > x20_;
  int mDefault;
  uint x4c_;
  uint x50_;

  SLdrDebugMenuDataInt();
  SLdrDebugMenuDataInt(SLdrDebugMenuDataInt&& other) = default;
  ~SLdrDebugMenuDataInt() override;
  SLdrDebugMenuDataInt& operator=(SLdrDebugMenuDataInt&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDebugMenuData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDebugMenuData >& self) const override;
  rstl::auto_ptr< CDebugMenuDataInt > BuildTypedef(const rstl::rc_ptr< SLdrDebugMenuDataInt >& self) const;

  static void Load(SLdrDebugMenuDataInt& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuDataInt& from, SLdrDebugMenuDataInt& to);
  static SLdrDebugMenuDataInt MakeCopy(const SLdrDebugMenuDataInt& from);
};
CHECK_SIZEOF(SLdrDebugMenuDataInt, 0x58);
