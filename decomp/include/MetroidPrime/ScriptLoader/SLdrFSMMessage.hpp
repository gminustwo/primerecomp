#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFSMMessage final : SGOComponentProperties {
  SLdrFSMMessage();
  SLdrFSMMessage(SLdrFSMMessage&& other) = default;
  ~SLdrFSMMessage() override;
  SLdrFSMMessage& operator=(SLdrFSMMessage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFSMMessage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMMessage& from, SLdrFSMMessage& to);
  static SLdrFSMMessage MakeCopy(const SLdrFSMMessage& from);
};
CHECK_SIZEOF(SLdrFSMMessage, 0x8);
