#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIShape.hpp"

class CCircle;

struct SLdrCircle final : SLdrIShape {
  float x8_;
  uint xc_;

  SLdrCircle();
  SLdrCircle(SLdrCircle&& other) = default;
  ~SLdrCircle() override;
  SLdrCircle& operator=(SLdrCircle&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IShape > BuildTypedefInterface(const rstl::rc_ptr< SLdrIShape >& self) const override;
  rstl::auto_ptr< CCircle > BuildTypedef(const rstl::rc_ptr< SLdrCircle >& self) const;

  static void Load(SLdrCircle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCircle& from, SLdrCircle& to);
  static SLdrCircle MakeCopy(const SLdrCircle& from);
};
CHECK_SIZEOF(SLdrCircle, 0x10);
