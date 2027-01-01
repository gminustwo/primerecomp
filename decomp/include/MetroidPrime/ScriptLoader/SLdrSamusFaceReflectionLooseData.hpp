#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFaceReflectionParameters_MP1TypeDef.hpp"

struct SLdrSamusFaceReflectionLooseData final {
  SLdrFaceReflectionParameters_MP1TypeDef mMode1;
  SLdrFaceReflectionParameters_MP1TypeDef mMode2;
  SLdrFaceReflectionParameters_MP1TypeDef mMode3;

  SLdrSamusFaceReflectionLooseData();
  SLdrSamusFaceReflectionLooseData(SLdrSamusFaceReflectionLooseData&& other) = default;
  ~SLdrSamusFaceReflectionLooseData();
  SLdrSamusFaceReflectionLooseData& operator=(SLdrSamusFaceReflectionLooseData&& other) = default;

  static void Load(SLdrSamusFaceReflectionLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSamusFaceReflectionLooseData& from, SLdrSamusFaceReflectionLooseData& to);
  static SLdrSamusFaceReflectionLooseData MakeCopy(const SLdrSamusFaceReflectionLooseData& from);
};
CHECK_SIZEOF(SLdrSamusFaceReflectionLooseData, 0xc0);
