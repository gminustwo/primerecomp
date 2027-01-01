#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Tubular;

struct SLdrMotionSplineCollisionGeneration_Tubular final : SLdrIMotionSplineCollisionGeneration {
  SLdrCollisionMaterial mCollisionMaterial;
  float x34_;
  float x38_;
  float x3c_;
  bool mGenerateUnderSpline;

  SLdrMotionSplineCollisionGeneration_Tubular();
  SLdrMotionSplineCollisionGeneration_Tubular(SLdrMotionSplineCollisionGeneration_Tubular&& other) = default;
  ~SLdrMotionSplineCollisionGeneration_Tubular() override;
  SLdrMotionSplineCollisionGeneration_Tubular& operator=(SLdrMotionSplineCollisionGeneration_Tubular&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IMotionSplineCollisionGeneration > BuildTypedefInterface(const rstl::rc_ptr< SLdrIMotionSplineCollisionGeneration >& self) const override;
  rstl::auto_ptr< CMotionSplineCollisionGeneration_Tubular > BuildTypedef(const rstl::rc_ptr< SLdrMotionSplineCollisionGeneration_Tubular >& self) const;

  static void Load(SLdrMotionSplineCollisionGeneration_Tubular& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Tubular& from, SLdrMotionSplineCollisionGeneration_Tubular& to);
  static SLdrMotionSplineCollisionGeneration_Tubular MakeCopy(const SLdrMotionSplineCollisionGeneration_Tubular& from);
};
CHECK_SIZEOF(SLdrMotionSplineCollisionGeneration_Tubular, 0x48);
