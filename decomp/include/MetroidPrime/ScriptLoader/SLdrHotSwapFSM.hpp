#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHotSwapFSM final {
  rstl::string mSubFlow;
  CObjectId mStateMachine;

  SLdrHotSwapFSM();
  SLdrHotSwapFSM(SLdrHotSwapFSM&& other) = default;
  ~SLdrHotSwapFSM();
  SLdrHotSwapFSM& operator=(SLdrHotSwapFSM&& other) = default;

  static void Load(SLdrHotSwapFSM& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHotSwapFSM& from, SLdrHotSwapFSM& to);
  static SLdrHotSwapFSM MakeCopy(const SLdrHotSwapFSM& from);
};
CHECK_SIZEOF(SLdrHotSwapFSM, 0x28);
