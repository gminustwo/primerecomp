#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionPlayerRangedAttack;

struct SLdrProjectileMotionPlayerRangedAttack final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  float mMinImpulse;
  float mMaxImpulse;

  SLdrProjectileMotionPlayerRangedAttack();
  SLdrProjectileMotionPlayerRangedAttack(SLdrProjectileMotionPlayerRangedAttack&& other) = default;
  ~SLdrProjectileMotionPlayerRangedAttack() override;
  SLdrProjectileMotionPlayerRangedAttack& operator=(SLdrProjectileMotionPlayerRangedAttack&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionPlayerRangedAttack > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionPlayerRangedAttack >& self) const;

  static void Load(SLdrProjectileMotionPlayerRangedAttack& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionPlayerRangedAttack& from, SLdrProjectileMotionPlayerRangedAttack& to);
  static SLdrProjectileMotionPlayerRangedAttack MakeCopy(const SLdrProjectileMotionPlayerRangedAttack& from);
};
CHECK_SIZEOF(SLdrProjectileMotionPlayerRangedAttack, 0x18);
