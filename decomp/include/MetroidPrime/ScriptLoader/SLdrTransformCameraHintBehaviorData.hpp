#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CTransformCameraHintBehaviorData;

struct SLdrTransformCameraHintBehaviorData final : SLdrICameraBehaviorData {
  bool mAdoptPosition;
  bool mAdoptOrientation;

  SLdrTransformCameraHintBehaviorData();
  SLdrTransformCameraHintBehaviorData(SLdrTransformCameraHintBehaviorData&& other) = default;
  ~SLdrTransformCameraHintBehaviorData() override;
  SLdrTransformCameraHintBehaviorData& operator=(SLdrTransformCameraHintBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CTransformCameraHintBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrTransformCameraHintBehaviorData >& self) const;

  static void Load(SLdrTransformCameraHintBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTransformCameraHintBehaviorData& from, SLdrTransformCameraHintBehaviorData& to);
  static SLdrTransformCameraHintBehaviorData MakeCopy(const SLdrTransformCameraHintBehaviorData& from);
};
CHECK_SIZEOF(SLdrTransformCameraHintBehaviorData, 0x10);
