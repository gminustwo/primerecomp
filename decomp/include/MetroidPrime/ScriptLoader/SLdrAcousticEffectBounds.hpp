#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrAcousticEffectBounds final {
  CVector3f x0_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x10_;
  ELdrAcousticEffectBoundsType mAcousticEffectBoundsType;
  bool x3c_;
  bool x3d_;
  bool x3e_;

  SLdrAcousticEffectBounds();
  SLdrAcousticEffectBounds(SLdrAcousticEffectBounds&& other) = default;
  ~SLdrAcousticEffectBounds();
  SLdrAcousticEffectBounds& operator=(SLdrAcousticEffectBounds&& other) = default;

  static void Load(SLdrAcousticEffectBounds& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAcousticEffectBounds& from, SLdrAcousticEffectBounds& to);
  static SLdrAcousticEffectBounds MakeCopy(const SLdrAcousticEffectBounds& from);
};
CHECK_SIZEOF(SLdrAcousticEffectBounds, 0x40);
