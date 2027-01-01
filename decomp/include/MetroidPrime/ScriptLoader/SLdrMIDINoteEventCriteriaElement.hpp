#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDINoteEventCriteriaElement final {
  uint x0_;
  int x4_;
  uint x8_;
  int xc_;

  SLdrMIDINoteEventCriteriaElement();
  SLdrMIDINoteEventCriteriaElement(SLdrMIDINoteEventCriteriaElement&& other) = default;
  ~SLdrMIDINoteEventCriteriaElement();
  SLdrMIDINoteEventCriteriaElement& operator=(SLdrMIDINoteEventCriteriaElement&& other) = default;

  static void Load(SLdrMIDINoteEventCriteriaElement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINoteEventCriteriaElement& from, SLdrMIDINoteEventCriteriaElement& to);
  static SLdrMIDINoteEventCriteriaElement MakeCopy(const SLdrMIDINoteEventCriteriaElement& from);
};
CHECK_SIZEOF(SLdrMIDINoteEventCriteriaElement, 0x10);
