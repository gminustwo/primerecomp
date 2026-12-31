#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterOr;

struct SLdrCollisionFilterOr final : SLdrICollisionFilterType {
  rstl::rc_ptr< STypedefInterfaceProperties > mFirst;
  rstl::rc_ptr< STypedefInterfaceProperties > mSecond;

  SLdrCollisionFilterOr();
  SLdrCollisionFilterOr(SLdrCollisionFilterOr&& other) = default;
  ~SLdrCollisionFilterOr() override;
  SLdrCollisionFilterOr& operator=(SLdrCollisionFilterOr&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterOr > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterOr >& self) const;

  static void Load(SLdrCollisionFilterOr& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterOr& from, SLdrCollisionFilterOr& to);
  static SLdrCollisionFilterOr MakeCopy(const SLdrCollisionFilterOr& from);
};
CHECK_SIZEOF(SLdrCollisionFilterOr, 0x28);
