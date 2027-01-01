#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileBounceData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileCollisionResponseData.hpp"

struct SLdrProjectileCollisionDataNew final {
  SLdrProjectileBounceData x0_;
  SLdrProjectileBounceData x60_;
  rstl::rc_ptr< STypedefInterfaceProperties > xc0_;
  TSLdrVector< SLdrProjectileCollisionResponseData > xd0_;
  rstl::rc_ptr< STypedefInterfaceProperties > xf8_;
  float x108_;
  ELdrMaterialTypeEnum mMaterialTypeEnum;
  uint x110_;
  bool x114_;
  bool x115_;
  bool x116_;
  bool x117_;
  bool x118_;
  bool x119_;
  bool x11a_;
  bool x11b_;
  bool x11c_;
  bool x11d_;
  bool x11e_;
  bool x11f_;

  SLdrProjectileCollisionDataNew();
  SLdrProjectileCollisionDataNew(SLdrProjectileCollisionDataNew&& other) = default;
  ~SLdrProjectileCollisionDataNew();
  SLdrProjectileCollisionDataNew& operator=(SLdrProjectileCollisionDataNew&& other) = default;

  static void Load(SLdrProjectileCollisionDataNew& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileCollisionDataNew& from, SLdrProjectileCollisionDataNew& to);
  static SLdrProjectileCollisionDataNew MakeCopy(const SLdrProjectileCollisionDataNew& from);
};
CHECK_SIZEOF(SLdrProjectileCollisionDataNew, 0x120);
