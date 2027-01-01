#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrPickupData final {
  CDataEnumValue x0_;
  SLdrExplosionData mExplosionData;
  CObjectId x3c_;
  CObjectId x4c_;
  CObjectId x5c_;
  CObjectId x6c_;
  CObjectId x7c_;
  uint x8c_;
  uint x90_;
  int x94_;
  uint x98_;
  uint x9c_;
  uint xa0_;
  float xa4_;
  uint xa8_;
  uint xac_;
  uint xb0_;
  float xb4_;
  ELdrPickupMovement mPickupMovement;
  bool xbc_;
  bool xbd_;
  bool xbe_;
  bool xbf_;
  bool xc0_;
  bool xc1_;
  bool xc2_;
  bool xc3_;

  SLdrPickupData();
  SLdrPickupData(SLdrPickupData&& other) = default;
  ~SLdrPickupData();
  SLdrPickupData& operator=(SLdrPickupData&& other) = default;

  static void Load(SLdrPickupData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupData& from, SLdrPickupData& to);
  static SLdrPickupData MakeCopy(const SLdrPickupData& from);
};
CHECK_SIZEOF(SLdrPickupData, 0xc4);
