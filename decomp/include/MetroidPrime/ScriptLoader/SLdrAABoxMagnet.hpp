#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAABoxMagnet final : SGOComponentProperties {
  ELdrAABoxFace mAABoxFace;
  bool xc_;

  SLdrAABoxMagnet();
  SLdrAABoxMagnet(SLdrAABoxMagnet&& other) = default;
  ~SLdrAABoxMagnet() override;
  SLdrAABoxMagnet& operator=(SLdrAABoxMagnet&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAABoxMagnet& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAABoxMagnet& from, SLdrAABoxMagnet& to);
  static SLdrAABoxMagnet MakeCopy(const SLdrAABoxMagnet& from);
};
CHECK_SIZEOF(SLdrAABoxMagnet, 0x10);
