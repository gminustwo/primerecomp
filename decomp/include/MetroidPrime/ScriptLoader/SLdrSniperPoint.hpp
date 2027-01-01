#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrSniperPoint final : SGOComponentProperties {
  SLdrAIPostCommonData mAIPostCommonData;
  SLdrFactionFlags mFactionFlags;
  float x98_;
  ELdrMovementContext mMovementContext;
  bool xa0_;
  bool xa1_;
  bool xa2_;

  SLdrSniperPoint();
  SLdrSniperPoint(SLdrSniperPoint&& other) = default;
  ~SLdrSniperPoint() override;
  SLdrSniperPoint& operator=(SLdrSniperPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSniperPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSniperPoint& from, SLdrSniperPoint& to);
  static SLdrSniperPoint MakeCopy(const SLdrSniperPoint& from);
};
CHECK_SIZEOF(SLdrSniperPoint, 0xa8);
