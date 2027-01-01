#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"

class CGameOptionReal;

struct SLdrGameOptionReal final : SLdrIGameOption {
  CDataEnumValue x8_;
  rstl::string x10_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;

  SLdrGameOptionReal();
  SLdrGameOptionReal(SLdrGameOptionReal&& other) = default;
  ~SLdrGameOptionReal() override;
  SLdrGameOptionReal& operator=(SLdrGameOptionReal&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameOption > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameOption >& self) const override;
  rstl::auto_ptr< CGameOptionReal > BuildTypedef(const rstl::rc_ptr< SLdrGameOptionReal >& self) const;

  static void Load(SLdrGameOptionReal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionReal& from, SLdrGameOptionReal& to);
  static SLdrGameOptionReal MakeCopy(const SLdrGameOptionReal& from);
};
CHECK_SIZEOF(SLdrGameOptionReal, 0x38);
