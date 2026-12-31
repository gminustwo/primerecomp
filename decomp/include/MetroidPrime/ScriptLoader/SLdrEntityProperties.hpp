#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "rstl/owned_memory.hpp"
#include "types.h"

// What the level's file has for every object. The names of the fields are guesses.
struct SLdrEntityProperties : SGOComponentProperties {
  SLdrEntityProperties();
  ~SLdrEntityProperties() override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);

  bool mActive;
  bool x9_;
  CVector3f mPosition;
  CVector3f mRotation; // degrees
  CVector3f mScale;
};
CHECK_SIZEOF(SLdrEntityProperties, 0x30);
