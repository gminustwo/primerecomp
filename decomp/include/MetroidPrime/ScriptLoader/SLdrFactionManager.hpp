#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFactionManager final : SGOComponentProperties {
  CObjectId x8_;
  CDataEnumBitField x18_;
  CDataEnumBitField x80_;
  CDataEnumBitField xe8_;

  SLdrFactionManager();
  SLdrFactionManager(SLdrFactionManager&& other) = default;
  ~SLdrFactionManager() override;
  SLdrFactionManager& operator=(SLdrFactionManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFactionManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFactionManager& from, SLdrFactionManager& to);
  static SLdrFactionManager MakeCopy(const SLdrFactionManager& from);
};
CHECK_SIZEOF(SLdrFactionManager, 0x150);
