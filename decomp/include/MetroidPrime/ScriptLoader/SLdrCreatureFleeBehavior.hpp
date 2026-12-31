#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrCreatureFleeBehavior final : SGOComponentProperties {
  SLdrMinMaxDouble mMinMaxDouble;
  SLdrFactionFlags mFactionFlags;
  rstl::rc_ptr< STypedefInterfaceProperties > x78_;
  TSLdrVector< int > x88_;
  float xb0_;
  float xb4_;
  float xb8_;
  float xbc_;
  float xc0_;
  float xc4_;
  float xc8_;
  bool xcc_;
  bool xcd_;
  bool xce_;
  bool xcf_;

  SLdrCreatureFleeBehavior();
  SLdrCreatureFleeBehavior(SLdrCreatureFleeBehavior&& other) = default;
  ~SLdrCreatureFleeBehavior() override;
  SLdrCreatureFleeBehavior& operator=(SLdrCreatureFleeBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureFleeBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureFleeBehavior& from, SLdrCreatureFleeBehavior& to);
  static SLdrCreatureFleeBehavior MakeCopy(const SLdrCreatureFleeBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureFleeBehavior, 0xd0);
