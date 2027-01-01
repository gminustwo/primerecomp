#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionPattern.hpp"

class CCreatureActionPatternSequence;

struct SLdrCreatureActionPatternSequence final : SLdrICreatureActionPattern {
  SLdrCommonActionData mCommonActionData;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mActions;

  SLdrCreatureActionPatternSequence();
  SLdrCreatureActionPatternSequence(SLdrCreatureActionPatternSequence&& other) = default;
  ~SLdrCreatureActionPatternSequence() override;
  SLdrCreatureActionPatternSequence& operator=(SLdrCreatureActionPatternSequence&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< ICreatureActionPattern > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionPattern >& self) const override;
  rstl::auto_ptr< CCreatureActionPatternSequence > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionPatternSequence >& self) const;

  static void Load(SLdrCreatureActionPatternSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionPatternSequence& from, SLdrCreatureActionPatternSequence& to);
  static SLdrCreatureActionPatternSequence MakeCopy(const SLdrCreatureActionPatternSequence& from);
};
CHECK_SIZEOF(SLdrCreatureActionPatternSequence, 0xd0);
