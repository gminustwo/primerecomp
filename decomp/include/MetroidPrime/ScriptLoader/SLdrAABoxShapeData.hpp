#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class CAABoxShapeData;

struct SLdrAABoxShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mCenter;
  CVector3f mSize;
  bool mLocalOffset;

  SLdrAABoxShapeData();
  SLdrAABoxShapeData(SLdrAABoxShapeData&& other) = default;
  ~SLdrAABoxShapeData() override;
  SLdrAABoxShapeData& operator=(SLdrAABoxShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< CAABoxShapeData > BuildTypedef(const rstl::rc_ptr< SLdrAABoxShapeData >& self) const;

  static void Load(SLdrAABoxShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAABoxShapeData& from, SLdrAABoxShapeData& to);
  static SLdrAABoxShapeData MakeCopy(const SLdrAABoxShapeData& from);
};
CHECK_SIZEOF(SLdrAABoxShapeData, 0x28);
