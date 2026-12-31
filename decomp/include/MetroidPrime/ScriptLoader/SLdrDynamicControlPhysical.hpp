#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlPhysical;

struct SLdrDynamicControlPhysical final : SLdrIDynamicControl {
  ELdrPhysicalControlEnum mPhysicalControlEnum;

  SLdrDynamicControlPhysical();
  SLdrDynamicControlPhysical(SLdrDynamicControlPhysical&& other) = default;
  ~SLdrDynamicControlPhysical() override;
  SLdrDynamicControlPhysical& operator=(SLdrDynamicControlPhysical&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlPhysical > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlPhysical >& self) const;

  static void Load(SLdrDynamicControlPhysical& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlPhysical& from, SLdrDynamicControlPhysical& to);
  static SLdrDynamicControlPhysical MakeCopy(const SLdrDynamicControlPhysical& from);
};
CHECK_SIZEOF(SLdrDynamicControlPhysical, 0x10);
