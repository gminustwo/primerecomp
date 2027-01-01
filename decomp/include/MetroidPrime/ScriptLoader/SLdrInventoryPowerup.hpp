#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIInventoryValue.hpp"

class CInventoryPowerup;

struct SLdrInventoryPowerup final : SLdrIInventoryValue {
  CDataEnumValue mItem;
  bool mHasItem;

  SLdrInventoryPowerup();
  SLdrInventoryPowerup(SLdrInventoryPowerup&& other) = default;
  ~SLdrInventoryPowerup() override;
  SLdrInventoryPowerup& operator=(SLdrInventoryPowerup&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IInventoryValue > BuildTypedefInterface(const rstl::rc_ptr< SLdrIInventoryValue >& self) const override;
  rstl::auto_ptr< CInventoryPowerup > BuildTypedef(const rstl::rc_ptr< SLdrInventoryPowerup >& self) const;

  static void Load(SLdrInventoryPowerup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryPowerup& from, SLdrInventoryPowerup& to);
  static SLdrInventoryPowerup MakeCopy(const SLdrInventoryPowerup& from);
};
CHECK_SIZEOF(SLdrInventoryPowerup, 0x10);
