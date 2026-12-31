#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHotSwapFSM.hpp"

struct SLdrFSMHotSwapper final : SGOComponentProperties {
  TSLdrVector< SLdrHotSwapFSM > mHotSwaps;

  SLdrFSMHotSwapper();
  SLdrFSMHotSwapper(SLdrFSMHotSwapper&& other) = default;
  ~SLdrFSMHotSwapper() override;
  SLdrFSMHotSwapper& operator=(SLdrFSMHotSwapper&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFSMHotSwapper& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMHotSwapper& from, SLdrFSMHotSwapper& to);
  static SLdrFSMHotSwapper MakeCopy(const SLdrFSMHotSwapper& from);
};
CHECK_SIZEOF(SLdrFSMHotSwapper, 0x30);
