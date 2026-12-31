#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrToneTapHoldPair final {
  CObjectId x0_;
  CObjectId x10_;

  SLdrToneTapHoldPair();
  SLdrToneTapHoldPair(SLdrToneTapHoldPair&& other) = default;
  ~SLdrToneTapHoldPair();
  SLdrToneTapHoldPair& operator=(SLdrToneTapHoldPair&& other) = default;

  static void Load(SLdrToneTapHoldPair& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrToneTapHoldPair& from, SLdrToneTapHoldPair& to);
  static SLdrToneTapHoldPair MakeCopy(const SLdrToneTapHoldPair& from);
};
CHECK_SIZEOF(SLdrToneTapHoldPair, 0x20);
