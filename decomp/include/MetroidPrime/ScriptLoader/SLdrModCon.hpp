#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrModCon final : SGOComponentProperties {
  CObjectId x8_;
  CDataEnumBitField x18_;
  ELdrRenderTargetScene mRenderTargetScene;
  bool x84_;

  SLdrModCon();
  SLdrModCon(SLdrModCon&& other) = default;
  ~SLdrModCon() override;
  SLdrModCon& operator=(SLdrModCon&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrModCon& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrModCon& from, SLdrModCon& to);
  static SLdrModCon MakeCopy(const SLdrModCon& from);
};
CHECK_SIZEOF(SLdrModCon, 0x88);
