#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionSelector.hpp"

class CCreatureActionSelectorLeastRecentlyUsed;

struct SLdrCreatureActionSelectorLeastRecentlyUsed final : SLdrICreatureActionSelector {
  float mCooldown;
  bool mByPriority;

  SLdrCreatureActionSelectorLeastRecentlyUsed();
  SLdrCreatureActionSelectorLeastRecentlyUsed(SLdrCreatureActionSelectorLeastRecentlyUsed&& other) = default;
  ~SLdrCreatureActionSelectorLeastRecentlyUsed() override;
  SLdrCreatureActionSelectorLeastRecentlyUsed& operator=(SLdrCreatureActionSelectorLeastRecentlyUsed&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureActionSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionSelector >& self) const override;
  rstl::auto_ptr< CCreatureActionSelectorLeastRecentlyUsed > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionSelectorLeastRecentlyUsed >& self) const;

  static void Load(SLdrCreatureActionSelectorLeastRecentlyUsed& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSelectorLeastRecentlyUsed& from, SLdrCreatureActionSelectorLeastRecentlyUsed& to);
  static SLdrCreatureActionSelectorLeastRecentlyUsed MakeCopy(const SLdrCreatureActionSelectorLeastRecentlyUsed& from);
};
CHECK_SIZEOF(SLdrCreatureActionSelectorLeastRecentlyUsed, 0x10);
