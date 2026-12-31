#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGrappleInfo_MP1Typedef.hpp"

struct SLdrGrapplePointMP1 final : SGOComponentProperties {
  SLdrGrappleInfo_MP1Typedef mGrappleInfo;

  SLdrGrapplePointMP1();
  SLdrGrapplePointMP1(SLdrGrapplePointMP1&& other) = default;
  ~SLdrGrapplePointMP1() override;
  SLdrGrapplePointMP1& operator=(SLdrGrapplePointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGrapplePointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGrapplePointMP1& from, SLdrGrapplePointMP1& to);
  static SLdrGrapplePointMP1 MakeCopy(const SLdrGrapplePointMP1& from);
};
CHECK_SIZEOF(SLdrGrapplePointMP1, 0x38);
