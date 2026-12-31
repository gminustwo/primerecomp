#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPickupSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupConditionCheck.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupCounter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupGroup.hpp"

class CPickupSelector_InventoryCheck;

struct SLdrPickupSelector_InventoryCheck final : SLdrIPickupSelector {
  TSLdrVector< SLdrPickupGroup > mGroups;
  TSLdrVector< SLdrPickupCounter > mCounters;
  TSLdrVector< SLdrPickupConditionCheck > mConditionChecks;
  float mProbability;

  SLdrPickupSelector_InventoryCheck();
  SLdrPickupSelector_InventoryCheck(SLdrPickupSelector_InventoryCheck&& other) = default;
  ~SLdrPickupSelector_InventoryCheck() override;
  SLdrPickupSelector_InventoryCheck& operator=(SLdrPickupSelector_InventoryCheck&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPickupSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPickupSelector >& self) const override;
  rstl::auto_ptr< CPickupSelector_InventoryCheck > BuildTypedef(const rstl::rc_ptr< SLdrPickupSelector_InventoryCheck >& self) const;

  static void Load(SLdrPickupSelector_InventoryCheck& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupSelector_InventoryCheck& from, SLdrPickupSelector_InventoryCheck& to);
  static SLdrPickupSelector_InventoryCheck MakeCopy(const SLdrPickupSelector_InventoryCheck& from);
};
CHECK_SIZEOF(SLdrPickupSelector_InventoryCheck, 0x88);
