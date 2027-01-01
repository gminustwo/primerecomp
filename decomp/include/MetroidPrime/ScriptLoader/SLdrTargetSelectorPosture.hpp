#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorPosture;

struct SLdrTargetSelectorPosture final : SLdrITargetSelector {
  ELdrPosture mPosture;
  bool mCheckSelf;

  SLdrTargetSelectorPosture();
  SLdrTargetSelectorPosture(SLdrTargetSelectorPosture&& other) = default;
  ~SLdrTargetSelectorPosture() override;
  SLdrTargetSelectorPosture& operator=(SLdrTargetSelectorPosture&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorPosture > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorPosture >& self) const;

  static void Load(SLdrTargetSelectorPosture& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorPosture& from, SLdrTargetSelectorPosture& to);
  static SLdrTargetSelectorPosture MakeCopy(const SLdrTargetSelectorPosture& from);
};
CHECK_SIZEOF(SLdrTargetSelectorPosture, 0x10);
