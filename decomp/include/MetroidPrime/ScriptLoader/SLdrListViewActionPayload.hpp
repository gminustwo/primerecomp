#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"

struct SLdrListViewActionPayload final : STypedefInterfaceProperties {
  SLdrListItem mListItem;

  SLdrListViewActionPayload();
  SLdrListViewActionPayload(SLdrListViewActionPayload&& other) = default;
  ~SLdrListViewActionPayload() override;
  SLdrListViewActionPayload& operator=(SLdrListViewActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrListViewActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrListViewActionPayload& from, SLdrListViewActionPayload& to);
  static SLdrListViewActionPayload MakeCopy(const SLdrListViewActionPayload& from);
};
CHECK_SIZEOF(SLdrListViewActionPayload, 0x28);
