#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSaveSlot final : SGOComponentProperties {
  CObjectId x8_;
  int x18_;

  SLdrSaveSlot();
  SLdrSaveSlot(SLdrSaveSlot&& other) = default;
  ~SLdrSaveSlot() override;
  SLdrSaveSlot& operator=(SLdrSaveSlot&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSaveSlot& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSaveSlot& from, SLdrSaveSlot& to);
  static SLdrSaveSlot MakeCopy(const SLdrSaveSlot& from);
};
CHECK_SIZEOF(SLdrSaveSlot, 0x20);
