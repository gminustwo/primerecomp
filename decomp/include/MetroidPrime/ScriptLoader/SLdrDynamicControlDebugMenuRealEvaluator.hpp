#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"

class CDynamicControlDebugMenuRealEvaluator;

struct SLdrDynamicControlDebugMenuRealEvaluator final : SLdrIDynamicControl {
  rstl::string mName;
  rstl::rc_ptr< SLdrDebugMenuDataReal > mMenuData;
  rstl::rc_ptr< STypedefInterfaceProperties > mControl;
  bool mAddToDebugMenu;

  SLdrDynamicControlDebugMenuRealEvaluator();
  SLdrDynamicControlDebugMenuRealEvaluator(SLdrDynamicControlDebugMenuRealEvaluator&& other) = default;
  ~SLdrDynamicControlDebugMenuRealEvaluator() override;
  SLdrDynamicControlDebugMenuRealEvaluator& operator=(SLdrDynamicControlDebugMenuRealEvaluator&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IDynamicControl > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicControl >& self) const override;
  rstl::auto_ptr< CDynamicControlDebugMenuRealEvaluator > BuildTypedef(const rstl::rc_ptr< SLdrDynamicControlDebugMenuRealEvaluator >& self) const;

  static void Load(SLdrDynamicControlDebugMenuRealEvaluator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlDebugMenuRealEvaluator& from, SLdrDynamicControlDebugMenuRealEvaluator& to);
  static SLdrDynamicControlDebugMenuRealEvaluator MakeCopy(const SLdrDynamicControlDebugMenuRealEvaluator& from);
};
CHECK_SIZEOF(SLdrDynamicControlDebugMenuRealEvaluator, 0x48);
