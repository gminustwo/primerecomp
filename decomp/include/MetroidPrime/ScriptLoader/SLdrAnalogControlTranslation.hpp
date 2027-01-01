#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnalogControlTranslation final {
  CVector3f x0_;
  CMayaSpline x10_;
  CMayaSpline x48_;
  CMayaSpline x80_;
  ELdrAnalogControlType mAnalogControlType;
  float xbc_;
  float xc0_;
  float xc4_;
  bool xc8_;
  bool xc9_;
  bool xca_;
  bool xcb_;
  bool xcc_;

  SLdrAnalogControlTranslation();
  SLdrAnalogControlTranslation(SLdrAnalogControlTranslation&& other) = default;
  ~SLdrAnalogControlTranslation();
  SLdrAnalogControlTranslation& operator=(SLdrAnalogControlTranslation&& other) = default;

  static void Load(SLdrAnalogControlTranslation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnalogControlTranslation& from, SLdrAnalogControlTranslation& to);
  static SLdrAnalogControlTranslation MakeCopy(const SLdrAnalogControlTranslation& from);
};
CHECK_SIZEOF(SLdrAnalogControlTranslation, 0xd0);
