#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrObjectFollow final : SGOComponentProperties {
  CVector3f x8_;
  rstl::string x18_;
  CVector3f x30_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x40_;
  ELdrObjectFollowType mObjectFollowType;
  ELdrObjectFollowInitialOffsetSpace mObjectFollowInitialOffsetSpace;
  ELdrObjectFollowRelativeTranslation mObjectFollowRelativeTranslation;
  ELdrObjectFollowOrientation mObjectFollowOrientation;
  ELdrObjectFollowMovementDirectionPlaneConstraint mObjectFollowMovementDirectionPlaneConstraint;
  ELdrObjectFollowRelativeOrientationType mObjectFollowRelativeOrientationType;
  ELdrObjectFollowOrientationAxis mObjectFollowOrientationAxis;
  ELdrObjectFollowApplyOrientation mObjectFollowApplyOrientation;
  bool x88_;
  bool x89_;
  bool x8a_;

  SLdrObjectFollow();
  SLdrObjectFollow(SLdrObjectFollow&& other) = default;
  ~SLdrObjectFollow() override;
  SLdrObjectFollow& operator=(SLdrObjectFollow&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrObjectFollow& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectFollow& from, SLdrObjectFollow& to);
  static SLdrObjectFollow MakeCopy(const SLdrObjectFollow& from);
};
CHECK_SIZEOF(SLdrObjectFollow, 0x90);
