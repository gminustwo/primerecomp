#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CLineOfSightCollisionBehaviorData;

struct SLdrLineOfSightCollisionBehaviorData final : SLdrICameraBehaviorData {
  CVector3f mOffset;
  float mRadius;
  float mDelay;
  ELdrLookAtType mLookAtType;
  bool x20_;

  SLdrLineOfSightCollisionBehaviorData();
  SLdrLineOfSightCollisionBehaviorData(SLdrLineOfSightCollisionBehaviorData&& other) = default;
  ~SLdrLineOfSightCollisionBehaviorData() override;
  SLdrLineOfSightCollisionBehaviorData& operator=(SLdrLineOfSightCollisionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CLineOfSightCollisionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrLineOfSightCollisionBehaviorData >& self) const;

  static void Load(SLdrLineOfSightCollisionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLineOfSightCollisionBehaviorData& from, SLdrLineOfSightCollisionBehaviorData& to);
  static SLdrLineOfSightCollisionBehaviorData MakeCopy(const SLdrLineOfSightCollisionBehaviorData& from);
};
CHECK_SIZEOF(SLdrLineOfSightCollisionBehaviorData, 0x28);
