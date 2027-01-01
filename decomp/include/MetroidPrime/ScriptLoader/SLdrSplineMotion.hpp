#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSplineMotion final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  rstl::rc_ptr< STypedefInterfaceProperties > x28_;
  CVector3f x38_;
  float x44_;
  ELdrSplineAdvancementDirection mSplineAdvancementDirection;
  float x4c_;
  uint x50_;
  uint x54_;
  float x58_;
  ELdrOrientSplineReferenceEntity mOrientSplineReferenceEntity;
  ELdrCalculateDurationOption mCalculateDurationOption;
  bool x64_;
  bool x65_;
  bool x66_;
  bool x67_;
  bool x68_;
  bool x69_;
  bool x6a_;
  bool x6b_;
  bool x6c_;
  bool x6d_;
  bool x6e_;
  bool x6f_;
  bool x70_;
  bool x71_;
  bool x72_;
  bool x73_;
  bool x74_;
  bool x75_;
  bool x76_;
  bool x77_;
  bool x78_;

  SLdrSplineMotion();
  SLdrSplineMotion(SLdrSplineMotion&& other) = default;
  ~SLdrSplineMotion() override;
  SLdrSplineMotion& operator=(SLdrSplineMotion&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSplineMotion& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSplineMotion& from, SLdrSplineMotion& to);
  static SLdrSplineMotion MakeCopy(const SLdrSplineMotion& from);
};
CHECK_SIZEOF(SLdrSplineMotion, 0x80);
