#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColliderGroup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CColliderPositionBehaviorData;

struct SLdrColliderPositionBehaviorData final : SLdrICameraBehaviorData {
  TSLdrVector< SLdrColliderGroup > mColliderGroups;
  SLdrConvergence mConvergence;
  CVector3f mLookAtOffset;
  float x6c_;
  float mInitialDistanceFactor;
  float mObscuredHorizontalFactor;
  float mObscuredVerticalFactor;
  float mObscuredTimeScale;
  float mReturnTimeScale;
  float mMaxVerticalOffset;
  float mMaxHorizontalOffset;
  float mLookAtRingScale;
  ELdrLookAtType mLookAtType;

  SLdrColliderPositionBehaviorData();
  SLdrColliderPositionBehaviorData(SLdrColliderPositionBehaviorData&& other) = default;
  ~SLdrColliderPositionBehaviorData() override;
  SLdrColliderPositionBehaviorData& operator=(SLdrColliderPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CColliderPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrColliderPositionBehaviorData >& self) const;

  static void Load(SLdrColliderPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColliderPositionBehaviorData& from, SLdrColliderPositionBehaviorData& to);
  static SLdrColliderPositionBehaviorData MakeCopy(const SLdrColliderPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrColliderPositionBehaviorData, 0x98);
