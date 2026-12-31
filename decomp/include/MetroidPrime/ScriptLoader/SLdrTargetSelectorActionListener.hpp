#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorActionListenerActionData.hpp"

class CTargetSelectorActionListener;

struct SLdrTargetSelectorActionListener final : SLdrITargetSelector {
  SLdrTargetSelectorActionListenerActionData mTargetSelectorActionListenerActionData;

  SLdrTargetSelectorActionListener();
  SLdrTargetSelectorActionListener(SLdrTargetSelectorActionListener&& other) = default;
  ~SLdrTargetSelectorActionListener() override;
  SLdrTargetSelectorActionListener& operator=(SLdrTargetSelectorActionListener&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorActionListener > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorActionListener >& self) const;

  static void Load(SLdrTargetSelectorActionListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorActionListener& from, SLdrTargetSelectorActionListener& to);
  static SLdrTargetSelectorActionListener MakeCopy(const SLdrTargetSelectorActionListener& from);
};
CHECK_SIZEOF(SLdrTargetSelectorActionListener, 0x10);
