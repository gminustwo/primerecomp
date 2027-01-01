#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorStateFlags;

struct SLdrTargetSelectorStateFlags final : SLdrITargetSelector {
  SLdrTargetSelectorStateFlags();
  SLdrTargetSelectorStateFlags(SLdrTargetSelectorStateFlags&& other) = default;
  ~SLdrTargetSelectorStateFlags() override;
  SLdrTargetSelectorStateFlags& operator=(SLdrTargetSelectorStateFlags&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorStateFlags > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorStateFlags >& self) const;

  static void Load(SLdrTargetSelectorStateFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorStateFlags& from, SLdrTargetSelectorStateFlags& to);
  static SLdrTargetSelectorStateFlags MakeCopy(const SLdrTargetSelectorStateFlags& from);
};
CHECK_SIZEOF(SLdrTargetSelectorStateFlags, 0x8);
