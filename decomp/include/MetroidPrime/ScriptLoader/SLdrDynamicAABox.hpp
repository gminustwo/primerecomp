#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicPhysicsPrimitive.hpp"

class CDynamicAABox;

struct SLdrDynamicAABox final : SLdrIDynamicPhysicsPrimitive {
  CVector3f mOffset;
  float mWidth;
  float mHeight;
  float mDepth;

  SLdrDynamicAABox();
  SLdrDynamicAABox(SLdrDynamicAABox&& other) = default;
  ~SLdrDynamicAABox() override;
  SLdrDynamicAABox& operator=(SLdrDynamicAABox&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IDynamicPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CDynamicAABox > BuildTypedef(const rstl::rc_ptr< SLdrDynamicAABox >& self) const;

  static void Load(SLdrDynamicAABox& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicAABox& from, SLdrDynamicAABox& to);
  static SLdrDynamicAABox MakeCopy(const SLdrDynamicAABox& from);
};
CHECK_SIZEOF(SLdrDynamicAABox, 0x20);
