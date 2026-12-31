#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSaveSlotMPT final : SGOComponentProperties {
  SLdrSaveSlotMPT();
  SLdrSaveSlotMPT(SLdrSaveSlotMPT&& other) = default;
  ~SLdrSaveSlotMPT() override;
  SLdrSaveSlotMPT& operator=(SLdrSaveSlotMPT&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSaveSlotMPT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSaveSlotMPT& from, SLdrSaveSlotMPT& to);
  static SLdrSaveSlotMPT MakeCopy(const SLdrSaveSlotMPT& from);
};
CHECK_SIZEOF(SLdrSaveSlotMPT, 0x8);
