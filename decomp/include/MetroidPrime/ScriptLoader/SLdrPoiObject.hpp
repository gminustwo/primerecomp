#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrPoiObject final : SGOComponentProperties {
  SLdrFactionFlags mFactionFlags;
  int mPriority;
  float mMaxDistance;
  float mLookTime;
  float mIgnoreTime;
  bool x80_;
  bool x81_;
  bool mHasOwnTimes;

  SLdrPoiObject();
  SLdrPoiObject(SLdrPoiObject&& other) = default;
  ~SLdrPoiObject() override;
  SLdrPoiObject& operator=(SLdrPoiObject&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPoiObject& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPoiObject& from, SLdrPoiObject& to);
  static SLdrPoiObject MakeCopy(const SLdrPoiObject& from);
};
CHECK_SIZEOF(SLdrPoiObject, 0x88);
