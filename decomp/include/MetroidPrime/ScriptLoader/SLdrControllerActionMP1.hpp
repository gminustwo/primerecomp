#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControllerActionMP1 final : SGOComponentProperties {
  int mCommand;
  bool mDeactivateOnClose;

  SLdrControllerActionMP1();
  SLdrControllerActionMP1(SLdrControllerActionMP1&& other) = default;
  ~SLdrControllerActionMP1() override;
  SLdrControllerActionMP1& operator=(SLdrControllerActionMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerActionMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerActionMP1& from, SLdrControllerActionMP1& to);
  static SLdrControllerActionMP1 MakeCopy(const SLdrControllerActionMP1& from);
};
CHECK_SIZEOF(SLdrControllerActionMP1, 0x10);
