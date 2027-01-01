#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitive.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorModuleData.hpp"

class CCharacterPrimitivesData;

struct SLdrCharacterPrimitivesData final : SLdrIActorModuleData {
  TSLdrVector< SLdrCharacterPrimitive > x8_;

  SLdrCharacterPrimitivesData();
  SLdrCharacterPrimitivesData(SLdrCharacterPrimitivesData&& other) = default;
  ~SLdrCharacterPrimitivesData() override;
  SLdrCharacterPrimitivesData& operator=(SLdrCharacterPrimitivesData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IActorModuleData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorModuleData >& self) const override;
  rstl::auto_ptr< CCharacterPrimitivesData > BuildTypedef(const rstl::rc_ptr< SLdrCharacterPrimitivesData >& self) const;

  static void Load(SLdrCharacterPrimitivesData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCharacterPrimitivesData& from, SLdrCharacterPrimitivesData& to);
  static SLdrCharacterPrimitivesData MakeCopy(const SLdrCharacterPrimitivesData& from);
};
CHECK_SIZEOF(SLdrCharacterPrimitivesData, 0x30);
