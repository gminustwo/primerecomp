#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPickupSelector.hpp"

class CPickupSelector_Generic;

struct SLdrPickupSelector_Generic final : SLdrIPickupSelector {
  CDataEnumBitField mPickups;

  SLdrPickupSelector_Generic();
  SLdrPickupSelector_Generic(SLdrPickupSelector_Generic&& other) = default;
  ~SLdrPickupSelector_Generic() override;
  SLdrPickupSelector_Generic& operator=(SLdrPickupSelector_Generic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPickupSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPickupSelector >& self) const override;
  rstl::auto_ptr< CPickupSelector_Generic > BuildTypedef(const rstl::rc_ptr< SLdrPickupSelector_Generic >& self) const;

  static void Load(SLdrPickupSelector_Generic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupSelector_Generic& from, SLdrPickupSelector_Generic& to);
  static SLdrPickupSelector_Generic MakeCopy(const SLdrPickupSelector_Generic& from);
};
CHECK_SIZEOF(SLdrPickupSelector_Generic, 0x70);
