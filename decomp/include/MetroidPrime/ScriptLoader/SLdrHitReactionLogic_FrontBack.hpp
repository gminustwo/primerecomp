#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"

class CHitReactionLogic_FrontBack;

struct SLdrHitReactionLogic_FrontBack final : SLdrIHitReactionLogic {
  bool mSnap;

  SLdrHitReactionLogic_FrontBack();
  SLdrHitReactionLogic_FrontBack(SLdrHitReactionLogic_FrontBack&& other) = default;
  ~SLdrHitReactionLogic_FrontBack() override;
  SLdrHitReactionLogic_FrontBack& operator=(SLdrHitReactionLogic_FrontBack&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IHitReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIHitReactionLogic >& self) const override;
  rstl::auto_ptr< CHitReactionLogic_FrontBack > BuildTypedef(const rstl::rc_ptr< SLdrHitReactionLogic_FrontBack >& self) const;

  static void Load(SLdrHitReactionLogic_FrontBack& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHitReactionLogic_FrontBack& from, SLdrHitReactionLogic_FrontBack& to);
  static SLdrHitReactionLogic_FrontBack MakeCopy(const SLdrHitReactionLogic_FrontBack& from);
};
CHECK_SIZEOF(SLdrHitReactionLogic_FrontBack, 0x10);
