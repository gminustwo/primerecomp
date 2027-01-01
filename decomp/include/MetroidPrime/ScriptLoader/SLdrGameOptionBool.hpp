#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"

class CGameOptionBool;

struct SLdrGameOptionBool final : SLdrIGameOption {
  CDataEnumValue x8_;
  rstl::string x10_;
  bool x28_;

  SLdrGameOptionBool();
  SLdrGameOptionBool(SLdrGameOptionBool&& other) = default;
  ~SLdrGameOptionBool() override;
  SLdrGameOptionBool& operator=(SLdrGameOptionBool&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameOption > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameOption >& self) const override;
  rstl::auto_ptr< CGameOptionBool > BuildTypedef(const rstl::rc_ptr< SLdrGameOptionBool >& self) const;

  static void Load(SLdrGameOptionBool& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionBool& from, SLdrGameOptionBool& to);
  static SLdrGameOptionBool MakeCopy(const SLdrGameOptionBool& from);
};
CHECK_SIZEOF(SLdrGameOptionBool, 0x30);
