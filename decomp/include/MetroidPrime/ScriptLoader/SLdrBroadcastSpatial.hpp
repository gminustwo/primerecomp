#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrBroadcastSpatial final : SGOComponentProperties {
  CObjectId x8_;
  CDataEnumValue x18_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x20_;
  bool x48_;

  SLdrBroadcastSpatial();
  SLdrBroadcastSpatial(SLdrBroadcastSpatial&& other) = default;
  ~SLdrBroadcastSpatial() override;
  SLdrBroadcastSpatial& operator=(SLdrBroadcastSpatial&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastSpatial& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastSpatial& from, SLdrBroadcastSpatial& to);
  static SLdrBroadcastSpatial MakeCopy(const SLdrBroadcastSpatial& from);
};
CHECK_SIZEOF(SLdrBroadcastSpatial, 0x50);
