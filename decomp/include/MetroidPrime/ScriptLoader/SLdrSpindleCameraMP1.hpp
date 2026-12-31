#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAngularSpeed2_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags9_MP1Typedef.hpp"

struct SLdrSpindleCameraMP1 final : SGOComponentProperties {
  SLdrFlags9_MP1Typedef mFlags;
  SLdrAngularSpeed2_MP1Typedef mSeg1;
  SLdrAngularSpeed2_MP1Typedef mSeg2;
  SLdrAngularSpeed2_MP1Typedef mSeg3;
  SLdrAngularSpeed2_MP1Typedef mSeg4;
  SLdrAngularSpeed2_MP1Typedef mSeg5;
  SLdrAngularSpeed2_MP1Typedef mSeg6;
  SLdrAngularSpeed2_MP1Typedef mSeg7;
  SLdrAngularSpeed2_MP1Typedef mSeg8;
  SLdrAngularSpeed2_MP1Typedef mSeg9;
  SLdrAngularSpeed2_MP1Typedef mSeg10;
  SLdrAngularSpeed2_MP1Typedef mSeg11;
  SLdrAngularSpeed2_MP1Typedef mSeg12;
  SLdrAngularSpeed2_MP1Typedef mSeg13;
  SLdrAngularSpeed2_MP1Typedef mSeg14;
  SLdrAngularSpeed2_MP1Typedef mSeg15;
  float mHintToCamDistMin;
  float mHintToCamDistMax;
  float mHintToCamVOffMin;
  float mHintToCamVOffMax;

  SLdrSpindleCameraMP1();
  SLdrSpindleCameraMP1(SLdrSpindleCameraMP1&& other) = default;
  ~SLdrSpindleCameraMP1() override;
  SLdrSpindleCameraMP1& operator=(SLdrSpindleCameraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpindleCameraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpindleCameraMP1& from, SLdrSpindleCameraMP1& to);
  static SLdrSpindleCameraMP1 MakeCopy(const SLdrSpindleCameraMP1& from);
};
CHECK_SIZEOF(SLdrSpindleCameraMP1, 0x190);
