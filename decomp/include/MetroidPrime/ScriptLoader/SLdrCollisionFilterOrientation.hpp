#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionOrientations.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"

class CCollisionFilterOrientation;

struct SLdrCollisionFilterOrientation final : SLdrICollisionFilterType {
  SLdrCollisionOrientations mCollisionOrientations;

  SLdrCollisionFilterOrientation();
  SLdrCollisionFilterOrientation(SLdrCollisionFilterOrientation&& other) = default;
  ~SLdrCollisionFilterOrientation() override;
  SLdrCollisionFilterOrientation& operator=(SLdrCollisionFilterOrientation&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICollisionFilterType > BuildTypedefInterface(const rstl::rc_ptr< SLdrICollisionFilterType >& self) const override;
  rstl::auto_ptr< CCollisionFilterOrientation > BuildTypedef(const rstl::rc_ptr< SLdrCollisionFilterOrientation >& self) const;

  static void Load(SLdrCollisionFilterOrientation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterOrientation& from, SLdrCollisionFilterOrientation& to);
  static SLdrCollisionFilterOrientation MakeCopy(const SLdrCollisionFilterOrientation& from);
};
CHECK_SIZEOF(SLdrCollisionFilterOrientation, 0x10);
