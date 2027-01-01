#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupManager final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  CDataEnumBitField x18_;

  SLdrPickupManager();
  SLdrPickupManager(SLdrPickupManager&& other) = default;
  ~SLdrPickupManager() override;
  SLdrPickupManager& operator=(SLdrPickupManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPickupManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupManager& from, SLdrPickupManager& to);
  static SLdrPickupManager MakeCopy(const SLdrPickupManager& from);
};
CHECK_SIZEOF(SLdrPickupManager, 0x80);
