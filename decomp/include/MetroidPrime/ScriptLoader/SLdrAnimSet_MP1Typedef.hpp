#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimSet_MP1Typedef final {
  CObjectId mACSFile;
  rstl::string mCharacter;
  rstl::string mDefaultAnim;

  SLdrAnimSet_MP1Typedef();
  SLdrAnimSet_MP1Typedef(SLdrAnimSet_MP1Typedef&& other) = default;
  ~SLdrAnimSet_MP1Typedef();
  SLdrAnimSet_MP1Typedef& operator=(SLdrAnimSet_MP1Typedef&& other) = default;

  static void Load(SLdrAnimSet_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimSet_MP1Typedef& from, SLdrAnimSet_MP1Typedef& to);
  static SLdrAnimSet_MP1Typedef MakeCopy(const SLdrAnimSet_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrAnimSet_MP1Typedef, 0x40);
