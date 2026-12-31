#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_ACSAnim_MP1Typedef final {
  rstl::string mGunMotion;
  rstl::string mGrappleArm;
  rstl::string mRightHand;
  rstl::string mPowerBeam;
  rstl::string mIceBeam;
  rstl::string mWaveBeam;
  rstl::string mPlasmaBeam;
  rstl::string mPhazonBeam;

  SLdrTwk_ACSAnim_MP1Typedef();
  SLdrTwk_ACSAnim_MP1Typedef(SLdrTwk_ACSAnim_MP1Typedef&& other) = default;
  ~SLdrTwk_ACSAnim_MP1Typedef();
  SLdrTwk_ACSAnim_MP1Typedef& operator=(SLdrTwk_ACSAnim_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_ACSAnim_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_ACSAnim_MP1Typedef& from, SLdrTwk_ACSAnim_MP1Typedef& to);
  static SLdrTwk_ACSAnim_MP1Typedef MakeCopy(const SLdrTwk_ACSAnim_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_ACSAnim_MP1Typedef, 0xc0);
