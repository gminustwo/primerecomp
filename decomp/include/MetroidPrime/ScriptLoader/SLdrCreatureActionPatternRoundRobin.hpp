#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionPattern.hpp"

class CCreatureActionPatternRoundRobin;

struct SLdrCreatureActionPatternRoundRobin final : SLdrICreatureActionPattern {
  SLdrCommonActionData mCommonActionData;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mSelector;

  SLdrCreatureActionPatternRoundRobin();
  SLdrCreatureActionPatternRoundRobin(SLdrCreatureActionPatternRoundRobin&& other) = default;
  ~SLdrCreatureActionPatternRoundRobin() override;
  SLdrCreatureActionPatternRoundRobin& operator=(SLdrCreatureActionPatternRoundRobin&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< ICreatureActionPattern > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionPattern >& self) const override;
  rstl::auto_ptr< CCreatureActionPatternRoundRobin > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionPatternRoundRobin >& self) const;

  static void Load(SLdrCreatureActionPatternRoundRobin& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionPatternRoundRobin& from, SLdrCreatureActionPatternRoundRobin& to);
  static SLdrCreatureActionPatternRoundRobin MakeCopy(const SLdrCreatureActionPatternRoundRobin& from);
};
CHECK_SIZEOF(SLdrCreatureActionPatternRoundRobin, 0xe0);
