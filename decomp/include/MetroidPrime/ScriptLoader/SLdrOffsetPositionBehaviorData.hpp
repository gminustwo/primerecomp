#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class COffsetPositionBehaviorData;

struct SLdrOffsetPositionBehaviorData final : SLdrICameraBehaviorData {
  CVector3f mOffset;
  ELdrPositionOffsetType mPositionOffsetType;

  SLdrOffsetPositionBehaviorData();
  SLdrOffsetPositionBehaviorData(SLdrOffsetPositionBehaviorData&& other) = default;
  ~SLdrOffsetPositionBehaviorData() override;
  SLdrOffsetPositionBehaviorData& operator=(SLdrOffsetPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< COffsetPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrOffsetPositionBehaviorData >& self) const;

  static void Load(SLdrOffsetPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOffsetPositionBehaviorData& from, SLdrOffsetPositionBehaviorData& to);
  static SLdrOffsetPositionBehaviorData MakeCopy(const SLdrOffsetPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrOffsetPositionBehaviorData, 0x18);
