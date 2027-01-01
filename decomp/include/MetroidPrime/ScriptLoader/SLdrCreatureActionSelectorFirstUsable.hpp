#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureActionSelector.hpp"

class CCreatureActionSelectorFirstUsable;

struct SLdrCreatureActionSelectorFirstUsable final : SLdrICreatureActionSelector {
  float mCooldown;

  SLdrCreatureActionSelectorFirstUsable();
  SLdrCreatureActionSelectorFirstUsable(SLdrCreatureActionSelectorFirstUsable&& other) = default;
  ~SLdrCreatureActionSelectorFirstUsable() override;
  SLdrCreatureActionSelectorFirstUsable& operator=(SLdrCreatureActionSelectorFirstUsable&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureActionSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureActionSelector >& self) const override;
  rstl::auto_ptr< CCreatureActionSelectorFirstUsable > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionSelectorFirstUsable >& self) const;

  static void Load(SLdrCreatureActionSelectorFirstUsable& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSelectorFirstUsable& from, SLdrCreatureActionSelectorFirstUsable& to);
  static SLdrCreatureActionSelectorFirstUsable MakeCopy(const SLdrCreatureActionSelectorFirstUsable& from);
};
CHECK_SIZEOF(SLdrCreatureActionSelectorFirstUsable, 0x10);
