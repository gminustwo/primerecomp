#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlSchemeCommandIcon final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CObjectId x10_;

  SLdrControlSchemeCommandIcon();
  SLdrControlSchemeCommandIcon(SLdrControlSchemeCommandIcon&& other) = default;
  ~SLdrControlSchemeCommandIcon() override;
  SLdrControlSchemeCommandIcon& operator=(SLdrControlSchemeCommandIcon&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrControlSchemeCommandIcon& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSchemeCommandIcon& from, SLdrControlSchemeCommandIcon& to);
  static SLdrControlSchemeCommandIcon MakeCopy(const SLdrControlSchemeCommandIcon& from);
};
CHECK_SIZEOF(SLdrControlSchemeCommandIcon, 0x20);
