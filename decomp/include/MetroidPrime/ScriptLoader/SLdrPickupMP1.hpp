#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMapInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrPickupMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  CObjectId mModel;
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId mPickupEffect;
  SLdrVector_MP1Typedef x80_;
  SLdrMapInfo_MP1Typedef mMapInfo;
  SLdrActorInformation_MP1Typedef mActorInformation;
  int mItemType;
  int mCapacity;
  int mAmount;
  float mPossibility;
  float mLifeTime;
  float mFadeInTime;
  float mStartDelay;
  bool x1a8_;
  bool x1a9_;

  SLdrPickupMP1();
  SLdrPickupMP1(SLdrPickupMP1&& other) = default;
  ~SLdrPickupMP1() override;
  SLdrPickupMP1& operator=(SLdrPickupMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPickupMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupMP1& from, SLdrPickupMP1& to);
  static SLdrPickupMP1 MakeCopy(const SLdrPickupMP1& from);
};
CHECK_SIZEOF(SLdrPickupMP1, 0x1b0);
