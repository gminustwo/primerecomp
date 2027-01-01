#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGroundColliderParameters.hpp"

struct SLdrDynamicActorCollision final : SGOComponentProperties {
  SLdrGroundColliderParameters mGroundColliderParameters;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  SLdrCollisionMaterial mCollisionMaterial;
  float x54_;
  float x58_;
  uint x5c_;
  uint x60_;
  bool x64_;
  bool x65_;
  bool x66_;
  bool x67_;
  bool x68_;
  bool x69_;
  bool x6a_;

  SLdrDynamicActorCollision();
  SLdrDynamicActorCollision(SLdrDynamicActorCollision&& other) = default;
  ~SLdrDynamicActorCollision() override;
  SLdrDynamicActorCollision& operator=(SLdrDynamicActorCollision&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDynamicActorCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicActorCollision& from, SLdrDynamicActorCollision& to);
  static SLdrDynamicActorCollision MakeCopy(const SLdrDynamicActorCollision& from);
};
CHECK_SIZEOF(SLdrDynamicActorCollision, 0x70);
