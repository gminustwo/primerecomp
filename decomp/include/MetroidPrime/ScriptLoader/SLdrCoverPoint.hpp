#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrCoverPoint final : SGOComponentProperties {
  SLdrAIPostCommonData mAIPostCommonData;
  SLdrFactionFlags mFactionFlags;
  ELdrCoverType mCoverType;
  bool mOnlyForFactions;

  SLdrCoverPoint();
  SLdrCoverPoint(SLdrCoverPoint&& other) = default;
  ~SLdrCoverPoint() override;
  SLdrCoverPoint& operator=(SLdrCoverPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCoverPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCoverPoint& from, SLdrCoverPoint& to);
  static SLdrCoverPoint MakeCopy(const SLdrCoverPoint& from);
};
CHECK_SIZEOF(SLdrCoverPoint, 0xa0);
