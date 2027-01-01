#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CRestrictPositionCameraBehaviorData;

struct SLdrRestrictPositionCameraBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< STypedefInterfaceProperties > mBehavior;
  bool mRestrictSide;
  bool mRestrictForward;
  bool mRestrictUp;
  bool mUseCameraSpace;

  SLdrRestrictPositionCameraBehaviorData();
  SLdrRestrictPositionCameraBehaviorData(SLdrRestrictPositionCameraBehaviorData&& other) = default;
  ~SLdrRestrictPositionCameraBehaviorData() override;
  SLdrRestrictPositionCameraBehaviorData& operator=(SLdrRestrictPositionCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CRestrictPositionCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrRestrictPositionCameraBehaviorData >& self) const;

  static void Load(SLdrRestrictPositionCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRestrictPositionCameraBehaviorData& from, SLdrRestrictPositionCameraBehaviorData& to);
  static SLdrRestrictPositionCameraBehaviorData MakeCopy(const SLdrRestrictPositionCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrRestrictPositionCameraBehaviorData, 0x20);
