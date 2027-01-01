#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags2_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGeneralData_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion2_MP1Typedef.hpp"

struct SLdrCameraShakerNewMP1 final : SGOComponentProperties {
  SLdrFlags2_MP1Typedef mFlags;
  SLdrGeneralData_MP1Typedef mGeneralData;
  SLdrHorizontalMotion2_MP1Typedef mShakerX;
  SLdrHorizontalMotion2_MP1Typedef mShakerY;
  SLdrHorizontalMotion2_MP1Typedef mShakerZ;

  SLdrCameraShakerNewMP1();
  SLdrCameraShakerNewMP1(SLdrCameraShakerNewMP1&& other) = default;
  ~SLdrCameraShakerNewMP1() override;
  SLdrCameraShakerNewMP1& operator=(SLdrCameraShakerNewMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraShakerNewMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShakerNewMP1& from, SLdrCameraShakerNewMP1& to);
  static SLdrCameraShakerNewMP1 MakeCopy(const SLdrCameraShakerNewMP1& from);
};
CHECK_SIZEOF(SLdrCameraShakerNewMP1, 0x98);
