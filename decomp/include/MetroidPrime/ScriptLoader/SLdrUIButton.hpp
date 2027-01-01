#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCircle.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRectangle.hpp"

struct SLdrUIButton final : SGOComponentProperties {
  rstl::rc_ptr< SLdrRectangle > x8_;
  rstl::rc_ptr< SLdrCircle > x18_;
  ELdrUIBoundingType mUIBoundingType;

  SLdrUIButton();
  SLdrUIButton(SLdrUIButton&& other) = default;
  ~SLdrUIButton() override;
  SLdrUIButton& operator=(SLdrUIButton&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIButton& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIButton& from, SLdrUIButton& to);
  static SLdrUIButton MakeCopy(const SLdrUIButton& from);
};
CHECK_SIZEOF(SLdrUIButton, 0x30);
