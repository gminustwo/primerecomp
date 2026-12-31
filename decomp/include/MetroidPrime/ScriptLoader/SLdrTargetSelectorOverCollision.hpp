#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorOverCollision;

struct SLdrTargetSelectorOverCollision final : SLdrITargetSelector {
  rstl::rc_ptr< STypedefInterfaceProperties > mCollisionFilter;
  float mDepth;

  SLdrTargetSelectorOverCollision();
  SLdrTargetSelectorOverCollision(SLdrTargetSelectorOverCollision&& other) = default;
  ~SLdrTargetSelectorOverCollision() override;
  SLdrTargetSelectorOverCollision& operator=(SLdrTargetSelectorOverCollision&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorOverCollision > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorOverCollision >& self) const;

  static void Load(SLdrTargetSelectorOverCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorOverCollision& from, SLdrTargetSelectorOverCollision& to);
  static SLdrTargetSelectorOverCollision MakeCopy(const SLdrTargetSelectorOverCollision& from);
};
CHECK_SIZEOF(SLdrTargetSelectorOverCollision, 0x20);
