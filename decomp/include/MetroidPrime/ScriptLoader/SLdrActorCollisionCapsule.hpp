#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorPhysicsPrimitive.hpp"

class CActorCollisionCapsule;

struct SLdrActorCollisionCapsule final : SLdrIActorPhysicsPrimitive {
  CVector3f mOffset;
  float mHeight;
  float mRadius;

  SLdrActorCollisionCapsule();
  SLdrActorCollisionCapsule(SLdrActorCollisionCapsule&& other) = default;
  ~SLdrActorCollisionCapsule() override;
  SLdrActorCollisionCapsule& operator=(SLdrActorCollisionCapsule&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IActorPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CActorCollisionCapsule > BuildTypedef(const rstl::rc_ptr< SLdrActorCollisionCapsule >& self) const;

  static void Load(SLdrActorCollisionCapsule& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorCollisionCapsule& from, SLdrActorCollisionCapsule& to);
  static SLdrActorCollisionCapsule MakeCopy(const SLdrActorCollisionCapsule& from);
};
CHECK_SIZEOF(SLdrActorCollisionCapsule, 0x20);
