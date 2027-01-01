#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrFireFleaMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  float x300_;
  bool x304_;
  bool x305_;

  SLdrFireFleaMP1();
  SLdrFireFleaMP1(SLdrFireFleaMP1&& other) = default;
  ~SLdrFireFleaMP1() override;
  SLdrFireFleaMP1& operator=(SLdrFireFleaMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFireFleaMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFireFleaMP1& from, SLdrFireFleaMP1& to);
  static SLdrFireFleaMP1 MakeCopy(const SLdrFireFleaMP1& from);
};
CHECK_SIZEOF(SLdrFireFleaMP1, 0x308);
