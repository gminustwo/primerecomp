#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"

class CGameOptionInt;

struct SLdrGameOptionInt final : SLdrIGameOption {
  CDataEnumValue x8_;
  rstl::string x10_;
  uint x28_;
  uint x2c_;
  int x30_;

  SLdrGameOptionInt();
  SLdrGameOptionInt(SLdrGameOptionInt&& other) = default;
  ~SLdrGameOptionInt() override;
  SLdrGameOptionInt& operator=(SLdrGameOptionInt&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameOption > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameOption >& self) const override;
  rstl::auto_ptr< CGameOptionInt > BuildTypedef(const rstl::rc_ptr< SLdrGameOptionInt >& self) const;

  static void Load(SLdrGameOptionInt& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionInt& from, SLdrGameOptionInt& to);
  static SLdrGameOptionInt MakeCopy(const SLdrGameOptionInt& from);
};
CHECK_SIZEOF(SLdrGameOptionInt, 0x38);
