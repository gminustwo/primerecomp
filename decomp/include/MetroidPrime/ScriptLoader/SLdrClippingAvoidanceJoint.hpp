#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

struct SLdrClippingAvoidanceJoint final {
  rstl::string x0_;
  CVector3f x18_;
  SLdrExplosionData mExplosionData;
  SLdrModelLightingData mModelLightingData;
  rstl::string x78_;
  float x90_;
  int x94_;
  bool x98_;
  bool x99_;
  bool x9a_;
  bool x9b_;

  SLdrClippingAvoidanceJoint();
  SLdrClippingAvoidanceJoint(SLdrClippingAvoidanceJoint&& other) = default;
  ~SLdrClippingAvoidanceJoint();
  SLdrClippingAvoidanceJoint& operator=(SLdrClippingAvoidanceJoint&& other) = default;

  static void Load(SLdrClippingAvoidanceJoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrClippingAvoidanceJoint& from, SLdrClippingAvoidanceJoint& to);
  static SLdrClippingAvoidanceJoint MakeCopy(const SLdrClippingAvoidanceJoint& from);
};
CHECK_SIZEOF(SLdrClippingAvoidanceJoint, 0xa0);
