#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_Grapple_Beam_Resource_MP1Typedef final {
  rstl::string mGrappleSegment;
  rstl::string mGrappleClaw;
  rstl::string mGrappleHit;
  rstl::string mGrappleMuzzle;
  rstl::string mGrappleSwoosh;

  SLdrTwk_Grapple_Beam_Resource_MP1Typedef();
  SLdrTwk_Grapple_Beam_Resource_MP1Typedef(SLdrTwk_Grapple_Beam_Resource_MP1Typedef&& other) = default;
  ~SLdrTwk_Grapple_Beam_Resource_MP1Typedef();
  SLdrTwk_Grapple_Beam_Resource_MP1Typedef& operator=(SLdrTwk_Grapple_Beam_Resource_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_Grapple_Beam_Resource_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_Grapple_Beam_Resource_MP1Typedef& from, SLdrTwk_Grapple_Beam_Resource_MP1Typedef& to);
  static SLdrTwk_Grapple_Beam_Resource_MP1Typedef MakeCopy(const SLdrTwk_Grapple_Beam_Resource_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_Grapple_Beam_Resource_MP1Typedef, 0x78);
