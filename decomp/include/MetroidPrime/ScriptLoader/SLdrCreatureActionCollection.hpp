#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

struct SLdrCreatureActionCollection final {
  CDataEnumValue mId;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mSelector;

  SLdrCreatureActionCollection();
  SLdrCreatureActionCollection(SLdrCreatureActionCollection&& other) = default;
  ~SLdrCreatureActionCollection();
  SLdrCreatureActionCollection& operator=(SLdrCreatureActionCollection&& other) = default;

  static void Load(SLdrCreatureActionCollection& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionCollection& from, SLdrCreatureActionCollection& to);
  static SLdrCreatureActionCollection MakeCopy(const SLdrCreatureActionCollection& from);
};
CHECK_SIZEOF(SLdrCreatureActionCollection, 0x40);
