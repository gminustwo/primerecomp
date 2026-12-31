#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorModuleData.hpp"

class CFSMData;

struct SLdrFSMData final : SLdrIActorModuleData {
  CObjectId x8_;

  SLdrFSMData();
  SLdrFSMData(SLdrFSMData&& other) = default;
  ~SLdrFSMData() override;
  SLdrFSMData& operator=(SLdrFSMData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IActorModuleData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorModuleData >& self) const override;
  rstl::auto_ptr< CFSMData > BuildTypedef(const rstl::rc_ptr< SLdrFSMData >& self) const;

  static void Load(SLdrFSMData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMData& from, SLdrFSMData& to);
  static SLdrFSMData MakeCopy(const SLdrFSMData& from);
};
CHECK_SIZEOF(SLdrFSMData, 0x18);
