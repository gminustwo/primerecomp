#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrCreatureContextInteractionDefinition final {
  rstl::string x0_;
  SLdrMinMaxDouble x18_;
  SLdrMinMaxDouble x20_;
  rstl::rc_ptr< STypedefInterfaceProperties > x28_;
  rstl::rc_ptr< STypedefInterfaceProperties > x38_;
  rstl::string x48_;
  CObjectId x60_;
  TSLdrVector< SLdrFSMVariableOverride > x70_;
  rstl::string x98_;
  CObjectId xb0_;
  TSLdrVector< SLdrFSMVariableOverride > xc0_;
  uint xe8_;
  ELdrContextInteractionInterruptType mContextInteractionInterruptType;
  bool xf0_;
  bool xf1_;
  bool xf2_;
  bool xf3_;

  SLdrCreatureContextInteractionDefinition();
  SLdrCreatureContextInteractionDefinition(SLdrCreatureContextInteractionDefinition&& other) = default;
  ~SLdrCreatureContextInteractionDefinition();
  SLdrCreatureContextInteractionDefinition& operator=(SLdrCreatureContextInteractionDefinition&& other) = default;

  static void Load(SLdrCreatureContextInteractionDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureContextInteractionDefinition& from, SLdrCreatureContextInteractionDefinition& to);
  static SLdrCreatureContextInteractionDefinition MakeCopy(const SLdrCreatureContextInteractionDefinition& from);
};
CHECK_SIZEOF(SLdrCreatureContextInteractionDefinition, 0xf8);
