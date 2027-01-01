#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControllerMotionDriver final : SGOComponentProperties {
  CVector3f x8_;
  CVector3f x14_;
  CVector3f x20_;
  CVector3f x2c_;
  CVector3f x38_;
  CMayaSpline mSpline;
  CDataEnumValue x80_;
  CDataEnumValue x84_;
  CDataEnumValue x88_;
  CDataEnumValue x8c_;
  CDataEnumValue x90_;
  CDataEnumValue x94_;
  float x98_;
  float x9c_;
  float xa0_;

  SLdrControllerMotionDriver();
  SLdrControllerMotionDriver(SLdrControllerMotionDriver&& other) = default;
  ~SLdrControllerMotionDriver() override;
  SLdrControllerMotionDriver& operator=(SLdrControllerMotionDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerMotionDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerMotionDriver& from, SLdrControllerMotionDriver& to);
  static SLdrControllerMotionDriver MakeCopy(const SLdrControllerMotionDriver& from);
};
CHECK_SIZEOF(SLdrControllerMotionDriver, 0xa8);
