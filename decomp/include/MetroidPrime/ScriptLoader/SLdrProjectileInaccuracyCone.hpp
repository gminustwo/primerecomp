#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileInaccuracy.hpp"

class CProjectileInaccuracyCone;

struct SLdrProjectileInaccuracyCone final : SLdrIProjectileInaccuracy {
  float mMaxError;

  SLdrProjectileInaccuracyCone();
  SLdrProjectileInaccuracyCone(SLdrProjectileInaccuracyCone&& other) = default;
  ~SLdrProjectileInaccuracyCone() override;
  SLdrProjectileInaccuracyCone& operator=(SLdrProjectileInaccuracyCone&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileInaccuracy > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileInaccuracy >& self) const override;
  rstl::auto_ptr< CProjectileInaccuracyCone > BuildTypedef(const rstl::rc_ptr< SLdrProjectileInaccuracyCone >& self) const;

  static void Load(SLdrProjectileInaccuracyCone& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileInaccuracyCone& from, SLdrProjectileInaccuracyCone& to);
  static SLdrProjectileInaccuracyCone MakeCopy(const SLdrProjectileInaccuracyCone& from);
};
CHECK_SIZEOF(SLdrProjectileInaccuracyCone, 0x10);
