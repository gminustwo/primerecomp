#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlReference;

struct SLdrDynamicControlReference final : SLdrIDynamicControl {
  CDataEnumValue mCommand;

  SLdrDynamicControlReference();
  SLdrDynamicControlReference(SLdrDynamicControlReference&& other) = default;
  ~SLdrDynamicControlReference() override;
  SLdrDynamicControlReference& operator=(SLdrDynamicControlReference&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlReference > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlReference >& self) const;

  static void Load(SLdrDynamicControlReference& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlReference& from, SLdrDynamicControlReference& to);
  static SLdrDynamicControlReference MakeCopy(const SLdrDynamicControlReference& from);
};
CHECK_SIZEOF(SLdrDynamicControlReference, 0x10);
