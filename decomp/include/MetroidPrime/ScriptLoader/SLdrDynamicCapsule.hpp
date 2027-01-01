#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicPhysicsPrimitive.hpp"

class CDynamicCapsule;

struct SLdrDynamicCapsule final : SLdrIDynamicPhysicsPrimitive {
  CVector3f mOffset;
  float mHeight;
  float mRadius;
  bool mRotatesWithObject;

  SLdrDynamicCapsule();
  SLdrDynamicCapsule(SLdrDynamicCapsule&& other) = default;
  ~SLdrDynamicCapsule() override;
  SLdrDynamicCapsule& operator=(SLdrDynamicCapsule&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IDynamicPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CDynamicCapsule > BuildTypedef(const rstl::rc_ptr< SLdrDynamicCapsule >& self) const;

  static void Load(SLdrDynamicCapsule& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicCapsule& from, SLdrDynamicCapsule& to);
  static SLdrDynamicCapsule MakeCopy(const SLdrDynamicCapsule& from);
};
CHECK_SIZEOF(SLdrDynamicCapsule, 0x20);
