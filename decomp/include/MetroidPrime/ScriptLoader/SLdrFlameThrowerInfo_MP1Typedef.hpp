#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlameThrowerInfo_MP1Typedef final {
  CObjectId mFlameFxId;
  CObjectId x10_;
  int mAttributes;
  int mLength;
  float x28_;
  float x2c_;
  float x30_;
  bool x34_;

  SLdrFlameThrowerInfo_MP1Typedef();
  SLdrFlameThrowerInfo_MP1Typedef(SLdrFlameThrowerInfo_MP1Typedef&& other) = default;
  ~SLdrFlameThrowerInfo_MP1Typedef();
  SLdrFlameThrowerInfo_MP1Typedef& operator=(SLdrFlameThrowerInfo_MP1Typedef&& other) = default;

  static void Load(SLdrFlameThrowerInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlameThrowerInfo_MP1Typedef& from, SLdrFlameThrowerInfo_MP1Typedef& to);
  static SLdrFlameThrowerInfo_MP1Typedef MakeCopy(const SLdrFlameThrowerInfo_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlameThrowerInfo_MP1Typedef, 0x38);
