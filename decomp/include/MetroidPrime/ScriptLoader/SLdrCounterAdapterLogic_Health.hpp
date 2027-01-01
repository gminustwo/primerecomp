#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICounterAdapterLogic.hpp"

class CCounterAdapterLogic_Health;

struct SLdrCounterAdapterLogic_Health final : SLdrICounterAdapterLogic {
  SLdrCounterAdapterLogic_Health();
  SLdrCounterAdapterLogic_Health(SLdrCounterAdapterLogic_Health&& other) = default;
  ~SLdrCounterAdapterLogic_Health() override;
  SLdrCounterAdapterLogic_Health& operator=(SLdrCounterAdapterLogic_Health&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICounterAdapterLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICounterAdapterLogic >& self) const override;
  rstl::auto_ptr< CCounterAdapterLogic_Health > BuildTypedef(const rstl::rc_ptr< SLdrCounterAdapterLogic_Health >& self) const;

  static void Load(SLdrCounterAdapterLogic_Health& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounterAdapterLogic_Health& from, SLdrCounterAdapterLogic_Health& to);
  static SLdrCounterAdapterLogic_Health MakeCopy(const SLdrCounterAdapterLogic_Health& from);
};
CHECK_SIZEOF(SLdrCounterAdapterLogic_Health, 0x8);
