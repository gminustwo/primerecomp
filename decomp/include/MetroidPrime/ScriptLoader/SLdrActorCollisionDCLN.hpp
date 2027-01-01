#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorPhysicsPrimitive.hpp"

class CActorCollisionDCLN;

struct SLdrActorCollisionDCLN final : SLdrIActorPhysicsPrimitive {
  CObjectId mCollisionModel;

  SLdrActorCollisionDCLN();
  SLdrActorCollisionDCLN(SLdrActorCollisionDCLN&& other) = default;
  ~SLdrActorCollisionDCLN() override;
  SLdrActorCollisionDCLN& operator=(SLdrActorCollisionDCLN&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< IActorPhysicsPrimitive > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorPhysicsPrimitive >& self) const override;
  rstl::auto_ptr< CActorCollisionDCLN > BuildTypedef(const rstl::rc_ptr< SLdrActorCollisionDCLN >& self) const;

  static void Load(SLdrActorCollisionDCLN& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorCollisionDCLN& from, SLdrActorCollisionDCLN& to);
  static SLdrActorCollisionDCLN MakeCopy(const SLdrActorCollisionDCLN& from);
};
CHECK_SIZEOF(SLdrActorCollisionDCLN, 0x18);
