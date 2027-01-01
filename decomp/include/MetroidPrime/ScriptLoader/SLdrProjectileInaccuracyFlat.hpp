#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileInaccuracy.hpp"

class CProjectileInaccuracyFlat;

struct SLdrProjectileInaccuracyFlat final : SLdrIProjectileInaccuracy {
  CMayaSpline mSpline;
  float mFirstShotMissDistance;
  float mFirstShotMinRange;
  float mStillTargetMultiplier;
  bool mFirstShotMisses;

  SLdrProjectileInaccuracyFlat();
  SLdrProjectileInaccuracyFlat(SLdrProjectileInaccuracyFlat&& other) = default;
  ~SLdrProjectileInaccuracyFlat() override;
  SLdrProjectileInaccuracyFlat& operator=(SLdrProjectileInaccuracyFlat&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileInaccuracy > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileInaccuracy >& self) const override;
  rstl::auto_ptr< CProjectileInaccuracyFlat > BuildTypedef(const rstl::rc_ptr< SLdrProjectileInaccuracyFlat >& self) const;

  static void Load(SLdrProjectileInaccuracyFlat& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileInaccuracyFlat& from, SLdrProjectileInaccuracyFlat& to);
  static SLdrProjectileInaccuracyFlat MakeCopy(const SLdrProjectileInaccuracyFlat& from);
};
CHECK_SIZEOF(SLdrProjectileInaccuracyFlat, 0x50);
