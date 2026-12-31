#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUIWidget final : SGOComponentProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CDataEnumValue x10_;
  CDataEnumValue x14_;
  CDataEnumValue x18_;
  ELdrUIWidgetState mUIWidgetState;
  ELdrUIWidgetAction x20_;
  ELdrUIWidgetAction x24_;
  ELdrUITouchProcess mUITouchProcess;
  ELdrUIWidgetAction x2c_;
  ELdrUIWidgetAction x30_;
  ELdrUIWidgetAction x34_;
  ELdrUIWidgetAction x38_;
  ELdrUIWidgetAction x3c_;
  ELdrUIWidgetAction x40_;
  ELdrUIWidgetAction x44_;
  ELdrUIWidgetAction x48_;
  bool x4c_;
  bool x4d_;
  bool x4e_;
  bool x4f_;

  SLdrUIWidget();
  SLdrUIWidget(SLdrUIWidget&& other) = default;
  ~SLdrUIWidget() override;
  SLdrUIWidget& operator=(SLdrUIWidget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIWidget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIWidget& from, SLdrUIWidget& to);
  static SLdrUIWidget MakeCopy(const SLdrUIWidget& from);
};
CHECK_SIZEOF(SLdrUIWidget, 0x50);
