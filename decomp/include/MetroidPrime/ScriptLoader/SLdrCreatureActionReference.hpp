#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

class CCreatureActionReference;

struct SLdrCreatureActionReference final : SLdrICreatureAction {
  CDataEnumValue mAction;

  SLdrCreatureActionReference();
  SLdrCreatureActionReference(SLdrCreatureActionReference&& other) = default;
  ~SLdrCreatureActionReference() override;
  SLdrCreatureActionReference& operator=(SLdrCreatureActionReference&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< CCreatureActionReference > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionReference >& self) const;

  static void Load(SLdrCreatureActionReference& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionReference& from, SLdrCreatureActionReference& to);
  static SLdrCreatureActionReference MakeCopy(const SLdrCreatureActionReference& from);
};
CHECK_SIZEOF(SLdrCreatureActionReference, 0x10);
