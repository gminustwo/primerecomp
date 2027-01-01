#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFollowLocatorCameraBehaviorData;

struct SLdrFollowLocatorCameraBehaviorData final : SLdrICameraBehaviorData {
  rstl::string mLocatorName;

  SLdrFollowLocatorCameraBehaviorData();
  SLdrFollowLocatorCameraBehaviorData(SLdrFollowLocatorCameraBehaviorData&& other) = default;
  ~SLdrFollowLocatorCameraBehaviorData() override;
  SLdrFollowLocatorCameraBehaviorData& operator=(SLdrFollowLocatorCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFollowLocatorCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFollowLocatorCameraBehaviorData >& self) const;

  static void Load(SLdrFollowLocatorCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFollowLocatorCameraBehaviorData& from, SLdrFollowLocatorCameraBehaviorData& to);
  static SLdrFollowLocatorCameraBehaviorData MakeCopy(const SLdrFollowLocatorCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrFollowLocatorCameraBehaviorData, 0x20);
