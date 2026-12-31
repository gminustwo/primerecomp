#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrListItem final {
  rstl::string x0_;
  int x18_;
  uint x1c_;

  SLdrListItem();
  SLdrListItem(SLdrListItem&& other) = default;
  ~SLdrListItem();
  SLdrListItem& operator=(SLdrListItem&& other) = default;

  static void Load(SLdrListItem& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrListItem& from, SLdrListItem& to);
  static SLdrListItem MakeCopy(const SLdrListItem& from);
};
CHECK_SIZEOF(SLdrListItem, 0x20);
