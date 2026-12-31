#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbI3DL2Settings.hpp"

struct SLdrReverbFieldNode final : SGOComponentProperties {
  SLdrReverbI3DL2Settings mReverbI3DL2Settings;
  bool x2a0_;

  SLdrReverbFieldNode();
  SLdrReverbFieldNode(SLdrReverbFieldNode&& other) = default;
  ~SLdrReverbFieldNode() override;
  SLdrReverbFieldNode& operator=(SLdrReverbFieldNode&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrReverbFieldNode& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReverbFieldNode& from, SLdrReverbFieldNode& to);
  static SLdrReverbFieldNode MakeCopy(const SLdrReverbFieldNode& from);
};
CHECK_SIZEOF(SLdrReverbFieldNode, 0x2a8);
