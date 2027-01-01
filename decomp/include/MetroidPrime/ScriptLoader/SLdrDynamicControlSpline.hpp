#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlSpline;

struct SLdrDynamicControlSpline final : SLdrIDynamicControl {
  CMayaSpline mSpline;
  rstl::rc_ptr< STypedefInterfaceProperties > mControl;
  rstl::string x50_;

  SLdrDynamicControlSpline();
  SLdrDynamicControlSpline(SLdrDynamicControlSpline&& other) = default;
  ~SLdrDynamicControlSpline() override;
  SLdrDynamicControlSpline& operator=(SLdrDynamicControlSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlSpline > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlSpline >& self) const;

  static void Load(SLdrDynamicControlSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlSpline& from, SLdrDynamicControlSpline& to);
  static SLdrDynamicControlSpline MakeCopy(const SLdrDynamicControlSpline& from);
};
CHECK_SIZEOF(SLdrDynamicControlSpline, 0x68);
