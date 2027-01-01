#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicPhysicsPrimitive.hpp"

class CDynamicSphere;

struct SLdrDynamicSphere final : SLdrIDynamicPhysicsPrimitive {
  CVector3f mOffset;
  float mRadius;

  SLdrDynamicSphere();
  SLdrDynamicSphere(SLdrDynamicSphere&& other) = default;
  ~SLdrDynamicSphere() override;
  SLdrDynamicSphere& operator=(SLdrDynamicSphere&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IDynamicPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CDynamicSphere > BuildTypedef(const rstl::rc_ptr< SLdrDynamicSphere >& self) const;

  static void Load(SLdrDynamicSphere& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicSphere& from, SLdrDynamicSphere& to);
  static SLdrDynamicSphere MakeCopy(const SLdrDynamicSphere& from);
};
CHECK_SIZEOF(SLdrDynamicSphere, 0x18);
