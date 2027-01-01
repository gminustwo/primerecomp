#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Pipe;

struct SLdrMotionSplineCollisionGeneration_Pipe final : SLdrIMotionSplineCollisionGeneration {
  SLdrCollisionMaterial mCollisionMaterial;
  float x34_;
  float x38_;
  float x3c_;
  uint x40_;
  float mStartAngle;
  float mEndAngle;

  SLdrMotionSplineCollisionGeneration_Pipe();
  SLdrMotionSplineCollisionGeneration_Pipe(SLdrMotionSplineCollisionGeneration_Pipe&& other) = default;
  ~SLdrMotionSplineCollisionGeneration_Pipe() override;
  SLdrMotionSplineCollisionGeneration_Pipe& operator=(SLdrMotionSplineCollisionGeneration_Pipe&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IMotionSplineCollisionGeneration > BuildTypedefInterface(const rstl::rc_ptr< SLdrIMotionSplineCollisionGeneration >& self) const override;
  rstl::auto_ptr< CMotionSplineCollisionGeneration_Pipe > BuildTypedef(const rstl::rc_ptr< SLdrMotionSplineCollisionGeneration_Pipe >& self) const;

  static void Load(SLdrMotionSplineCollisionGeneration_Pipe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Pipe& from, SLdrMotionSplineCollisionGeneration_Pipe& to);
  static SLdrMotionSplineCollisionGeneration_Pipe MakeCopy(const SLdrMotionSplineCollisionGeneration_Pipe& from);
};
CHECK_SIZEOF(SLdrMotionSplineCollisionGeneration_Pipe, 0x50);
