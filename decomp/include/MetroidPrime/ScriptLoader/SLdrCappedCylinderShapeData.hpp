#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class CCappedCylinderShapeData;

struct SLdrCappedCylinderShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mOffset;
  CVector3f mRotation;
  float mRadius;
  float mLength;
  bool mLocalOffset;

  SLdrCappedCylinderShapeData();
  SLdrCappedCylinderShapeData(SLdrCappedCylinderShapeData&& other) = default;
  ~SLdrCappedCylinderShapeData() override;
  SLdrCappedCylinderShapeData& operator=(SLdrCappedCylinderShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< CCappedCylinderShapeData > BuildTypedef(const rstl::rc_ptr< SLdrCappedCylinderShapeData >& self) const;

  static void Load(SLdrCappedCylinderShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCappedCylinderShapeData& from, SLdrCappedCylinderShapeData& to);
  static SLdrCappedCylinderShapeData MakeCopy(const SLdrCappedCylinderShapeData& from);
};
CHECK_SIZEOF(SLdrCappedCylinderShapeData, 0x30);
