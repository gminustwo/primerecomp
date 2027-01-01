#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCRC32ActionPayload final : STypedefInterfaceProperties {
  CStringCRC32 x8_;

  SLdrCRC32ActionPayload();
  SLdrCRC32ActionPayload(SLdrCRC32ActionPayload&& other) = default;
  ~SLdrCRC32ActionPayload() override;
  SLdrCRC32ActionPayload& operator=(SLdrCRC32ActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrCRC32ActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCRC32ActionPayload& from, SLdrCRC32ActionPayload& to);
  static SLdrCRC32ActionPayload MakeCopy(const SLdrCRC32ActionPayload& from);
};
CHECK_SIZEOF(SLdrCRC32ActionPayload, 0x10);
