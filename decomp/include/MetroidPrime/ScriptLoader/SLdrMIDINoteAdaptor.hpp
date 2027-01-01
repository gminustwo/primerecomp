#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDINoteAdaptor final : SGOComponentProperties {
  int x8_;

  SLdrMIDINoteAdaptor();
  SLdrMIDINoteAdaptor(SLdrMIDINoteAdaptor&& other) = default;
  ~SLdrMIDINoteAdaptor() override;
  SLdrMIDINoteAdaptor& operator=(SLdrMIDINoteAdaptor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDINoteAdaptor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINoteAdaptor& from, SLdrMIDINoteAdaptor& to);
  static SLdrMIDINoteAdaptor MakeCopy(const SLdrMIDINoteAdaptor& from);
};
CHECK_SIZEOF(SLdrMIDINoteAdaptor, 0x10);
