#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTunableSoundData.hpp"

struct SLdrSimpleSound final : SGOComponentProperties {
  SLdrTunableSoundData mTunableSoundData;

  SLdrSimpleSound();
  SLdrSimpleSound(SLdrSimpleSound&& other) = default;
  ~SLdrSimpleSound() override;
  SLdrSimpleSound& operator=(SLdrSimpleSound&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSimpleSound& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSimpleSound& from, SLdrSimpleSound& to);
  static SLdrSimpleSound MakeCopy(const SLdrSimpleSound& from);
};
CHECK_SIZEOF(SLdrSimpleSound, 0xc8);
