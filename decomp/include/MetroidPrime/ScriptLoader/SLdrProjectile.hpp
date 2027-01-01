#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileCollisionDataNew.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileLaunchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileLifetimeData.hpp"

struct SLdrProjectile final : SGOComponentProperties {
  SLdrProjectileLaunchData mProjectileLaunchData;
  SLdrProjectileLifetimeData mProjectileLifetimeData;
  SLdrProjectileCollisionDataNew mProjectileCollisionDataNew;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x248_;
  SLdrCollisionFilters mCollisionFilters;
  TSLdrVector< rstl::rc_ptr< SLdrIProjectileMotion > > x288_;
  float x2b0_;
  bool x2b4_;
  bool x2b5_;
  bool x2b6_;
  bool x2b7_;
  bool x2b8_;
  bool x2b9_;

  SLdrProjectile();
  SLdrProjectile(SLdrProjectile&& other) = default;
  ~SLdrProjectile() override;
  SLdrProjectile& operator=(SLdrProjectile&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProjectile& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectile& from, SLdrProjectile& to);
  static SLdrProjectile MakeCopy(const SLdrProjectile& from);
};
CHECK_SIZEOF(SLdrProjectile, 0x2c0);
