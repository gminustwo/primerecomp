#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlatformRiderPhysicsOptions.hpp"

struct SLdrActorCollision final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  SLdrCollisionMaterial mCollisionMaterial;
  SLdrPlatformRiderPhysicsOptions mPlatformRiderPhysicsOptions;
  bool x60_;
  bool x61_;
  bool x62_;
  bool x63_;

  SLdrActorCollision();
  SLdrActorCollision(SLdrActorCollision&& other) = default;
  ~SLdrActorCollision() override;
  SLdrActorCollision& operator=(SLdrActorCollision&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorCollision& from, SLdrActorCollision& to);
  static SLdrActorCollision MakeCopy(const SLdrActorCollision& from);
};
CHECK_SIZEOF(SLdrActorCollision, 0x68);
