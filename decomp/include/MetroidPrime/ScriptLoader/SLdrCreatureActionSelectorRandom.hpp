#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandomAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionSelector.hpp"

class CCreatureActionSelectorRandom;

struct SLdrCreatureActionSelectorRandom final : SLdrICreatureActionSelector {
  TSLdrVector< SLdrCreatureActionSelectorRandomAction > mActions;
  float mCooldown;
  int mMaxTimesInARow;
  bool mByPriority;
  bool mLimitTimesInARow;

  SLdrCreatureActionSelectorRandom();
  SLdrCreatureActionSelectorRandom(SLdrCreatureActionSelectorRandom&& other) = default;
  ~SLdrCreatureActionSelectorRandom() override;
  SLdrCreatureActionSelectorRandom& operator=(SLdrCreatureActionSelectorRandom&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureActionSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionSelector >& self) const override;
  rstl::auto_ptr< CCreatureActionSelectorRandom > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionSelectorRandom >& self) const;

  static void Load(SLdrCreatureActionSelectorRandom& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSelectorRandom& from, SLdrCreatureActionSelectorRandom& to);
  static SLdrCreatureActionSelectorRandom MakeCopy(const SLdrCreatureActionSelectorRandom& from);
};
CHECK_SIZEOF(SLdrCreatureActionSelectorRandom, 0x40);
