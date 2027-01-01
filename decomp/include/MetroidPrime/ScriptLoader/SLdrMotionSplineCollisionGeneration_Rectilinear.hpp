#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Rectilinear;

struct SLdrMotionSplineCollisionGeneration_Rectilinear final : SLdrIMotionSplineCollisionGeneration {
  SLdrCollisionMaterial mCollisionMaterial;
  float x34_;
  float x38_;
  float x3c_;

  SLdrMotionSplineCollisionGeneration_Rectilinear();
  SLdrMotionSplineCollisionGeneration_Rectilinear(SLdrMotionSplineCollisionGeneration_Rectilinear&& other) = default;
  ~SLdrMotionSplineCollisionGeneration_Rectilinear() override;
  SLdrMotionSplineCollisionGeneration_Rectilinear& operator=(SLdrMotionSplineCollisionGeneration_Rectilinear&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IMotionSplineCollisionGeneration > BuildTypedefInterface(const rstl::rc_ptr< SLdrIMotionSplineCollisionGeneration >& self) const override;
  rstl::auto_ptr< CMotionSplineCollisionGeneration_Rectilinear > BuildTypedef(const rstl::rc_ptr< SLdrMotionSplineCollisionGeneration_Rectilinear >& self) const;

  static void Load(SLdrMotionSplineCollisionGeneration_Rectilinear& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionSplineCollisionGeneration_Rectilinear& from, SLdrMotionSplineCollisionGeneration_Rectilinear& to);
  static SLdrMotionSplineCollisionGeneration_Rectilinear MakeCopy(const SLdrMotionSplineCollisionGeneration_Rectilinear& from);
};
CHECK_SIZEOF(SLdrMotionSplineCollisionGeneration_Rectilinear, 0x40);
