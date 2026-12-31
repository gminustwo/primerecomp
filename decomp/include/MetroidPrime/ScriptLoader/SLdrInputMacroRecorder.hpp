#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInputMacroRecorder final : SGOComponentProperties {
  CObjectId x8_;

  SLdrInputMacroRecorder();
  SLdrInputMacroRecorder(SLdrInputMacroRecorder&& other) = default;
  ~SLdrInputMacroRecorder() override;
  SLdrInputMacroRecorder& operator=(SLdrInputMacroRecorder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInputMacroRecorder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInputMacroRecorder& from, SLdrInputMacroRecorder& to);
  static SLdrInputMacroRecorder MakeCopy(const SLdrInputMacroRecorder& from);
};
CHECK_SIZEOF(SLdrInputMacroRecorder, 0x18);
