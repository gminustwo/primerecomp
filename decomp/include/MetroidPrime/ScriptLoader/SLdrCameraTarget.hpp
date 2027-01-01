#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAABoxShapeData.hpp"

struct SLdrCameraTarget final : SGOComponentProperties {
  rstl::string mLocatorName;
  rstl::rc_ptr< SLdrAABoxShapeData > mBoundsShape;
  ELdrCameraTargetPriority mCameraTargetPriority;
  bool mActive;
  bool mUseBoundsShape;
  bool mUseMovementHeading;

  SLdrCameraTarget();
  SLdrCameraTarget(SLdrCameraTarget&& other) = default;
  ~SLdrCameraTarget() override;
  SLdrCameraTarget& operator=(SLdrCameraTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraTarget& from, SLdrCameraTarget& to);
  static SLdrCameraTarget MakeCopy(const SLdrCameraTarget& from);
};
CHECK_SIZEOF(SLdrCameraTarget, 0x38);
