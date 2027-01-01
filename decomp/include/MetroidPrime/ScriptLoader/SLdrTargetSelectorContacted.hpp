#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorContacted;

struct SLdrTargetSelectorContacted final : SLdrITargetSelector {
  SLdrTargetSelectorContacted();
  SLdrTargetSelectorContacted(SLdrTargetSelectorContacted&& other) = default;
  ~SLdrTargetSelectorContacted() override;
  SLdrTargetSelectorContacted& operator=(SLdrTargetSelectorContacted&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorContacted > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorContacted >& self) const;

  static void Load(SLdrTargetSelectorContacted& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorContacted& from, SLdrTargetSelectorContacted& to);
  static SLdrTargetSelectorContacted MakeCopy(const SLdrTargetSelectorContacted& from);
};
CHECK_SIZEOF(SLdrTargetSelectorContacted, 0x8);
