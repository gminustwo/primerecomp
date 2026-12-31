#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCappedCylinderShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

struct SLdrCameraTargetPlayer final : SGOComponentProperties {
  CVector3f mLookAtOffset;
  SLdrConvergence x18_;
  SLdrConvergence x48_;
  rstl::rc_ptr< SLdrCappedCylinderShapeData > mBoundsShape;
  CVector3f mBoundsPadding;
  float x94_;
  float x98_;
  float x9c_;
  float mSigma;
  float xa4_;
  bool mUseBoundsShape;

  SLdrCameraTargetPlayer();
  SLdrCameraTargetPlayer(SLdrCameraTargetPlayer&& other) = default;
  ~SLdrCameraTargetPlayer() override;
  SLdrCameraTargetPlayer& operator=(SLdrCameraTargetPlayer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraTargetPlayer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraTargetPlayer& from, SLdrCameraTargetPlayer& to);
  static SLdrCameraTargetPlayer MakeCopy(const SLdrCameraTargetPlayer& from);
};
CHECK_SIZEOF(SLdrCameraTargetPlayer, 0xb0);
