#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"

class CHitReactionLogic_StdSnapAI;

struct SLdrHitReactionLogic_StdSnapAI final : SLdrIHitReactionLogic {
  bool mSnap;

  SLdrHitReactionLogic_StdSnapAI();
  SLdrHitReactionLogic_StdSnapAI(SLdrHitReactionLogic_StdSnapAI&& other) = default;
  ~SLdrHitReactionLogic_StdSnapAI() override;
  SLdrHitReactionLogic_StdSnapAI& operator=(SLdrHitReactionLogic_StdSnapAI&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IHitReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIHitReactionLogic >& self) const override;
  rstl::auto_ptr< CHitReactionLogic_StdSnapAI > BuildTypedef(const rstl::rc_ptr< SLdrHitReactionLogic_StdSnapAI >& self) const;

  static void Load(SLdrHitReactionLogic_StdSnapAI& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHitReactionLogic_StdSnapAI& from, SLdrHitReactionLogic_StdSnapAI& to);
  static SLdrHitReactionLogic_StdSnapAI MakeCopy(const SLdrHitReactionLogic_StdSnapAI& from);
};
CHECK_SIZEOF(SLdrHitReactionLogic_StdSnapAI, 0x10);
