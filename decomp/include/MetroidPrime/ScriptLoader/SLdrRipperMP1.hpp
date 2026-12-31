#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGrappleInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrRipperMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrGrappleInfo_MP1Typedef mGrappleInfo;
  CVector3f x330_;
  CVector3f x33c_;
  int mFlavor;

  SLdrRipperMP1();
  SLdrRipperMP1(SLdrRipperMP1&& other) = default;
  ~SLdrRipperMP1() override;
  SLdrRipperMP1& operator=(SLdrRipperMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRipperMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRipperMP1& from, SLdrRipperMP1& to);
  static SLdrRipperMP1 MakeCopy(const SLdrRipperMP1& from);
};
CHECK_SIZEOF(SLdrRipperMP1, 0x350);
