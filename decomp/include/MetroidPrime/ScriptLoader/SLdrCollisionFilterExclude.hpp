#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterMaterials.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterExclude;

struct SLdrCollisionFilterExclude final : SLdrICollisionFilterType {
  SLdrCollisionFilterMaterials mCollisionFilterMaterials;

  SLdrCollisionFilterExclude();
  SLdrCollisionFilterExclude(SLdrCollisionFilterExclude&& other) = default;
  ~SLdrCollisionFilterExclude() override;
  SLdrCollisionFilterExclude& operator=(SLdrCollisionFilterExclude&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterExclude > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterExclude >& self) const;

  static void Load(SLdrCollisionFilterExclude& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterExclude& from, SLdrCollisionFilterExclude& to);
  static SLdrCollisionFilterExclude MakeCopy(const SLdrCollisionFilterExclude& from);
};
CHECK_SIZEOF(SLdrCollisionFilterExclude, 0x30);
