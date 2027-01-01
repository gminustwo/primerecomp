#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class COBBoxShapeData;

struct SLdrOBBoxShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mCenter;
  CVector3f mRotation;
  CVector3f mSize;
  bool mLocalOffset;

  SLdrOBBoxShapeData();
  SLdrOBBoxShapeData(SLdrOBBoxShapeData&& other) = default;
  ~SLdrOBBoxShapeData() override;
  SLdrOBBoxShapeData& operator=(SLdrOBBoxShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< COBBoxShapeData > BuildTypedef(const rstl::rc_ptr< SLdrOBBoxShapeData >& self) const;

  static void Load(SLdrOBBoxShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOBBoxShapeData& from, SLdrOBBoxShapeData& to);
  static SLdrOBBoxShapeData MakeCopy(const SLdrOBBoxShapeData& from);
};
CHECK_SIZEOF(SLdrOBBoxShapeData, 0x30);
