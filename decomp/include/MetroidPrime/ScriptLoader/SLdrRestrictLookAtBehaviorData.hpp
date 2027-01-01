#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CRestrictLookAtBehaviorData;

struct SLdrRestrictLookAtBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< STypedefInterfaceProperties > mBehavior;
  bool mRestrictSide;
  bool mRestrictForward;
  bool mRestrictUp;
  bool mUseCameraSpace;

  SLdrRestrictLookAtBehaviorData();
  SLdrRestrictLookAtBehaviorData(SLdrRestrictLookAtBehaviorData&& other) = default;
  ~SLdrRestrictLookAtBehaviorData() override;
  SLdrRestrictLookAtBehaviorData& operator=(SLdrRestrictLookAtBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CRestrictLookAtBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrRestrictLookAtBehaviorData >& self) const;

  static void Load(SLdrRestrictLookAtBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRestrictLookAtBehaviorData& from, SLdrRestrictLookAtBehaviorData& to);
  static SLdrRestrictLookAtBehaviorData MakeCopy(const SLdrRestrictLookAtBehaviorData& from);
};
CHECK_SIZEOF(SLdrRestrictLookAtBehaviorData, 0x20);
