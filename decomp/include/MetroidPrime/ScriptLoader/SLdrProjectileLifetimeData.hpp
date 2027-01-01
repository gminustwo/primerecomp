#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileColorFadeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileEffectData.hpp"

struct SLdrProjectileLifetimeData final {
  TSLdrVector< SLdrProjectileEffectData > x0_;
  CObjectId x28_;
  CVector3f x38_;
  CVector3f x44_;
  CVector3f x50_;
  SLdrProjectileColorFadeData mProjectileColorFadeData;
  CVector3f x98_;
  float xa4_;
  float xa8_;
  float xac_;
  float xb0_;
  float xb4_;
  uint xb8_;
  ELdrProjectileOrientation mProjectileOrientation;
  ELdrProjectileOrientationDirection mProjectileOrientationDirection;
  float xc4_;
  bool xc8_;
  bool xc9_;
  bool xca_;
  bool xcb_;
  bool xcc_;
  bool xcd_;
  bool xce_;
  bool xcf_;
  bool xd0_;
  bool xd1_;

  SLdrProjectileLifetimeData();
  SLdrProjectileLifetimeData(SLdrProjectileLifetimeData&& other) = default;
  ~SLdrProjectileLifetimeData();
  SLdrProjectileLifetimeData& operator=(SLdrProjectileLifetimeData&& other) = default;

  static void Load(SLdrProjectileLifetimeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileLifetimeData& from, SLdrProjectileLifetimeData& to);
  static SLdrProjectileLifetimeData MakeCopy(const SLdrProjectileLifetimeData& from);
};
CHECK_SIZEOF(SLdrProjectileLifetimeData, 0xd8);
