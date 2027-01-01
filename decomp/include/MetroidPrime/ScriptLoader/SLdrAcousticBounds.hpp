#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAcousticBounds final {
  CVector3f x0_;
  ELdrAcousticBoundsType mAcousticBoundsType;

  SLdrAcousticBounds();
  SLdrAcousticBounds(SLdrAcousticBounds&& other) = default;
  ~SLdrAcousticBounds();
  SLdrAcousticBounds& operator=(SLdrAcousticBounds&& other) = default;

  static void Load(SLdrAcousticBounds& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAcousticBounds& from, SLdrAcousticBounds& to);
  static SLdrAcousticBounds MakeCopy(const SLdrAcousticBounds& from);
};
CHECK_SIZEOF(SLdrAcousticBounds, 0x10);
