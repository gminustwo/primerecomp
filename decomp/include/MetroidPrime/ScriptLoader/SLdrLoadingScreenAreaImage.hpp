#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLoadingScreenAreaImage final {
  CObjectId mArea;
  CObjectId mImage;

  SLdrLoadingScreenAreaImage();
  SLdrLoadingScreenAreaImage(SLdrLoadingScreenAreaImage&& other) = default;
  ~SLdrLoadingScreenAreaImage();
  SLdrLoadingScreenAreaImage& operator=(SLdrLoadingScreenAreaImage&& other) = default;

  static void Load(SLdrLoadingScreenAreaImage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLoadingScreenAreaImage& from, SLdrLoadingScreenAreaImage& to);
  static SLdrLoadingScreenAreaImage MakeCopy(const SLdrLoadingScreenAreaImage& from);
};
CHECK_SIZEOF(SLdrLoadingScreenAreaImage, 0x20);
