#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUICamera final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;

  SLdrUICamera();
  SLdrUICamera(SLdrUICamera&& other) = default;
  ~SLdrUICamera() override;
  SLdrUICamera& operator=(SLdrUICamera&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUICamera& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUICamera& from, SLdrUICamera& to);
  static SLdrUICamera MakeCopy(const SLdrUICamera& from);
};
CHECK_SIZEOF(SLdrUICamera, 0x20);
