#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionTokenSetArray.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAttackManagerScoringCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrAttackManager final : SGOComponentProperties {
  CDataEnumBitField x8_;
  CDataEnumBitField x70_;
  CDataEnumValue xd8_;
  SLdrMinMaxDouble mMinMaxDouble;
  TSLdrVector< rstl::rc_ptr< SLdrIAttackManagerScoringCriterion > > xe8_;
  TSLdrVector< SLdrCreatureActionTokenSetArray > x110_;
  ELdrAttackManagerTargetType mAttackManagerTargetType;
  uint x13c_;
  bool x140_;

  SLdrAttackManager();
  SLdrAttackManager(SLdrAttackManager&& other) = default;
  ~SLdrAttackManager() override;
  SLdrAttackManager& operator=(SLdrAttackManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAttackManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackManager& from, SLdrAttackManager& to);
  static SLdrAttackManager MakeCopy(const SLdrAttackManager& from);
};
CHECK_SIZEOF(SLdrAttackManager, 0x148);
