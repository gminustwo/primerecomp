#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrBroadcastSpatialListener final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;
  CDataEnumValue x30_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x38_;

  SLdrBroadcastSpatialListener();
  SLdrBroadcastSpatialListener(SLdrBroadcastSpatialListener&& other) = default;
  ~SLdrBroadcastSpatialListener() override;
  SLdrBroadcastSpatialListener& operator=(SLdrBroadcastSpatialListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastSpatialListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastSpatialListener& from, SLdrBroadcastSpatialListener& to);
  static SLdrBroadcastSpatialListener MakeCopy(const SLdrBroadcastSpatialListener& from);
};
CHECK_SIZEOF(SLdrBroadcastSpatialListener, 0x60);
