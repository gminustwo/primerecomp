#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenerateDeleterOptions.hpp"

struct SLdrGeneratorDeleter final : SGOComponentProperties {
  SLdrGenerateDeleterOptions mGenerateDeleterOptions;

  SLdrGeneratorDeleter();
  SLdrGeneratorDeleter(SLdrGeneratorDeleter&& other) = default;
  ~SLdrGeneratorDeleter() override;
  SLdrGeneratorDeleter& operator=(SLdrGeneratorDeleter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGeneratorDeleter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGeneratorDeleter& from, SLdrGeneratorDeleter& to);
  static SLdrGeneratorDeleter MakeCopy(const SLdrGeneratorDeleter& from);
};
CHECK_SIZEOF(SLdrGeneratorDeleter, 0x10);
