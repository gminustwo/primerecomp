#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCRC32EventCriteria final : STypedefInterfaceProperties {
  CStringCRC32 x8_;

  SLdrCRC32EventCriteria();
  SLdrCRC32EventCriteria(SLdrCRC32EventCriteria&& other) = default;
  ~SLdrCRC32EventCriteria() override;
  SLdrCRC32EventCriteria& operator=(SLdrCRC32EventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrCRC32EventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCRC32EventCriteria& from, SLdrCRC32EventCriteria& to);
  static SLdrCRC32EventCriteria MakeCopy(const SLdrCRC32EventCriteria& from);
};
CHECK_SIZEOF(SLdrCRC32EventCriteria, 0x10);
