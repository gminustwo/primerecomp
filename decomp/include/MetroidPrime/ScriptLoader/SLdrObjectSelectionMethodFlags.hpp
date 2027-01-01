#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrObjectSelectionMethodFlags final {
  bool mCreatures;
  bool mOrbitTargets;
  bool mConnectedObjects;
  bool mRebuildConnectedObjects;

  SLdrObjectSelectionMethodFlags();
  SLdrObjectSelectionMethodFlags(SLdrObjectSelectionMethodFlags&& other) = default;
  ~SLdrObjectSelectionMethodFlags();
  SLdrObjectSelectionMethodFlags& operator=(SLdrObjectSelectionMethodFlags&& other) = default;

  static void Load(SLdrObjectSelectionMethodFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectSelectionMethodFlags& from, SLdrObjectSelectionMethodFlags& to);
  static SLdrObjectSelectionMethodFlags MakeCopy(const SLdrObjectSelectionMethodFlags& from);
};
CHECK_SIZEOF(SLdrObjectSelectionMethodFlags, 0x4);
