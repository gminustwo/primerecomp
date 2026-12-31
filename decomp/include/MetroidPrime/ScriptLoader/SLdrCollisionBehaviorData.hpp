#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CCollisionBehaviorData;

struct SLdrCollisionBehaviorData final : SLdrICameraBehaviorData {
  CVector3f mOffset;
  float mRadius;
  ELdrLookAtType mLookAtType;
  bool x1c_;

  SLdrCollisionBehaviorData();
  SLdrCollisionBehaviorData(SLdrCollisionBehaviorData&& other) = default;
  ~SLdrCollisionBehaviorData() override;
  SLdrCollisionBehaviorData& operator=(SLdrCollisionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CCollisionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrCollisionBehaviorData >& self) const;

  static void Load(SLdrCollisionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionBehaviorData& from, SLdrCollisionBehaviorData& to);
  static SLdrCollisionBehaviorData MakeCopy(const SLdrCollisionBehaviorData& from);
};
CHECK_SIZEOF(SLdrCollisionBehaviorData, 0x20);
