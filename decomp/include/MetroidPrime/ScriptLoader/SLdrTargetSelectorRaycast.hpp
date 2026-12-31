#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"

class CTargetSelectorRaycast;

struct SLdrTargetSelectorRaycast final : SLdrITargetSelector {
  CVector3f mDirection;
  CVector3f mOffset;
  SLdrCollisionFilters mIncludeFilters;
  SLdrCollisionFilters mExcludeFilters;
  float mLength;
  bool x50_;

  SLdrTargetSelectorRaycast();
  SLdrTargetSelectorRaycast(SLdrTargetSelectorRaycast&& other) = default;
  ~SLdrTargetSelectorRaycast() override;
  SLdrTargetSelectorRaycast& operator=(SLdrTargetSelectorRaycast&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorRaycast > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorRaycast >& self) const;

  static void Load(SLdrTargetSelectorRaycast& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorRaycast& from, SLdrTargetSelectorRaycast& to);
  static SLdrTargetSelectorRaycast MakeCopy(const SLdrTargetSelectorRaycast& from);
};
CHECK_SIZEOF(SLdrTargetSelectorRaycast, 0x58);
