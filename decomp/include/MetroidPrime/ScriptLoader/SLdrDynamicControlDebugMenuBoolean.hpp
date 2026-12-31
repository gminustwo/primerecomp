#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlDebugMenuBoolean;

struct SLdrDynamicControlDebugMenuBoolean final : SLdrIDynamicControl {
  rstl::string mName;
  rstl::rc_ptr< STypedefInterfaceProperties > mWhenEqual;
  rstl::rc_ptr< STypedefInterfaceProperties > mOtherwise;
  bool mAddToDebugMenu;
  bool mDefault;
  bool mValue;

  SLdrDynamicControlDebugMenuBoolean();
  SLdrDynamicControlDebugMenuBoolean(SLdrDynamicControlDebugMenuBoolean&& other) = default;
  ~SLdrDynamicControlDebugMenuBoolean() override;
  SLdrDynamicControlDebugMenuBoolean& operator=(SLdrDynamicControlDebugMenuBoolean&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlDebugMenuBoolean > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlDebugMenuBoolean >& self) const;

  static void Load(SLdrDynamicControlDebugMenuBoolean& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlDebugMenuBoolean& from, SLdrDynamicControlDebugMenuBoolean& to);
  static SLdrDynamicControlDebugMenuBoolean MakeCopy(const SLdrDynamicControlDebugMenuBoolean& from);
};
CHECK_SIZEOF(SLdrDynamicControlDebugMenuBoolean, 0x48);
