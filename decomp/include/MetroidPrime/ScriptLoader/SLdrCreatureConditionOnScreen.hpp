#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionOnScreen;

struct SLdrCreatureConditionOnScreen final : SLdrICreatureCondition {
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  bool mMustBeVisible;

  SLdrCreatureConditionOnScreen();
  SLdrCreatureConditionOnScreen(SLdrCreatureConditionOnScreen&& other) = default;
  ~SLdrCreatureConditionOnScreen() override;
  SLdrCreatureConditionOnScreen& operator=(SLdrCreatureConditionOnScreen&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionOnScreen > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionOnScreen >& self) const;

  static void Load(SLdrCreatureConditionOnScreen& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionOnScreen& from, SLdrCreatureConditionOnScreen& to);
  static SLdrCreatureConditionOnScreen MakeCopy(const SLdrCreatureConditionOnScreen& from);
};
CHECK_SIZEOF(SLdrCreatureConditionOnScreen, 0x10);
