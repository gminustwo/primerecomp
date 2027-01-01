#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFirstPersonCameraMP1 final : SGOComponentProperties {
  SLdrFirstPersonCameraMP1();
  SLdrFirstPersonCameraMP1(SLdrFirstPersonCameraMP1&& other) = default;
  ~SLdrFirstPersonCameraMP1() override;
  SLdrFirstPersonCameraMP1& operator=(SLdrFirstPersonCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFirstPersonCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFirstPersonCameraMP1& from, SLdrFirstPersonCameraMP1& to);
  static SLdrFirstPersonCameraMP1 MakeCopy(const SLdrFirstPersonCameraMP1& from);
};
CHECK_SIZEOF(SLdrFirstPersonCameraMP1, 0x8);
