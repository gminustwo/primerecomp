#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class CPointShapeData;

struct SLdrPointShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mOffset;
  float x14_;

  SLdrPointShapeData();
  SLdrPointShapeData(SLdrPointShapeData&& other) = default;
  ~SLdrPointShapeData() override;
  SLdrPointShapeData& operator=(SLdrPointShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< CPointShapeData > BuildTypedef(const rstl::rc_ptr< SLdrPointShapeData >& self) const;

  static void Load(SLdrPointShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPointShapeData& from, SLdrPointShapeData& to);
  static SLdrPointShapeData MakeCopy(const SLdrPointShapeData& from);
};
CHECK_SIZEOF(SLdrPointShapeData, 0x18);
