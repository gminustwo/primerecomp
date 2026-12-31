#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

class CCapsuleShapeData;

struct SLdrCapsuleShapeData final : SLdrIPrimitiveShapeData {
  CVector3f mCenter;
  CVector3f mRotation;
  float mRadius;
  float mLength;
  bool mLocalOffset;

  SLdrCapsuleShapeData();
  SLdrCapsuleShapeData(SLdrCapsuleShapeData&& other) = default;
  ~SLdrCapsuleShapeData() override;
  SLdrCapsuleShapeData& operator=(SLdrCapsuleShapeData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPrimitiveShapeData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPrimitiveShapeData >& self) const override;
  rstl::auto_ptr< CCapsuleShapeData > BuildTypedef(const rstl::rc_ptr< SLdrCapsuleShapeData >& self) const;

  static void Load(SLdrCapsuleShapeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCapsuleShapeData& from, SLdrCapsuleShapeData& to);
  static SLdrCapsuleShapeData MakeCopy(const SLdrCapsuleShapeData& from);
};
CHECK_SIZEOF(SLdrCapsuleShapeData, 0x30);
