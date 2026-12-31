#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"

struct SLdrUIListView final : SGOComponentProperties {
  TSLdrVector< SLdrListItem > x8_;
  CDataEnumValue x30_;
  CDataEnumValue x34_;
  bool x38_;
  bool x39_;

  SLdrUIListView();
  SLdrUIListView(SLdrUIListView&& other) = default;
  ~SLdrUIListView() override;
  SLdrUIListView& operator=(SLdrUIListView&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIListView& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIListView& from, SLdrUIListView& to);
  static SLdrUIListView MakeCopy(const SLdrUIListView& from);
};
CHECK_SIZEOF(SLdrUIListView, 0x40);
