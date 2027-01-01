#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIShape.hpp"

class CRectangle;

struct SLdrRectangle final : SLdrIShape {
  float x8_;
  float xc_;

  SLdrRectangle();
  SLdrRectangle(SLdrRectangle&& other) = default;
  ~SLdrRectangle() override;
  SLdrRectangle& operator=(SLdrRectangle&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IShape > BuildTypedefInterface(const rstl::rc_ptr< SLdrIShape >& self) const override;
  rstl::auto_ptr< CRectangle > BuildTypedef(const rstl::rc_ptr< SLdrRectangle >& self) const;

  static void Load(SLdrRectangle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRectangle& from, SLdrRectangle& to);
  static SLdrRectangle MakeCopy(const SLdrRectangle& from);
};
CHECK_SIZEOF(SLdrRectangle, 0x10);
