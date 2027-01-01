#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMapInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrDoorMP1 final : SGOComponentProperties {
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrVector_MP1Typedef mOrbitPos;
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrMapInfo_MP1Typedef mMapInfo;
  float mAnimationLength;
  bool mOpen;
  bool mProjectilesCollide;
  bool mBallDoor;
  bool x173_;
  bool x174_;
  bool x175_;

  SLdrDoorMP1();
  SLdrDoorMP1(SLdrDoorMP1&& other) = default;
  ~SLdrDoorMP1() override;
  SLdrDoorMP1& operator=(SLdrDoorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDoorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDoorMP1& from, SLdrDoorMP1& to);
  static SLdrDoorMP1 MakeCopy(const SLdrDoorMP1& from);
};
CHECK_SIZEOF(SLdrDoorMP1, 0x178);
