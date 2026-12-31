#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorOnScreen;

struct SLdrTargetSelectorOnScreen final : SLdrITargetSelector {
  bool mCheckVisibility;
  bool mCheckSelf;

  SLdrTargetSelectorOnScreen();
  SLdrTargetSelectorOnScreen(SLdrTargetSelectorOnScreen&& other) = default;
  ~SLdrTargetSelectorOnScreen() override;
  SLdrTargetSelectorOnScreen& operator=(SLdrTargetSelectorOnScreen&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorOnScreen > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorOnScreen >& self) const;

  static void Load(SLdrTargetSelectorOnScreen& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorOnScreen& from, SLdrTargetSelectorOnScreen& to);
  static SLdrTargetSelectorOnScreen MakeCopy(const SLdrTargetSelectorOnScreen& from);
};
CHECK_SIZEOF(SLdrTargetSelectorOnScreen, 0x10);
