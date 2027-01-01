#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIObjectSelectionMethod.hpp"

class CSequenceObjectSelectionMethod;

struct SLdrSequenceObjectSelectionMethod final : SLdrIObjectSelectionMethod {
  bool mLoop;

  SLdrSequenceObjectSelectionMethod();
  SLdrSequenceObjectSelectionMethod(SLdrSequenceObjectSelectionMethod&& other) = default;
  ~SLdrSequenceObjectSelectionMethod() override;
  SLdrSequenceObjectSelectionMethod& operator=(SLdrSequenceObjectSelectionMethod&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IObjectSelectionMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIObjectSelectionMethod >& self) const override;
  rstl::auto_ptr< CSequenceObjectSelectionMethod > BuildTypedef(const rstl::rc_ptr< SLdrSequenceObjectSelectionMethod >& self) const;

  static void Load(SLdrSequenceObjectSelectionMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSequenceObjectSelectionMethod& from, SLdrSequenceObjectSelectionMethod& to);
  static SLdrSequenceObjectSelectionMethod MakeCopy(const SLdrSequenceObjectSelectionMethod& from);
};
CHECK_SIZEOF(SLdrSequenceObjectSelectionMethod, 0x10);
