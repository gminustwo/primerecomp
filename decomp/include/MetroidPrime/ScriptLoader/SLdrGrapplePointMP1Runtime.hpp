#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGrapplePointMP1Runtime final : SGOComponentProperties {
  SLdrGrapplePointMP1Runtime();
  SLdrGrapplePointMP1Runtime(SLdrGrapplePointMP1Runtime&& other) = default;
  ~SLdrGrapplePointMP1Runtime() override;
  SLdrGrapplePointMP1Runtime& operator=(SLdrGrapplePointMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGrapplePointMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGrapplePointMP1Runtime& from, SLdrGrapplePointMP1Runtime& to);
  static SLdrGrapplePointMP1Runtime MakeCopy(const SLdrGrapplePointMP1Runtime& from);
};
CHECK_SIZEOF(SLdrGrapplePointMP1Runtime, 0x8);
