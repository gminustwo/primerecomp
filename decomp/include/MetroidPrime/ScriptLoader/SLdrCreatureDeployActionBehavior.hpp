#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionCollection.hpp"

struct SLdrCreatureDeployActionBehavior final : SGOComponentProperties {
  TSLdrVector< SLdrCreatureActionCollection > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  CDataEnumBitField x40_;
  CDataEnumValue xa8_;
  CDataEnumBitField xb0_;

  SLdrCreatureDeployActionBehavior();
  SLdrCreatureDeployActionBehavior(SLdrCreatureDeployActionBehavior&& other) = default;
  ~SLdrCreatureDeployActionBehavior() override;
  SLdrCreatureDeployActionBehavior& operator=(SLdrCreatureDeployActionBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureDeployActionBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureDeployActionBehavior& from, SLdrCreatureDeployActionBehavior& to);
  static SLdrCreatureDeployActionBehavior MakeCopy(const SLdrCreatureDeployActionBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureDeployActionBehavior, 0x118);
