#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CAnimatedCameraBehaviorData;

struct SLdrAnimatedCameraBehaviorData final : SLdrICameraBehaviorData {
  CObjectId x8_;
  rstl::string x18_;
  bool x30_;
  bool x31_;
  bool x32_;

  SLdrAnimatedCameraBehaviorData();
  SLdrAnimatedCameraBehaviorData(SLdrAnimatedCameraBehaviorData&& other) = default;
  ~SLdrAnimatedCameraBehaviorData() override;
  SLdrAnimatedCameraBehaviorData& operator=(SLdrAnimatedCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CAnimatedCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrAnimatedCameraBehaviorData >& self) const;

  static void Load(SLdrAnimatedCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimatedCameraBehaviorData& from, SLdrAnimatedCameraBehaviorData& to);
  static SLdrAnimatedCameraBehaviorData MakeCopy(const SLdrAnimatedCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrAnimatedCameraBehaviorData, 0x38);
