#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCappedCylinderShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

struct SLdrCameraTargetCreature final : SGOComponentProperties {
  CVector3f mLookAtOffset;
  SLdrConvergence mConvergence;
  rstl::rc_ptr< SLdrCappedCylinderShapeData > mBoundsShape;
  CVector3f mBoundsPadding;
  bool mActive;
  bool mUseBoundsShape;

  SLdrCameraTargetCreature();
  SLdrCameraTargetCreature(SLdrCameraTargetCreature&& other) = default;
  ~SLdrCameraTargetCreature() override;
  SLdrCameraTargetCreature& operator=(SLdrCameraTargetCreature&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraTargetCreature& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraTargetCreature& from, SLdrCameraTargetCreature& to);
  static SLdrCameraTargetCreature MakeCopy(const SLdrCameraTargetCreature& from);
};
CHECK_SIZEOF(SLdrCameraTargetCreature, 0x68);
