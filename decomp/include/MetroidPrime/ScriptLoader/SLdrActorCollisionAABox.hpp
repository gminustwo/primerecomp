#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorPhysicsPrimitive.hpp"

class CActorCollisionAABox;

struct SLdrActorCollisionAABox final : SLdrIActorPhysicsPrimitive {
  CVector3f mSize;
  CVector3f mOffset;

  SLdrActorCollisionAABox();
  SLdrActorCollisionAABox(SLdrActorCollisionAABox&& other) = default;
  ~SLdrActorCollisionAABox() override;
  SLdrActorCollisionAABox& operator=(SLdrActorCollisionAABox&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IActorPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CActorCollisionAABox > BuildTypedef(const rstl::rc_ptr< SLdrActorCollisionAABox >& self) const;

  static void Load(SLdrActorCollisionAABox& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorCollisionAABox& from, SLdrActorCollisionAABox& to);
  static SLdrActorCollisionAABox MakeCopy(const SLdrActorCollisionAABox& from);
};
CHECK_SIZEOF(SLdrActorCollisionAABox, 0x20);
