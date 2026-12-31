#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlDebugMenuRealMultiplier;

struct SLdrDynamicControlDebugMenuRealMultiplier final : SLdrIDynamicControl {
  rstl::string mName;
  rstl::rc_ptr< SLdrDebugMenuDataReal > mMenuData;
  rstl::rc_ptr< STypedefInterfaceProperties > mControl;
  bool mAddToDebugMenu;

  SLdrDynamicControlDebugMenuRealMultiplier();
  SLdrDynamicControlDebugMenuRealMultiplier(SLdrDynamicControlDebugMenuRealMultiplier&& other) = default;
  ~SLdrDynamicControlDebugMenuRealMultiplier() override;
  SLdrDynamicControlDebugMenuRealMultiplier& operator=(SLdrDynamicControlDebugMenuRealMultiplier&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlDebugMenuRealMultiplier > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlDebugMenuRealMultiplier >& self) const;

  static void Load(SLdrDynamicControlDebugMenuRealMultiplier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlDebugMenuRealMultiplier& from, SLdrDynamicControlDebugMenuRealMultiplier& to);
  static SLdrDynamicControlDebugMenuRealMultiplier MakeCopy(const SLdrDynamicControlDebugMenuRealMultiplier& from);
};
CHECK_SIZEOF(SLdrDynamicControlDebugMenuRealMultiplier, 0x48);
