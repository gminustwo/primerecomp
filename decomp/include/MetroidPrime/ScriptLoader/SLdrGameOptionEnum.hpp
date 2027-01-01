#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"

class CGameOptionEnum;

struct SLdrGameOptionEnum final : SLdrIGameOption {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  rstl::string x10_;

  SLdrGameOptionEnum();
  SLdrGameOptionEnum(SLdrGameOptionEnum&& other) = default;
  ~SLdrGameOptionEnum() override;
  SLdrGameOptionEnum& operator=(SLdrGameOptionEnum&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameOption > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameOption >& self) const override;
  rstl::auto_ptr< CGameOptionEnum > BuildTypedef(const rstl::rc_ptr< SLdrGameOptionEnum >& self) const;

  static void Load(SLdrGameOptionEnum& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionEnum& from, SLdrGameOptionEnum& to);
  static SLdrGameOptionEnum MakeCopy(const SLdrGameOptionEnum& from);
};
CHECK_SIZEOF(SLdrGameOptionEnum, 0x28);
