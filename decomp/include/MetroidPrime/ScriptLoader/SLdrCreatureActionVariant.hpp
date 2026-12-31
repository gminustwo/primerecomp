#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

class CCreatureActionVariant;

struct SLdrCreatureActionVariant final : SLdrICreatureAction {
  SLdrCommonActionData mCommonActionData;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mSelector;

  SLdrCreatureActionVariant();
  SLdrCreatureActionVariant(SLdrCreatureActionVariant&& other) = default;
  ~SLdrCreatureActionVariant() override;
  SLdrCreatureActionVariant& operator=(SLdrCreatureActionVariant&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< CCreatureActionVariant > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionVariant >& self) const;

  static void Load(SLdrCreatureActionVariant& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionVariant& from, SLdrCreatureActionVariant& to);
  static SLdrCreatureActionVariant MakeCopy(const SLdrCreatureActionVariant& from);
};
CHECK_SIZEOF(SLdrCreatureActionVariant, 0xe0);
