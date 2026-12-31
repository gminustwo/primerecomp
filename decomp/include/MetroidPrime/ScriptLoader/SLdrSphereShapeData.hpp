#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class CSphereShapeData;

struct SLdrSphereShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mCenter;
  float mRadius;
  bool mLocalOffset;

  SLdrSphereShapeData();
  SLdrSphereShapeData(SLdrSphereShapeData&& other) = default;
  ~SLdrSphereShapeData() override;
  SLdrSphereShapeData& operator=(SLdrSphereShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< CSphereShapeData > BuildTypedef(const rstl::rc_ptr< SLdrSphereShapeData >& self) const;

  static void Load(SLdrSphereShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSphereShapeData& from, SLdrSphereShapeData& to);
  static SLdrSphereShapeData MakeCopy(const SLdrSphereShapeData& from);
};
CHECK_SIZEOF(SLdrSphereShapeData, 0x20);
