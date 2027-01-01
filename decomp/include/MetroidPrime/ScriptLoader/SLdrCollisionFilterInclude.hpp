#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterMaterials.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterInclude;

struct SLdrCollisionFilterInclude final : SLdrICollisionFilterType {
  SLdrCollisionFilterMaterials mCollisionFilterMaterials;

  SLdrCollisionFilterInclude();
  SLdrCollisionFilterInclude(SLdrCollisionFilterInclude&& other) = default;
  ~SLdrCollisionFilterInclude() override;
  SLdrCollisionFilterInclude& operator=(SLdrCollisionFilterInclude&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterInclude > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterInclude >& self) const;

  static void Load(SLdrCollisionFilterInclude& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterInclude& from, SLdrCollisionFilterInclude& to);
  static SLdrCollisionFilterInclude MakeCopy(const SLdrCollisionFilterInclude& from);
};
CHECK_SIZEOF(SLdrCollisionFilterInclude, 0x30);
