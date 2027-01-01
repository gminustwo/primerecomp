#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorLinked;

struct SLdrTargetSelectorLinked final : SLdrITargetSelector {
  float mMaxDistance;
  bool mAllowMatchingTypes;

  SLdrTargetSelectorLinked();
  SLdrTargetSelectorLinked(SLdrTargetSelectorLinked&& other) = default;
  ~SLdrTargetSelectorLinked() override;
  SLdrTargetSelectorLinked& operator=(SLdrTargetSelectorLinked&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorLinked > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorLinked >& self) const;

  static void Load(SLdrTargetSelectorLinked& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorLinked& from, SLdrTargetSelectorLinked& to);
  static SLdrTargetSelectorLinked MakeCopy(const SLdrTargetSelectorLinked& from);
};
CHECK_SIZEOF(SLdrTargetSelectorLinked, 0x10);
