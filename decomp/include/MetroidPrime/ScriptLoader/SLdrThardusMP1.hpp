#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrThardusMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId x300_;
  CObjectId x310_;
  CObjectId x320_;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  CObjectId x360_;
  CObjectId x370_;
  CObjectId x380_;
  CObjectId x390_;
  CObjectId x3a0_;
  CObjectId x3b0_;
  CObjectId x3c0_;
  CObjectId x3d0_;
  CObjectId x3e0_;
  CObjectId x3f0_;
  CObjectId x400_;
  CObjectId x410_;
  CObjectId x420_;
  CObjectId x430_;
  CObjectId x440_;
  CObjectId x450_;
  CObjectId x460_;
  CObjectId x470_;
  CObjectId x480_;
  CObjectId x490_;
  CObjectId x4a0_;
  CObjectId x4b0_;
  CObjectId x4c0_;
  CObjectId x4d0_;
  CObjectId x4e0_;
  CObjectId x4f0_;
  CObjectId x500_;
  CObjectId x510_;
  CObjectId x520_;
  float x530_;
  float x534_;
  float x538_;
  float x53c_;
  float x540_;
  float x544_;
  bool x548_;
  bool x549_;
  bool x54a_;

  SLdrThardusMP1();
  SLdrThardusMP1(SLdrThardusMP1&& other) = default;
  ~SLdrThardusMP1() override;
  SLdrThardusMP1& operator=(SLdrThardusMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrThardusMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrThardusMP1& from, SLdrThardusMP1& to);
  static SLdrThardusMP1 MakeCopy(const SLdrThardusMP1& from);
};
CHECK_SIZEOF(SLdrThardusMP1, 0x550);
