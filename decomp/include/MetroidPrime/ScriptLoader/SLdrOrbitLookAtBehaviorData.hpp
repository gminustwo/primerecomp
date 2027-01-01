#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class COrbitLookAtBehaviorData;

struct SLdrOrbitLookAtBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mDistanceConvergence;
  SLdrConvergence mHeightConvergence;
  CDataEnumValue mSkipCommand;
  float mDistance;
  float mHeight;
  float mTurnTime;
  bool mReverse;

  SLdrOrbitLookAtBehaviorData();
  SLdrOrbitLookAtBehaviorData(SLdrOrbitLookAtBehaviorData&& other) = default;
  ~SLdrOrbitLookAtBehaviorData() override;
  SLdrOrbitLookAtBehaviorData& operator=(SLdrOrbitLookAtBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< COrbitLookAtBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrOrbitLookAtBehaviorData >& self) const;

  static void Load(SLdrOrbitLookAtBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrbitLookAtBehaviorData& from, SLdrOrbitLookAtBehaviorData& to);
  static SLdrOrbitLookAtBehaviorData MakeCopy(const SLdrOrbitLookAtBehaviorData& from);
};
CHECK_SIZEOF(SLdrOrbitLookAtBehaviorData, 0x80);
