#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorPhysicsPrimitive.hpp"

class CActorCollisionRenderBounds;

struct SLdrActorCollisionRenderBounds final : SLdrIActorPhysicsPrimitive {
  SLdrActorCollisionRenderBounds();
  SLdrActorCollisionRenderBounds(SLdrActorCollisionRenderBounds&& other) = default;
  ~SLdrActorCollisionRenderBounds() override;
  SLdrActorCollisionRenderBounds& operator=(SLdrActorCollisionRenderBounds&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IActorPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CActorCollisionRenderBounds > BuildTypedef(const rstl::rc_ptr< SLdrActorCollisionRenderBounds >& self) const;

  static void Load(SLdrActorCollisionRenderBounds& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorCollisionRenderBounds& from, SLdrActorCollisionRenderBounds& to);
  static SLdrActorCollisionRenderBounds MakeCopy(const SLdrActorCollisionRenderBounds& from);
};
CHECK_SIZEOF(SLdrActorCollisionRenderBounds, 0x8);
