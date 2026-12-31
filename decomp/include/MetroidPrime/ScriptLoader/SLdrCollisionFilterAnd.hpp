#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterAnd;

struct SLdrCollisionFilterAnd final : SLdrICollisionFilterType {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrCollisionFilterAnd();
  SLdrCollisionFilterAnd(SLdrCollisionFilterAnd&& other) = default;
  ~SLdrCollisionFilterAnd() override;
  SLdrCollisionFilterAnd& operator=(SLdrCollisionFilterAnd&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterAnd > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterAnd >& self) const;

  static void Load(SLdrCollisionFilterAnd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterAnd& from, SLdrCollisionFilterAnd& to);
  static SLdrCollisionFilterAnd MakeCopy(const SLdrCollisionFilterAnd& from);
};
CHECK_SIZEOF(SLdrCollisionFilterAnd, 0x28);
