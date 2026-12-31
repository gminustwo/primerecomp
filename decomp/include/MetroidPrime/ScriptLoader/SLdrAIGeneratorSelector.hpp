#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"

struct SLdrAIGeneratorSelector final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  SLdrCollisionMaterial mCollisionMaterial;
  int x44_;
  int x48_;
  int x4c_;
  float x50_;
  uint x54_;
  float x58_;
  bool x5c_;
  bool x5d_;
  bool x5e_;
  bool x5f_;

  SLdrAIGeneratorSelector();
  SLdrAIGeneratorSelector(SLdrAIGeneratorSelector&& other) = default;
  ~SLdrAIGeneratorSelector() override;
  SLdrAIGeneratorSelector& operator=(SLdrAIGeneratorSelector&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAIGeneratorSelector& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIGeneratorSelector& from, SLdrAIGeneratorSelector& to);
  static SLdrAIGeneratorSelector MakeCopy(const SLdrAIGeneratorSelector& from);
};
CHECK_SIZEOF(SLdrAIGeneratorSelector, 0x60);
