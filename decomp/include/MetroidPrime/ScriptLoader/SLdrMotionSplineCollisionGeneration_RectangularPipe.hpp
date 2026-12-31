#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_RectangularPipe;

struct SLdrMotionSplineCollisionGeneration_RectangularPipe final : SLdrIMotionSplineCollisionGeneration {
  SLdrCollisionMaterial mCollisionMaterial;
  float x34_;
  float x38_;
  float x3c_;
  uint x40_;

  SLdrMotionSplineCollisionGeneration_RectangularPipe();
  SLdrMotionSplineCollisionGeneration_RectangularPipe(SLdrMotionSplineCollisionGeneration_RectangularPipe&& other) = default;
  ~SLdrMotionSplineCollisionGeneration_RectangularPipe() override;
  SLdrMotionSplineCollisionGeneration_RectangularPipe& operator=(SLdrMotionSplineCollisionGeneration_RectangularPipe&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IMotionSplineCollisionGeneration > BuildTypedefInterface(const rstl::rc_ptr< SLdrIMotionSplineCollisionGeneration >& self) const override;
  rstl::auto_ptr< CMotionSplineCollisionGeneration_RectangularPipe > BuildTypedef(const rstl::rc_ptr< SLdrMotionSplineCollisionGeneration_RectangularPipe >& self) const;

  static void Load(SLdrMotionSplineCollisionGeneration_RectangularPipe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionSplineCollisionGeneration_RectangularPipe& from, SLdrMotionSplineCollisionGeneration_RectangularPipe& to);
  static SLdrMotionSplineCollisionGeneration_RectangularPipe MakeCopy(const SLdrMotionSplineCollisionGeneration_RectangularPipe& from);
};
CHECK_SIZEOF(SLdrMotionSplineCollisionGeneration_RectangularPipe, 0x48);
