#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterPreset;

struct SLdrCollisionFilterPreset final : SLdrICollisionFilterType {
  ELdrPresetCollisionFilter mPresetCollisionFilter;

  SLdrCollisionFilterPreset();
  SLdrCollisionFilterPreset(SLdrCollisionFilterPreset&& other) = default;
  ~SLdrCollisionFilterPreset() override;
  SLdrCollisionFilterPreset& operator=(SLdrCollisionFilterPreset&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterPreset > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterPreset >& self) const;

  static void Load(SLdrCollisionFilterPreset& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterPreset& from, SLdrCollisionFilterPreset& to);
  static SLdrCollisionFilterPreset MakeCopy(const SLdrCollisionFilterPreset& from);
};
CHECK_SIZEOF(SLdrCollisionFilterPreset, 0x10);
