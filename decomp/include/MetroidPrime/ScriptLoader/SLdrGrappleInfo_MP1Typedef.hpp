#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGrappleInfo_MP1Typedef final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  bool x2c_;
  bool mLockSwingTurn;

  SLdrGrappleInfo_MP1Typedef();
  SLdrGrappleInfo_MP1Typedef(SLdrGrappleInfo_MP1Typedef&& other) = default;
  ~SLdrGrappleInfo_MP1Typedef();
  SLdrGrappleInfo_MP1Typedef& operator=(SLdrGrappleInfo_MP1Typedef&& other) = default;

  static void Load(SLdrGrappleInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGrappleInfo_MP1Typedef& from, SLdrGrappleInfo_MP1Typedef& to);
  static SLdrGrappleInfo_MP1Typedef MakeCopy(const SLdrGrappleInfo_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrGrappleInfo_MP1Typedef, 0x30);
