#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionIncomingProjectile;

struct SLdrCreatureConditionIncomingProjectile final : SLdrICreatureCondition {
  TSLdrVector< CDataEnumValue > mOnlyWeaponTypes;
  CDataEnumBitField mOnlyWeaponTypeSet;
  TSLdrVector< CDataEnumValue > mIgnoredWeaponTypes;
  CDataEnumBitField mIgnoredWeaponTypeSet;
  float mMaxTime;
  float mExtraRadius;
  float mMaxDistanceAtRest;
  bool mUseOnlyWeaponTypes;

  SLdrCreatureConditionIncomingProjectile();
  SLdrCreatureConditionIncomingProjectile(SLdrCreatureConditionIncomingProjectile&& other) = default;
  ~SLdrCreatureConditionIncomingProjectile() override;
  SLdrCreatureConditionIncomingProjectile& operator=(SLdrCreatureConditionIncomingProjectile&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionIncomingProjectile > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionIncomingProjectile >& self) const;

  static void Load(SLdrCreatureConditionIncomingProjectile& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionIncomingProjectile& from, SLdrCreatureConditionIncomingProjectile& to);
  static SLdrCreatureConditionIncomingProjectile MakeCopy(const SLdrCreatureConditionIncomingProjectile& from);
};
CHECK_SIZEOF(SLdrCreatureConditionIncomingProjectile, 0x138);
