#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataInt.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlDebugMenuInt;

struct SLdrDynamicControlDebugMenuInt final : SLdrIDynamicControl {
  rstl::string mName;
  rstl::rc_ptr< SLdrDebugMenuDataInt > mMenuData;
  rstl::rc_ptr< STypedefInterfaceProperties > mWhenEqual;
  rstl::rc_ptr< STypedefInterfaceProperties > mOtherwise;
  int mValue;
  bool mAddToDebugMenu;

  SLdrDynamicControlDebugMenuInt();
  SLdrDynamicControlDebugMenuInt(SLdrDynamicControlDebugMenuInt&& other) = default;
  ~SLdrDynamicControlDebugMenuInt() override;
  SLdrDynamicControlDebugMenuInt& operator=(SLdrDynamicControlDebugMenuInt&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlDebugMenuInt > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlDebugMenuInt >& self) const;

  static void Load(SLdrDynamicControlDebugMenuInt& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlDebugMenuInt& from, SLdrDynamicControlDebugMenuInt& to);
  static SLdrDynamicControlDebugMenuInt MakeCopy(const SLdrDynamicControlDebugMenuInt& from);
};
CHECK_SIZEOF(SLdrDynamicControlDebugMenuInt, 0x58);
