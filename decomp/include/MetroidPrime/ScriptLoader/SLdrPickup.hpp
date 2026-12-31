#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupSpawnData.hpp"

struct SLdrPickup final : SGOComponentProperties {
  SLdrPickupData mPickupData;
  rstl::rc_ptr< STypedefInterfaceProperties > xd0_;
  SLdrPickupSpawnData mPickupSpawnData;
  ELdrPlayAcquiredEffects mPlayAcquiredEffects;

  SLdrPickup();
  SLdrPickup(SLdrPickup&& other) = default;
  ~SLdrPickup() override;
  SLdrPickup& operator=(SLdrPickup&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPickup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickup& from, SLdrPickup& to);
  static SLdrPickup MakeCopy(const SLdrPickup& from);
};
CHECK_SIZEOF(SLdrPickup, 0x108);
