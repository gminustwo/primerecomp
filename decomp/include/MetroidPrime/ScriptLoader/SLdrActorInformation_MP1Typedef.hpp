#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLighting_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScannable_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisor_MP1Typedef.hpp"

struct SLdrActorInformation_MP1Typedef final {
  CObjectId mXRayModel;
  CObjectId mXRaySkin;
  CObjectId mInfraModel;
  CObjectId mInfraSkin;
  CObjectId mFrozenModel;
  SLdrLighting_MP1Typedef mLighting;
  SLdrScannable_MP1Typedef mScannable;
  SLdrVisor_MP1Typedef mVisor;
  float mFadeInTime;
  float mFadeOutTime;
  float mThermalHeat;
  float mParticleThermalHeat;
  float mSortBias;
  ELdrWaterSortType mWaterSortType;
  bool xdd_;
  bool mUseGlobalRenderTime;
  bool xdf_;
  bool mHotInThermal;
  bool mForceRenderUnsorted;
  bool mNoSortThermal;
  bool xe3_;
  bool xe4_;
  bool xe5_;
  bool xe6_;

  SLdrActorInformation_MP1Typedef();
  SLdrActorInformation_MP1Typedef(SLdrActorInformation_MP1Typedef&& other) = default;
  ~SLdrActorInformation_MP1Typedef();
  SLdrActorInformation_MP1Typedef& operator=(SLdrActorInformation_MP1Typedef&& other) = default;

  static void Load(SLdrActorInformation_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorInformation_MP1Typedef& from, SLdrActorInformation_MP1Typedef& to);
  static SLdrActorInformation_MP1Typedef MakeCopy(const SLdrActorInformation_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrActorInformation_MP1Typedef, 0xe8);
