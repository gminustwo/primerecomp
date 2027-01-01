#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIInventoryValue.hpp"

class CInventoryConsumable;

struct SLdrInventoryConsumable final : SLdrIInventoryValue {
  CDataEnumValue mItem;
  int mCount;

  SLdrInventoryConsumable();
  SLdrInventoryConsumable(SLdrInventoryConsumable&& other) = default;
  ~SLdrInventoryConsumable() override;
  SLdrInventoryConsumable& operator=(SLdrInventoryConsumable&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IInventoryValue > BuildTypedefInterface(const rstl::rc_ptr< SLdrIInventoryValue >& self) const override;
  rstl::auto_ptr< CInventoryConsumable > BuildTypedef(const rstl::rc_ptr< SLdrInventoryConsumable >& self) const;

  static void Load(SLdrInventoryConsumable& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryConsumable& from, SLdrInventoryConsumable& to);
  static SLdrInventoryConsumable MakeCopy(const SLdrInventoryConsumable& from);
};
CHECK_SIZEOF(SLdrInventoryConsumable, 0x10);
