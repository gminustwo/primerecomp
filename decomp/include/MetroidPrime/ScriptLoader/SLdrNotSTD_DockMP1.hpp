#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNotSTD_DockMP1 final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;
  TSLdrVector< CVector3f > x30_;
  bool x58_;
  bool x59_;

  SLdrNotSTD_DockMP1();
  SLdrNotSTD_DockMP1(SLdrNotSTD_DockMP1&& other) = default;
  ~SLdrNotSTD_DockMP1() override;
  SLdrNotSTD_DockMP1& operator=(SLdrNotSTD_DockMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNotSTD_DockMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNotSTD_DockMP1& from, SLdrNotSTD_DockMP1& to);
  static SLdrNotSTD_DockMP1 MakeCopy(const SLdrNotSTD_DockMP1& from);
};
CHECK_SIZEOF(SLdrNotSTD_DockMP1, 0x60);
