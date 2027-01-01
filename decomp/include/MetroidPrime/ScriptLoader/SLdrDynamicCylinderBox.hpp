#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicPhysicsPrimitive.hpp"

class CDynamicCylinderBox;

struct SLdrDynamicCylinderBox final : SLdrIDynamicPhysicsPrimitive {
  CVector3f mOffset;
  float mRadius;
  float mHeight;

  SLdrDynamicCylinderBox();
  SLdrDynamicCylinderBox(SLdrDynamicCylinderBox&& other) = default;
  ~SLdrDynamicCylinderBox() override;
  SLdrDynamicCylinderBox& operator=(SLdrDynamicCylinderBox&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IDynamicPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIDynamicPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CDynamicCylinderBox > BuildTypedef(const rstl::rc_ptr< SLdrDynamicCylinderBox >& self) const;

  static void Load(SLdrDynamicCylinderBox& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicCylinderBox& from, SLdrDynamicCylinderBox& to);
  static SLdrDynamicCylinderBox MakeCopy(const SLdrDynamicCylinderBox& from);
};
CHECK_SIZEOF(SLdrDynamicCylinderBox, 0x20);
